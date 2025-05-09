CC = g++
CFLAGS = -Wall $(shell pkg-config --cflags opencv4)
LDFLAGS = $(shell pkg-config --libs opencv4)

# Makefile format \
target: dependencies \
	action

output_send: camera_send.o camera_socket.o
	$(CC) camera_send.o camera_socket.o -o camera_send_main $(LDFLAGS)

camera_send.o: camera_send.cpp
	$(CC) -c camera_send.cpp $(CFLAGS)

camera_socket.o: camera_socket.cpp camera_socket.h 
	$(CC) -c camera_socket.cpp $(CFLAGS)

# TODO: repeat for receive 

compile1: camera_udp_send.cpp camera_stream_utils.cpp camera_udp_tx.cpp
	g++ -o camcam camera_udp_send.cpp camera_stream_utils.cpp camera_udp_tx.cpp -I/usr/include/opencv4 `pkg-config --libs opencv4`
	sudo chmod +x camcam

compile2: camera_stream_utils.cpp
	g++ -c camera_stream_utils.cpp -I/usr/include/opencv4 `pkg-config --libs opencv4`

compile1_test: camcam
	 ./camcam 192.168.1.2 1234 hi

compile3: camera_udp_recv.cpp camera_udp_rx.cpp
	g++ -o camrecv camera_udp_recv.cpp camera_udp_rx.cpp -I/usr/include/opencv4 -I/usr/include/boost `pkg-config --libs opencv4`
	sudo chmod +x camrecv

compile3_test: camrecv
	./camrecv 1234

compile_tcp_conn: camera_tcp_connection.cpp
	g++ -c camera_tcp_connection.cpp -I/usr/include/boost

compile_tcp_server: camera_tcp_tx.cpp
	g++ -c camera_tcp_tx.cpp -I/usr/include/boost

compile4_cam_tcp_send: camera_tcp_send.cpp camera_tcp_tx.cpp camera_tcp_connection.cpp camera_stream_utils.cpp
	g++ -o tcp_cam_send camera_tcp_send.cpp camera_tcp_tx.cpp camera_tcp_connection.cpp camera_stream_utils.cpp -I/usr/include/opencv4 -I/usr/include/boost `pkg-config --libs opencv4`
	sudo chmod +x tcp_cam_send

compile5_cam_tcp_recv: camera_tcp_recv.cpp camera_tcp_rx.cpp camera_tcp_connection.cpp camera_stream_utils.cpp
	g++ -o tcp_cam_recv camera_tcp_recv.cpp camera_tcp_rx.cpp camera_tcp_connection.cpp camera_stream_utils.cpp -I/usr/include/opencv4 -I/usr/include/boost `pkg-config --libs opencv4`
	sudo chmod +x tcp_cam_recv
clean:
	rm *.o camera_send_main

