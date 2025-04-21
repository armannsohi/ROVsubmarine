#include<stdio.h>
#include<stdlib.h>
#include<unistd.h>
#include<stdlib.h>
#include<arpa/inet.h>
#include<sys/socket.h>

#include<opencv4/opencv2/opencv.hpp>
#include<opencv4/opencv2/videoio.hpp>
#include<opencv4/opencv2/highgui/highgui.hpp>
#include<opencv4/opencv2/imgproc.hpp>
#include<opencv4/opencv2/imgcodecs.hpp>
#include <iostream>

#include "camera_stream_utils.h"

using namespace cv;
int main(int argc, char* argv[]){
    // TODO: Comments
   
    printf("Initialize image stream sender\n");
    CameraStreamUtils * utils = new CameraStreamUtils();
    utils->setup_camera();
    utils->show_camera();
    utils->cleanup();

    return EXIT_SUCCESS;
}