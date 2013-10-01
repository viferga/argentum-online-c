#ifndef DEBUG_H
#define DEBUG_H

////////////////////////////////////////////////////////////
/// Define a portable debug macro
////////////////////////////////////////////////////////////
#define DEBUG_MODE		0x00
#define RELEASE_MODE	0x01

#if defined(_DEBUG) || defined(DEBUG) || !defined(NDEBUG) || defined(__DEBUG) || defined(__DEBUG__)
#	define COMPILE_TYPE DEBUG_MODE
#else
#	define COMPILE_TYPE RELEASE_MODE
#endif

////////////////////////////////////////////////////////////
/// Define a custom assert macro
////////////////////////////////////////////////////////////
#ifndef assert
#	if COMPILE_TYPE == DEBUG_MODE
#		define assert_paste(a, b) a##b
		// Compile time assert
#		define cassert_line(predicate, line, file) \
		typedef char assert_paste(assertion_failed_##file##_, line)[2 * !!(predicate) - 1];
#		define cassert_file(predicate, file) assert_line(predicate, __LINE__, file)
#		ifndef cassert
#			ifdef __FILE__
#				define cassert(predicate) cassert_line(predicate, __LINE__, __FILE__)
#			else
#				define cassert(predicate) cassert_line(predicate, __LINE__, __func__)
#			endif
#		endif
		// Run time assert
#		ifndef assert
#			define assert(predicate) // todo
#		endif
#	else
#		ifndef cassert
#			define cassert(predicate)
#		endif
#		ifndef assert
#			define assert(predicate) // todo
#		endif
#	endif
#endif

#endif // DEBUG_H
