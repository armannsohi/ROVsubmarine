#include <iostream>
#include <winsock2.h>
#include <ws2tcpip.h>
#include <Xinput.h>
#include <string>
#include <sstream>
#include <cmath>

#pragma comment(lib, "Ws2_32.lib")
#pragma comment(lib, "XInput.lib")

#define SERVER_IP "172.20.10.8"
#define SERVER_PORT 1234

struct ControllerStatePacket {
    float lx, ly;
    float rx, ry;
    float lt, rt;
    WORD buttons;
};

// Converts a DWORD value into a readable string for controller buttons
std::string getButtonState(DWORD buttonState, DWORD buttonMask, const std::string &buttonName)
{
    return (buttonState & buttonMask) ? buttonName + ": pressed" : buttonName + ": not pressed";
}

float normalizeThumbstick(SHORT value) {
    return (value < 0) ? (value / 32768.0f) : (value / 32767.0f);
}

float normalizeTrigger(BYTE value) {
    return value / 255.0f;
}

float applyDeadzone(float value, float deadzone = 0.1f) {
    return (fabs(value) < deadzone) ? 0.0f : value;
}

// Sends the full controller state to the server
void sendControllerState(SOCKET sock, const XINPUT_STATE& state) {
    ControllerStatePacket packet;
    packet.lx = applyDeadzone(normalizeThumbstick(state.Gamepad.sThumbLX));
    packet.ly = applyDeadzone(normalizeThumbstick(state.Gamepad.sThumbLY));
    packet.rx = applyDeadzone(normalizeThumbstick(state.Gamepad.sThumbRX));
    packet.ry = applyDeadzone(normalizeThumbstick(state.Gamepad.sThumbRY));
    packet.lt = normalizeTrigger(state.Gamepad.bLeftTrigger);
    packet.rt = normalizeTrigger(state.Gamepad.bRightTrigger);
    packet.buttons = state.Gamepad.wButtons;

    send(sock, reinterpret_cast<const char*>(&packet), sizeof(packet), 0);
}

int main()
{
    // Initialize Winsock
    WSADATA wsaData;
    if (WSAStartup(MAKEWORD(2, 2), &wsaData) != 0)
    {
        std::cerr << "WSAStartup failed.\n";
        return 1;
    }

    // Create socket and connect
    SOCKET sock = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
    if (sock == INVALID_SOCKET)
    {
        std::cerr << "Socket creation failed.\n";
        WSACleanup();
        return 1;
    }

    sockaddr_in serverAddr{};
    serverAddr.sin_family = AF_INET;
    serverAddr.sin_port = htons(SERVER_PORT);
    inet_pton(AF_INET, SERVER_IP, &serverAddr.sin_addr);

    if (connect(sock, (sockaddr *)&serverAddr, sizeof(serverAddr)) == SOCKET_ERROR)
    {
        std::cerr << "Failed to connect to server.\n";
        closesocket(sock);
        WSACleanup();
        return 1;
    }

    std::cout << "Connected to server.\n";

    // Main loop
    XINPUT_STATE state;
    DWORD dwResult;
    while (true)
    {
        ZeroMemory(&state, sizeof(XINPUT_STATE));
        dwResult = XInputGetState(0, &state); // Controller 0

        if (dwResult == ERROR_SUCCESS)
        {
            // Controller is connected and we can read the state
            sendControllerState(sock, state);
        }
        else
        {
            std::cerr << "Controller not connected.\n";
        }

        Sleep(100); // Poll at 10 FPS
    }

    // Cleanup
    closesocket(sock);
    WSACleanup();
    return 0;
}
