compile1_tcp_send: blocking_send.cpp
	g++ blocking_send.cpp -o  bsender -I/usr/include/boost -I/usr/include/opencv4 `pkg-config --libs opencv4` -lpthread -std=c++17
	sudo chmod +x bsender 

compile2_buoy: blocking_recv.cpp camera_udp_tx.cpp
	g++ blocking_recv.cpp camera_udp_tx.cpp -o breceive -I/usr/include/boost -I/usr/include/opencv4 `pkg-config --libs opencv4` -lpthread -std=c++17
	sudo chmod +x breceive 


