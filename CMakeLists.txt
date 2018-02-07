cmake_minimum_required(VERSION 3.9.1)
project(furianDPI CXX)
#set(CMAKE_BUILD_TYPE Release)
#set(CMAKE_CXX_FLAGS "-std=c++1z -O3 -Wall")
set(CMAKE_BUILD_TYPE Debug)
#set(CMAKE_CXX_FLAGS "-std=c++1z -O0 -g -Wall")
set(CMAKE_CXX_FLAGS "-std=c++1z -O0 -g -Wall -DSPDLOG_DEBUG_ON")

set(CMAKE_ARCHIVE_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/lib)
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/lib)
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)

file(GLOB SOURCES "src/*.cc")
add_executable(furian_dpi ${SOURCES})
add_dependencies(furian_dpi spdlog sol2)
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
target_link_libraries(furian_dpi_test pthread lua5.3)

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

##################################
# Download and install Sol2
# (Sol is a C++ library binding to Lua)

ExternalProject_Add(sol2
  URL https://github.com/ThePhD/sol2/archive/develop.zip
  #URL https://github.com/ThePhD/sol2/archive/v2.19.0.tar.gz

  PREFIX ${CMAKE_CURRENT_BINARY_DIR}/sol2
  INSTALL_COMMAND ""
)
ExternalProject_Get_Property(sol2 source_dir binary_dir)

include_directories(${source_dir}/)
include_directories(/usr/include/lua5.3/)
#add_dependencies(sol2 catch2)
target_link_libraries(furian_dpi lua5.3)

#####################################
#### Download and install Catch2
#### Catch2 stands for C++ Automated Test Cases
###
###ExternalProject_Add(catch2
###  URL https://github.com/catchorg/Catch2/archive/v1.12.0.tar.gz
###
###  PREFIX ${CMAKE_CURRENT_BINARY_DIR}/catch2
###  INSTALL_COMMAND ""
###)
###ExternalProject_Get_Property(catch2 source_dir binary_dir)
###
###include_directories(${source_dir}/include)

#####################################
#### Download and install vanilla lua lib
###
###ExternalProject_Add(vanilla_lua
###  URL http://www.lua.org/ftp/lua-5.3.4.tar.gz
###
###  PREFIX ${CMAKE_CURRENT_BINARY_DIR}/vanilla_lua
###  INSTALL_COMMAND ""
###)
###ExternalProject_Get_Property(vanilla_lua source_dir binary_dir)
###
###include_directories(${source_dir}/include)
