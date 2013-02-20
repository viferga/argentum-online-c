#ifndef GRAPHICS_MATRIXSTACK_H
#define GRAPHICS_MATRIXSTACK_H

////////////////////////////////////////////////////////////
// Headers
////////////////////////////////////////////////////////////
#include <Math/Geometry/Matrix.h>

////////////////////////////////////////////////////////////
// Definitions
////////////////////////////////////////////////////////////
#define MATRIX_STACK_DEFAULT_SIZE		64
#define MATRIX_STACK_ERROR_OK			0x00
#define MATRIX_STACK_ERROR_OVERFLOW		0x01
#define MATRIX_STACK_ERROR_UNDERFLOW	0x02

////////////////////////////////////////////////////////////
// Member data
////////////////////////////////////////////////////////////
struct MatrixStack
{
	struct Matrix4f *	Data;
	uint32				Depth;
	uint32				Pointer;
	uint32				Error;
};

////////////////////////////////////////////////////////////
// Methods
////////////////////////////////////////////////////////////

struct MatrixStack * StackCreate(uint32 Depth);

void StackDestroy(struct MatrixStack * Stack);

void StackLoadIdentity(struct MatrixStack * Stack);

void StackLoadMatrix(struct MatrixStack * Stack, struct Matrix4f * Matrix);

void StackLoadTransform(struct MatrixStack * Stack, struct TransformType * Transform);

void StackMultMatrix(struct MatrixStack * Stack, struct Matrix4f * Matrix);

void StackMultTransform(struct MatrixStack * Stack, struct TransformType * Transform);

void StackPush(struct MatrixStack * Stack);

void StackPop(struct MatrixStack * Stack);

void StackScale(struct MatrixStack * Stack, float x, float y, float z);

void StackTranslate(struct MatrixStack * Stack, float x, float y, float z);

void StackRotate(struct MatrixStack * Stack, float Angle, float x, float y, float z);

void StackScale3f(struct MatrixStack * Stack, struct Vector3f * Vector);

void StackTranslate3f(struct MatrixStack * Stack, struct Vector3f * Vector);

void StackRotate3f(struct MatrixStack * Stack, float Angle, struct Vector3f * Vector);

void StackPushMatrix(struct MatrixStack * Stack, struct Matrix4f * Matrix);

void StackPushTransform(struct MatrixStack * Stack, struct TransformType * Transform);

struct Matrix4f * StackGetMatrix(struct MatrixStack * Stack);

void StackCopyMatrix(struct MatrixStack * Stack, struct Matrix4f * Matrix);

uint32 StackGetError(struct MatrixStack * Stack);

#endif // GRAPHICS_MATRIXSTACK_H
