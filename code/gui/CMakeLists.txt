cmake_minimum_required(VERSION 3.16)           # Qt5 needs ≥3.16 for qt5_wrap_cpp
project(test_main LANGUAGES CXX)

# Run moc / rcc / uic automatically 
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)
set(CMAKE_AUTOUIC ON)

# locate qt
find_package(Qt6 COMPONENTS Widgets QUIET)
if (NOT Qt6_FOUND)                   
    find_package(Qt5 REQUIRED COMPONENTS Widgets)
    set(QT_LIB Qt5::Widgets)
else()
    set(QT_LIB Qt6::Widgets)
endif()


set(SOURCES # Sources list
    test_main.cpp
    custom-widgets/ReactiveLabel.cpp
    custom-widgets/StylesheetLoader.cpp
    resources/resources.qrc
    
    # Include headers w/ QOBJECT
    custom-widgets/ReactiveLabel.h
    custom-widgets/StylesheetLoader.h
)

add_executable(test_main ${SOURCES})

# Include path + cflags
target_compile_features(test_main PRIVATE cxx_std_17)
target_include_directories(test_main PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/custom-widgets
)

# Link Qt library
target_link_libraries(test_main PRIVATE ${QT_LIB})
