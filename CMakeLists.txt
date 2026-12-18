
cmake_minimum_required(VERSION 3.16)

project(BMPWatermark)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(watermark
    src/main.cpp
    src/bmp.cpp
    src/watermark.cpp
)

target_include_directories(watermark PRIVATE include)
