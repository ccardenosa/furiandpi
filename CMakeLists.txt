cmake_minimum_required(VERSION 3.9.5)
project(furianDPI CXX)
#set(CMAKE_BUILD_TYPE Release)
#set(CMAKE_CXX_FLAGS "-std=c++1z -O3")
set(CMAKE_BUILD_TYPE Debug)
set(CMAKE_CXX_FLAGS "-std=c++1z -O0 -g")

set(CMAKE_ARCHIVE_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/lib)
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/lib)
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)

file(GLOB SOURCES "src/*.cc")
add_executable(furian_dpi ${SOURCES})
add_dependencies(furian_dpi spdlog)
include_directories(include)
include_directories(include/conduits)

include(ExternalProject)

##################################
# Download and install GoogleTest

ExternalProject_Add(gtest
  URL https://github.com/google/googletest/archive/release-1.8.0.zip
  # URL https://github.com/google/googletest/archive/release-1.8.0.tar.gz
  # Comment above line, and uncomment line below to use subversion.
  # SVN_REPOSITORY http://googletest.googlecode.com/svn/trunk/ 
  # Uncomment line below to freeze a revision (here the one for 1.7.0)
  # SVN_REVISION -r700

  PREFIX ${CMAKE_CURRENT_BINARY_DIR}/gtest
  INSTALL_COMMAND ""
)
ExternalProject_Get_Property(gtest source_dir binary_dir)

################
# Define a test
file(GLOB SOURCES "test/*.cc")
add_executable(furian_dpi_test ${SOURCES})

######################################
# Configure the test to use GoogleTest
#
# If used often, could be made a macro.

add_dependencies(furian_dpi_test gtest)
include_directories(${source_dir}/googletest/include)
target_link_libraries(furian_dpi_test ${binary_dir}/googlemock/gtest/libgtest.a)
target_link_libraries(furian_dpi_test ${binary_dir}/googlemock/gtest/libgtest_main.a)
###target_link_libraries(furian_dpi_test ${binary_dir}/googlemock/gtest/libgmock.a)
###target_link_libraries(furian_dpi_test ${binary_dir}/googlemock/gtest/libgmock_main.a)
target_link_libraries(furian_dpi_test pthread)

##################################
# Just make the test runnable with
#   $ make test

enable_testing()
add_test(NAME    furian_dpi_test
         COMMAND furian_dpi_test)

##################################
# Download and install Spdlog

ExternalProject_Add(spdlog
  URL https://github.com/gabime/spdlog/archive/v0.16.3.tar.gz 

  PREFIX ${CMAKE_CURRENT_BINARY_DIR}/spdlog
  INSTALL_COMMAND ""
)
ExternalProject_Get_Property(spdlog source_dir binary_dir)

include_directories(${source_dir}/include)
target_link_libraries(furian_dpi pthread)
