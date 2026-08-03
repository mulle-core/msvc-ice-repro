cmake_minimum_required(VERSION 3.15)
project(msvc-ice-repro C)

# Replicate mulle-core's include structure
include_directories(
   ${CMAKE_SOURCE_DIR}
   ${CMAKE_SOURCE_DIR}/mulle-container
   ${CMAKE_SOURCE_DIR}/mulle-allocator
   ${CMAKE_SOURCE_DIR}/mulle-c11
   ${CMAKE_SOURCE_DIR}/mulle-data
   ${CMAKE_SOURCE_DIR}/mulle-thread
   ${CMAKE_SOURCE_DIR}/mintomic
)

add_definitions(-D_CRT_SECURE_NO_WARNINGS)

# These three files trigger MSVC C1001 internal compiler error
add_library(repro STATIC
   mulle-container/mulle--array.c
   mulle-container/mulle--assoc.c
   mulle-container/mulle-container-callback.c
)
