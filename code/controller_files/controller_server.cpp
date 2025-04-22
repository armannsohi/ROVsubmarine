#include <iostream>
#include <winsock2.h>
#include <ws2tcpip.h>
#include <Xinput.h>
#include <string>
#include <sstream>

#pragma comment(lib, "Ws2_32.lib")
#pragma comment(lib, "XInput.lib")

#define SERVER_IP "172.20.10.8"
#define SERVER_PORT 1234

// Converts a DWORD value into a readable string for controller buttons
std::string getButtonState(DWORD buttonState, DWORD buttonMask, const std::string &buttonName)
{
    return (buttonState & buttonMask) ? buttonName + ": pressed" : buttonName + ": not pressed";
}

// Sends the full controller state to the server
void sendControllerState(SOCKET sock, const XINPUT_STATE &state)
{
    std::stringstream msg;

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

    // Left Trigger and Right Trigger (converted to range 0-255 for easier processing)
    msg << "Left Trigger: " << (int)state.Gamepad.bLeftTrigger << "\n";
    msg << "Right Trigger: " << (int)state.Gamepad.bRightTrigger << "\n";

    // Left and Right Thumbsticks (with normalized values)
    msg << "Left Thumbstick X: " << (int)state.Gamepad.sThumbLX << "\n";
    msg << "Left Thumbstick Y: " << (int)state.Gamepad.sThumbLY << "\n";
    msg << "Right Thumbstick X: " << (int)state.Gamepad.sThumbRX << "\n";
    msg << "Right Thumbstick Y: " << (int)state.Gamepad.sThumbRY << "\n";

    // Send the message to the server
    send(sock, msg.str().c_str(), msg.str().size(), 0);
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
