#############################################################################
#	Argentum Online C
#	Copyright (C) 2009 - 2014
#	Vicente Eduardo Ferrer García - Parra Studios (vic798@gmail.com)
#
#	A cross-platform mmorpg which keeps the original essence of
#	Argentum Online as combats, magics, guilds, although it has new
#	implementations as 3D graphics engine, new gameplay,
#	and a better performance, among others.
#
#	GNU Affero General Public License 3.0
#
#  This program is free software: you can redistribute it and/or modify
#  it under the terms of the GNU Affero General Public License as
#  published by the Free Software Foundation, either version 3 of the
#  License, or (at your option) any later version.
#
#  This program is distributed in the hope that it will be useful,
#  but WITHOUT ANY WARRANTY; without even the implied warranty of
#  MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
#  GNU Affero General Public License for more details.
#
#  You should have received a copy of the GNU Affero General Public License
#  along with this program.  If not, see <http://www.gnu.org/licenses/> or
#  <http://www.affero.org/oagpl.html>.
#
#	Apache 2.0
#
#  Licensed under the Apache License, Version 2.0 (the "License");
#  you may not use this file except in compliance with the License.
#  You may obtain a copy of the License at
#  
#      http://www.apache.org/licenses/LICENSE-2.0
#  
#  Unless required by applicable law or agreed to in writing, software
#  distributed under the License is distributed on an "AS IS" BASIS,
#  WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
#  See the License for the specific language governing permissions and
#  limitations under the License.
#############################################################################

#############################################################################
#	File: CMakeLists.txt
#	Author: Aviar <nelsonbassett13@gmail.com>
#	Date: 04/02/2014
#	Description: Generates project build files for entire project.
#   Defines the project name, global project properties,
#   and script options.
#
#	Last Modified:	05/11/2014 by Parra
#						Making it functional in Linux and extending it.
#############################################################################

# Define our project
project(ArgentumOnlineC)

# Include functionalities
include(FindPkgConfig)
include(CheckIncludeFile)
include(CheckFunctionExists)

# Define CMake compatibility
cmake_minimum_required(VERSION 2.8)

# Define project version
set(PROJECT_NAME "Argentum Online C")

set(PROJECT_RELEASE_LEVEL_ALPHA		0xA)	# For internal use
set(PROJECT_RELEASE_LEVEL_BETA		0xB)	# For internal use
set(PROJECT_RELEASE_LEVEL_GAMMA	0xC)	# For release candidates
set(PROJECT_RELEASE_LEVEL_FINAL 		0xF)	# For final release
set(PROJECT_RELEASE_SERIAL				0x0)

set(PROJECT_VERSION_MAJOR 0x0 CACHE STRING "Version (major) of ${PROJECT_NAME}")
set(PROJECT_VERSION_MINOR 0x1 CACHE STRING "Version (minor) of ${PROJECT_NAME}")
set(PROJECT_VERSION_MICRO ${RELEASE_LEVEL_BETA} CACHE STRING "Version (micro) of ${PROJECT_NAME}")
set(PROJECT_VERSION ${PROJECT_VERSION_MAJOR}.${PROJECT_VERSION_MINOR}.${PROJECT_VERSION_MICRO}
	CACHE STRING "Version of ${PROJECT_NAME}")

# Some variables
option(BUILD_SHARED_LIBS "Build project libraries as shared?" ON)
option(BUILD_STD_VERSION_NEWEST "Build project with newest C/C++ standards?" ON)

# Set compiler flags
if(BUILD_STD_VERSION_NEWEST)
	# Compile CXX to newest C++x11 standard, but compile C
	# to widely adopted/compatible C11 standard
	set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -Wall -std=c++11")
	set(CMAKE_C_FLAGS "${CMAKE_C_FLAGS} -Wall -std=c11")

	# Compiler-specific C++11 activation. We can replace this for CXXFeatures
	# when Cmake 2.9 is released
	# http://stackoverflow.com/questions/10984442/how-to-detect-c11-support-of-a-compiler-with-cmake
	if("${CMAKE_CXX_COMPILER_ID}" MATCHES "GNU")
	    execute_process(
	        COMMAND ${CMAKE_CXX_COMPILER} -dumpversion OUTPUT_VARIABLE GCC_VERSION)
	    if(NOT (GCC_VERSION VERSION_GREATER 4.7 OR GCC_VERSION VERSION_EQUAL 4.7))
	        message(FATAL_ERROR "${PROJECT_NAME} requires g++ 4.7 or greater.")
	    endif()
	elseif("${CMAKE_CXX_COMPILER_ID}" MATCHES "Clang")
	    set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -stdlib=libc++")
	elseif(NOT (${MSVC_VERSION} GREATER 1800 OR ${MSVC_VERSION} EQUAL 1800))
		message(FATAL_ERROR "${PROJECT_NAME} requires MSVC 12 or greater.")
	else()
	    message(FATAL_ERROR "Your C++ compiler does not support C++11.")
	endif()
else(BUILD_STD_VERSION_NEWEST)
	# Compile in oldest standards allowed
	set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -Wall -std=c++98")
	set(CMAKE_C_FLAGS "${CMAKE_C_FLAGS} -Wall -std=c89")
endif(BUILD_STD_VERSION_NEWEST)

# Code pulled from Spring RTS cmake file located at
# https://github.com/spring/
# Checks Architecture
if(CMAKE_SIZEOF_VOID_P EQUAL 8)
	message(STATUS "Building for 64-bit environment")
	set(ARCH_BITS 64)
else(CMAKE_SIZEOF_VOID_P EQUAL 8)
	message(STATUS "Building for 32-bit environment")
	set(ARCH_BITS 32)
endif(CMAKE_SIZEOF_VOID_P EQUAL 8)

# Include core, later this will be the game engine
include_directories(BEFORE SYSTEM ${PROJECT_SOURCE_DIR}/common/src)

# Finally have enough information for final directory path
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY "build/x${ARCH_BITS}/${CMAKE_BUILD_TYPE}")

# Permit building only subset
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
	add_custom_target(	Docs COMMAND 
							${DOXYGEN_EXECUTABLE} 
							${PROJECT_BINARY_DIR}/Doxyfile SOURCES 
							${PROJECT_BINARY_DIR}/Doxyfile)
endif(BUILD_DOCUMENTATION)

if(BUILD_TESTS)
	add_subdirectory(test)
endif(BUILD_TESTS)
