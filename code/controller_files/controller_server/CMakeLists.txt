cmake_minimum_required(VERSION 3.16)

project(controller_server LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(SDL3_DIR "C:/Users/arman/Downloads/SDL3-devel-3.2.10-mingw/SDL3-3.2.10/x86_64-w64-mingw32/lib/cmake/SDL3")
set(OpenCV_DIR "C:/Users/arman/source/build/install")


# Find SDL3
find_package(SDL3 REQUIRED)

# Find OpenCV
find_package(OpenCV REQUIRED)
include_directories(C:/Users/arman/cse123/cse123rov/code/controller_files)
include_directories(C:/Users/arman/cse123/cse123rov/camera-and-comms-subsystems)
include_directories(C:/Users/arman/source/boost_1_88_0/boost_1_88_0)
add_executable(controller_server main.cpp C:/Users/arman/cse123/cse123rov/code/controller_files/controller.cpp C:/Users/arman/cse123/cse123rov/camera-and-comms-subsystems/camera_udp_rx.cpp)

find_package(Qt6 REQUIRED COMPONENTS Core Widgets Network)

include(GNUInstallDirs)
target_link_libraries(${PROJECT_NAME}
    PRIVATE Qt6::Core
    PRIVATE Qt6::Widgets
    PRIVATE Qt6::Network
    PRIVATE SDL3::SDL3
    PRIVATE ${OpenCV_LIBS}
    PRIVATE ${Boost_LIBRARIES}
)
install(TARGETS controller_server
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
)
