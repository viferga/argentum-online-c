#ifndef CONFIG_H
#define CONFIG_H

////////////////////////////////////////////////////////////
// Headers
////////////////////////////////////////////////////////////
#include <Types.h>

////////////////////////////////////////////////////////////
// Project definitions
////////////////////////////////////////////////////////////
#define APPLICATION_NAME			"Argentum Online C Client"
#define APPLICATION_VERSION			"0.1.0"
#define APPLICATION_MAJOR_VERSION	0x00
#define APPLICATION_MINOR_VERSION	0x01
#define APPLICATION_MICRO_VERSION 	0x0B
#define APPLICATION_VERSION_HEX		((APPLICATION_MAJOR_VERSION << 16) | \
									(APPLICATION_MINOR_VERSION << 8) | \
									(APPLICATION_MICRO_VERSION))

#endif // CONFIG_H
