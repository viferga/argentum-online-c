#ifndef SCENE_SKY_H
#define SCENE_SKY_H

#include <Graphics/Texture.h>
#include <Math/Geometry/Vector.h>

struct SkyType
{
	struct Texture TextureList[5];
	float Length;
	float Width;
	float Height;
	float Rotation;
};

struct SkyType * SkyCreate();

void SkyDestroy(struct SkyType * Sky);

void SkyRender(struct SkyType * Sky, struct CameraType * Camera);

void SkyUpdate(struct SkyType * Sky, struct CameraType * Camera);

#endif // SCENE_SKY_H