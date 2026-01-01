cmake_minimum_required(VERSION 3.15)
project(PackageTest CXX)

find_package(mandelbrot_set CONFIG REQUIRED)
find_package(thread_lib CONFIG REQUIRED)

add_executable(example src/example.cpp)
target_link_libraries(example mandelbrot_set::mandelbrot_set)
target_link_libraries(example thread_lib::thread_lib)
