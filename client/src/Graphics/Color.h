#ifndef GRAPHICS_COLOR_H
#define GRAPHICS_COLOR_H

////////////////////////////////////////////////////////////
// Headers
////////////////////////////////////////////////////////////
#include <Types.h>

////////////////////////////////////////////////////////////
/// Color is an utility for manipulating
/// 32-bits RGBA colors
////////////////////////////////////////////////////////////
struct Color4ub
{
	union
	{
		struct
		{
			uint8 r; ///< Red component
			uint8 g; ///< Green component
			uint8 b; ///< Blue component
			uint8 a; ///< Alpha (transparency) component
		};

		uint8 rgba[4];
	};
};

struct Color4f
{
	union
	{
		struct
		{
			float r;
			float g;
			float b;
			float a;
		};

		float rgba[4];
	};
};

void Color4ubCopy(struct Color4ub * Dest, struct Color4ub * Source);

void Color4ubSet(struct Color4ub * Color, uint8 r, uint8 g, uint8 b, uint8 a);

uint32 Color4ubPack(struct Color4ub * Color);

uint32 Color4fPack(struct Color4f * Color);

#endif // GRAPHICS_COLOR_H
