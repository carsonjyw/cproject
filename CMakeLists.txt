cmake_minimum_required(VERSION 3.16)
project(SmartStudyPlanner VERSION 1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_executable(cproject
    src/main.cpp
    src/Task.cpp
    src/TaskManager.cpp
    src/Storage.cpp
    src/BackgroundService.cpp
)

target_include_directories(cproject PRIVATE include)

if(MSVC)
    target_compile_options(cproject PRIVATE /W4 /permissive-)
else()
    target_compile_options(cproject PRIVATE -Wall -Wextra -Wpedantic)
endif()
