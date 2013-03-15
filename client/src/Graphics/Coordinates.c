////////////////////////////////////////////////////////////
// Headers
////////////////////////////////////////////////////////////
#include <Graphics/Coordinates.h>

void Coord2fSet(struct Coord2f * Coord, float u, float v)
{
	Coord->u = u;
	Coord->v = v;
}

void Coord2fMult(struct Coord2f * Coord, float Value)
{
	Coord->u *= Value;
	Coord->v *= Value;
}

void Coord2fDiv(struct Coord2f * Coord, float Value)
{
	Coord->u /= Value;
	Coord->v /= Value;
}

void Coord2fAdd(struct Coord2f * Left, struct Coord2f * Right)
{
	Left->u += Right->u;
	Left->v += Right->v;
}

void Coord2fSubEx(struct Coord2f * Dest, struct Coord2f * Left, struct Coord2f * Right)
{
	Dest->u = Left->u - Right->u;
	Dest->v = Left->u - Right->v;
}

void Coord3fSet(struct Coord3f * Coord, float u, float v, float w)
{
	Coord->u = u;
	Coord->v = v;
	Coord->w = w;
}