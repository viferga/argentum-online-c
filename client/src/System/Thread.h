#ifndef SYSTEM_THREAD_H
#define SYSTEM_THREAD_H

////////////////////////////////////////////////////////////
// Headers
////////////////////////////////////////////////////////////
#include <Types.h>

#if PLATFORM_TYPE == PLATFORM_WINDOWS

    #include <windows.h>

#elif PLATFORM_TYPE == PLATFORM_LINUX || PLATFORM_TYPE == PLATFORM_MACOS || PLATFORM_TYPE == PLATFORM_FREEBSD

    #include <pthread.h>

#endif

////////////////////////////////////////////////////////////
// Member data
////////////////////////////////////////////////////////////

typedef void (*FuncType)(void *);

#if PLATFORM_TYPE == PLATFORM_WINDOWS

	typedef struct {
		HANDLE		Handle;		///< Win32 thread handle
		FuncType	Function;	///< Function to call as the thread entry point
		void *		Data;		///< Data to pass to the thread function
	} Thread;

#elif PLATFORM_TYPE == PLATFORM_LINUX || PLATFORM_TYPE == PLATFORM_MACOS || PLATFORM_TYPE == PLATFORM_FREEBSD

	typedef struct {
		pthread_t	pThread;	///< Unix thread instance
		bool		IsActive;	///< Thread state (active or inactive)
		FuncType	Function;	///< Function to call as the thread entry point
		void *		Data;		///< Data to pass to the thread function
	} Thread;

#endif

////////////////////////////////////////////////////////////
/// Create and run the thread
///
////////////////////////////////////////////////////////////
void ThreadLaunch(Thread * ThreadEx, FuncType Function, void * UserData);

////////////////////////////////////////////////////////////
/// Wait until the thread finishes
///
////////////////////////////////////////////////////////////
void ThreadWait(Thread * ThreadEx);

////////////////////////////////////////////////////////////
/// Terminate the thread
/// Terminating a thread with this function is not safe,
/// you should rather try to make the thread function
/// terminate by itself
///
////////////////////////////////////////////////////////////
void ThreadTerminate(Thread * ThreadEx);

#endif // SYSTEM_THREAD_H
