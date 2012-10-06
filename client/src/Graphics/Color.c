#include <Graphics/Color.h>

void Color4ubCopy(struct Color4ub * Dest, struct Color4ub * Source)
{
	if (Dest && Source)
	{
		Dest->a = Source->a;
		Dest->r = Source->r;
		Dest->g = Source->g;
		Dest->b = Source->b;
	}
}

void Color4ubSet(struct Color4ub * Color, uint8 r, uint8 g, uint8 b, uint8 a)
{
	if (Color)
	{
		Color->a = a;
		Color->r = r;
		Color->g = g;
		Color->b = b;
	}
}

uint32 Color4ubPack(struct Color4ub * Color)
{
	return (Color->a << 24) | (Color->b << 16) | (Color->g << 8) | (Color->r << 0);
}

uint32 Color4fPack(struct Color4f * Color)
{
	return ((uint8)(Color->a * 255.0f) << 24) |
		   ((uint8)(Color->b * 255.0f) << 16) |
		   ((uint8)(Color->g * 255.0f) << 8)  |
		   ((uint8)(Color->r * 255.0f) << 0);
}