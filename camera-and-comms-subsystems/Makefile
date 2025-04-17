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

compile1: camera_send.cpp
g++ -o camcam camera_send.cpp `pkg-config --cflags --libs opencv4 `

clean:
	rm *.o camera_send_main

