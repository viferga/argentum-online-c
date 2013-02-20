#ifndef GRAPHICS_VERTEXATTRIBUTE_H
#define GRAPHICS_VERTEXATTRIBUTE_H

////////////////////////////////////////////////////////////
// Headers
////////////////////////////////////////////////////////////
#include <Types.h>

////////////////////////////////////////////////////////////
// Definitions
////////////////////////////////////////////////////////////
#define VERTEX_ATTRIB_UINT8_1	0x00
#define VERTEX_ATTRIB_UINT8_2	0x01
#define VERTEX_ATTRIB_UINT8_3	0x02
#define VERTEX_ATTRIB_UINT8_4	0x03
#define VERTEX_ATTRIB_UINT32_1	0x04
#define VERTEX_ATTRIB_UINT32_2	0x05
#define VERTEX_ATTRIB_FLOAT_1	0x06
#define VERTEX_ATTRIB_FLOAT_2	0x07
#define VERTEX_ATTRIB_FLOAT_3	0x08
#define VERTEX_ATTRIB_FLOAT_4	0x09

////////////////////////////////////////////////////////////
// Member data
////////////////////////////////////////////////////////////
struct VertexAttrib
{
	char*	Name;
	uint32	Type;
	uint32	Offset;
};

#endif // GRAPHICS_VERTEXATTRIBUTE_H