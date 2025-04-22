// controller.cpp
#include <winsock2.h>
#include <ws2tcpip.h>
#include <windows.h>
#include <Xinput.h>
#include <iostream>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <cmath>

#pragma comment(lib, "ws2_32.lib")
#pragma comment(lib, "Xinput.lib")

float normalizeThumbstick(SHORT val) {
    return (val < 0) ? (val / 32768.0f) : (val / 32767.0f);
}

float normalizeTrigger(BYTE val) {
    return val / 255.0f;
}

float applyDeadzone(float val, float deadzone = 0.24f) {
    if (fabs(val) < deadzone)
        return 0.0f;
    return val;
}

void sendControllerState(SOCKET sock, const XINPUT_STATE& state) {
    float lx = applyDeadzone(normalizeThumbstick(state.Gamepad.sThumbLX));
    float ly = applyDeadzone(normalizeThumbstick(state.Gamepad.sThumbLY));
    float rx = applyDeadzone(normalizeThumbstick(state.Gamepad.sThumbRX));
    float ry = applyDeadzone(normalizeThumbstick(state.Gamepad.sThumbRY));
    float lt = normalizeTrigger(state.Gamepad.bLeftTrigger);
    float rt = normalizeTrigger(state.Gamepad.bRightTrigger);
    WORD buttons = state.Gamepad.wButtons;

    char buffer[128];
    int len = snprintf(buffer, sizeof(buffer),
        "%.3f,%.3f,%.3f,%.3f,%.2f,%.2f,%u\n",
        lx, ly, rx, ry, lt, rt, buttons);

    send(sock, buffer, len, 0);
}

int main() {
    WSADATA wsaData;
    if (WSAStartup(MAKEWORD(2, 2), &wsaData) != 0) {
        std::cerr << "WSAStartup failed\n";
        return 1;
    }

    SOCKET sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock == INVALID_SOCKET) {
        std::cerr << "Socket creation failed\n";
        WSACleanup();
        return 1;
    }

    sockaddr_in serverAddr;
    serverAddr.sin_family = AF_INET;
    serverAddr.sin_port = htons(1234); // Change to your port
    inet_pton(AF_INET, "172.20.10.9", &serverAddr.sin_addr); // Change to your Pi's IP

    if (connect(sock, (sockaddr*)&serverAddr, sizeof(serverAddr)) < 0) {
        std::cerr << "Connection failed\n";
        closesocket(sock);
        WSACleanup();
        return 1;
    }

    std::cout << "Connected to server.\n";

    XINPUT_STATE state;
    DWORD dwResult;

    while (true) {
        dwResult = XInputGetState(0, &state);

        if (dwResult == ERROR_SUCCESS) {
            sendControllerState(sock, state);
        } else {
            std::cerr << "Controller not connected.\n";
        }

        Sleep(50); // 20 FPS update
    }

    closesocket(sock);
    WSACleanup();
    return 0;
}
