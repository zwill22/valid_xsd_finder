cmake_minimum_required(VERSION 3.31)
project(ValidXSDFinder)

set(CMAKE_C_STANDARD 99)
set(CMAKE_CXX_STANDARD 23)

add_library(xsd xsd.c)

find_package(LibXml2 REQUIRED)

target_link_libraries(xsd PRIVATE LibXml2::LibXml2)
target_include_directories(xsd PRIVATE ${LIBXML2_INCLUDE_DIR} ${LIBXML2_INCLUDE_DIR}/libxml)

add_executable(finder main.cpp)
target_link_libraries(finder PRIVATE xsd)
