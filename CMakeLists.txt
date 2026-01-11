cmake_minimum_required(VERSION 3.10)
project(dep_ana_test C)

# Set C standard
set(CMAKE_C_STANDARD 99)

# Set output directories
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_SOURCE_DIR}/out)
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY ${CMAKE_SOURCE_DIR}/out)

# Include directories for header files
include_directories(${CMAKE_SOURCE_DIR}/libs)

# Build base libraries (no dependencies)
add_library(p3 SHARED libs/libp3/libp3.c)
add_library(p4 SHARED libs/libp4/libp4.c)
add_library(p5 SHARED libs/libp5/libp5.c)

# Build dependent libraries
# libp1 depends on libp3 and libp5
add_library(p1 SHARED libs/libp1/libp1.c)
target_link_libraries(p1 p3 p5)

# libp2 depends on libp4
add_library(p2 SHARED libs/libp2/libp2.c)
target_link_libraries(p2 p4)

# Build executables
# p1 -> libp1
add_executable(prog_p1 programs/p1.c)
target_link_libraries(prog_p1 p1)

# p2 -> libp1 & libp2
add_executable(prog_p2 programs/p2.c)
target_link_libraries(prog_p2 p1 p2)

# p3 -> libp1 & libp2 & libp3
add_executable(prog_p3 programs/p3.c)
target_link_libraries(prog_p3 p1 p2 p3)

# p4 -> libp1 & libp2 & libp3 & libp4
add_executable(prog_p4 programs/p4.c)
target_link_libraries(prog_p4 p1 p2 p3 p4)

# p5 -> libp1 & libp2 & libp3 & libp4 & libp5
add_executable(prog_p5 programs/p5.c)
target_link_libraries(prog_p5 p1 p2 p3 p4 p5)

# Set RPATH for executables to find shared libraries
set_target_properties(prog_p1 prog_p2 prog_p3 prog_p4 prog_p5 PROPERTIES
    INSTALL_RPATH "${CMAKE_SOURCE_DIR}/out"
    BUILD_WITH_INSTALL_RPATH TRUE
)
