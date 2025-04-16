#pragma once
#include<opencv4/opencv2/opencv.hpp>
#include<opencv4/opencv2/videoio.hpp>
#include<opencv4/opencv2/highgui/highgui.hpp>
#include<opencv4/opencv2/imgproc.hpp>
#include<opencv4/opencv2/core/mat.hpp>

#include<iostream>
#include<cstdio>
#include<cstdlib>
class CameraStreamUtils {
public:

    void printFrame(cv::Mat::Mat frame);
private:
};