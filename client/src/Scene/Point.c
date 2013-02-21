#include <Scene/Point.h>
#include <Graphics/Device.h> //todo: remove this
#include <System/Memory/General.h>

struct PointType * PointCreate(float Size, struct Color4ub * Color)
{
	struct PointType * Point = (struct PointType*)(Allocate(sizeof(struct PointType)));

	if (!Point)
		return NULL;

	if (!Color)
	{
		Color4ubSet(&Point->Color, 255, 0, 255, 127);
	}
	else
	{
		Color4ubCopy(&Point->Color, Color);
	}

	Point->Size = Size;

	return Point;
}

void PointDestroy(struct PointType * Point)
{
	Deallocate(Point);
}

void PointUpdate(struct PointType * Point, float ElapsedTime)
{
	// Nothing here
}

void PointRender(struct PointType * Point)
{
	glPointSize(Point->Size);

	glBegin(GL_POINTS);
		glColor4ubv((GLubyte*)&Point->Color);
		glVertex3f(0.0f, 0.0f, 0.0f);
	glEnd();
}
