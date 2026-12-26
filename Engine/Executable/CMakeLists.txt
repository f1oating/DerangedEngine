cmake_minimum_required(VERSION 4.3)
project(Executable)

set(CMAKE_CXX_STANDARD 20)

add_executable(Executable main.cpp)

target_link_libraries(Executable
    PRIVATE
        Application
)