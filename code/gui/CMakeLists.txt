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

# Find Qt6
find_package(Qt6 REQUIRED COMPONENTS Core Widgets Network Svg SvgWidgets)

# Find Boost (header-only is OK)
find_package(Boost REQUIRED)  # Add COMPONENTS if you use any specific

# Project include directories
include_directories(
    C:/Users/arman/cse123/cse123rov/code/controller_files
    C:/Users/arman/cse123/cse123rov/camera-and-comms-subsystems
    C:/Users/arman/source/boost_1_88_0/boost_1_88_0
    ${OpenCV_INCLUDE_DIRS}
    # Add custom-widgets, QFlightControls if needed, adjust path!
    C:/Users/arman/cse123/cse123rov/code/custom-widgets
    C:/Users/arman/cse123/cse123rov/code/custom-widgets/QFlightControls
)

# Collect all sources (adapt paths as needed!)
set(SOURCES
    main.cpp
    C:/Users/arman/cse123/cse123rov/code/controller_files/controller.cpp
    C:/Users/arman/cse123/cse123rov/camera-and-comms-subsystems/camera_udp_rx.cpp

    # Custom widgets:
    C:/Users/arman/cse123/cse123rov/code/custom-widgets/ReactiveLabel.cpp
    C:/Users/arman/cse123/cse123rov/code/custom-widgets/StylesheetLoader.cpp
    C:/Users/arman/cse123/cse123rov/code/custom-widgets/TempBarWidget.cpp

    # Headers containing Q_OBJECT
    C:/Users/arman/cse123/cse123rov/code/custom-widgets/ReactiveLabel.h
    C:/Users/arman/cse123/cse123rov/code/custom-widgets/StylesheetLoader.h
    C:/Users/arman/cse123/cse123rov/code/custom-widgets/TempBarWidget.h

    # QFlightControls sources (adjust as needed, add .h if using Q_OBJECT/macros)
    C:/Users/arman/cse123/cse123rov/code/custom-widgets/QFlightControls/qfi/qfi_AI.cpp
    C:/Users/arman/cse123/cse123rov/code/custom-widgets/QFlightControls/qfi/qfi_HI.cpp

    # Add resources file if you have one (update path)
    C:/Users/arman/cse123/cse123rov/code/resources/resources.qrc
)

add_executable(controller_server ${SOURCES})

# Qt6 MOC/RCC/UIC (needed for Q_OBJECT, .qrc)
set_target_properties(controller_server PROPERTIES
    AUTOMOC ON
    AUTORCC ON
    AUTOUIC ON
)

# Link libraries
target_link_libraries(controller_server
    PRIVATE Qt6::Core
    PRIVATE Qt6::Widgets
    PRIVATE Qt6::Network
    PRIVATE Qt6::Svg         # ADD THIS for QFlightControls SVG
    PRIVATE Qt6::SvgWidgets  # And this if you use it
    PRIVATE SDL3::SDL3
    PRIVATE ${OpenCV_LIBS}
    PRIVATE ${Boost_LIBRARIES}
)

# Optional: install if you want
install(TARGETS controller_server
    LIBRARY DESTINATION bin
    RUNTIME DESTINATION bin
)