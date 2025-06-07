#include "camera_tcp_connection.h"

#define MAX_BUF_SZ 65536

Camera_TCP_Connection::Camera_TCP_Connection(ip::tcp::socket &&socket, Observer &observer, int conn_id) : 
tcp_socket(std::move(socket)), recv_buf(), send_buf(), send_mutex(), observer(observer), is_receiving(false), is_sending(false), id(conn_id)
{}

void Camera_TCP_Connection::exec_recv(void){
    is_receiving = true;
    auto buf = recv_buf.prepare(MAX_BUF_SZ);
    //auto ref = shared_from_this(); // Boost shared pointer management
    tcp_socket.async_read_some(buf,[this](auto &err, size_t num_bytes_read){
        if(err){
            std::cerr << "Error: Unable to receive message from TCP socket; " << err.message() << "\n";
            //return cleanup();
        }

        recv_buf.commit(num_bytes_read);

        observer.on_recv(id,(char*)(recv_buf.data().data()),num_bytes_read);

        recv_buf.consume(num_bytes_read);

        this->exec_recv();
    });
}

// void Camera_TCP_Connection::exec_send(void){
//     is_sending = true;
//     //auto ref = shared_from_this();

//     tcp_socket.async_write_some(send_buf.data(),[this](auto &err, size_t num_bytes_sent){
//         //boost::system::error_code err;
//         //std::size_t num_bytes_sent = tcp_socket.write_some(send_buf.data(), err);

//         std::cout << "WRITING SOME" << std::endl;
//         if(err){
//             std::cerr << "Error: Unable to send message to TCP socket; " << err.message() << "\n";
//             return cleanup();
//         }

//         auto guard = std::lock_guard<std::mutex>(send_mutex);
//         std::cout << "[send] Consumed " << num_bytes_sent << ", remaining: " << send_buf.size() << std::endl;
//         send_buf.consume(num_bytes_sent);

//         if(send_buf.size() == 0){
//             std::cout << "0 SIZE BUFFER";
//             is_sending = false;
//             return;
//         }
    
//         exec_send();
//     });
// }
// void Camera_TCP_Connection::exec_send(void) {
//     is_sending = true;

//     boost::asio::async_write(tcp_socket, send_buf.data(), [this](auto err, size_t num_bytes_sent) {
//         if (err) {
//             std::cerr << "Error: Unable to send message to TCP socket; " << err.message() << "\n";
//             return cleanup();
//         }

//         std::lock_guard<std::mutex> guard(send_mutex);
//         send_buf.consume(num_bytes_sent);

//         if (send_buf.size() == 0) {
//             is_sending = false;
//             return;
//         }

//         exec_send();  // Only if you have more queued after
//     });
// }
void Camera_TCP_Connection::exec_send() {
    auto self = shared_from_this(); // Assume you inherit from enable_shared_from_this
    boost::asio::async_write(tcp_socket, send_buf.data(),
        [this, self](boost::system::error_code ec, std::size_t bytes_transferred) {
            if (ec) {
                std::cerr << "Send error: " << ec.message() << std::endl;
                is_sending = false;
                return;
            }

            {
                std::lock_guard<std::mutex> guard(send_mutex);
                // Remove sent data
                send_buf.consume(bytes_transferred);

                if (send_buf.size() > 0) {
                    // More data to send — continue sending
                    exec_send();
                } else {
                    // No more data — stop sending
                    is_sending = false;
                }
            }
        });
}



// The two functions below are abstract and intended to be overwritten
void Camera_TCP_Connection::Observer::on_recv(int conn_id, char* data, size_t n) {}
void Camera_TCP_Connection::Observer::on_close_conn(int conn_id){}

//Camera_TCP_Connection* Camera_TCP_Connection::tcp_conn = nullptr;
// Camera_TCP_Connection* Camera_TCP_Connection::get_instance(ip::tcp::socket && socket, Observer & observer, int conn_id){
//     if(tcp_conn == nullptr) tcp_conn = new Camera_TCP_Connection(std::move(socket),observer,conn_id);
//     return tcp_conn;
// }
// Camera_TCP_Connection* Camera_TCP_Connection::get_instance(void){
//     return tcp_conn;
// }

std::shared_ptr<Camera_TCP_Connection>
Camera_TCP_Connection::create(ip::tcp::socket &&socket, Camera_TCP_Connection::Observer &observer,int id) {

    return std::shared_ptr<Camera_TCP_Connection>(new Camera_TCP_Connection{std::move(socket), observer, id});
}

void Camera_TCP_Connection::start_receiving(void){
    if(!is_receiving) exec_recv();
}

void Camera_TCP_Connection::send_tcp_msg(const char *data, size_t n) {
    bool should_start_send = false;
    {
        std::lock_guard<std::mutex> guard(send_mutex);

        auto buf = send_buf.prepare(n); // Reserve space
        boost::asio::buffer_copy(buf, boost::asio::buffer(data, n)); // copy data into reserved space
    
        send_buf.commit(n);

        if (!is_sending) {
            is_sending = true;
            should_start_send = true;
        }
    }

    if (should_start_send) exec_send();
}
// void Camera_TCP_Connection::send_tcp_msg(const char *data, size_t n) {
//     boost::system::error_code ec;
//     boost::asio::write(tcp_socket, boost::asio::buffer(data, n), ec);
//     if (ec) {
//         std::cerr << "[send_tcp_msg] Send error: " << ec.message() << "\n";
//         cleanup();
//         throw std::runtime_error("TCP send failed"); // <--- Force exit
//     }
// }


void Camera_TCP_Connection::cleanup(void){
    try {
        tcp_socket.cancel(); //Cancel async operations if async
        tcp_socket.close();
    } catch (std::exception &e){
        std::cerr << "Error: Unable to close TCP socket; " << e.what() << "\n";
        return;
    }

    observer.on_close_conn(this->id);
}

