cmake_minimum_required(VERSION 3.15)
project(msvc-ice-repro C)

include_directories(
   ${CMAKE_SOURCE_DIR}
   ${CMAKE_SOURCE_DIR}/mulle-container
   ${CMAKE_SOURCE_DIR}/mulle-allocator
   ${CMAKE_SOURCE_DIR}/mulle-c11
   ${CMAKE_SOURCE_DIR}/mulle-data
)

add_definitions(-D_CRT_SECURE_NO_WARNINGS)

add_library(repro STATIC
   mulle-container/mulle--assoc.c
)
