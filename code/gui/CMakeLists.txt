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
find_package(Qt6 COMPONENTS Widgets Svg SvgWidgets QUIET)
if (NOT Qt6_FOUND)
    find_package(Qt5 REQUIRED COMPONENTS Widgets Svg)
    set(QT_LIB Qt5::Widgets)
    set(QT_SVG_LIB Qt5::Svg)
else()
    set(QT_LIB Qt6::Widgets)
    set(QT_SVG_LIB Qt6::Svg)
    set(QT_SVGW_LIB Qt6::SvgWidgets)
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


# ---------------------------------------------------------------------------
# 3.  Sources
# ---------------------------------------------------------------------------
set(SOURCES
    test_main.cpp
    custom-widgets/ReactiveLabel.cpp
    custom-widgets/StylesheetLoader.cpp
    custom-widgets/TempBarWidget.cpp
    resources/resources.qrc

    # headers containing Q_OBJECT
    custom-widgets/ReactiveLabel.h
    custom-widgets/StylesheetLoader.h
    custom-widgets/TempBarWidget.h

    # Add QFlightControls sources
    custom-widgets/QFlightControls/qfi/qfi_AI.cpp
    custom-widgets/QFlightControls/qfi/qfi_HI.cpp

    ../controller_files/controller.cpp
)

add_executable(test_main ${SOURCES})

target_include_directories(test_main PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/custom-widgets
    ${CMAKE_CURRENT_SOURCE_DIR}/custom-widgets/QFlightControls
    ${CMAKE_CURRENT_SOURCE_DIR}/vendored/SDL/include 
    ${Boost_INCLUDE_DIRS}
    /usr/include/qt6
    /usr/include/qt6/QtSvg
    ${OpenCV_INCLUDE_DIRS}
)

set(CMAKE_RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/$<CONFIGURATION>")
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/$<CONFIGURATION>")
add_subdirectory(vendored/SDL EXCLUDE_FROM_ALL)

# ---------------------------------------------------------------------------
# 4.  Link everything we actually found
# ---------------------------------------------------------------------------
target_link_libraries(test_main
    PRIVATE
        ${QT_LIB}
        ${QT_SVG_LIB}
        ${QT_SVGW_LIB}
        Boost::boost
        SDL3::SDL3-shared
)

if (OpenCV_FOUND)
    target_link_libraries(test_main PRIVATE ${OpenCV_LIBS})
endif()

# ---------------------------------------------------------------------------
# 5.  (Optional) print a summary at configure time
# ---------------------------------------------------------------------------
message(STATUS "------------------------------------------------------------")
message(STATUS "Qt library      : ${QT_LIB}")
message(STATUS "OpenCV found    : ${OpenCV_FOUND}")
message(STATUS "Boost found     : ${Boost_FOUND}")
message(STATUS "SDL3 found      : ${SDL3_FOUND}")
message(STATUS "------------------------------------------------------------")
