cmake_minimum_required(VERSION 3.16)
project(test_main LANGUAGES CXX)

# ---------------------------------------------------------------------------
# 0.  C++ flags and Qt auto-tools
# ---------------------------------------------------------------------------
set(CMAKE_AUTOMOC  ON)
set(CMAKE_AUTORCC ON)
set(CMAKE_AUTOUIC ON)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# ---------------------------------------------------------------------------
# 1.  Qt 5/6 Widgets (whichever is found first)
# ---------------------------------------------------------------------------
find_package(Qt6 COMPONENTS Widgets QUIET)
if (NOT Qt6_FOUND)
    find_package(Qt5 REQUIRED COMPONENTS Widgets)
    set(QT_LIB Qt5::Widgets)
else()
    set(QT_LIB Qt6::Widgets)
endif()

# ---------------------------------------------------------------------------
# 2.  Optional third-party libraries
# ---------------------------------------------------------------------------
## 2a. OpenCV ---------------------------------------------------------------
find_package(OpenCV QUIET COMPONENTS core imgproc highgui)
if (OpenCV_FOUND)
    message(STATUS "Found OpenCV ${OpenCV_VERSION}")
endif()

## 2b. Boost (header-only parts work without explicit components) ----------
find_package(Boost QUIET)   # add COMPONENTS filesystem program_options … if you need them
if (Boost_FOUND)
    message(STATUS "Found Boost ${Boost_VERSION}")
endif()

## 2c. SDL 3 ---------------------------------------------------------------
# The official CMake config file installs a target called SDL3::SDL3
find_package(SDL3 QUIET)
if (SDL3_FOUND)
    message(STATUS "Found SDL ${SDL3_VERSION}")
endif()

find_package(Qt6 REQUIRED COMPONENTS Svg)

# ---------------------------------------------------------------------------
# 3.  Sources
# ---------------------------------------------------------------------------
set(SOURCES
    test_main.cpp
    custom-widgets/ReactiveLabel.cpp
    custom-widgets/StylesheetLoader.cpp
    resources/resources.qrc

    # headers containing Q_OBJECT
    custom-widgets/ReactiveLabel.h
    custom-widgets/StylesheetLoader.h

    # Add QFlightControls sources
    custom-widgets/QFlightControls/qfi_AI.cpp
    custom-widgets/QFlightControls/qfi_HI.cpp
)

add_executable(test_main ${SOURCES})

target_include_directories(test_main PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/custom-widgets
    ${CMAKE_CURRENT_SOURCE_DIR}/QFlightControls
    ${Boost_INCLUDE_DIRS}
)

# ---------------------------------------------------------------------------
# 4.  Link everything we actually found
# ---------------------------------------------------------------------------
target_link_libraries(test_main
    PRIVATE
        ${QT_LIB}
        Boost::boost          # header-only target is always present when Boost is found
)

if (OpenCV_FOUND)
    target_link_libraries(test_main PRIVATE ${OpenCV_LIBS})
endif()

if (SDL3_FOUND)
    target_link_libraries(test_main PRIVATE SDL3::SDL3)
endif()

target_link_libraries(test_main PRIVATE Qt6::Svg)

# ---------------------------------------------------------------------------
# 5.  (Optional) print a summary at configure time
# ---------------------------------------------------------------------------
message(STATUS "------------------------------------------------------------")
message(STATUS "Qt library      : ${QT_LIB}")
message(STATUS "OpenCV found    : ${OpenCV_FOUND}")
message(STATUS "Boost found     : ${Boost_FOUND}")
message(STATUS "SDL3 found      : ${SDL3_FOUND}")
message(STATUS "------------------------------------------------------------")
