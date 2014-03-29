# Name: CMakeLists.txt
# Author: Aviar <nelsonbassett13@gmail.com>
# Date:
# Description: Generates client project build files.

set(AOC_CLIENT_MAJOR_VERSION 0)
set(AOC_CLIENT_MINOR_VERSION 1)

set(CLIENT_VERSION 
	${AOC_CLIENT_MAJOR_VERSION}.${AOC_CLIENT_MINOR_VERSION})

#This section finds and adds third party modules
find_package(OpenGL REQUIRED)
include_directories(${OPENGL_INCLUDE_DIR})

#Gather the libraries
set(CLIENT_LIBS ${CLIENT_LIBS} ${OPENGL_gl_LIBRARY})

include_directories("src")

add_executable(aocClient ${CMAKE_CURRENT_SOURCE_DIR}/src/main)
target_link_libraries(aocClient ${CLIENT_LIBS})
