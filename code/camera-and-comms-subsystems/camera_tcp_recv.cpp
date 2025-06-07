#include<iostream>
#include<cstdlib>

#include "camera_tcp_rx.h"

#define PORT 1234
int main(int argc, char** argv){
    std::cout << "Initialize image TCP sender.\n";
    
    // TODO: Abstract TCP code similarly to UDP code
    struct : Camera_TCP_RX::Observer {
		void on_conn_success(int conn_id){
			std::cout << "New client connected with id " << conn_id << std::endl;
		}
		void on_recv(int conn_id, char* data, size_t n){
			std::cout << "Data received from client " << conn_id << ": ";
			std::cout.write(data, n);
			std::cout << std::endl;
		}
		void on_close_conn(int conn_id){
			std::cout << "Client " << conn_id << " disconnected" << std::endl;
		}
	} observer;

	

	io_context context;

	Camera_TCP_RX cam_send_server(context,observer); 
	cam_send_server.listen(ip::tcp::v4(),PORT);
    cam_send_server.start_accept_pending_connection();

	std::thread thread( 
		[&context] () {
			context.run();
	});

	thread.join();
	
    return EXIT_SUCCESS;
}
