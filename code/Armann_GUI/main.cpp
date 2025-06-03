#include <QApplication>
#include <QWidget>
#include <QLabel>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QThread>
#include <QImage>
#include <QMutex>
#include <QMutexLocker>
#include <QTimer>
#include <QLineEdit>
#include <QTcpSocket>
#include <QDebug>
#include <QObject>
#include <thread>
#include <iostream>
#include <sstream>
#include <chrono>

#include <boost/asio.hpp>
#include <opencv2/opencv.hpp>
#include <SDL3/SDL.h>

#include "C:/Users/arman/cse123/cse123rov/code/controller_files/controller.h"
#include "tempbarwidget.h"
#include "compasswidget.h"

#define SERVER_IP   "10.0.0.5"
#define SERVER_PORT 1239
#define UDP_PORT    1234
#define DEVICE_ID   0

using boost::asio::ip::tcp;
using boost::asio::ip::udp;

class VideoDisplayWidget : public QWidget {
    Q_OBJECT

public:
    explicit VideoDisplayWidget(QWidget* parent = nullptr)
        : QWidget(parent), image_label(new QLabel(this)) {
        auto* layout = new QVBoxLayout(this);
        layout->addWidget(image_label);
        image_label->setScaledContents(true);
        setLayout(layout);
    }

public slots:
    void updateFrame(const QImage& frame) {
        image_label->setPixmap(QPixmap::fromImage(frame));
    }

private:
    QLabel* image_label;
};

class UdpReceiverWorker : public QObject {
    Q_OBJECT

public:
    explicit UdpReceiverWorker(QObject* parent = nullptr) : QObject(parent) {}

signals:
    void newFrameReady(const QImage& frame);

public slots:
    void startListening() {
        try {
            boost::asio::io_context io_context;
            udp::socket socket(io_context, udp::endpoint(udp::v4(), UDP_PORT));
            socket.set_option(boost::asio::socket_base::receive_buffer_size(1024 * 1024));

            std::map<int, std::vector<uchar>> chunks;
            int total_packets = -1;
            int packets_received = 0;

            while (true) {
                std::vector<char> buf(1500);
                udp::endpoint sender_endpoint;
                boost::system::error_code err;

                size_t bytes_received = socket.receive_from(boost::asio::buffer(buf), sender_endpoint, 0, err);
                if (err || bytes_received < 4) continue;

                int packet_idx = (uint8_t)buf[0] | ((uint8_t)buf[1] << 8);
                int num_packets = (uint8_t)buf[2] | ((uint8_t)buf[3] << 8);
                if (num_packets <= 0) continue;

                if (total_packets == -1) total_packets = num_packets;
                if (num_packets != total_packets) {
                    chunks.clear();
                    total_packets = num_packets;
                    packets_received = 0;
                }

                std::vector<uchar> chunk(buf.begin() + 4, buf.begin() + bytes_received);
                chunks[packet_idx] = chunk;
                packets_received++;

                if (packets_received == total_packets) {
                    std::vector<uchar> full_jpeg;
                    for (int i = 0; i < total_packets; ++i) {
                        if (chunks.find(i) != chunks.end()) {
                            full_jpeg.insert(full_jpeg.end(), chunks[i].begin(), chunks[i].end());
                        }
                    }

                    cv::Mat decoded = cv::imdecode(full_jpeg, cv::IMREAD_COLOR);
                    if (!decoded.empty()) {
                        cv::cvtColor(decoded, decoded, cv::COLOR_BGR2RGB);
                        QImage img(decoded.data, decoded.cols, decoded.rows, decoded.step, QImage::Format_RGB888);
                        emit newFrameReady(img.copy());
                    }

                    chunks.clear();
                    total_packets = -1;
                    packets_received = 0;
                }
            }

        } catch (const std::exception& ex) {
            qDebug() << "[UDP Error]:" << ex.what();
        }
    }
};

class ControllerClient : public QThread {
    Q_OBJECT

public:
    explicit ControllerClient(QObject* parent = nullptr) : QThread(parent) {}

signals:
    void temperatureUpdated(double temp);
    void angleUpdated(double angle);

protected:
    void run() override {
        boost::asio::io_context io_context;
        tcp::socket socket(io_context);

        try {
            tcp::endpoint endpoint(boost::asio::ip::make_address(SERVER_IP), SERVER_PORT);
            socket.connect(endpoint);
        } catch (const boost::system::system_error& e) {
            std::cerr << "Connection error: " << e.what() << std::endl;
            return;
        }

        SDL_Gamepad* gamepad = nullptr;
        std::stringstream ss;
        initialize_SDL(gamepad);

        std::string ID = "controller:1235";
        boost::asio::write(socket, boost::asio::buffer(ID));

        while (true) {
            SDL_PumpEvents();
            GetInput_Packed(gamepad, ss);
            boost::asio::write(socket, boost::asio::buffer(ss.str()));
            ss.str("");
            ss.clear();

            char buf[1024] = {0};
            boost::system::error_code ec;
            size_t len = socket.read_some(boost::asio::buffer(buf), ec);
            if (ec) {
                std::cerr << "[TCP Read Error]: " << ec.message() << std::endl;
                break;
            }

            std::string sensor_data(buf, len);
            //std::cout << "Sensor data: " << sensor_data << std::endl;

            try {
                std::istringstream iss(sensor_data);
                std::vector<std::string> parts;
                std::string part;
                while (iss >> part) parts.push_back(part);

                if (parts.size() >= 3) {
                    double angle = std::stod(parts[1]);
                    double temp = std::stod(parts.back());
                    emit angleUpdated(angle);
                    emit temperatureUpdated(temp);
                }
            } catch (...) {
                // ignore parse errors
            }

            std::this_thread::sleep_for(std::chrono::milliseconds(100));
        }
    }
};

int main(int argc, char *argv[]) {
    QApplication app(argc, argv);

    QWidget mainWindow;
    mainWindow.setWindowTitle("Embedded Video Receiver with Temperature & Compass");

    VideoDisplayWidget* videoWidget = new VideoDisplayWidget;
    TemperatureBar* tempBar = new TemperatureBar;
    CompassWidget* compassWidget = new CompassWidget;
    QLineEdit* angleTextBox = new QLineEdit;
    angleTextBox->setReadOnly(true);
    angleTextBox->setAlignment(Qt::AlignCenter);
    angleTextBox->setFixedHeight(30);
    angleTextBox->setText("45.0");
    compassWidget->setDegrees(45.0);

    QHBoxLayout* mainLayout = new QHBoxLayout(&mainWindow);
    mainLayout->addWidget(videoWidget, 1);

    QVBoxLayout* sidePanel = new QVBoxLayout;
    sidePanel->addWidget(tempBar);

    QVBoxLayout* compassLayout = new QVBoxLayout;
    compassLayout->addWidget(compassWidget);
    compassLayout->addWidget(angleTextBox);
    sidePanel->addLayout(compassLayout);

    sidePanel->addStretch();
    mainLayout->addLayout(sidePanel);

    mainWindow.resize(1000, 480);
    mainWindow.show();

    QThread* receiverThread = new QThread;
    UdpReceiverWorker* worker = new UdpReceiverWorker;
    worker->moveToThread(receiverThread);

    QObject::connect(receiverThread, &QThread::started, worker, &UdpReceiverWorker::startListening);
    QObject::connect(worker, &UdpReceiverWorker::newFrameReady, videoWidget, &VideoDisplayWidget::updateFrame);
    QObject::connect(&app, &QCoreApplication::aboutToQuit, [=]() {
        receiverThread->quit();
        receiverThread->wait();
        delete worker;
        delete receiverThread;
    });

    receiverThread->start();

    ControllerClient* controller = new ControllerClient;
    QObject::connect(controller, &ControllerClient::temperatureUpdated,
                     tempBar, &TemperatureBar::set_temperature,
                     Qt::QueuedConnection);

    QObject::connect(controller, &ControllerClient::angleUpdated,
                     compassWidget, &CompassWidget::setDegrees,
                     Qt::QueuedConnection);

    QObject::connect(controller, &ControllerClient::angleUpdated,
                     angleTextBox, [angleTextBox](double angle) {
                         angleTextBox->setText(QString::number(angle, 'f', 1));
                     }, Qt::QueuedConnection);

    controller->start();

    return app.exec();
}

#include "main.moc"


