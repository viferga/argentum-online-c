#ifndef GRAPHICS_OPENGLHELPER_H
#define GRAPHICS_OPENGLHELPER_H

////////////////////////////////////////////////////////////
// Headers
////////////////////////////////////////////////////////////
#include <Types.h>

////////////////////////////////////////////////////////////
/// Begin rendering states
////////////////////////////////////////////////////////////
void OpenGLBegin(struct OpenGLInfoType * OpenGLInfo);

////////////////////////////////////////////////////////////
/// End rendering states
////////////////////////////////////////////////////////////
void OpenGLEnd(struct OpenGLInfoType * OpenGLInfo);

#endif // GRAPHICS_OPENGLHELPER_H

/*
////////////////////////////////////////////////////////////
/// Begin rendering states
////////////////////////////////////////////////////////////
void OpenGLBegin(struct OpenGLInfoType * OpenGLInfo)
{
	if (OpenGLInfo->States[GL_STATES_MODE] == GL_STATES_SAVE)
	{
		// Save render states
		glPushAttrib(GL_ALL_ATTRIB_BITS);

		// Save matrices
		glMatrixMode(GL_MODELVIEW);
		glPushMatrix();
		glMatrixMode(GL_PROJECTION);
		glPushMatrix();
	}

	if (OpenGLInfo->States[GL_RENDERING_MODE] == GL_RENDERING_2D)
	{
		GLint Viewport[4];

		glGetIntegerv(GL_VIEWPORT, Viewport);

        glMatrixMode(GL_PROJECTION);
        glPushMatrix();
        glLoadIdentity();

		glOrtho(Viewport[0], Viewport[0] + Viewport[2], Viewport[1] + Viewport[3], Viewport[1], -1.0f, 1.0f);

		glMatrixMode(GL_MODELVIEW);
		glPushMatrix();
		glLoadIdentity();

        glPushAttrib(GL_DEPTH_BUFFER_BIT | GL_LIGHTING_BIT);

        glDisable(GL_DEPTH_TEST);
        glDisable(GL_LIGHTING);
		glDisable(GL_DITHER);

		glEnable(GL_TEXTURE_2D);
	}
	else if (OpenGLInfo->States[GL_RENDERING_MODE] == GL_RENDERING_3D)
	{
		glEnable(GL_DEPTH_TEST);
		glDepthFunc(GL_LEQUAL);

		glEnable(GL_LIGHTING);
		glEnable(GL_DITHER);
		glEnable(GL_CULL_FACE);

		glDisable(GL_TEXTURE_2D);
	}

}

////////////////////////////////////////////////////////////
/// End rendering states
////////////////////////////////////////////////////////////
void OpenGLEnd(struct OpenGLInfoType * OpenGLInfo)
{
	if (OpenGLInfo->States[GL_STATES_MODE] == GL_STATES_SAVE)
	{
		// Restore render states
		glPopAttrib();

		// Restore matrices
		glMatrixMode(GL_PROJECTION);
		glPopMatrix();
		glMatrixMode(GL_MODELVIEW);
		glPopMatrix();
	}

	if (OpenGLInfo->States[GL_RENDERING_MODE] == GL_RENDERING_2D)
	{
        glPopAttrib();

		glMatrixMode(GL_PROJECTION);
		glPopMatrix();

		glMatrixMode(GL_MODELVIEW);
		glPopMatrix();

		glDisable(GL_BLEND);
		glDisable(GL_TEXTURE_2D);

		glEnable(GL_DEPTH_TEST);
        glEnable(GL_LIGHTING);
		glEnable(GL_DITHER);
	}
	else if (OpenGLInfo->States[GL_RENDERING_MODE] == GL_RENDERING_3D)
	{
		glDisable(GL_DEPTH_TEST);
		glDisable(GL_LIGHTING);
		glDisable(GL_DITHER);
		glDisable(GL_CULL_FACE);
		
		glEnable(GL_TEXTURE_2D);
	}
}
*/