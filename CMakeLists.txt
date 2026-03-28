cmake_minimum_required(VERSION 3.14)

project(image_processor)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(
    image_processor
    image_processor.cpp

    controller/controller.cpp

    image/image.cpp

    bmp/bmp_reader.cpp
    bmp/bmp_writer.cpp

    filters/crop.cpp
    filters/grayscale.cpp
    filters/negative.cpp
    filters/matrix_filter.cpp
    filters/sharpening.cpp
    filters/edge_detection.cpp
    filters/gaussian_blur.cpp
    filters/glass_distortion.cpp
)

target_include_directories(
    image_processor
    PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}
)

find_package(Python3 REQUIRED COMPONENTS Interpreter)

add_custom_target(
    test_image_processor
    COMMAND ${Python3_EXECUTABLE}
            ${CMAKE_CURRENT_SOURCE_DIR}/test_script/test_image_processor.py
            $<TARGET_FILE:image_processor>
    DEPENDS image_processor
    WORKING_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}
)