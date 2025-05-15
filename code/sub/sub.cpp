#include <iostream>
#include <string>
#include <cstring>
#include <unistd.h>
#include <optional>
#include <netinet/in.h>
#include <sstream>
#include <arpa/inet.h>
#include "/home/devin2/cse123rov/servo-control/servo.h"
#include "/home/devin2/cse123rov/code/attitude/BNO055.h"
#include "/home/devin2/cse123rov/light-subsystem/light.h"


#define PORT 1239
#define SERVER_IP "169.233.116.98"
#define BUFFER_SIZE 4096

#define TOP_SERVO 18
#define DOWN_SERVO 24
#define RIGHT_SERVO 12
#define LEFT_SERVO 1
#define MOTOR 14

// Parses a float value from a line in the format: "Key:Value"
// Returns `defaultValue` if parsing fails or the key isn't found
float extractFloatValue(const std::string& msg, const std::string& key, float defaultValue = 0.0f) {
    std::istringstream stream(msg);
    std::string line;

    while (std::getline(stream, line)) {
        if (line.rfind(key, 0) == 0) {  // line starts with key
            std::size_t colon_pos = line.find(':');
            if (colon_pos != std::string::npos) {
                std::string value_str = line.substr(colon_pos + 1);
                try {
                    return std::stof(value_str);
                } catch (const std::exception& e) {
                    std::cerr << "Failed to parse float from '" << key << "': " << e.what() << std::endl;
                    return defaultValue;
                }
            }
        }
    }

    std::cerr << "Key not found: " << key << std::endl;
    return defaultValue;
}


int main() {
    int server_fd;
    sockaddr_in address;
    socklen_t addrlen = sizeof(address);
    char buffer[BUFFER_SIZE];

    // Create socket
    server_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (server_fd == -1) {
        std::cerr << "Socket creation failed.\n";
        return 1;
    }

    // Bind to port
    address.sin_family = AF_INET;
    address.sin_port = htons(PORT);
    inet_pton(AF_INET, SERVER_IP, &address.sin_addr);
    setup();
    light_setup();

    if (connect(server_fd, (sockaddr *)&address, addrlen) == -1)
    {
        std::cerr << "Failed to connect to server.\n";
        close(server_fd);
        return 1;
    }
    std::string ID = "submarine";
    send(server_fd, ID.c_str(), ID.size(), 0);
    if(gpioInitialise()< 0){
        std::cout << "Failed to initialize" << std::endl;
        return 1;
    }
    // Read and display incoming data
    while (true) {
        memset(buffer, 0, BUFFER_SIZE);
        float input = 0.0f;
        ssize_t bytesReceived = recv(server_fd, buffer, BUFFER_SIZE - 1, 0);
        if (bytesReceived <= 0) {
            std::cerr << "Connection closed or error occurred.\n";
        }
        std::string msg(buffer);
        float X_input = extractFloatValue(msg, "Right Stick X:");
        float Y_input = extractFloatValue(msg, "Right Stick Y:");
        float P_input = extractFloatValue(msg, "Left Stick Y:");
        float RB_LIGHT_ON = extractFloatValue(msg, "Right Trigger:");
        float LB_LIGHT_ON = extractFloatValue(msg, "Left Trigger:");
        if (RB_LIGHT_ON > 0){
            light_on();
        }
        if (LB_LIGHT_ON > 0){
            light_off();
        }

        int X_pulse_width = servo_input_to_pulse(X_input * -1.0f);
        int X_pulse_width_opp = servo_input_to_pulse(X_input);
        int Y_pulse_width = servo_input_to_pulse(Y_input * -1.0f);
        int Y_pulse_width_opp = servo_input_to_pulse(Y_input);
        int P_pulse_width = motor_input_to_pulse(P_input * -1.0f);

        gpioServo(TOP_SERVO, X_pulse_width);
        gpioServo(DOWN_SERVO, X_pulse_width_opp);
        gpioServo(RIGHT_SERVO, Y_pulse_width);
        
        gpioServo(LEFT_SERVO, Y_pulse_width_opp);
        gpioServo(MOTOR, P_pulse_width);
        std::string query;
        query = sensor_query();
        send(server_fd, query.c_str(), query.size(), 0);
        //send(server_fd, "hi", 2, 0);
    }
    close(server_fd);
    return 0;
}
