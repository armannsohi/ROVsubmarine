#include<iostream>
#include<cstdlib>

#include "camera_tcp_rx.h"

#define PORT 1234
int main(int argc, char** argv){
    std::cout << "Initialize image TCP sender.\n";
    
    // TODO: Abstract TCP code similarly to UDP code
    struct : Camera_TCP_TX::Observer {
		void Camera_TCP_TX::Observer::on_conn_success(int conn_id){

		}
		void Camera_TCP_TX::Observer::on_recv(int conn_id, char* data, size_t n){

		}
		void Camera_TCP_TX::Observer::on_close_conn(int conn_id){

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



    // struct : TcpServer::Observer {
	//   void onConnectionAccepted(int id) {
	//     std::cout << "New client connected with id " << id << std::endl;
	//   };
	//   void onConnectionClosed(int id) {
	//     std::cout << "Client " << id << " disconnected" << std::endl;
	//   };
	//   void onReceived(int id, const char* data, size_t size) {
	//     std::cout << "Data received from client " << id << ": ";
	//     std::cout.write(data, size);
	//     std::cout << std::endl;
	//   }
	// } observer;

	// boost::asio::io_context context;
	// std::thread thread{[&context]() { context.run(); }};

	// TcpServer server{context, observer};
	// server.listen(boost::asio::ip::tcp::v4(), 1234);
	// server.startAcceptingConnections();	
    return EXIT_SUCCESS;
}
