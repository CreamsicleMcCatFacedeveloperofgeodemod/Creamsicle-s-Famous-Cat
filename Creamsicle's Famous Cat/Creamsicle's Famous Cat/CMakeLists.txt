cmake_minimum_required(VERSION 3.15)
project(CreamsiclesFamousCat)

set(CMAKE_CXX_STANDARD 17)

include_directories("${CMAKE_SOURCE_DIR}/GeodeSDK/include")

add_library(CreamsiclesFamousCat MODULE src/main.cpp)