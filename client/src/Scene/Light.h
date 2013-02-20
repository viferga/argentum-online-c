#ifndef SCENE_LIGHT_H
#define SCENE_LIGHT_H

////////////////////////////////////////////////////////////
// Headers
////////////////////////////////////////////////////////////
#include <Types.h>
// #include <Graphics/Device.h>
#include <Math/Geometry/Vector.h>

////////////////////////////////////////////////////////////
// Definitions
////////////////////////////////////////////////////////////
#define LIGHT_SPOT		0x00
#define LIGHT_POINT		0x01

////////////////////////////////////////////////////////////
// Member data
////////////////////////////////////////////////////////////
struct LightType
{
	uint32 Id;
	uint32 Type;
	uint32 DisplayList;

	struct Vector4f Ambient;
	struct Vector4f Diffuse;
	struct Vector4f Specular;
	struct Vector3f Attenuation; // 0 : constant, 1 : linear, 2 : quadratic
/*
	GLuint FrontShadowFBOId;
	GLuint FrontShadowTextureId;

	GLuint BackShadowFBOId;
	GLuint BackShadowTextureId;
*/
	bool Enabled;
};

#include <Scene/Entity.h>

struct EntityType * LightCreate();


#endif // SCENE_LIGHT_H
