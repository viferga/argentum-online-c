#ifndef TYPES_H
#define TYPES_H

////////////////////////////////////////////////////////////
// Define portable fixed-size types
////////////////////////////////////////////////////////////
#include <limits.h>
#include <float.h>
#include <Platform.h>

// 8 bits integer types
#if UCHAR_MAX == 0xFF
    typedef signed   char int8;
    typedef unsigned char uint8;
#else
#	error No 8 bits integer type for this platform
#endif

// 16 bits integer types
#if USHRT_MAX == 0xFFFF
    typedef signed   short int16;
    typedef unsigned short uint16;
#elif UINT_MAX == 0xFFFF
    typedef signed   int int16;
    typedef unsigned int uint16;
#elif ULONG_MAX == 0xFFFF
    typedef signed   long int16;
    typedef unsigned long uint16;
#else
#	error No 16 bits integer type for this platform
#endif

// 32 bits integer types
#if USHRT_MAX == 0xFFFFFFFF
    typedef signed   short int32;
    typedef unsigned short uint32;
#elif UINT_MAX == 0xFFFFFFFF
    typedef signed   int int32;
    typedef unsigned int uint32;
#elif ULONG_MAX == 0xFFFFFFFF
    typedef signed   long int32;
    typedef unsigned long uint32;
#else
#	error No 32 bits integer type for this platform
#endif

// 64 bits integer types
#if COMPILER_TYPE == COMPILER_MSVC
	typedef unsigned __int64 uint64;
	typedef __int64 int64;
#else
	typedef unsigned long long uint64;
	typedef long long int64;
#endif

// floating point types
#if PRECISION_TYPE == SINGLE_PRECISION
	typedef float real;
#elif PRECISION_TYPE == DOUBLE_PRECISION
#	if ARCH_TYPE == ARCHITECTURE_32
		typedef double real;
#	elif ARCH_TYPE == ARCHITECTURE_64
		typedef long double real;
#	endif
#else
#	error No floating point type for this platform
#endif

////////////////////////////////////////////////////////////
/// Generic boolean macros
////////////////////////////////////////////////////////////
#ifndef bool
#	define bool		uint8
#endif
#ifndef false
#	define false	0x00
#endif
#ifndef true
#	define true		0x01
#endif

#endif // TYPES_H
