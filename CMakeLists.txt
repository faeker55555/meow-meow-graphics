cmake_minimum_required(VERSION 3.15)
project(PixelWindow CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)


set(USE_EXAMPLES OFF CACHE BOOL "" FORCE)


add_subdirectory(third_party/minifb)

add_library(stb_image STATIC third_party/stb/stb_image_impl.cpp)
target_include_directories(stb_image PUBLIC third_party/stb)

add_executable(silly_things main.cpp)

target_link_libraries(silly_things PRIVATE minifb stb_image)


