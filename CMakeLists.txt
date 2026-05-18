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
project(cppuml LANGUAGES C CXX)

include(CTest)

find_package(LLVM REQUIRED CONFIG)

find_package(Clang REQUIRED CONFIG)

message(STATUS "Found LLVM ${LLVM_PACKAGE_VERSION}")
message(STATUS "Using LLVMConfig.cmake in: ${LLVM_DIR}")
message(STATUS "Using ClangConfig.cmake in: ${Clang_DIR}")

if(NOT CMAKE_CONFIGURATION_TYPES AND NOT CMAKE_BUILD_TYPE)
	set(CMAKE_BUILD_TYPE Debug CACHE STRING "Build type" FORCE)
endif()

# Set the paths to the source and header directories
set(SOURCE_DIR ${CMAKE_CURRENT_SOURCE_DIR}/src)
set(HEADER_DIR ${CMAKE_CURRENT_SOURCE_DIR}/inc)
#set(EXECUTABLE_OUTPUT_PATH ${CMAKE_BINARY_DIR}/bin)

separate_arguments(LLVM_DEFINITIONS_LIST NATIVE_COMMAND ${LLVM_DEFINITIONS})

add_subdirectory(support/UMLMetamodel)

# Add the source files
file(GLOB SOURCES CONFIGURE_DEPENDS "${SOURCE_DIR}/*.cpp")

# Build the executable
add_executable(${PROJECT_NAME} ${SOURCES})
target_compile_features(${PROJECT_NAME} PRIVATE cxx_std_23)
target_include_directories(${PROJECT_NAME} PRIVATE
	${HEADER_DIR}
	${LLVM_INCLUDE_DIRS}
)
target_compile_definitions(${PROJECT_NAME} PRIVATE ${LLVM_DEFINITIONS_LIST})

set_target_properties(${PROJECT_NAME} PROPERTIES OUTPUT_NAME ${PROJECT_NAME})
set_target_properties(${PROJECT_NAME} PROPERTIES PREFIX "")

if(LLVM_LIBRARY_DIRS)
	list(REMOVE_DUPLICATES LLVM_LIBRARY_DIRS)
	set_target_properties(${PROJECT_NAME} PROPERTIES
		BUILD_RPATH "${LLVM_LIBRARY_DIRS}"
		INSTALL_RPATH "${LLVM_LIBRARY_DIRS}"
		INSTALL_RPATH_USE_LINK_PATH TRUE
	)
endif()

set(LLVM_LINK_COMPONENTS Support)

# Link with the library
target_link_libraries(${PROJECT_NAME} PRIVATE
	UMLMetamodel
	clangTooling
	clangFrontend
	clangAST
	clangBasic
	LLVM
	)

if(BUILD_TESTING)
	add_test(
		NAME cppuml_fixture_regression
		COMMAND ${CMAKE_CURRENT_SOURCE_DIR}/tests/test_diagrams.sh
			--cppuml-bin=$<TARGET_FILE:${PROJECT_NAME}>
			--output-dir=${CMAKE_CURRENT_BINARY_DIR}/test-output
	)
endif()

# Specify the installation directory
#set(INSTALL_DIR /path/to/installation/directory)

# Install the library and set permissions
#install(TARGETS UMLMetamodel DESTINATION ${INSTALL_DIR})
