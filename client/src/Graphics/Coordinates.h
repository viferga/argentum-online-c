#ifndef GRAPHICS_COORDINATES_H
#define GRAPHICS_COORDINATES_H

////////////////////////////////////////////////////////////
// Member data
////////////////////////////////////////////////////////////
struct Coord2f
{
	union
	{
		struct
		{
			float u, v;
		};

		float uv[2];
	};
};

struct Coord3f
{
	union
	{
		struct
		{
			float u, v, w;
		};

		float uvw[2];
	};
};

////////////////////////////////////////////////////////////
// Methods
////////////////////////////////////////////////////////////

void Coord2fSet(struct Coord2f * Coord, float u, float v);

void Coord2fMult(struct Coord2f * Coord, float Value);

void Coord2fDiv(struct Coord2f * Coord, float Value);

void Coord2fAdd(struct Coord2f * Left, struct Coord2f * Right);

void Coord2fSubEx(struct Coord2f * Dest, struct Coord2f * Left, struct Coord2f * Right);

void Coord3fSet(struct Coord3f * Coord, float u, float v, float w);

void Coord3fMult(struct Coord3f * Coord, float Value);

void Coord3fDiv(struct Coord3f * Coord, float Value);

void Coord3fAdd(struct Coord3f * Left, struct Coord3f * Right);

#endif // GRAPHICS_COORDINATES_H
