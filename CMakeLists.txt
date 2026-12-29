cmake_minimum_required(VERSION 3.20)
project(QOLL CXX)

add_library(QOLL STATIC QOLL/Dependencies/utills.cpp)
target_include_directories(QOLL PUBLIC QOLL/Dependencies)
target_compile_features(QOLL PUBLIC cxx_std_20)
