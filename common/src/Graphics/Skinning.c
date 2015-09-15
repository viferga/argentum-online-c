/////////////////////////////////////////////////////////////////////////////
//  Argentum Online C by Parra Studios
//
//  A cross-platform mmorpg which keeps the original essence of
//  Argentum Online created by Pablo Ignacio Marquez (Gulfas Morgolock),
//  as combats, magics, guilds, although it has new implementations such as
//  3D graphics engine, new gameplay, and a better performance, among others.
//
//  Copyright (C) 2009-2014 Vicente Ferrer Garcia (Parra) - vic798@gmail.com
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

////////////////////////////////////////////////////////////
// Headers
////////////////////////////////////////////////////////////
#include <Graphics/Skinning.h>

#include <System/IOHelper.h> // todo: remove this

////////////////////////////////////////////////////////////
// Methods
////////////////////////////////////////////////////////////

void LightBaseInitialize(struct LightBase * Light)
{
	if (Light)
	{
		Vector3fSetNull(&Light->Color);
		Light->AmbientIntensity = 0.0f;
		Light->DiffuseIntensity = 0.0f;
	}
}

void LightDirectionalInitialize(struct LightDirectional * Light)
{
	if (Light)
	{
		LightBaseInitialize(&Light->Base);
		Vector3fSetNull(&Light->Direction);
	}
}

void LightPointInitialize(struct LightPoint * Light)
{
	if (Light)
	{
		LightBaseInitialize(&Light->Base);
		Vector3fSetNull(&Light->Position);
		Light->Attenuation.Constant = 1.0f;
		Light->Attenuation.Linear = 0.0f;
		Light->Attenuation.Exp = 0.0f;
	}
}

void LightSpotInitialize(struct LightSpot * Light)
{
	if (Light)
	{
		LightPointInitialize(&Light->Point);
		Vector3fSetNull(&Light->Direction);
		Light->Cutoff = 0.0f;
	}
}

bool SkinningGetLocations(struct SkinningTechniqueType * Skinning)
{
	if (Skinning)
	{
		uinteger i;

		// Link shader uniforms
		Skinning->WVPLocation = ShaderProgramGetUniformLocation(&Skinning->Technique, "WVP");
		Skinning->WorldMatrixLocation = ShaderProgramGetUniformLocation(&Skinning->Technique, "World");
		Skinning->ColorTextureLocation = ShaderProgramGetUniformLocation(&Skinning->Technique, "ColorMap");
		Skinning->EyeWorldPosLocation = ShaderProgramGetUniformLocation(&Skinning->Technique, "EyeWorldPos");
		Skinning->LightDirectionalLocation.Color = ShaderProgramGetUniformLocation(&Skinning->Technique, "DirectLight.Base.Color");
		Skinning->LightDirectionalLocation.AmbientIntensity = ShaderProgramGetUniformLocation(&Skinning->Technique, "DirectLight.Base.AmbientIntensity");
		Skinning->LightDirectionalLocation.Direction = ShaderProgramGetUniformLocation(&Skinning->Technique, "DirectLight.Direction");
		Skinning->LightDirectionalLocation.DiffuseIntensity = ShaderProgramGetUniformLocation(&Skinning->Technique, "DirectLight.Base.DiffuseIntensity");
		Skinning->MatSpecularIntensityLocation = ShaderProgramGetUniformLocation(&Skinning->Technique, "MatSpecularIntensity");
		Skinning->MatSpecularPowerLocation = ShaderProgramGetUniformLocation(&Skinning->Technique, "SpecularPower");
		Skinning->LightsPointSizeLocation = ShaderProgramGetUniformLocation(&Skinning->Technique, "PointLightsSize");
		Skinning->LightsSpotSizeLocation = ShaderProgramGetUniformLocation(&Skinning->Technique, "SpotLightsSize");

		// Check if uniform locations are valid
		if (Skinning->WVPLocation == GL_UNIFORM_LOCATION_INVALID ||
			Skinning->WorldMatrixLocation == GL_UNIFORM_LOCATION_INVALID ||
			Skinning->ColorTextureLocation == GL_UNIFORM_LOCATION_INVALID ||
			Skinning->EyeWorldPosLocation == GL_UNIFORM_LOCATION_INVALID ||
			Skinning->LightDirectionalLocation.Color == GL_UNIFORM_LOCATION_INVALID ||
			Skinning->LightDirectionalLocation.AmbientIntensity == GL_UNIFORM_LOCATION_INVALID ||
			Skinning->LightDirectionalLocation.Direction == GL_UNIFORM_LOCATION_INVALID ||
			Skinning->LightDirectionalLocation.DiffuseIntensity == GL_UNIFORM_LOCATION_INVALID ||
			Skinning->MatSpecularIntensityLocation == GL_UNIFORM_LOCATION_INVALID ||
			Skinning->MatSpecularPowerLocation == GL_UNIFORM_LOCATION_INVALID ||
			Skinning->LightsPointSizeLocation == GL_UNIFORM_LOCATION_INVALID ||
			Skinning->LightsSpotSizeLocation == GL_UNIFORM_LOCATION_INVALID)
		{
			return false;
		}

		// Link shader point light uniforms
		for (i = 0; i < SKINNING_LIGHT_POINT_MAX; ++i)
		{
			char UniformName[0x40];

			sprintf(UniformName, "PointLights[%d].Base.Color", i);
			Skinning->LightPointLocations[i].Color = ShaderProgramGetUniformLocation(&Skinning->Technique, UniformName);

			sprintf(UniformName, "PointLights[%d].Base.AmbientIntensity", i);
			Skinning->LightPointLocations[i].AmbientIntensity = ShaderProgramGetUniformLocation(&Skinning->Technique, UniformName);

			sprintf(UniformName, "PointLights[%d].Position", i);
			Skinning->LightPointLocations[i].Position = ShaderProgramGetUniformLocation(&Skinning->Technique, UniformName);

			sprintf(UniformName, "PointLights[%d].Base.DiffuseIntensity", i);
			Skinning->LightPointLocations[i].DiffuseIntensity = ShaderProgramGetUniformLocation(&Skinning->Technique, UniformName);

			sprintf(UniformName, "PointLights[%d].Atten.Constant", i);
			Skinning->LightPointLocations[i].Attenuation.Constant = ShaderProgramGetUniformLocation(&Skinning->Technique, UniformName);

			sprintf(UniformName, "PointLights[%d].Atten.Linear", i);
			Skinning->LightPointLocations[i].Attenuation.Linear = ShaderProgramGetUniformLocation(&Skinning->Technique, UniformName);

			sprintf(UniformName, "PointLights[%d].Atten.Exp", i);
			Skinning->LightPointLocations[i].Attenuation.Exp = ShaderProgramGetUniformLocation(&Skinning->Technique, UniformName);

			if (Skinning->LightPointLocations[i].Color == GL_UNIFORM_LOCATION_INVALID ||
				Skinning->LightPointLocations[i].AmbientIntensity == GL_UNIFORM_LOCATION_INVALID ||
				Skinning->LightPointLocations[i].Position == GL_UNIFORM_LOCATION_INVALID ||
				Skinning->LightPointLocations[i].DiffuseIntensity == GL_UNIFORM_LOCATION_INVALID ||
				Skinning->LightPointLocations[i].Attenuation.Constant == GL_UNIFORM_LOCATION_INVALID ||
				Skinning->LightPointLocations[i].Attenuation.Linear == GL_UNIFORM_LOCATION_INVALID ||
				Skinning->LightPointLocations[i].Attenuation.Exp == GL_UNIFORM_LOCATION_INVALID)
			{
				return false;
			}
		}

		// Link shader point light uniforms
		for (i = 0; i < SKINNING_LIGHT_SPOT_MAX; ++i)
		{
			char UniformName[0x40];

			sprintf(UniformName, "SpotLights[%d].Base.Base.Color", i);
			Skinning->LightSpotLocations[i].Color = ShaderProgramGetUniformLocation(&Skinning->Technique, UniformName);

			sprintf(UniformName, "SpotLights[%d].Base.Base.AmbientIntensity", i);
			Skinning->LightSpotLocations[i].AmbientIntensity = ShaderProgramGetUniformLocation(&Skinning->Technique, UniformName);

			sprintf(UniformName, "SpotLights[%d].Base.Position", i);
			Skinning->LightSpotLocations[i].Position = ShaderProgramGetUniformLocation(&Skinning->Technique, UniformName);

			sprintf(UniformName, "SpotLights[%d].Direction", i);
			Skinning->LightSpotLocations[i].Direction = ShaderProgramGetUniformLocation(&Skinning->Technique, UniformName);

			sprintf(UniformName, "SpotLights[%d].Cutoff", i);
			Skinning->LightSpotLocations[i].Cutoff = ShaderProgramGetUniformLocation(&Skinning->Technique, UniformName);

			sprintf(UniformName, "SpotLights[%d].Base.Base.DiffuseIntensity", i);
			Skinning->LightSpotLocations[i].DiffuseIntensity = ShaderProgramGetUniformLocation(&Skinning->Technique, UniformName);

			sprintf(UniformName, "SpotLights[%d].Base.Atten.Constant", i);
			Skinning->LightSpotLocations[i].Atten.Constant = ShaderProgramGetUniformLocation(&Skinning->Technique, UniformName);

			sprintf(UniformName, "SpotLights[%d].Base.Atten.Linear", i);
			Skinning->LightSpotLocations[i].Atten.Linear = ShaderProgramGetUniformLocation(&Skinning->Technique, UniformName);

			sprintf(UniformName, "SpotLights[%d].Base.Atten.Exp", i);
			Skinning->LightSpotLocations[i].Atten.Exp = ShaderProgramGetUniformLocation(&Skinning->Technique, UniformName);

			if (Skinning->LightSpotLocations[i].Color == GL_UNIFORM_LOCATION_INVALID ||
				Skinning->LightSpotLocations[i].AmbientIntensity == GL_UNIFORM_LOCATION_INVALID ||
				Skinning->LightSpotLocations[i].Position == GL_UNIFORM_LOCATION_INVALID ||
				Skinning->LightSpotLocations[i].Direction == GL_UNIFORM_LOCATION_INVALID ||
				Skinning->LightSpotLocations[i].Cutoff == GL_UNIFORM_LOCATION_INVALID ||
				Skinning->LightSpotLocations[i].DiffuseIntensity == GL_UNIFORM_LOCATION_INVALID ||
				Skinning->LightSpotLocations[i].Atten.Constant == GL_UNIFORM_LOCATION_INVALID ||
				Skinning->LightSpotLocations[i].Atten.Linear == GL_UNIFORM_LOCATION_INVALID ||
				Skinning->LightSpotLocations[i].Atten.Exp == GL_UNIFORM_LOCATION_INVALID)
			{
				return false;
			}
		}

		// Link shader bone uniforms
		for (i = 0; i < SKINNING_BONES_MAX; ++i)
		{
			char UniformName[0x40];

			sprintf(UniformName, "Bones[%d]", i);
			Skinning->BoneLocations[i] = ShaderProgramGetUniformLocation(&Skinning->Technique, UniformName);

			if (Skinning->BoneLocations[i] == GL_UNIFORM_LOCATION_INVALID)
			{
				return false;
			}
		}

		return true;
	}

	return false;
}

bool SkinningInitialize(struct SkinningTechniqueType * Skinning)
{
	if (Skinning)
	{
		// Initialize shader program, load shaders and build the program
		if (ShaderProgramInitialize(&Skinning->Technique) &&
			ShaderProgramAppend(&Skinning->Technique, GL_VERTEX_SHADER, "Shaders/Skinning.vs") &&
			ShaderProgramAppend(&Skinning->Technique, GL_FRAGMENT_SHADER, "Shaders/Skinning.fs") &&
			ShaderProgramLink(&Skinning->Technique))
		{
			return SkinningGetLocations(Skinning);
		}
	}

	return false;
}

void SkinningSetWVP(struct SkinningTechniqueType * Skinning, struct Matrix4f * WVP)
{
	if (Skinning && WVP)
	{
		DeviceGetExt()->glUniformMatrix4fv(Skinning->WVPLocation, 1, GL_TRUE, (const GLfloat *)&WVP->v[0]);
	}
}

void SkinningSetWorldMatrix(struct SkinningTechniqueType * Skinning, struct Matrix4f * World)
{
	if (Skinning && World)
	{
		DeviceGetExt()->glUniformMatrix4fv(Skinning->WorldMatrixLocation, 1, GL_TRUE, (const GLfloat *)&World->v[0]);
	}
}

void SkinningSetColorTextureUnit(struct SkinningTechniqueType * Skinning, uinteger TextureUnit)
{
	if (Skinning)
	{
		DeviceGetExt()->glUniform1i(Skinning->ColorTextureLocation, TextureUnit);
	}
}

void SkinningSetDirectionalLight(struct SkinningTechniqueType * Skinning, struct LightDirectional * Light)
{
	if (Skinning && Light)
	{
		struct Vector3f NormalizedDirection;

		// Copy direction vector
		Vector3fCopy(&NormalizedDirection, &Light->Direction);

		// Normalize light direction
		Vector3fNormalize(&NormalizedDirection);

		// Set color
		DeviceGetExt()->glUniform3f(Skinning->LightDirectionalLocation.Color, Light->Base.Color.x, Light->Base.Color.y, Light->Base.Color.z);

		// Set ambient intensity
		DeviceGetExt()->glUniform1f(Skinning->LightDirectionalLocation.AmbientIntensity, Light->Base.AmbientIntensity);

		// Set light direction
		DeviceGetExt()->glUniform3f(Skinning->LightDirectionalLocation.Direction, NormalizedDirection.x, NormalizedDirection.y, NormalizedDirection.z);

		// Set diffuse intensity
		DeviceGetExt()->glUniform1f(Skinning->LightDirectionalLocation.DiffuseIntensity, Light->Base.DiffuseIntensity);
	}
}

void SkinningSetPointLights(struct SkinningTechniqueType * Skinning, struct LightPoint * Lights, uinteger Size)
{
	if (Skinning && Lights && Size > 0)
	{
		uinteger i;

		DeviceGetExt()->glUniform1i(Skinning->LightsPointSizeLocation, Size);

		for (i = 0; i < Size; ++i)
		{
			// Set point light properties
			DeviceGetExt()->glUniform3f(Skinning->LightPointLocations[i].Color, Lights[i].Base.Color.x, Lights[i].Base.Color.y, Lights[i].Base.Color.z);
			DeviceGetExt()->glUniform1f(Skinning->LightPointLocations[i].AmbientIntensity, Lights[i].Base.AmbientIntensity);
			DeviceGetExt()->glUniform1f(Skinning->LightPointLocations[i].DiffuseIntensity, Lights[i].Base.DiffuseIntensity);
			DeviceGetExt()->glUniform3f(Skinning->LightPointLocations[i].Position, Lights[i].Position.x, Lights[i].Position.y, Lights[i].Position.z);
			DeviceGetExt()->glUniform1f(Skinning->LightPointLocations[i].Attenuation.Constant, Lights[i].Attenuation.Constant);
			DeviceGetExt()->glUniform1f(Skinning->LightPointLocations[i].Attenuation.Linear, Lights[i].Attenuation.Linear);
			DeviceGetExt()->glUniform1f(Skinning->LightPointLocations[i].Attenuation.Exp, Lights[i].Attenuation.Exp);
		}
	}
}

void SkinningSetSpotLights(struct SkinningTechniqueType * Skinning, struct LightSpot * Lights, uinteger Size)
{
	if (Skinning && Lights && Size > 0)
	{
		uinteger i;

		DeviceGetExt()->glUniform1i(Skinning->LightsSpotSizeLocation, Size);

		for (i = 0; i < Size; ++i)
		{
			struct Vector3f NormalizedDirection;

			// Copy direction vector
			Vector3fCopy(&NormalizedDirection, &Lights[i].Direction);

			// Normalize light direction
			Vector3fNormalize(&NormalizedDirection);

			// Set spot light properties
			DeviceGetExt()->glUniform3f(Skinning->LightSpotLocations[i].Color, Lights[i].Point.Base.Color.x, Lights[i].Point.Base.Color.y, Lights[i].Point.Base.Color.z);
			DeviceGetExt()->glUniform1f(Skinning->LightSpotLocations[i].AmbientIntensity, Lights[i].Point.Base.AmbientIntensity);
			DeviceGetExt()->glUniform1f(Skinning->LightSpotLocations[i].DiffuseIntensity, Lights[i].Point.Base.DiffuseIntensity);
			DeviceGetExt()->glUniform3f(Skinning->LightSpotLocations[i].Position, Lights[i].Point.Position.x, Lights[i].Point.Position.y, Lights[i].Point.Position.z);
			DeviceGetExt()->glUniform3f(Skinning->LightSpotLocations[i].Direction, NormalizedDirection.x, NormalizedDirection.y, NormalizedDirection.z);
			DeviceGetExt()->glUniform1f(Skinning->LightSpotLocations[i].Cutoff, cosf(degtorad(Lights[i].Cutoff)));
			DeviceGetExt()->glUniform1f(Skinning->LightSpotLocations[i].Atten.Constant, Lights[i].Point.Attenuation.Constant);
			DeviceGetExt()->glUniform1f(Skinning->LightSpotLocations[i].Atten.Linear, Lights[i].Point.Attenuation.Linear);
			DeviceGetExt()->glUniform1f(Skinning->LightSpotLocations[i].Atten.Exp, Lights[i].Point.Attenuation.Exp);
		}
	}
}

void SkinningSetEyeWorldPos(struct SkinningTechniqueType * Skinning, struct Vector3f * EyeWorldPos)
{
	if (Skinning && EyeWorldPos)
	{
		DeviceGetExt()->glUniform3f(Skinning->EyeWorldPosLocation, EyeWorldPos->x, EyeWorldPos->y, EyeWorldPos->z);
	}
}

void SkinningSetMatSpecularIntensity(struct SkinningTechniqueType * Skinning, float Intensity)
{
	if (Skinning)
	{
		DeviceGetExt()->glUniform1f(Skinning->MatSpecularIntensityLocation, Intensity);
	}
}

void SkinningSetMatSpecularPower(struct SkinningTechniqueType * Skinning, float Power)
{
	if (Skinning)
	{
		DeviceGetExt()->glUniform1f(Skinning->MatSpecularPowerLocation, Power);
	}
}

void SkinningSetBoneTransform(struct SkinningTechniqueType * Skinning, uinteger Index, struct Matrix4f * Transform)
{
	if (Skinning)
	{
		DeviceGetExt()->glUniformMatrix4fv(Skinning->BoneLocations[Index], 1, GL_TRUE, (const GLfloat *)&Transform->v[0]);
	}
}

void SkinningDestroy(struct SkinningTechniqueType * Skinning)
{
	if (Skinning)
	{
		// Destroy shader program
		ShaderProgramDestroy(&Skinning->Technique);
	}
}
