cmake_minimum_required(VERSION 3.20)
project(sparc_c_http C)

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)

add_executable(server server.c)
