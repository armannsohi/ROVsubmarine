#include<iostream>
#include<cstdlib>

#include "camera_tcp_rx.h"

#define PORT 1234
int main(int argc, char** argv){
    std::cout << "Initialize image TCP sender.\n";
    
    // TODO: Abstract TCP code similarly to UDP code
    struct : Camera_TCP_TX::Observer {
		void Camera_TCP_TX::Observer::on_conn_success(int conn_id){
			std::cout << "New client connected with id " << conn_id << std::endl;
		}
		void Camera_TCP_TX::Observer::on_recv(int conn_id, char* data, size_t n){
			std::cout << "Data received from client " << conn_id << ": ";
			std::cout.write(data, n);
			std::cout << std::endl;
		}
		void Camera_TCP_TX::Observer::on_close_conn(int conn_id){
			td::cout << "Client " << conn_id << " disconnected" << std::endl;
		}
	} observer;

	io_context context;

	std::thread thread( 
		[&context] () {
			context.run();
	});

	Camera_TCP_TX cam_send_server(context,observer); 
	cam_send_server.listen(ip::tcp::v4,PORT);
    cam_send_server.start_accept_pending_connection();
	
    return EXIT_SUCCESS;
}
