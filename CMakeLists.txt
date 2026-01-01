cmake_minimum_required(VERSION 3.15)
project(mandelbrot_set CXX)

add_library(${PROJECT_NAME}
        include/rgb.h
        include/mandelbrot_set.h

        src/mandelbrot_set.cpp
        src/color_palette.h
        src/color_palette.cpp)
target_include_directories(${PROJECT_NAME} PUBLIC include)

find_package(thread_lib CONFIG REQUIRED)
target_link_libraries(${PROJECT_NAME} PUBLIC thread_lib::thread_lib)

if (WITH_TRACY)
    message(STATUS "Tracy enabled")
    find_package(Tracy REQUIRED)
    target_link_libraries(${PROJECT_NAME} PUBLIC Tracy::TracyClient )
    target_compile_definitions(${PROJECT_NAME} PRIVATE WITH_TRACY)
else()
    message(STATUS "Tracy disabled")
endif()

set_target_properties(${PROJECT_NAME} PROPERTIES PUBLIC_HEADER "include/mandelbrot_set.h")
install(TARGETS ${PROJECT_NAME})
install(
        DIRECTORY include/
        DESTINATION include
)
