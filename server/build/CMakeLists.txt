# Name: CMakeLists.txr
# Author: Aviar <nelsonbassett13@gmail.com>
# Date:
# Description: Generates server project build files.

set(AOC_SERVER_MAJOR_VERSION 0)
set(AOC_SERVER_MINOR_VERSION 1)

set(SERVER_VERSION 
    ${AOC_SERVER_MAJOR_VER}.${AOC_SERVER_MINOR_VER})

include(CheckLibraryExists)
include(CheckIncludeFiles)

#Module Dependencies

#Platform specific checks/dependencies

#This probably doesn't work
if(${CMAKE_SYSTEM_NAME} MATCHES "Windows")
	CHECK_LIBRARY_EXISTS(wsock32 "" HAVE_WSOCK)
	CHECK_LIBRARY_EXISTS(pdh "" HAVE_PDH)
endif(${CMAKE_SYSTEM_NAME} MATCHES "Windows")

if(${CMAKE_SYSTEM_NAME} MATCHES "Linux")
	CHECK_INCLUDE_FILES("sys/socket.h" HAVE_SOCKETH)
	if(NOT HAVE_SOCKETH)
		message(FATAL_ERROR "Detected Linux, but could not find socket.h. Please make sure Linux headers are installed and locatable through PATH.")
	endif(NOT HAVE_SOCKETH)
endif(${CMAKE_SYSTEM_NAME} MATCHES "Linux")

include_directories("src")

add_executable(aocServer ${CMAKE_CURRENT_SOURCE_DIR}/src/main)
