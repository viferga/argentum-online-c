#ifndef GRAPHICS_INDEXBUFFER_H
#define GRAPHICS_INDEXBUFFER_H

////////////////////////////////////////////////////////////
// Headers
////////////////////////////////////////////////////////////
#include <Types.h>

////////////////////////////////////////////////////////////
// Member data
////////////////////////////////////////////////////////////
struct IndexBuffer
{
	void *		Data;
	union
	{
		uint16 * Data16;
		uint32 * Data32;
	};
	uint32		Size;
	uint32		Count;
	bool		Dynamic;
	uint32		IndexSize;
};

////////////////////////////////////////////////////////////
// Methods
////////////////////////////////////////////////////////////
struct IndexBuffer * IndexBufferCreate(uint32 Size, bool Dynamic, uint32 IndexSize);

void IndexBufferDestroy(struct IndexBuffer * Buffer);

void IndexBufferReset(struct IndexBuffer * Buffer);

void IndexBufferAdd(struct IndexBuffer * Buffer, uint32 Index);

void IndexBufferAddTriangle(struct IndexBuffer * Buffer, uint32 VertexBase);

void IndexBufferAddQuad(struct IndexBuffer * Buffer, uint32 VertexBase);

void IndexBufferAddGrid(struct IndexBuffer * Buffer, uint32 VertexBase, uint32 Length, uint32 Rows, uint32 Cols, bool Outward);

uint32 IndexBufferLength(struct IndexBuffer * Buffer);

uint32 IndexBufferSizeI(struct IndexBuffer * Buffer);

bool IndexBufferIsAvailable(struct IndexBuffer * Buffer, uint32 Count);

#endif // GRAPHICS_INDEXBUFFER_H
