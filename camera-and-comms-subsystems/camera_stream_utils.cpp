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

void CameraStreamUtils::print_frame(const cv::Mat &frame)
{
    // for(int i=0; i<frame.rows;i++){
    //     for(int j=0;j<frame.cols;j++){
    //         std::cout << frame.at<int>(i,j) << " ";
    //     }
    //     std::cout << "L\n";
    // }
    // std::vector<uchar> buf;
    // cv::imencode(".jpg",frame,buf);
    // printf("Buf sz: %ld\n",buf.size());
    // fflush(stdout);
    //std::cout << "END OF FRAME" << std::endl;
    if (frame.channels() != 3 || frame.type() != CV_8UC3) {
        std::cerr << "print_frame only supports CV_8UC3 (BGR) images.\n";
        return;
    }

    std::cout << "Frame size: " << frame.rows << "x" << frame.cols << " (BGR)\n";

    for (int i = 0; i < frame.rows; ++i) {
        const cv::Vec3b* row_ptr = frame.ptr<cv::Vec3b>(i);

        std::cout << "Row " << i << ": ";
        for (int j = 0; j < frame.cols; ++j) {
            const cv::Vec3b& pixel = row_ptr[j];
            std::cout << "B: " << std::setw(3) << (int)pixel[0]
                      << " G: " << std::setw(3) << (int)pixel[1]
                      << " R: " << std::setw(3) << (int)pixel[2] << " | ";
        }
        std::cout << "\n";
    }

    std::cout << "END OF FRAME\n" << std::endl;
}

void CameraStreamUtils::log_frame(const cv::Mat &frame){
    std::ostringstream oss;
    oss << frame;
    oss << "END OF FRAME" << std::endl;
}

bool CameraStreamUtils::setup_camera(void)
{
    current_frame = new cv::Mat();
    img_stream = new cv::VideoCapture("./test_video2.mp4");
    img_stream->set(cv::CAP_PROP_FOURCC, cv::VideoWriter::fourcc('M', 'J', 'P', 'G'));
    if(!img_stream->isOpened()){
        perror("Error: Can't open cam\n");
        return false;
    } 
    return true;
}

void CameraStreamUtils::show_camera(void){
    cv::startWindowThread();
    cv::namedWindow(CAMERA_WINDOW_NAME);
    std::cout << "Begin showing camera stream." << std::endl;
    while(true){
        *img_stream >> *current_frame;
        if(current_frame->empty()) break;

        cv::Mat frame_copy = current_frame->clone();
        std::thread print_thread([this,frame_copy]() {
            this->print_frame(frame_copy);
        });
        print_thread.detach();
        //print_frame(*current_frame);
        //send_encoded_frame(current_frame,sock_fd,sock_server_addr,91); // Send frame over UDP socket connection

        cv::imshow(CAMERA_WINDOW_NAME,*current_frame); // Show frame

        if(cv::waitKey(20)==ESC_KEYCODE) break; // Exit and close
    }
    std::cout << "Ended showing camera stream." << std::endl;
}

void CameraStreamUtils::show_camera(std::function<void()> do_each_frame){
    cv::startWindowThread();
    cv::namedWindow(CAMERA_WINDOW_NAME);
    std::cout << "Begin showing camera stream." << std::endl;
    while(true){
        *img_stream >> *current_frame;
        if(current_frame->empty()) break;

        cv::Mat frame_copy = current_frame->clone();

        std::thread temp_thread([do_each_frame]{
            do_each_frame();
        });

        temp_thread.detach();

        cv::imshow(CAMERA_WINDOW_NAME,*current_frame); // Show frame

        if(cv::waitKey(20)==ESC_KEYCODE) {
            break; // Exit and close
        }
    }
    std::cout << "Ended showing camera stream." << std::endl;
}

void CameraStreamUtils::encode_frame(cv::Mat &src_frame, std::vector<uchar> &dst_buffer){
}

void CameraStreamUtils::decode_frame(std::vector<uchar> &src_buffer, cv::Mat &dst_frame){
}

void CameraStreamUtils::set_stream_resolution(int width, int height){
    if(img_stream == nullptr) {
        std::cerr << "Error: The image stream VideoCapture object is null. Please make sure CameraStreamUtils::setup_camera() was called." << std::endl;
        return;
    }

    bool is_set_width = img_stream->set(cv::CAP_PROP_FRAME_WIDTH,width);
    bool is_set_height = img_stream->set(cv::CAP_PROP_FRAME_HEIGHT, height);

    if(!(is_set_width || is_set_height)) {
        std::cerr << "Error: Unsupported VideoCapture dimensions. Check resolution width and height." << std::endl;
        return;
    }
    else std::cout << "Successfully set stream resolution to: " << width << "x" << height << std::endl;
}

int CameraStreamUtils::count_zero_rows(cv::Mat frame)
{
    int zero_row_cnt = 0;
    for(int i=0; i<frame.rows; i++){

        bool is_zero_row = true;

        for(int j=0;j<frame.cols;j++){

            if(frame.at<int>(i,j) != 0) {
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

void CameraStreamUtils::report_stream_data(void){
    if(img_stream == nullptr) return;
    std::cout << "Width: " << img_stream->get(cv::CAP_PROP_FRAME_WIDTH) << "Height: " << img_stream->get(cv::CAP_PROP_FRAME_HEIGHT) << std::endl;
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


