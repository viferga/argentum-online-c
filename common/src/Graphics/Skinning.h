/////////////////////////////////////////////////////////////////////////////
//  Argentum Online C by Parra Studios
//
//  A cross-platform mmorpg which keeps the original essence of
//  Argentum Online created by Pablo Ignacio Marquez (Gulfas Morgolock),
//  as combats, magics, guilds, although it has new implementations such as
//  3D graphics engine, new gameplay, and a better performance, among others.
//
//  Copyright (C) 2009-2015 Vicente Ferrer Garcia (Parra) - vic798@gmail.com
//
//  This program is free software: you can redistribute it and/or modify
//  it under the terms of the GNU Affero General Public License as
//  published by the Free Software Foundation, either version 3 of the
//  License, or (at your option) any later version.
//
//  This program is distributed in the hope that it will be useful,
//  but WITHOUT ANY WARRANTY; without even the implied warranty of
//  MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
//  GNU Affero General Public License for more details.
//
//  You should have received a copy of the GNU Affero General Public License
//  along with this program.  If not, see <http://www.gnu.org/licenses/> or
//  <http://www.affero.org/oagpl.html>.
/////////////////////////////////////////////////////////////////////////////

#ifndef GRAPHICS_SKINNING_H
#define	GRAPHICS_SKINNING_H

////////////////////////////////////////////////////////////
// Headers
////////////////////////////////////////////////////////////
#include <Math/Geometry/Vector.h>
#include <Graphics/Device.h>
#include <Graphics/ShaderProgram.h>

////////////////////////////////////////////////////////////
// Definitions
////////////////////////////////////////////////////////////
#define SKINNING_LIGHT_POINT_MAX		2
#define SKINNING_LIGHT_SPOT_MAX			2
#define SKINNING_BONES_MAX				100

////////////////////////////////////////////////////////////
// Member data
////////////////////////////////////////////////////////////
struct LightBase
{
    struct Vector3f Color;
    float AmbientIntensity;
    float DiffuseIntensity;
};

struct LightDirectional
{
	struct LightBase Base;
	struct Vector3f Direction;
};

struct LightPoint
{
	struct LightBase Base;
	struct Vector3f Position;

    struct
    {
        float Constant;
        float Linear;
        float Exp;
    } Attenuation;
};

struct LightSpot
{
	struct LightPoint Point;
	struct Vector3f Direction;
    float Cutoff;
};

struct SkinningTechniqueType
{
	GLuint WVPLocation;
	GLuint WorldMatrixLocation;
	GLuint ColorTextureLocation;
	GLuint EyeWorldPosLocation;
	GLuint MatSpecularIntensityLocation;
	GLuint MatSpecularPowerLocation;
	GLuint LightsPointSizeLocation;
	GLuint LightsSpotSizeLocation;

	struct
	{
		GLuint Color;
		GLuint AmbientIntensity;
		GLuint DiffuseIntensity;
		GLuint Direction;
	} LightDirectionalLocation;

	struct {
		GLuint Color;
		GLuint AmbientIntensity;
		GLuint DiffuseIntensity;
		GLuint Position;

		struct
		{
			GLuint Constant;
			GLuint Linear;
			GLuint Exp;
		} Attenuation;
	} LightPointLocations[SKINNING_LIGHT_POINT_MAX];

	struct
	{
		GLuint Color;
		GLuint AmbientIntensity;
		GLuint DiffuseIntensity;
		GLuint Position;
		GLuint Direction;
		GLuint Cutoff;

		struct
		{
			GLuint Constant;
			GLuint Linear;
			GLuint Exp;
		} Atten;
	} LightSpotLocations[SKINNING_LIGHT_SPOT_MAX];

	GLuint BoneLocations[SKINNING_BONES_MAX];

	struct ShaderProgramType Technique;
};

////////////////////////////////////////////////////////////
// Methods
////////////////////////////////////////////////////////////

void LightBaseInitialize(struct LightBase * Light);

void LightDirectionalInitialize(struct LightDirectional * Light);

void LightPointInitialize(struct LightPoint * Light);

void LightSpotInitialize(struct LightSpot * Light);

bool SkinningInitialize(struct SkinningTechniqueType * Skinning);

void SkinningSetWVP(struct SkinningTechniqueType * Skinning, struct Matrix4f * WVP);

void SkinningSetWorldMatrix(struct SkinningTechniqueType * Skinning, struct Matrix4f * World);

void SkinningSetColorTextureUnit(struct SkinningTechniqueType * Skinning, uinteger TextureUnit);

void SkinningSetDirectionalLight(struct SkinningTechniqueType * Skinning, struct LightDirectional * Light);

void SkinningSetPointLights(struct SkinningTechniqueType * Skinning, struct LightPoint * Lights, uinteger Size);

void SkinningSetSpotLights(struct SkinningTechniqueType * Skinning, struct LightSpot * Lights, uinteger Size);

void SkinningSetEyeWorldPos(struct SkinningTechniqueType * Skinning, struct Vector3f * EyeWorldPos);

void SkinningSetMatSpecularIntensity(struct SkinningTechniqueType * Skinning, float Intensity);

void SkinningSetMatSpecularPower(struct SkinningTechniqueType * Skinning, float Power);

void SkinningSetBoneTransform(struct SkinningTechniqueType * Skinning, uinteger Index, struct Matrix4f * Transform);

void SkinningDestroy(struct SkinningTechniqueType * Skinning);

#endif // GRAPHICS_SKINNING_H
