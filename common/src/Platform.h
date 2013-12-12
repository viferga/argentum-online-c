/////////////////////////////////////////////////////////////////////////////
//  Argentum Online C by Parra Studios
//
//  A cross-platform mmorpg which keeps the original essence of
//  Argentum Online created by Pablo Ignacio Marquez (Gulfas Morgolock),
//  as combats, magics, guilds, although it has new implementations such as
//  3D graphics engine, new gameplay, and a better performance, among others.
//
//  Copyright (C) 2009-2014 Vicente Ferrer Garcia (Parra) - vic798@gmail.com
//
//  This program is free software: you can redistribute it and/or modify
//  it under the terms of the GNU Affero General Public License as
//  published by the Free Software Foundation, either version 3 of the
//  License, or (at your option) any later version.
//
//  This program is distributed in the hope that it will be useful,
//  but WITHOUT ANY WARRANTY; without even the implied warranty of
//  MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
//  GNU Affero General Public License for more details.
//
//  You should have received a copy of the GNU Affero General Public License
//  along with this program.  If not, see <http://www.gnu.org/licenses/> or
//  <http://www.affero.org/oagpl.html>.
/////////////////////////////////////////////////////////////////////////////

#ifndef PLATFORM_H
#define PLATFORM_H

////////////////////////////////////////////////////////////
/// Headers
////////////////////////////////////////////////////////////
#include <Debug.h>

////////////////////////////////////////////////////////////
/// Default macros
////////////////////////////////////////////////////////////
#define PLATFORM_WINDOWS	0x00
#define PLATFORM_LINUX		0x01
#define PLATFORM_BSD		0x02
#define PLATFORM_MACOS		0x03
#define PLATFORM_SYMBIAN	0x04
#define PLATFORM_IOS		0x05
#define PLATFORM_ANDROID	0x06
#define PLATFORM_NACL		0x07

#define COMPILER_GCCE		0x00
#define COMPILER_WINSCW		0x01
#define COMPILER_MSVC		0x02
#define COMPILER_MSQC		0x03
#define COMPILER_MINGW		0x04
#define COMPILER_BORLAND	0x05
#define COMPILER_GNUC		0x06
#define COMPILER_WATCOM		0x07
#define COMPILER_POWERC		0x08

#define ENDIAN_LITTLE		0x00
#define ENDIAN_BIG			0x01

#define ARCHITECTURE_32		0x00
#define ARCHITECTURE_64		0x01

#define ASM_SYNTAX_INTEL	0x00
#define ASM_SYNTAX_ATANDT	0x01
#define ASM_SYNTAX_UNKNOWN  0x02

////////////////////////////////////////////////////////////
/// Identify the compiler
////////////////////////////////////////////////////////////
#if defined(__GCCE__)
#   define COMPILER_TYPE COMPILER_GCCE
#   define COMPILER_VERSION _MSC_VER
#	include <staticlibinit_gcce.h>
#elif defined(__WINSCW__)
#   define COMPILER_TYPE COMPILER_WINSCW
#   define COMPILER_VERSION _MSC_VER
#	pragma warning (disable: 4996)
#elif defined(_QC)
#   define COMPILER_TYPE COMPILER_MSQC
#   define COMPILER_VERSION _QC
#elif defined(_MSC_VER)
#	define COMPILER_TYPE COMPILER_MSVC
#	define COMPILER_VERSION _MSC_VER
#elif defined(__MINGW32__)
#	define COMPILER_TYPE COMPILER_MINGW
#	define COMPILER_VERSION __MINGW32__
#elif defined (__GNUC__)
#	define COMPILER_TYPE COMPILER_GNUC
#	define COMPILER_VERSION (((__GNUC__) * 100) + (__GNUC_MINOR__ * 10) + __GNUC_PATCHLEVEL__)
#   define __cdecl __attribute__((__cdecl__)) // for maintain portability
#elif defined(__BORLANDC__)
#   define COMPILER_TYPE COMPILER_BORLAND
#   define COMPILER_VERSION __BCPLUSPLUS__
#   define __FUNCTION__ __FUNC__
#elif defined(__WATCOMC__)
#	define COMPILER_TYPE COMPILER_WATCOM
#   define COMPILER_VERSION __WATCOMC__
#elif defined(__POWERC)
#	define COMPILER_TYPE COMPILER_POWERC
#   define COMPILER_VERSION __POWERC
#else
#   error This compiler is not supported
#endif

#if COMPILER_TYPE == COMPILER_MSVC
#   if COMPILER_VERSION >= 1200
#		ifndef inline
#			define inline __forceinline
#		endif
#   endif
#	ifndef __func__
#		define __func__ __FUNCTION__
#	endif
#elif COMPILER_TYPE == COMPILER_MINGW
#   ifndef inline
#       define inline __inline
#   endif
#else
#   ifndef inline
#	   define inline __inline
#	endif
#endif

////////////////////////////////////////////////////////////
/// Identify the operating system
////////////////////////////////////////////////////////////
#if defined(__SYMBIAN32__)
#   define PLATFORM_TYPE PLATFORM_SYMBIAN
#elif defined(linux) || defined(__linux)
#   define PLATFORM_TYPE PLATFORM_LINUX
#elif defined(__FreeBSD__) || defined(__OpenBSD__) || defined(__NetBSD__) || defined(__DragonFly__)
#	define PLATFORM_TYPE PLATFORM_BSD
#elif defined(_WIN32) || defined(__WIN32__) || defined(_WIN64)
#	ifndef WIN32_LEAN_AND_MEAN
#		define WIN32_LEAN_AND_MEAN
#	endif
#   define PLATFORM_TYPE PLATFORM_WINDOWS
#elif defined(__APPLE_CC__)
#   if __ENVIRONMENT_IPHONE_OS_VERSION_MIN_REQUIRED__ >= 40000 || __IPHONE_OS_VERSION_MIN_REQUIRED >= 40000
#       define PLATFORM_TYPE PLATFORM_IOS
#	endif
#elif defined(__APPLE__) || defined(MACOSX) || defined(macintosh) || defined(Macintosh)
#	define PLATFORM_TYPE PLATFORM_MACOS
#elif defined(__ANDROID__)
#   define PLATFORM_TYPE PLATFORM_ANDROID
#elif defined(__native_client__)
#   define PLATFORM_TYPE PLATFORM_NACL
#elif defined(__SVR4)
#	define PLATFORM_TYPE PLATFORM_SOLARIS
#elif defined(__HAIKU__) || defined(__BEOS__)
#	define PLATFORM_TYPE PLATFORM_HAIKU
#else
#	error This operating system is not supported
#endif

////////////////////////////////////////////////////////////
/// Identify the architecture type
////////////////////////////////////////////////////////////
#if defined(__x86_64__) || defined(_M_X64) || defined(__powerpc64__) || defined(__alpha__) || defined(__ia64__) || defined(__s390__) || defined(__s390x__) || \
	(defined(__sparc__) || defined(__sparc)) && (defined(__arch64__) || defined(__sparcv9) || defined(__sparc_v9__))
#   define ARCH_TYPE ARCHITECTURE_64
#else
#   define ARCH_TYPE ARCHITECTURE_32
#endif

////////////////////////////////////////////////////////////
/// Identify the endianess
////////////////////////////////////////////////////////////
#if defined(__m68k__) || defined(mc68000) || defined(_M_M68K) || (defined(__MIPS__) && defined(__MISPEB__)) || \
    defined(__ppc__) || defined(__POWERPC__) || defined(_M_PPC) || defined(__sparc__) || defined(__hppa__)
#	define ENDIAN_TYPE ENDIAN_BIG
#elif defined(__386__) || defined(i386)    || defined(__i386__)	 || \
      defined(__X86)   || defined(_M_IX86)						 || \
	  defined(_M_X64)  || defined(__x86_64__)					 || \
	  defined(alpha)   || defined(__alpha) || defined(__alpha__) || \
	  defined(_M_ALPHA)											 || \
	  defined(ARM)     || defined(_ARM)    || defined(__arm__)	 || \
	  defined(WIN32)   || defined(_WIN32)  || defined(__WIN32__) || \
	  defined(_WIN32_WCE) || defined(__NT__)					 || \
	  defined(__MIPSEL__)

#	define ENDIAN_TYPE ENDIAN_LITTLE
#else
#	error This endianess is not supported
#endif

////////////////////////////////////////////////////////////
/// Identify supported assembly language
////////////////////////////////////////////////////////////

// todo
#define ASM_SYNTAX_TYPE ASM_SYNTAX_UNKNOWN

#if (ARCH_TYPE == ARCH_IA32) || (ARCH_TYPE == ARCH_AMD64)
#	if (COMPILER_TYPE == COMPILER_GNU)
		// GCC assembler
#	elif (COMPILER_TYPE == COMPILER_SUNPRO)
		// GCC-compatible assembler
#	endif
//#elif (COMPILER_TYPE == COMPILER_GNU) && (COMPILER_VERSION >= compiler_version_build(4, 0, 1))
	// GCC 4.0.1 intrinsic
#endif

#endif // PLATFORM_H
