////////////////////////////////////////////////////////////
// Headers
////////////////////////////////////////////////////////////
#include <Math/Geometry/Plane.h>
#include <Math/Geometry/Matrix.h>

void PlaneSetSignBits(struct PlaneType * Plane)
{
	float InvLen = 1.0f / Vector3fLength(&Plane->v);

	if (InvLen != 1.0f)
	{
		Vector3fMultiply(&Plane->v, InvLen);
		Plane->d *= InvLen;
	}

	Plane->SignBits = 0;

	if		(fabs(Plane->a) == 1.0f)	Plane->SignBits  = 1 << 0;
	else if (fabs(Plane->b) == 1.0f)	Plane->SignBits  = 1 << 1;
	else if (fabs(Plane->c) == 1.0f)	Plane->SignBits  = 1 << 2;
	if		(Plane->a < 0.0f)			Plane->SignBits |= 1 << 3;
	if		(Plane->b < 0.0f)			Plane->SignBits |= 1 << 4;
	if		(Plane->c < 0.0f)			Plane->SignBits |= 1 << 5;
}

bool PlaneCheckPoint(struct PlaneType * Plane, struct Vector3f * Point)
{
	float PlaneEqVal = Plane->d;

	if (Plane->SignBits & 7)
	{
		uint32 i;

		for (i = 0; i < 3; i++)
		{
			if (Plane->SignBits & (1 << i))
			{
				PlaneEqVal += (Plane->SignBits & (8 << i)) ? -Point->v[i] : Point->v[i];
				break;
			}
		}
	}
	else
	{
		PlaneEqVal += Vector3fDot(&Plane->v, Point);
	}

	return (PlaneEqVal < 0.0f);
}

void PlaneTranslate(struct PlaneType * Plane, struct Vector3f * Vector)
{
	Plane->d -= Vector3fDot(&Plane->v, Vector);
}
float PlaneNormalizeEx(struct PlaneType * Dest, struct PlaneType * Src)
{
	float Normal = PlaneGetNormal(Src);

	if (Normal)
	{
		Dest->a = Src->a / Normal;
		Dest->b = Src->b / Normal;
		Dest->c = Src->c / Normal;
		Dest->d = Src->d / Normal;
	}
	else
	{
		Dest->a = Dest->b = Dest->c = Dest->d = 0.0f;
	}

	return Normal;
}

float PlaneNormalize(struct PlaneType * Plane)
{
	float Normal = PlaneGetNormal(Plane);

	if (Normal)
	{
		Plane->a /= Normal;
		Plane->b /= Normal;
		Plane->c /= Normal;
		Plane->d /= Normal;
	}
	else
	{
		Plane->a = Plane->b = Plane->c = Plane->d = 0.0f;
	}

	return Normal;
}

float PlaneGetNormal(struct PlaneType * Plane)
{
	return (float)sqrt(Plane->a * Plane->a + Plane->b * Plane->b + Plane->c * Plane->c);
}

float PlaneDotCoord(struct PlaneType * Plane, struct Vector3f * Vector)
{
	if (!Plane || !Vector)
		return 0.0f;

	return Plane->a * Vector->x + Plane->b * Vector->y + Plane->c * Vector->z + Plane->d;
}
