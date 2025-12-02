cmake_minimum_required(VERSION 3.0.0)
project(graphics_engine VERSION 0.1.0)
cmake_policy(SET CMP0072 NEW)

find_package(OpenGL REQUIRED)

set(EXECUTABLE_NAME graphics_engine.exe)
file(GLOB SRC_FILES src/*.cpp src/*.c include/*.cpp include/*.c)
add_executable(${EXECUTABLE_NAME} ${SRC_FILES})

target_include_directories(${EXECUTABLE_NAME} PRIVATE include)
set(CMAKE_PREFIX_PATH "/usr/local/lib/cmake")
include_directories(/usr/local/include)
target_link_libraries(${EXECUTABLE_NAME} glfw OpenGL::GL)