#ifndef CONFIG_H
#define CONFIG_H

////////////////////////////////////////////////////////////
// Project definitions
////////////////////////////////////////////////////////////
#define APPLICATION_NAME			"Argentum Online C"
#define APPLICATION_VERSION			"0.1.0"
#define APPLICATION_MAJOR_VERSION	0x00
#define APPLICATION_MINOR_VERSION	0x01
#define APPLICATION_MICRO_VERSION 	0x00
#define APPLICATION_VERSION_HEX		((APPLICATION_MAJOR_VERSION << 16) | \
									(APPLICATION_MINOR_VERSION << 8) | \
									(APPLICATION_MICRO_VERSION))

////////////////////////////////////////////////////////////
/// Define a portable debug macro
////////////////////////////////////////////////////////////
#define DEBUG_MODE		0x00
#define RELEASE_MODE	0x01

#if defined(_DEBUG) || defined(DEBUG) || !defined(NDEBUG)
#	define COMPILE_TYPE DEBUG_MODE
#else
#	define COMPILE_TYPE RELEASE_MODE
#endif

////////////////////////////////////////////////////////////
/// Define floating point type precision
////////////////////////////////////////////////////////////
#define SINGLE_PRECISION 0x00
#define DOUBLE_PRECISION 0x01

#ifndef PRECISION_TYPE
#	define PRECISION_TYPE SINGLE_PRECISION
#endif

#ifndef FLOAT_TOLERANCE
#	if PRECISION_TYPE == SINGLE_PRECISION
#		define FLOAT_TOLERANCE 1e-05
#	elif PRECISION_TYPE == DOUBLE_PRECISION
#		define FLOAT_TOLERANCE 1e-09
#	endif
#endif

////////////////////////////////////////////////////////////
// Safe memory deallocation macros
////////////////////////////////////////////////////////////
#include <stdlib.h>

#ifndef Delete
    #define Delete(ptr) { if (ptr) { free((void*)ptr); (ptr) = NULL; } }
#endif

#ifndef NULL // todo: this should be implemented in memory module
	#define NULL ((void*)0)
#endif

#ifndef NULLCHAR // todo: this should be implemented in string module
	#define NULLCHAR '\0'
#endif

#endif // CONFIG_H
