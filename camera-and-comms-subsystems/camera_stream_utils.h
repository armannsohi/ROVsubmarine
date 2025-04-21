#pragma once
#include<opencv4/opencv2/core.hpp>
#include<opencv4/opencv2/videoio.hpp>
#include<opencv4/opencv2/highgui/highgui.hpp>
#include<opencv4/opencv2/imgproc.hpp>
#include<opencv4/opencv2/core/mat.hpp>
#include<iostream>
#include<cstdio>
#include<cstdlib>

using namespace cv;

#define DEVICE_ID 0
#define ESC_KEYCODE 27
#define CAMERA_WINDOW_NAME "Camera Display"

class CameraStreamUtils {
    public:
        CameraStreamUtils();
        void print_frame(cv::Mat frame);
        bool setup_camera(void);
        void show_camera(void);
        cv::Mat_<float> get_frame_from_rows(cv::Mat row_i, int row_cnt, int row_sz, int row_idx); // Reconstruct a frame from mat rows
        void report_stream_data(void);
        void report_frame_data(void);
        void cleanup(void);
    private:
        cv::VideoCapture* img_stream;
        cv::Mat* current_frame;
        int count_zero_rows(cv::Mat frame);
};