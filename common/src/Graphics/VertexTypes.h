#ifndef GRAPHICS_VERTEXTYPES_H
#define GRAPHICS_VERTEXTYPES_H

////////////////////////////////////////////////////////////
// Headers
////////////////////////////////////////////////////////////
#include <Math/Geometry/Vector.h>
#include <Graphics/Coordinates.h>
#include <Graphics/VertexAttribute.h>
#include <Graphics/VertexBuffer.h>

////////////////////////////////////////////////////////////
// Member data
////////////////////////////////////////////////////////////
struct VertexType
{
	struct Vector3f Position;
	struct Vector3f Normal;

	union
	{
		struct Coord2f Coord;
		struct Coord3f CoordTA; // Texture Array Component
	};
};

////////////////////////////////////////////////////////////
// Methods
////////////////////////////////////////////////////////////
void VertexSetPosition(struct VertexType * Vertex, float x, float y, float z);

void VertexSetNormal(struct VertexType * Vertex, float x, float y, float z);

void VertexSetTexture(struct VertexType * Vertex, float x, float y);

void VertexSetTextureA(struct VertexType * Vertex, float x, float y, float z);

void VertexAddToBuffer(struct VertexType * Vertex, struct VertexBuffer * Buffer);

struct VertexBuffer * VertexCreateBuffer(uint32 Size, bool Dynamic);

struct VertexBuffer * VertexCreateBufferA(uint32 Size, bool Dynamic);

#endif // GRAPHICS_VERTEXTYPES_H