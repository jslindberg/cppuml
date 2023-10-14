cmake_minimum_required(VERSION 3.22)
project(cppuml)

set(CMAKE_BUILD_TYPE Debug)

# Set the paths to the source, library, and header directories
set(SOURCE_DIR /mnt/machost/Projects/cppuml/cppuml/src)
set(LIBRARY_DIR /mnt/machost/Documents/TestUMLOutput/build)
set(HEADER_DIR /mnt/machost/Projects/cppuml/cppuml/inc)

# Include header files
include_directories(${HEADER_DIR})
include_directories("/usr/lib/gcc/aarch64-linux-gnu/11/plugin/include")
include_directories("/mnt/machost/Documents/TestUMLOutput")

# Set the library directory
link_directories(${LIBRARY_DIR})

# Build the library
#add_subdirectory(${LIBRARY_DIR}) # Include the library's CMakeLists.txt file

# Add the source files
file(GLOB SOURCES "${SOURCE_DIR}/*.cpp")

# Build the executable
#add_executable(${PROJECT_NAME} ${SOURCES})

add_library(cppuml SHARED ${SOURCES})
set_target_properties(cppuml PROPERTIES OUTPUT_NAME cppuml)
set_target_properties(cppuml PROPERTIES SUFFIX ".so")
set_target_properties(cppuml PROPERTIES PREFIX "")
set_target_properties(cppuml PROPERTIES C_STANDARD 23)

# Link with the library
target_link_libraries(${PROJECT_NAME} PUBLIC uml)
target_link_libraries(${PROJECT_NAME} PUBLIC log4cxx)

# Specify the installation directory
#set(INSTALL_DIR /path/to/installation/directory)

# Install the library and set permissions
#install(TARGETS uml DESTINATION ${INSTALL_DIR})
#install(FILES ${CMAKE_CURRENT_BINARY_DIR}/libuml.so PERMISSIONS OWNER_READ OWNER_WRITE GROUP_READ GROUP_EXECUTE WORLD_READ WORLD_EXECUTE DESTINATION ${INSTALL_DIR})

