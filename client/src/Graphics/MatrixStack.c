////////////////////////////////////////////////////////////
// Headers
////////////////////////////////////////////////////////////
#include <Graphics/MatrixStack.h>
#include <System/Memory/General.h>

////////////////////////////////////////////////////////////
// Methods
////////////////////////////////////////////////////////////
/*
struct MatrixStack * StackCreate(uint32 Depth)
{
	struct MatrixStack * Stack = Allocate(sizeof(struct MatrixStack));

	if (!Stack)
		return NULL;

	Stack->Depth	= Depth;
	Stack->Pointer	= 0;
	Stack->Data		= Allocate(sizeof(struct Matrix4f) * Depth);
	Stack->Error	= MATRIX_STACK_ERROR_OK;

	if (!Stack->Data)
	{
		Deallocate(Stack);
		return NULL;
	}

	Matrix4fIdentity(&Stack->Data[0]);

	return Stack;
}

void StackDestroy(struct MatrixStack * Stack)
{
	if (Stack)
	{
		if (Stack->Data)
		{
			Deallocate(Stack->Data);
		}

		Deallocate(Stack);
	}
}

void StackLoadIdentity(struct MatrixStack * Stack)
{
	Matrix4fIdentity(&Stack->Data[Stack->Pointer]);
}

void StackLoadMatrix(struct MatrixStack * Stack, struct Matrix4f * Matrix)
{
	Matrix4fCopy(&Stack->Data[Stack->Pointer], Matrix);
}

void StackLoadTransform(struct MatrixStack * Stack, struct TransformType * Transform)
{
	struct Matrix4f Matrix;
	TransformGetMatrix(Transform, &Matrix);
	StackLoadMatrix(Stack, &Matrix);
}

void StackMultMatrix(struct MatrixStack * Stack, struct Matrix4f * Matrix)
{
	struct Matrix4f Temp;
	Matrix4fCopy(&Temp, &Stack->Data[Stack->Pointer]);
	Matrix4fMultiply(&Stack->Data[Stack->Pointer], &Temp, Matrix);
}

void StackMultTransform(struct MatrixStack * Stack, struct TransformType * Transform)
{
	struct Matrix4f Matrix;
	TransformGetMatrix(Transform, &Matrix);
	StackMultMatrix(Stack, &Matrix);
}

void StackPush(struct MatrixStack * Stack)
{
	if (Stack->Pointer < (Stack->Depth - 1))
	{
		Stack->Pointer++;
		Matrix4fCopy(&Stack->Data[Stack->Pointer], &Stack->Data[Stack->Pointer - 1]);
	}
	else
	{
		Stack->Error = MATRIX_STACK_ERROR_OVERFLOW;
	}
}

void StackPop(struct MatrixStack * Stack)
{
	if (Stack->Pointer > 0)
	{
		Stack->Pointer--;
	}
	else
	{
		Stack->Error = MATRIX_STACK_ERROR_UNDERFLOW;
	}
}

void StackScale(struct MatrixStack * Stack, float x, float y, float z)
{
	struct Matrix4f Temp, Scale;
	Matrix4fScale(&Scale, x, y, z);
	Matrix4fCopy(&Temp, &Stack->Data[Stack->Pointer]);
	Matrix4fMultiply(&Stack->Data[Stack->Pointer], &Temp, &Scale);
}

void StackTranslate(struct MatrixStack * Stack, float x, float y, float z)
{
	struct Matrix4f Temp, Translation;
	Matrix4fTranslation(&Translation, x, y, z);
	Matrix4fCopy(&Temp, &Stack->Data[Stack->Pointer]);
	Matrix4fMultiply(&Stack->Data[Stack->Pointer], &Temp, &Translation);
}

void StackRotate(struct MatrixStack * Stack, float Angle, float x, float y, float z)
{
	struct Matrix4f Temp, Rotate;
	Matrix4fRotation(&Rotate, degtorad(Angle), x, y, z);
	Matrix4fCopy(&Temp, &Stack->Data[Stack->Pointer]);
	Matrix4fMultiply(&Stack->Data[Stack->Pointer], &Temp, &Rotate);
}

void StackScale3f(struct MatrixStack * Stack, struct Vector3f * Vector)
{
	struct Matrix4f Temp, Scale;
	Matrix4fScale3f(&Scale, Vector);
	Matrix4fCopy(&Temp, &Stack->Data[Stack->Pointer]);
	Matrix4fMultiply(&Stack->Data[Stack->Pointer], &Temp, &Scale);
}

void StackTranslate3f(struct MatrixStack * Stack, struct Vector3f * Vector)
{
	struct Matrix4f Temp, Translation;
	Matrix4fIdentity(&Translation);
	Vector3fCopy((struct Vector3f*)&Translation.m[3][0], Vector);
	Matrix4fCopy(&Temp, &Stack->Data[Stack->Pointer]);
	Matrix4fMultiply(&Stack->Data[Stack->Pointer], &Temp, &Translation);
}

void StackRotate3f(struct MatrixStack * Stack, float Angle, struct Vector3f * Vector)
{
	struct Matrix4f Temp, Rotate;
	Matrix4fRotation(&Rotate, degtorad(Angle), Vector->x, Vector->y, Vector->z);
	Matrix4fCopy(&Temp, &Stack->Data[Stack->Pointer]);
	Matrix4fMultiply(&Stack->Data[Stack->Pointer], &Temp, &Rotate);
}

void StackPushMatrix(struct MatrixStack * Stack, struct Matrix4f * Matrix)
{
	if (Stack->Pointer < Stack->Depth)
	{
		Stack->Pointer++;
		Matrix4fCopy(&Stack->Data[Stack->Pointer], Matrix);
	}
	else
	{
		Stack->Error = MATRIX_STACK_ERROR_OVERFLOW;
	}
}

void StackPushTransform(struct MatrixStack * Stack, struct TransformType * Transform)
{
	struct Matrix4f Matrix;
	TransformGetMatrix(Transform, &Matrix);
	StackPushMatrix(Stack, &Matrix);	
}

struct Matrix4f * StackGetMatrix(struct MatrixStack * Stack)
{
	return &Stack->Data[Stack->Pointer];
}

void StackCopyMatrix(struct MatrixStack * Stack, struct Matrix4f * Matrix)
{
	Matrix4fCopy(Matrix, &Stack->Data[Stack->Pointer]);
}

uint32 StackGetError(struct MatrixStack * Stack)
{
	uint32 Error = Stack->Error;
	Stack->Error = MATRIX_STACK_ERROR_OK;
	return Error;
}
*/