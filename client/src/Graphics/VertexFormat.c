////////////////////////////////////////////////////////////
// Headers
////////////////////////////////////////////////////////////
#include <Graphics/VertexFormat.h>

////////////////////////////////////////////////////////////
// Methods
////////////////////////////////////////////////////////////

bool VertexFormatXYZ(uint32 Format)
{
	return (Format & VERTEX_FORMAT_XYZ);
}

bool VertexFormatTexCoords(uint32 Format)
{
	return (Format & VERTEX_FORMAT_TEXCOORDS);
}

bool VertexFormatDiffuse(uint32 Format)
{
	return (Format & VERTEX_FORMAT_DIFFUSE);
}

bool VertexFormatSpecular(uint32 Format)
{
	return (Format & VERTEX_FORMAT_SPECULAR);
}

bool VertexFormatNormal(uint32 Format)
{
	return (Format & VERTEX_FORMAT_NORMAL);
}