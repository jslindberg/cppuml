cmake_minimum_required(VERSION 3.28)
project(UMLMetamodel LANGUAGES CXX)

# Set the source directory to the current directory
set(SOURCE_DIR ${CMAKE_CURRENT_SOURCE_DIR})

# Collect all C++ source files in the directory
file(GLOB_RECURSE SOURCES CONFIGURE_DEPENDS ${SOURCE_DIR}/*.cpp)

# Add the source files to the library
add_library(UMLMetamodel STATIC ${SOURCES})

target_compile_features(UMLMetamodel PUBLIC cxx_std_23)
target_include_directories(UMLMetamodel PUBLIC ${SOURCE_DIR})
