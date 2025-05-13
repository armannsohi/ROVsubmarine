#pragma once
#include<iostream>
#include<boost/asio.hpp>

using namespace boost::asio;

class Camera_TCP_Connection {
    public:
        struct Observer {
            virtual void on_recv(int conn_id, char* data, size_t n);
            virtual void on_close_conn(int conn_id);
        };

        Camera_TCP_Connection(const Camera_TCP_Connection &inst) = delete;

        static Camera_TCP_Connection* get_instance(ip::tcp::socket &&socket, Observer &observer,int conn_id=0);
        static Camera_TCP_Connection* get_instance(void);

        void start_receiving(void);
        void send_tcp_msg(const char* data, size_t n);
        void cleanup(void);

        Camera_TCP_Connection(ip::tcp::socket &&socket, Observer &observer, int conn_id=0);

    private:
        //Camera_TCP_Connection(ip::tcp::socket &&socket, Observer &observer, int conn_id=0);
        ip::tcp::socket tcp_socket;
        streambuf send_buf, recv_buf;
        std::mutex send_mutex;
        Observer &observer;
        int id;
        bool is_sending, is_receiving;
        static Camera_TCP_Connection* tcp_conn; // Singleton
        void exec_recv(void);
        void exec_send(void);

};