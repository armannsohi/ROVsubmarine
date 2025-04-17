#include "camera_stream_utils.h"

void CameraStreamUtils::print_frame(cv::Mat frame)
{
    for(int i=0; i<frame.rows;i++){
        for(int j=0;j<frame.cols;j++){
            std::cout << frame.at<float>(i,j) << " ";
        }
        std::cout << "\n";
    }
    std::flush();
}

bool CameraStreamUtils::setup_camera(void)
{
    img_stream = new cv::VideoCapture(0);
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
        if(current_frame.empty()) break;

        //send_encoded_frame(current_frame,sock_fd,sock_server_addr,91); // Send frame over UDP socket connection

        cv::imshow(CAMERA_WINDOW_NAME,*current_frame); // Show frame

        if(cv::waitKey(1)==ESC_KEYCODE) break; // Exit and close
    }
    std::cout << "Ended showing camera stream." << std::endl;
}

cv::Mat_<float> CameraStreamUtils::get_frame_from_rows(cv::Mat row_i, int row_cnt, int row_sz)
{
    // TODO
    static int current_count = 0;

    cv::Mat result = cv::Mat(row_cnt,row_sz,CV_32F);
    while(current_count < row_cnt){
        //Append row until frame is complete
        current_count++;
    }

    current_count = 0;
    return result;
}

void CameraStreamUtils::cleanup(void){

    if(img_stream != nullptr){
        img_stream->release();
        delete img_stream;
    }

    if(current_frame != nullptr) delete current_frame;

    cv::destroyAllWindows();
}
