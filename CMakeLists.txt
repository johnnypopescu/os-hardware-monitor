cmake_minimum_required(VERSION 3.20)
project(OSMonitor)

set(CMAKE_CXX_STANDARD 17)

add_executable(OSMonitor os_monitor.cpp)

# Windows API
if(WIN32)
    target_link_libraries(OSMonitor PRIVATE kernel32)
endif()
