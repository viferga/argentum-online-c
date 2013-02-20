#include <Graphics/Color.h>
#include <Math/Geometry/Vector.h>

#define BATCH_RENDER_DEFAULT_VERTICES	1024



/*

struct VertexCache * BatchRenderCreate(uint32 Size)
{
	struct VertexCache * Cache = (struct VertexCache*)(Allocate(sizeof(struct VertexCache)));

	if (!Cache)
		return NULL;

	Cache->List = (struct VertexInfo*)(Allocate(sizeof(struct VertexInfo) * Size));

	if (!Cache->List)
	{
		Delete(Cache);
		return NULL;
	}

	Cache->Size = Size;
	Cache->Atlas = NULL;

	BatchRenderReset(Cache);

	return Cache;
}

void BatchRenderReset(struct VertexCache * Cache, bool ResetMemory)
{
	if (Cache)
	{
		// Clear the list
		if (Cache->List && ResetMemory)
		{
			memset(Cache->List, 0, sizeof(struct VertexInfo) * Cache->Size);
		}

		// Reset the size
		Cache->Count = 0;
	}
}

struct BatchRenderDestroy(struct VertexCache * Cache)
{
	if (Cache)
	{
		BatchRenderReset(Cache);
		Delete(Cache);
	}
}

void BatchRenderSetTexture(struct VertexCache * Cache, struct Texture * TexData)
{
	if (Cache && TexData)
	{
		if (Cache->Atlas && TexData->Id != Cache->Atlas->Id)
		{
			BatchRenderFlush(Cache);
		}

		Cache->Atlas = TexData;
	}
}

void BatchRenderAddVertex(struct VertexCache * Cache, struct Vector2f * Vertor, union CoordType * Coord, struct Color4ub * Color)
{
	if (Cache->Count < Cache->Size)
	{
		Vector2fCopy(&Cache->List[Cache->Count].Vector, Vector);
		CoordCopy(&Cache->List[Cache->Count].Coord, Coord);
		Color4ubCopy(&Cache->List[Cache->Count].Color, Color);

		Cache->Count++;
	}
}

void BatchRenderFlush(struct VertexCache * Cache)
{
	if (!Cache || Cache->Count == 0)
		return;





	// Bind texture atlas

	// Render vertices

	BatchRenderReset(Cache, false);
}

*/