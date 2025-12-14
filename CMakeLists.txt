cmake_minimum_required(VERSION 3.0.0)
project(graphics_engine VERSION 0.1.0)
cmake_policy(SET CMP0072 NEW)

find_package(OpenGL REQUIRED)

if(WIN32)
    set(EXECUTABLE_NAME graphics_engine)
elseif(UNIX)
    set(EXECUTABLE_NAME graphics_engine.exe)
endif()

file(GLOB SRC_FILES src/*.cpp src/*.c include/*.cpp include/*.c)
file(GLOB SCRIPT_FILES scripts/src/*.cpp scripts/src/*.c scripts/include/*.cpp scripts/include/*.c)

add_executable(${EXECUTABLE_NAME} ${SRC_FILES} ${SCRIPT_FILES})

target_include_directories(${EXECUTABLE_NAME} PRIVATE include scripts/include)
if(WIN32)
    include_directories("libraries/include")
    target_link_libraries(${EXECUTABLE_NAME} "${CMAKE_SOURCE_DIR}/libraries/lib/glfw3.lib" OpenGL::GL)
elseif(UNIX)
    set(CMAKE_PREFIX_PATH "/usr/local/lib/cmake")
    include_directories(/usr/local/include)
    target_link_libraries(${EXECUTABLE_NAME} glfw OpenGL::GL)
endif()