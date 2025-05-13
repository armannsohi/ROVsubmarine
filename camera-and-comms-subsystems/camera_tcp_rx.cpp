#include "camera_tcp_rx.h"

Camera_TCP_RX * tcp_server = nullptr;

// The three functions below are intended to be overwritten
void Camera_TCP_RX::Observer::on_conn_success(int conn_id){}
void Camera_TCP_RX::Observer::on_recv(int conn_id, char* data, size_t n){}
void Camera_TCP_RX::Observer::on_close_conn(int conn_id){}

// Constructor definition
Camera_TCP_RX::Camera_TCP_RX(io_context &io_context, Observer &observer) : 
tcp_acceptor(io_context), tcp_connections(), observer(observer), num_connections(0), is_accepting(false), is_closed(false)
{}

void Camera_TCP_RX::accept_new_connection(void){
    is_accepting = true;
    tcp_acceptor.async_accept([this](auto &err, ip::tcp::socket socket){
        if(err){
            std::cerr << "Error: Unable to accept new TCP connection. " << err.message() << "\n";

            is_accepting = false;
            return;
        } else {
            Camera_TCP_Connection* tcp_connection = Camera_TCP_Connection::get_instance(std::move(socket),*this,num_connections);
            
            tcp_connection->start_receiving();

            std::pair<int,Camera_TCP_Connection*> tagged_connection(num_connections,std::move(tcp_connection));
            tcp_connections.insert({tagged_connection});

            std::cout << "Success: Accepted new TCP connection.\n";

            observer.on_conn_success(num_connections);
            num_connections++;
        } 
        this->accept_new_connection();
    });
}

void Camera_TCP_RX::on_recv(int conn_id, char *data, size_t n){

    observer.on_recv(conn_id,data,n);
}


void Camera_TCP_RX::on_close_conn(int conn_id)
{
    if(is_closed) return;
    if(tcp_connections.erase(conn_id) > 0){
        std::cout << "Successfully closed TCP connection./n";
        observer.on_close_conn(conn_id);
    }
}

bool Camera_TCP_RX::listen(const ip::tcp &protocol, uint16_t port){
    try {
        // Open socket and set 
        tcp_acceptor.open(protocol);
        tcp_acceptor.set_option(ip::tcp::acceptor::reuse_address(true));
        
        // Bind socket to addr and listen
        ip::tcp::endpoint endpoint = ip::tcp::endpoint(protocol,port);
        tcp_acceptor.bind(endpoint);
        tcp_acceptor.listen(socket_base::max_connections);

    } catch(std::exception &err){
        std::cerr << "Error: Unable to listen for tcp connections; " << err.what() << "\n";
        return false;
    }

    return true;
}

void Camera_TCP_RX::start_accept_pending_connection(void){
    if(!is_accepting) accept_new_connection();
}

void Camera_TCP_RX::send_tcp_msg(int conn_id, char *data, size_t n){
    if(tcp_connections.count(conn_id)==0){
        std::cerr << "Error: Send TCP message. No connection found";
        return;
    }
    tcp_connections.at(conn_id)->send_tcp_msg(data,n);
}

void Camera_TCP_RX::cleanup(void){
    is_closed = true;
    tcp_acceptor.cancel();

    for(auto &connection_i : tcp_connections) connection_i.second->cleanup();

    tcp_connections.clear();
    std::cout << "Successfully disconnected from TCP connection.\n";
    is_closed = false;
}
