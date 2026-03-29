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
project(cppuml)

find_package(LLVM REQUIRED CONFIG)

find_package(Clang REQUIRED CONFIG)

set(CMAKE_SKIP_BUILD_RPATH FALSE)
set(CMAKE_BUILD_WITH_INSTALL_RPATH TRUE)
set(CMAKE_INSTALL_RPATH_USE_LINK_PATH TRUE)
set(CMAKE_INSTALL_RPATH "/usr/lib/llvm-21/lib")

message(STATUS "Found LLVM ${LLVM_PACKAGE_VERSION}")
message(STATUS "Using LLVMConfig.cmake in: ${LLVM_DIR}")
message(STATUS "Using ClangConfig.cmake in: ${CLANG_DIR}")

set(CMAKE_BUILD_TYPE Debug)
set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Set the paths to the source, library, and header directories
set(SOURCE_DIR /mnt/machost/Projects/cppuml/cppuml/src)
set(LIBRARY_DIR /mnt/machost/Documents/TestUMLOutput/build)
set(HEADER_DIR /mnt/machost/Projects/cppuml/cppuml/inc)
#set(EXECUTABLE_OUTPUT_PATH ${CMAKE_BINARY_DIR}/bin)

# Include header files
include_directories(${HEADER_DIR})
include_directories("/mnt/machost/Documents/TestUMLOutput")
include_directories(${LLVM_INCLUDE_DIRS})

separate_arguments(LLVM_DEFINITIONS_LIST NATIVE_COMMAND ${LLVM_DEFINITIONS})
add_definitions(${LLVM_DEFINITIONS_LIST})

# Set the library directory
link_directories(${LIBRARY_DIR})

message(STATUS "Adding link directory:  ${LIBRARY_DIR}")

# Build the library
#add_subdirectory(${LIBRARY_DIR}) # Include the library's CMakeLists.txt file

# Add the source files
file(GLOB SOURCES "${SOURCE_DIR}/*.cpp")

# Build the executable
add_executable(${PROJECT_NAME} ${SOURCES})

set_target_properties(${PROJECT_NAME} PROPERTIES OUTPUT_NAME ${PROJECT_NAME})
set_target_properties(${PROJECT_NAME} PROPERTIES PREFIX "")
set_target_properties(${PROJECT_NAME} PROPERTIES C_STANDARD 23)
set_target_properties(${PROJECT_NAME} PROPERTIES
	BUILD_RPATH ${CMAKE_PREFIX_PATH}
	INSTALL_RPATH ${CMAKE_PREFIX_PATH}
)

set(LLVM_LINK_COMPONENTS Support)

# Link with the library
message(STATUS "Using libraries:  ${llvm_libs}")
target_link_libraries(${PROJECT_NAME} PRIVATE
	uml
	clangTooling
	clangFrontend
	clangAST
	clangBasic
	LLVM
	)

# Specify the installation directory
#set(INSTALL_DIR /path/to/installation/directory)

# Install the library and set permissions
#install(TARGETS uml DESTINATION ${INSTALL_DIR})
#install(FILES ${CMAKE_CURRENT_BINARY_DIR}/libuml.so PERMISSIONS OWNER_READ OWNER_WRITE GROUP_READ GROUP_EXECUTE WORLD_READ WORLD_EXECUTE DESTINATION ${INSTALL_DIR})

