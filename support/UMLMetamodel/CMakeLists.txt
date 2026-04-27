# Copyright (C) 2026 Jon S. Lindberg
#
# This file is part of cppuml.
#
# cppuml is free software: you can redistribute it and/or modify it under the
# terms of the GNU Lesser General Public License as published by the Free
# Software Foundation, either version 3 of the License, or (at your option)
# any later version.
#
# cppuml is distributed in the hope that it will be useful, but WITHOUT ANY
# WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS FOR
# A PARTICULAR PURPOSE. See the GNU Lesser General Public License for more
# details.
#
# You should have received a copy of the GNU Lesser General Public License
# along with cppuml. If not, see <https://www.gnu.org/licenses/>.
#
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
