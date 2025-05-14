#pragma once
#include "camera_tcp_connection.h"

using namespace boost::asio;
class Camera_TCP_TX : Camera_TCP_Connection::Observer { 
public:
    //Override observer
    struct Observer {
    virtual void on_conn_success();
    virtual void on_recv(const char* data, size_t n);
    virtual void on_disconnect();
    };

    Camera_TCP_TX(io_context &context, Observer &observer);

    void connect(ip::tcp::endpoint &ep);
    void disconnect(void);
    void send_tcp_msg(const char* data, size_t n);

private:
    void on_recv(int conn_id, char* data, size_t n) override;
    void on_close_conn(int conn_id) override;

    std::shared_ptr<Camera_TCP_Connection> tcp_connection;
    Observer &observer;
    io_context &context; 
};

