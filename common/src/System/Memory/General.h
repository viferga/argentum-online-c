#ifndef SYSTEM_MEMORY_GENERAL_H
#define SYSTEM_MEMORY_GENERAL_H

////////////////////////////////////////////////////////////
// Headers
////////////////////////////////////////////////////////////
#include <Types.h>

////////////////////////////////////////////////////////////
// Definitions
////////////////////////////////////////////////////////////
#define	MEMORY_SYSTEM_DEFAULT	0x00	//< By default
#define MEMORY_SYSTEM_CUSTOM	0x01	//< Memory Pool

#ifndef	MEMORY_SYSTEM_TYPE
#	define MEMORY_SYSTEM_TYPE	MEMORY_SYSTEM_DEFAULT
#endif

////////////////////////////////////////////////////////////
// Definitions
////////////////////////////////////////////////////////////
#if MEMORY_SYSTEM_TYPE == MEMORY_SYSTEM_DEFAULT
#	include <stdlib.h>
#	ifndef Allocate
#		define Allocate malloc
#	endif
#	ifndef Reallocate
#		define Reallocate realloc
#	endif
#	ifndef Deallocate
#		define Deallocate(ptr) { if (ptr) { free((void*)ptr); (ptr) = NULL; } }
#	endif
#elif MEMORY_SYSTEM_TYPE == MEMORY_SYSTEM_CUSTOM
#	include <System/Memory/Pool.h>
#else
#	error Invalid memory system
#endif

#endif // SYSTEM_MEMORY_GENERAL_H
