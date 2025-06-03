cmake_minimum_required(VERSION 3.16)

project(Armann_GUI VERSION 0.1 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(SDL3_DIR "C:/Users/arman/Downloads/SDL3-devel-3.2.10-mingw/SDL3-3.2.10/x86_64-w64-mingw32/lib/cmake/SDL3")
set(OpenCV_DIR "C:/Users/arman/source/build/install")

set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)
set(CMAKE_AUTOUIC ON)

# Find packages
find_package(SDL3 REQUIRED)
find_package(OpenCV REQUIRED)
find_package(Qt6 REQUIRED COMPONENTS Core Widgets Network)

# Include directories
include_directories(
    C:/Users/arman/cse123/cse123rov/code/controller_files
    C:/Users/arman/cse123/cse123rov/camera-and-comms-subsystems
    C:/Users/arman/source/boost_1_88_0/boost_1_88_0
)

# Add executable and all source files at once
add_executable(Armann_GUI
    main.cpp
    tempbarwidget.cpp
    compasswidget.cpp
    C:/Users/arman/cse123/cse123rov/code/controller_files/controller.cpp
    C:/Users/arman/cse123/cse123rov/camera-and-comms-subsystems/camera_udp_rx.cpp
)

# Link libraries
target_link_libraries(Armann_GUI
    PRIVATE Qt6::Core
    PRIVATE Qt6::Widgets
    PRIVATE Qt6::Network
    PRIVATE SDL3::SDL3
    PRIVATE ${OpenCV_LIBS}
    PRIVATE ${Boost_LIBRARIES}
)

# Installation (optional)
include(GNUInstallDirs)
install(TARGETS Armann_GUI
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
)
