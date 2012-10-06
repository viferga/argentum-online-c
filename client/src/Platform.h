#ifndef PLATFORM_H
#define PLATFORM_H

#include <Config.h>

////////////////////////////////////////////////////////////
/// Default macros
////////////////////////////////////////////////////////////
#define PLATFORM_WINDOWS	0x00
#define PLATFORM_LINUX		0x01
#define PLATFORM_FREEBSD	0x02
#define PLATFORM_MACOS		0x03
#define PLATFORM_SYMBIAN	0x04
#define PLATFORM_IOS		0x05
#define PLATFORM_ANDROID	0x06
#define PLATFORM_NACL		0x07

#define COMPILER_MSVC		0x00
#define COMPILER_GNUC		0x01
#define COMPILER_BORLAND	0x02
#define COMPILER_WINSCW		0x03
#define COMPILER_GCCE		0x04

#define ENDIAN_LITTLE		0x00
#define ENDIAN_BIG			0x01

#define ARCHITECTURE_32		0x00
#define ARCHITECTURE_64		0x01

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
#elif defined(_MSC_VER)
#	define COMPILER_TYPE COMPILER_MSVC
#	define COMPILER_VERSION _MSC_VER
#elif defined (__GNUC__)
#	define COMPILER_TYPE COMPILER_GNUC
#	define COMPILER_VERSION (((__GNUC__) * 100) + (__GNUC_MINOR__ * 10) + __GNUC_PATCHLEVEL__)
#elif defined(__BORLANDC__)
#   define COMPILER_TYPE COMPILER_BORLAND
#   define COMPILER_VERSION __BCPLUSPLUS__
#   define __FUNCTION__ __FUNC__
#else
#   error This compiler is not supported
#endif

#if COMPILER_TYPE == COMPILER_MSVC
#   if COMPILER_VERSION >= 1200
#       define inline __forceinline
#   endif
#elif defined(__MINGW32__)
#   if !defined(inline)
#       define inline __inline
#   endif
#else
#   define inline __inline
#endif

////////////////////////////////////////////////////////////
/// Identify the operating system
////////////////////////////////////////////////////////////
#if defined(__SYMBIAN32__)
#   define PLATFORM_TYPE PLATFORM_SYMBIAN
#elif defined(linux) || defined(__linux)
#   define PLATFORM_TYPE PLATFORM_LINUX
#elif defined(__FreeBSD__)
#	define PLATFORM_TYPE PLATFORM_FREEBSD
#elif defined(_WIN32) || defined(__WIN32__)
#   define PLATFORM_TYPE PLATFORM_WINDOWS
#elif defined(__APPLE_CC__)
#   if __ENVIRONMENT_IPHONE_OS_VERSION_MIN_REQUIRED__ >= 40000 || __IPHONE_OS_VERSION_MIN_REQUIRED >= 40000
#       define PLATFORM_TYPE PLATFORM_IOS
#	endif
#elif defined(__APPLE__) || defined(MACOSX) || defined(macintosh) || defined(Macintosh)
#	define PLATFORM_TYPE PLATFORM_MACOS
#elif defined(__ANDROID__)
#   define PLATFORM_TYPE PLATFORM_ANDROID
#elif defined( __native_client__ )
#   define PLATFORM_TYPE PLATFORM_NACL
#	ifdef BUILD_RENDER_SYSTEM
#		if RENDER_SYSTEM_TYPE == RENDER_SYSTEM_D3D9
#			error D3D9 is not supported on NaCl
#		elif RENDER_SYSTEM_TYPE == RENDER_SYSTEM_GL
#			error OpenGL is not supported on NaCl
#		elif RENDER_SYSTEM_TYPE != RENDER_SYSTEM_GLES2
#			error GLES2 render system is required for NaCl
#		endif
#	endif
#else
#	error This operating system is not supported
#endif

////////////////////////////////////////////////////////////
/// Identify the architecture type
////////////////////////////////////////////////////////////
#if defined(__x86_64__) || defined(_M_X64) || defined(__powerpc64__) || defined(__alpha__) || defined(__ia64__) || defined(__s390__) || defined(__s390x__)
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
#else
#	define ENDIAN_TYPE ENDIAN_LITTLE
#endif

#endif // PLATFORM_H