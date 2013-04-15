#ifndef SCENE_POINT_H
#define SCENE_POINT_H

////////////////////////////////////////////////////////////
// Headers
////////////////////////////////////////////////////////////
#include <Graphics/Color.h>

#define POINT_SIZE_DEFAULT	12.0f

struct PointType
{
	float			Size;
	struct Color4ub Color;
};

struct PointType * PointCreate(float Size, struct Color4ub * Color);

void PointDestroy(struct PointType * Point);

void PointUpdate(struct PointType * Point, float ElapsedTime);

void PointRender(struct PointType * Point);

#endif // SCENE_POINT_H
