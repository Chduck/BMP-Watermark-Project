cmake_minimum_required(VERSION 3.16)

project(BMPWatermark LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_library(bmp_watermark_lib
    src/bmp.cpp
    src/watermark.cpp
)

target_include_directories(bmp_watermark_lib
    PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/include
)

add_executable(watermark
    src/main.cpp
)

target_link_libraries(watermark
    PRIVATE
    bmp_watermark_lib
)

include(CTest)

if(BUILD_TESTING)
    add_executable(watermark_tests
        tests/test.cpp
    )

    target_link_libraries(watermark_tests
        PRIVATE
        bmp_watermark_lib
    )

    target_compile_definitions(watermark_tests
        PRIVATE
        TEST_DATA_DIR="${CMAKE_CURRENT_SOURCE_DIR}/tests"
    )

    add_test(
        NAME watermark_tests
        COMMAND watermark_tests
    )
endif()
