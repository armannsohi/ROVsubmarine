#include <iostream>
#include <winsock2.h>
#include <ws2tcpip.h>
#include <Xinput.h>
#include <string>
#include <sstream>
#include <iomanip>
#include <cmath>
#include <thread>

#pragma comment(lib, "Ws2_32.lib")
#pragma comment(lib, "XInput.lib")

#define SERVER_IP "169.233.116.174"
#define SERVER_PORT 1234
#define BUFFER_SIZE 4096

// Converts a DWORD value into a readable string for controller buttons
std::string getButtonState(DWORD buttonState, DWORD buttonMask, const std::string &buttonName)
{
    return (buttonState & buttonMask) ? buttonName + ": pressed" : buttonName + ": not pressed";
}

// Helper function to normalize thumbstick values (-32768 to 32767) into -0.5 to 0.5
float normalizeThumb(int x, int y)
{
    float fx = static_cast<float>(x);
    float fy = static_cast<float>(y);
    float magnitude = sqrt(fx * fx + fy * fy);
    if (magnitude <= XINPUT_GAMEPAD_LEFT_THUMB_DEADZONE)
    {
        return 0.0f;
    }
    return fx / magnitude;
}

// Helper function to normalize trigger values (0 to 255) into 0.0 to 1.0
float normalizeTrigger(BYTE value)
{
    return static_cast<float>(value) / 255.0f;
}

// Sends the full normalized controller state to the server
void sendControllerState(SOCKET sock, const XINPUT_STATE &state)
{
    std::stringstream msg;
    msg << std::fixed << std::setprecision(3); // Limit float precision

    // Buttons
    msg << getButtonState(state.Gamepad.wButtons, XINPUT_GAMEPAD_A, "A") << "\n";
    msg << getButtonState(state.Gamepad.wButtons, XINPUT_GAMEPAD_B, "B") << "\n";
    msg << getButtonState(state.Gamepad.wButtons, XINPUT_GAMEPAD_X, "X") << "\n";
    msg << getButtonState(state.Gamepad.wButtons, XINPUT_GAMEPAD_Y, "Y") << "\n";
    msg << getButtonState(state.Gamepad.wButtons, XINPUT_GAMEPAD_START, "START") << "\n";
    msg << getButtonState(state.Gamepad.wButtons, XINPUT_GAMEPAD_BACK, "BACK") << "\n";
    msg << getButtonState(state.Gamepad.wButtons, XINPUT_GAMEPAD_LEFT_THUMB, "LEFT_THUMB") << "\n";
    msg << getButtonState(state.Gamepad.wButtons, XINPUT_GAMEPAD_RIGHT_THUMB, "RIGHT_THUMB") << "\n";
    msg << getButtonState(state.Gamepad.wButtons, XINPUT_GAMEPAD_LEFT_SHOULDER, "LEFT_SHOULDER") << "\n";
    msg << getButtonState(state.Gamepad.wButtons, XINPUT_GAMEPAD_RIGHT_SHOULDER, "RIGHT_SHOULDER") << "\n";

    // Triggers (0 to 1.0)
    msg << "Left Trigger: " << normalizeTrigger(state.Gamepad.bLeftTrigger) << "\n";
    msg << "Right Trigger: " << normalizeTrigger(state.Gamepad.bRightTrigger) << "\n";

    // Thumbsticks (-0.5 to 0.5)
    msg << "Left Thumbstick X: " << normalizeThumb(state.Gamepad.sThumbLX, state.Gamepad.sThumbLY) << "\n";
    msg << "Left Thumbstick Y: " << normalizeThumb(state.Gamepad.sThumbLY, state.Gamepad.sThumbLX) << "\n";
    msg << "Right Thumbstick X: " << normalizeThumb(state.Gamepad.sThumbRX, state.Gamepad.sThumbRY) << "\n";
    msg << "Right Thumbstick Y: " << normalizeThumb(state.Gamepad.sThumbRY, state.Gamepad.sThumbRX) << "\n";

    // Send the message
    send(sock, msg.str().c_str(), msg.str().size(), 0);
}

void udp_listener()
{
    WSADATA wsaData;
    if (WSAStartup(MAKEWORD(2, 2), &wsaData) != 0)
    {
        std::cerr << "WSAStartup failed.\n";
        return;
    }

    SOCKET sock = socket(AF_INET, SOCK_DGRAM, IPPROTO_UDP);
    sockaddr_in addr{};
    addr.sin_family = AF_INET;
    addr.sin_port = htons(1235);
    addr.sin_addr.s_addr = INADDR_ANY;

    bind(sock, (sockaddr *)&addr, sizeof(addr));
    char buffer[BUFFER_SIZE];
    std::cout << "[Client A] Listening for UDP messages...\n";

    while (true)
    {
        memset(buffer, 0, BUFFER_SIZE);
        ssize_t bytes = recv(sock, buffer, BUFFER_SIZE, 0);
        if (bytes <= 0){
            std::cerr << "Nothing\n";
        }
        if (bytes > 0)
        {
            std::cout << "[Client A] Received UDP: " << buffer << "\n";
        }
    }
    WSACleanup();
    closesocket(sock);
}

int main()
{
    WSADATA wsaData;
    std::thread(udp_listener).detach();
    Sleep(1);

    // Initialize Winsock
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

    DWORD dwResult;
    std::string ID = "controller:1235";
    send(sock, ID.c_str(), ID.size(), 0);
    char buffer[BUFFER_SIZE];
    while (true)
    {
        ssize_t bytes = recv(sock, buffer, 4096, 0);
        if (bytes > 0)
        {
            std::cout << "[Client A] Received UDP: " << std::string(buffer, bytes) << "\n";
        }

        XINPUT_STATE state;
        ZeroMemory(&state, sizeof(XINPUT_STATE));
        dwResult = XInputGetState(0, &state); // Controller 0

        if (dwResult == ERROR_SUCCESS)
        {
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