cmake_minimum_required(VERSION 4.2)
project(Collatz C)

set(CMAKE_C_STANDARD 23)

find_package(OpenMP REQUIRED)

add_executable(${PROJECT_NAME} main.c)

if(OpenMP_C_FOUND)
    target_link_libraries(${PROJECT_NAME} PUBLIC OpenMP::OpenMP_C)
endif()
