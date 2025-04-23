#pragma once
#include<opencv4/opencv2/core.hpp>
#include<opencv4/opencv2/videoio.hpp>
#include<opencv4/opencv2/highgui/highgui.hpp>
#include<opencv4/opencv2/imgproc.hpp>
#include<opencv4/opencv2/core/mat.hpp>
#include<iostream>
#include<cstdio>
#include<cstdlib>
#include<sstream>
#include<string>
#include<thread>
#include<iomanip>
#include<functional>

using namespace cv;

#define DEVICE_ID 0
#define ESC_KEYCODE 27
#define CAMERA_WINDOW_NAME "Camera Display"
#define RESOLUTION_WIDTH 640
#define RESOLUTION_HEIGHT 480

class CameraStreamUtils {
    public:
        CameraStreamUtils(const CameraStreamUtils &utils_inst) = delete;
        static CameraStreamUtils * get_instance(void);
        void print_frame(const cv::Mat &frame);
        bool setup_camera(void);
        void show_camera(void);
        void show_camera(std::function<void()> do_each_frame);
        void encode_frame(cv::Mat &src_frame, std::vector<uchar> &dst_buffer);
        void decode_frame(std::vector<uchar> &src_buffer,cv::Mat &dst_frame);
        void set_stream_resolution(int width, int height);
        cv::Mat_<float> get_frame_from_rows(cv::Mat row_i, int row_cnt, int row_sz, int row_idx); // Reconstruct a frame from mat rows
        cv::Mat * get_current_frame(void);
        void report_stream_data(void); //capture fps, frame dtype, frame shape
        void report_frame_data(void);
        void cleanup(void);
    private:
        cv::VideoCapture* img_stream;
        cv::Mat* current_frame;
        std::function<void()> lambda;
        static CameraStreamUtils* utils;
        int count_zero_rows(cv::Mat frame);
        void log_frame(const cv::Mat &frame);
        CameraStreamUtils(void);
};