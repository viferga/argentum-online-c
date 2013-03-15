#ifndef GRAPHICS_VERTEXFORMAT_H
#define GRAPHICS_VERTEXFORMAT_H

////////////////////////////////////////////////////////////
// Headers
////////////////////////////////////////////////////////////
#include <Types.h>

////////////////////////////////////////////////////////////
// Definitions
////////////////////////////////////////////////////////////
#define VERTEX_FORMAT_XYZ				0x01 << 0x00
#define VERTEX_FORMAT_TEXCOORDS			0x01 << 0x01
#define VERTEX_FORMAT_DIFFUSE			0x01 << 0x02
#define VERTEX_FORMAT_SPECULAR			0x01 << 0x03
#define VERTEX_FORMAT_NORMAL			0x01 << 0x04

////////////////////////////////////////////////////////////
// Methods
////////////////////////////////////////////////////////////

bool VertexFormatXYZ(uint32 Format);

bool VertexFormatTexCoords(uint32 Format);

bool VertexFormatDiffuse(uint32 Format);

bool VertexFormatSpecular(uint32 Format);

bool VertexFormatNormal(uint32 Format);

#endif // GRAPHICS_VERTEXFORMAT_H
