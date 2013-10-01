////////////////////////////////////////////////////////////
// Headers
////////////////////////////////////////////////////////////
#include <Graphics/VertexBuffer.h>
#include <System/Memory/General.h>

////////////////////////////////////////////////////////////
// Methods
////////////////////////////////////////////////////////////

struct VertexBuffer * VertexBufferCreate(uint32 VertexSize, struct VertexAttrib * Attribs, uint32 Size, bool Dynamic)
{
	struct VertexBuffer * Buffer = (struct VertexBuffer*)Allocate(sizeof(struct VertexBuffer));

	if (Buffer)
	{
		Buffer->VertexSize	= VertexSize;
		Buffer->Attribs		= Attribs;
		Buffer->Size		= Size;
		Buffer->Count		= 0;
		Buffer->Data		= (uint8*)Allocate(Buffer->Size * Buffer->VertexSize);
		Buffer->Dynamic		= Dynamic;
	}

	return Buffer;
}

void VertexBufferDestroy(struct VertexBuffer * Buffer)
{
	if (Buffer)
	{
		if (Buffer->Data)
		{
			Deallocate(Buffer->Data);
		}

		Deallocate(Buffer);
	}
}

void VertexBufferAdd(struct VertexBuffer * Buffer, void * Vertex)
{
	if (VertexBufferIsAvailable(Buffer, 1))
	{
		memcpy(Buffer->Data + Buffer->VertexSize * Buffer->Count, Vertex, Buffer->VertexSize);
		++Buffer->Count;
	}
}

uint32 VertexBufferLength(struct VertexBuffer * Buffer)
{
	return Buffer->Count;
}

bool VertexBufferIsAvailable(struct VertexBuffer * Buffer, uint32 Count)
{
	return ((Buffer->Count + Count) <= Buffer->Size);
}
