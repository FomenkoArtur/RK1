cmake_minimum_required(VERSION 3.20)
project(pipeline_project)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(pipeline_project
        main.cpp
        task1.cpp
        task2.cpp
)

find_package(Threads REQUIRED)
target_link_libraries(pipeline_project Threads::Threads)
