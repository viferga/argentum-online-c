////////////////////////////////////////////////////////////
// Headers
////////////////////////////////////////////////////////////
#include <Graphics/VertexTypes.h>

////////////////////////////////////////////////////////////
// Member Data
////////////////////////////////////////////////////////////
struct VertexAttrib VERTEX_TYPE_ATTRIBS[] =
{
	"vertPoint",		VERTEX_ATTRIB_FLOAT_3,	sizeoffset(struct VertexType, Position),
	"vertNormal",		VERTEX_ATTRIB_FLOAT_3,	sizeoffset(struct VertexType, Normal),
	"vertTexCoord0",	VERTEX_ATTRIB_FLOAT_2,	sizeoffset(struct VertexType, Coord),
	NULL,				0,						-1  
};

struct VertexAttrib VERTEX_TYPE_TA_ATTRIBS[] =
{
	"vertPoint",		VERTEX_ATTRIB_FLOAT_3,	sizeoffset(struct VertexType, Position), 
	"vertNormal",		VERTEX_ATTRIB_FLOAT_3,	sizeoffset(struct VertexType, Normal), 
	"vertTexCoord0",	VERTEX_ATTRIB_FLOAT_3,	sizeoffset(struct VertexType, CoordTA),
	NULL,				0,						-1
};

////////////////////////////////////////////////////////////
// Methods
////////////////////////////////////////////////////////////
void VertexSetPosition(struct VertexType * Vertex, float x, float y, float z)
{
	Vector3fSet(&Vertex->Position, x, y, z);
}

void VertexSetNormal(struct VertexType * Vertex, float x, float y, float z)
{
	Vector3fSet(&Vertex->Normal, x, y, z);
}

void VertexSetTexture(struct VertexType * Vertex, float x, float y)
{
	Coord2fSet(&Vertex->Coord, x, y);
}

void VertexSetTextureA(struct VertexType * Vertex, float x, float y, float z)
{
	Coord3fSet(&Vertex->CoordTA, x, y, z);
}

void VertexAddToBuffer(struct VertexType * Vertex, struct VertexBuffer * Buffer)
{
	VertexBufferAdd(Buffer, Vertex);
}

struct VertexBuffer * VertexCreateBuffer(uint32 Size, bool Dynamic)
{
	return VertexBufferCreate(sizeof(struct Vector3f) * 2 + sizeof(struct Vector2f), VERTEX_TYPE_ATTRIBS, Size, Dynamic);
}

struct VertexBuffer * VertexCreateBufferA(uint32 Size, bool Dynamic)
{
	return VertexBufferCreate(sizeof(struct Vector3f) * 3, VERTEX_TYPE_TA_ATTRIBS, Size, Dynamic);
}

//void VertexLoadShader(char * Name)
//{
//	display->loadShader(Name, VERTEX_ATTRIBS);
//}

//void VertexLoadShaderA(char * Name)
//{
//	display->loadShader(Name, VERTEX_TA_ATTRIBS);
//}
