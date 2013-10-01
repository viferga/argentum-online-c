////////////////////////////////////////////////////////////
// Headers
////////////////////////////////////////////////////////////
#include <Graphics/View.h>
#include <Graphics/Device.h>

////////////////////////////////////////////////////////////
// Methods
////////////////////////////////////////////////////////////

// todo: multiple view ports available

void ViewInitialize(struct ViewType * View, struct Color4f * Color, struct BoundingQuad * Quad)
{
	Color4fCopy(&View->Color, Color);
	BoundingQuadCopy(&View->Quad, Quad, true);
}

void ViewClear(struct ViewType * View, uint32 Flags)
{
	// Reset port
	ViewResetPort(View);

	// Clear color
	glClearColor(View->Color.r, View->Color.g, View->Color.b, View->Color.a);

	// Clear screen
	glClear(Flags);
}

void ViewResize(struct ViewType * View, struct BoundingQuad * Quad)
{
	BoundingQuadCopy(&View->Quad, Quad, true);
}

void ViewResetPort(struct ViewType * View)
{
	glViewport((GLint)View->Quad.Bounds[0].x, (GLint)View->Quad.Bounds[0].y,
			   (GLint)View->Quad.Bounds[1].x, (GLint)View->Quad.Bounds[1].y);
}