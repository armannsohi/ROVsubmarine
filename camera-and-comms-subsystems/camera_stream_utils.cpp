#include "camera_stream_utils.h"

#define EPSILON 1e-7

CameraStreamUtils::CameraStreamUtils(void){
}

CameraStreamUtils* CameraStreamUtils::utils = nullptr;
CameraStreamUtils* CameraStreamUtils::get_instance(void)
{
    if(utils == nullptr) utils = new CameraStreamUtils();
    return utils;
}

void CameraStreamUtils::print_frame(cv::Mat* frame)
{
    for(int i=0; i<frame.rows;i++){
        for(int j=0;j<frame.cols;j++){
            std::cout << frame.at<float>(i,j) << " ";
        }
        std::cout << "\n";
    }
}

bool CameraStreamUtils::setup_camera(void)
{
    current_frame = new cv::Mat();
    img_stream = new cv::VideoCapture("./test_video.mp4");
    img_stream->set(cv::CAP_PROP_FOURCC, cv::VideoWriter::fourcc('M', 'J', 'P', 'G'));
    if(!img_stream->isOpened()){
        perror("Error: Can't open cam\n");
        return false;
    } 
    return true;
}

void CameraStreamUtils::show_camera(void){
    std::cout << "Begin showing camera stream." << std::endl;
    while(true){
        *img_stream >> *current_frame;
        if(current_frame->empty()) break;

        print_frame(*current_frame);
        //send_encoded_frame(current_frame,sock_fd,sock_server_addr,91); // Send frame over UDP socket connection

        cv::imshow(CAMERA_WINDOW_NAME,*current_frame); // Show frame

        if(cv::waitKey(1)==ESC_KEYCODE) break; // Exit and close
    }
    std::cout << "Ended showing camera stream." << std::endl;
}

int CameraStreamUtils::count_zero_rows(cv::Mat frame)
{
    int zero_row_cnt = 0;
    for(int i=0; i<frame.rows; i++){

        bool is_zero_row = true;

        for(int j=0;j<frame.cols;j++){

            if(frame.at<float>(i,j) != 0) {
                is_zero_row = false;
                break;
            }
        }

        if(is_zero_row) zero_row_cnt++;
    }

    return zero_row_cnt;
}

cv::Mat_<float> CameraStreamUtils::get_frame_from_rows(cv::Mat row_i, int row_cnt, int row_sz, int row_idx)
{
    //Goal: check if the number of black/0 rows is 0; 
    //After the mat is filled == no black/0 rows return a complete frame

    cv::Mat result = cv::Mat::zeros(row_cnt,row_sz,CV_32F);
    cv::Mat gray_row;
    cv::cvtColor(row_i,gray_row,cv::COLOR_BGR2GRAY); //Convert to grayscale to get 2D matrix

    //While there are black/unfilled rows
    while(count_zero_rows(gray_row) != 0.0) { //WIP change to float comparison with tolerance
        result.row(row_idx) = row_i;
    }

    return result;
}

cv::Mat* CameraStreamUtils::get_current_frame(void)
{
    return current_frame;
}

void CameraStreamUtils::cleanup(void){

    if(img_stream != nullptr){
        img_stream->release();
        delete img_stream;
    }

    if(current_frame != nullptr) delete current_frame;

    if(utils != nullptr) delete utils;

    cv::destroyAllWindows();
}


