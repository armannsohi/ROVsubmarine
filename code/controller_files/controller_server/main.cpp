#include <iostream>
#include <SDL3/SDL.h>
#include <QTcpSocket>
#include <QCoreApplication>
#include <QHostAddress>
#include <QThread>
#include <sstream>
#include <string>
#include<opencv2/opencv.hpp>
#include<opencv2/videoio.hpp>
#include<opencv2/highgui/highgui.hpp>
#include<opencv2/imgproc.hpp>
#include "C:/Users/arman/cse123/cse123rov/code/controller_files/controller.h"
#include "C:/Users/arman/cse123/cse123rov/camera-and-comms-subsystems/camera_udp_rx.h"

#define SERVER_IP   "169.233.112.226"  // <--- CHANGE THIS to your Pi's IP!
#define SERVER_PORT 1234

bool TCP_To_Buoy(QTcpSocket& socket){
    socket.connectToHost(SERVER_IP, SERVER_PORT);
    if (!socket.waitForConnected(3000)){
        qDebug() << "Conneciton Failed: " << socket.errorString();
        return false;
    }
    return true;
}

void Send_To_Buoy(QTcpSocket& socket, std::stringstream& ss){
    std::string temp = ss.str();
    socket.write(temp.c_str(), static_cast<qint64>(temp.length()));
    socket.flush();
}



int main(int argc, char *argv[])
{
    QCoreApplication app(argc, argv);
    QTcpSocket socket;
    SDL_Gamepad* gamepad = nullptr;
    std::stringstream ss;
    initialize_SDL(gamepad);
    if(TCP_To_Buoy(socket) == false){
        return 1;
    }
    std::string ID = "controller:1235";
    socket.write(ID.c_str(), static_cast<qint64>(ID.length()));
    socket.flush();
    while(true){
        SDL_PumpEvents();
        GetInput_Packed(gamepad, ss);
        Send_To_Buoy(socket, ss);
        ss.str("");
        ss.clear();
        //std::cout << ss.str() << std::endl;
        QThread::msleep(100);
    }
    return 0;
}
