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

# Share parser objects with the model-level regression test.
list(REMOVE_ITEM SOURCES "${SOURCE_DIR}/main.cpp")
add_library(cppuml_core OBJECT ${SOURCES})
target_compile_features(cppuml_core PUBLIC cxx_std_23)
target_include_directories(cppuml_core PUBLIC ${HEADER_DIR})
target_include_directories(cppuml_core SYSTEM PUBLIC
	${LLVM_INCLUDE_DIRS}
	${CLANG_INCLUDE_DIRS}
)
target_compile_definitions(cppuml_core PUBLIC ${LLVM_DEFINITIONS_LIST})

add_executable(${PROJECT_NAME} "${SOURCE_DIR}/main.cpp")
target_link_libraries(${PROJECT_NAME} PRIVATE cppuml_core)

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

# Link with the library
target_link_libraries(cppuml_core PUBLIC
	UMLMetamodel
	clangTooling
	)

if(BUILD_TESTING)
	find_package(Python3 REQUIRED COMPONENTS Interpreter)
	add_test(NAME expression_cli_regression COMMAND ${Python3_EXECUTABLE}
		${CMAKE_CURRENT_SOURCE_DIR}/tests/test_expression_cli.py $<TARGET_FILE:${PROJECT_NAME}>
		${CMAKE_CURRENT_BINARY_DIR}/expression-output)
	add_executable(call_expression_formatting_test tests/call_expression_formatting.cpp)
	target_link_libraries(call_expression_formatting_test PRIVATE cppuml_core)
	add_test(NAME call_expression_formatting COMMAND call_expression_formatting_test)
	add_executable(expression_qualification_test tests/expression_qualification.cpp)
	target_link_libraries(expression_qualification_test PRIVATE cppuml_core)
	target_compile_definitions(expression_qualification_test PRIVATE CPPUML_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
	add_test(NAME expression_qualification COMMAND expression_qualification_test)
	add_executable(configuration_ownership_test tests/configuration_ownership.cpp)
	target_link_libraries(configuration_ownership_test PRIVATE cppuml_core)
	add_test(NAME configuration_ownership COMMAND configuration_ownership_test)
	add_executable(interaction_ownership_test tests/interaction_ownership.cpp)
	target_link_libraries(interaction_ownership_test PRIVATE cppuml_core)
	add_test(NAME interaction_ownership COMMAND interaction_ownership_test)
	add_executable(virtual_dispatch_test tests/virtual_dispatch.cpp)
	target_link_libraries(virtual_dispatch_test PRIVATE cppuml_core)
	add_test(NAME virtual_dispatch COMMAND virtual_dispatch_test)
	add_executable(sequence_receiver_alias_test tests/sequence_receiver_alias.cpp)
	target_link_libraries(sequence_receiver_alias_test PRIVATE cppuml_core)
	add_test(NAME sequence_receiver_alias COMMAND sequence_receiver_alias_test)
	add_test(NAME sequence_receivers_cli COMMAND ${Python3_EXECUTABLE}
		${CMAKE_CURRENT_SOURCE_DIR}/tests/test_sequence_receivers.py $<TARGET_FILE:${PROJECT_NAME}>
		${CMAKE_CURRENT_BINARY_DIR}/sequence-receiver-output)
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
