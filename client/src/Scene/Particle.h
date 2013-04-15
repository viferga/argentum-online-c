#ifndef SCENE_PARTICLE_H
#define SCENE_PARTICLE_H

//#include <Graphics/Color.h>
#include <Math/Geometry/Vector.h>

struct ParticleType
{
	bool			Active;
	float			Life;
	float			Fade;
	struct Vector3f Direction;
	struct Vector3f Gravity;
};

struct ParticleGroup
{
	float			  Radius;
	float			* Dimension;
	struct Vector3f * Position;
	struct Vector3f * Normal;
	//struct Color4ub * Color;
	struct Vector2f * Coords;
	uint32			  Texture;
	uint32			  Count;

	//GLuint			  VertexBuffer[3]; // 0: color, 1: vertices, 2: texture coordinates
};


#endif // SCENE_PARTICLE_H
