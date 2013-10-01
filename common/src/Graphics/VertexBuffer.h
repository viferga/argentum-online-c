#ifndef GRAPHICS_VERTEXBUFFER_H
#define GRAPHICS_VERTEXBUFFER_H

////////////////////////////////////////////////////////////
// Headers
////////////////////////////////////////////////////////////
#include <Graphics/VertexAttribute.h>

////////////////////////////////////////////////////////////
// Member data
////////////////////////////////////////////////////////////
struct VertexBuffer
{
  uint32				VertexSize;
  struct VertexAttrib *	Attribs;
  uint8 *				Data;
  uint32				Size;
  uint32				Count;
  bool					Dynamic;
};

////////////////////////////////////////////////////////////
// Methods
////////////////////////////////////////////////////////////
struct VertexBuffer * VertexBufferCreate(uint32 VertexSize, struct VertexAttrib * Attribs, uint32 Size, bool Dynamic);

void VertexBufferDestroy(struct VertexBuffer * Buffer);

void VertexBufferAdd(struct VertexBuffer * Buffer, void * Vertex);

uint32 VertexBufferLength(struct VertexBuffer * Buffer);

bool VertexBufferIsAvailable(struct VertexBuffer * Buffer, uint32 Count);

#endif // GRAPHICS_VERTEXBUFFER_H
