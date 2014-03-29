# File: CMakeLists.txt
# Author: Aviar <nelsonbassett13@gmail.com>
# Date: 04/02/2014
# Description: Generates project build files for entire project.
#   Defines the project name, global project properties,
#   and script options.

#Define our project
cmake_minimum_required(VERSION 2.8)
project(argentumOnlineC)

set(AOC_MAJOR 0)
set(AOC_MINOR 1)
set(AOC_VERSION ${AOC_MAJOR}.${AOC_MINOR})

#Project Dependencies
find_package(GTest QUIET)
find_package(Doxygen QUIET)

#Some variables
option(BUILD_SHARED_LIBS "Build project libraries as shared?" ON)
#Set compiler flags. Compile CXX to newest C++x11 standard, but compile C
#to widely adopted/compatible C99 standard.
set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -Wall -std=c++11")
set(CMAKE_C_FLAGS "${CMAKE_C_FLAGS} -Wall -std=c99")

# Compiler-specific C++11 activation. We can replace this for CXXFeatures when
# Cmake 2.9 is released.
##stackoverflow.com/questions/10984442/how-to-detect-c11-support-of-a-compiler-with-cmake
if ("${CMAKE_CXX_COMPILER_ID}" MATCHES "GNU")
    execute_process(
        COMMAND ${CMAKE_CXX_COMPILER} -dumpversion OUTPUT_VARIABLE GCC_VERSION)
    if (NOT (GCC_VERSION VERSION_GREATER 4.7 OR GCC_VERSION VERSION_EQUAL 4.7))
        message(FATAL_ERROR "${PROJECT_NAME} requires g++ 4.7 or greater.")
    endif ()
elseif ("${CMAKE_CXX_COMPILER_ID}" MATCHES "Clang")
    set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -stdlib=libc++")
elseif(NOT (${MSVC_VERSION} GREATER 1800 OR ${MSVC_VERSION} EQUAL 1800))
	message(FATAL_ERROR "${PROJECT_NAME} requires MSVC 12 or greater.")
else ()
    message(FATAL_ERROR "Your C++ compiler does not support C++11.")
endif ()

# Code pulled from Spring RTS cmake file located at
# https://github.com/spring/. Checks Architecture.
if    (CMAKE_SIZEOF_VOID_P EQUAL 8)
	message (STATUS "Building for 64-bit environment")
	set(MARCH_BITS 64)
else  (CMAKE_SIZEOF_VOID_P EQUAL 8)
	message (STATUS "Building for 32-bit environment")
	set(MARCH_BITS 32)
endif (CMAKE_SIZEOF_VOID_P EQUAL 8)

#Include common, later this will be a lib
include_directories(BEFORE SYSTEM ${PROJECT_SOURCE_DIR}/common/src)

# Finally have enough information for final directory path
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY "build/x${MARCH_BITS}/${CMAKE_BUILD_TYPE}")

# Permit building only subset.
option(BUILD_SERVER "Build AOC server?" ON)
option(BUILD_CLIENT "Build AOC client?" ON)
option(BUILD_DOCUMENTATION "Build AOC API documentation?" OFF)
option(BUILD_TESTS "Build AOC tests?" OFF)

set(INSTALLATION_BIN_DIR bin CACHE PATH "Installation directory for executables")

if(BUILD_SERVER)
	add_subdirectory(server)
endif(BUILD_SERVER)

if(BUILD_CLIENT)
	add_subdirectory(client)
endif(BUILD_CLIENT)

if(BUILD_DOCUMENTATION)
	find_package(Doxygen QUIET)
	if(NOT DOXYGEN_FOUND)
		message(FATAL_ERROR "Could not find Doxygen, please install Doxygen or unselect
		the build documentation option.")
	endif(NOT DOXYGEN_FOUND)
	configure_file(Doxyfile.in ${PROJECT_BINARY_DIR}/Doxyfile @ONLY IMMEDIATE)
	add_custom_target(Docs COMMAND ${DOXYGEN_EXECUTABLE} ${PROJECT_BINARY_DIR}/Doxyfile
		SOURCES ${PROJECT_BINARY_DIR}/Doxyfile	)
endif(BUILD_DOCUMENTATION)
