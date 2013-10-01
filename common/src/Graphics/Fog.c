////////////////////////////////////////////////////////////
// Headers
////////////////////////////////////////////////////////////
#include <System/Memory/General.h>
#include <Graphics/Fog.h>
#include <Graphics/Device.h>

/*
#ifdef RENDER_SYSTEM_OPENGL
#	if PIPELINE_SYSTEM_TYPE == RENDER_PIPELINE_FIXED
		uint32 glFogMode[] = { GL_EXP, GL_EXP2, GL_LINEAR };
#	else

#	endif
#else
#	error Not fog implementation for this render system
#endif
*/

struct FogType * FogCreate(uint32 Mode, struct Color4f * Color, float Density, float Near, float Far)
{
	struct FogType * Fog = (struct FogType*)Allocate(sizeof(struct FogType));

	if (Fog == NULL)
		return NULL;

	FogSet(Fog, Mode, Color, Density, Near, Far);

	return Fog;
}

void FogDestroy(struct FogType * Fog)
{
	if (Fog != NULL)
	{
		Deallocate(Fog);
	}
}

void FogSet(struct FogType * Fog, uint32 Type, struct Color4f * Color, float Density, float Near, float Far)
{
	Fog->Mode		= Type;
	Fog->Density	= Density;
	Fog->Near		= Near;
	Fog->Far		= Far;
	Color4fCopy(&Fog->Color, Color);
}

void FogEnable(struct FogType * Fog)
{
#ifdef RENDER_SYSTEM_OPENGL
#	if PIPELINE_SYSTEM_TYPE == RENDER_PIPELINE_FIXED
		glEnable(GL_FOG);
		glFogi(GL_FOG_MODE, glFogMode[Fog->Mode]);
		glFogfv(GL_FOG_COLOR, (const GLfloat*)&Fog->Color);
		glFogf(GL_FOG_DENSITY, Fog->Density);
		glHint(GL_FOG_HINT, GL_DONT_CARE);
		glFogf(GL_FOG_START, Fog->Near);
		glFogf(GL_FOG_END, Fog->Far);
#	else

#	endif
#endif
}

void FogDisable(struct FogType * Fog)
{
#ifdef RENDER_SYSTEM_OPENGL
#	if PIPELINE_SYSTEM_TYPE == RENDER_PIPELINE_FIXED
		glDisable(GL_FOG);
#	else

#	endif
#endif
}
