cmake_minimum_required(VERSION 3.18)
project(hpx_parallel_matrix_multiplication CXX)

find_package(HPX REQUIRED)

add_executable(matrix_multiplication_hpx matrix_multiplication_hpx.cpp)
target_link_libraries(matrix_multiplication_hpx PRIVATE HPX::hpx)
