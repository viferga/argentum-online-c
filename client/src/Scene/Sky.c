////////////////////////////////////////////////////////////
// Headers
////////////////////////////////////////////////////////////
#include <Scene/Sky.h>
#include <Graphics/Device.h>			//todo: remove this
#include <Graphics/TextureLoader.h>
#include <System/Memory/General.h>
#include <System/IOHelper.h>

////////////////////////////////////////////////////////////
// Internal Data
////////////////////////////////////////////////////////////
char * SkyGraphicsName[] = { "back", "front", "top", "left", "right"};

////////////////////////////////////////////////////////////
// Methods
////////////////////////////////////////////////////////////

struct SkyType * SkyCreate()
{
	struct SkyType * Sky = (struct SkyType*)malloc(sizeof(struct SkyType));

	if (Sky)
	{
		char Path[255];
		uint32 i;

		for (i = 0; i < 5; i++)
		{
			// 0 by default
			sprintf(Path, "data/sky/0/%s.png", SkyGraphicsName[i]);

			TextureLoadFromFile(Path, &Sky->TextureList[i]);

			if (!TextureCreate(&Sky->TextureList[i], false, false))
				return NULL;
		}

		// By default
		Sky->Length = 750.0f;
		Sky->Width = 550.0f;
		Sky->Height = 400.0f;
		Sky->Rotation = 0.01f;

		return Sky;
	}

	return NULL;
}

void SkyDestroy(struct SkyType * Sky)
{
	uint32 i;

	for (i = 0; i < 5; i++)
	{
		TextureDelete(&Sky->TextureList[0]);
	}

	Deallocate(Sky);
}

void SkyRender(struct SkyType * Sky, struct CameraType * Camera)
{
	GLboolean LightingEnabled;
	glGetBooleanv(GL_LIGHTING, &LightingEnabled);

	glDisable(GL_LIGHTING);
	glEnable(GL_TEXTURE_2D);

	glPushMatrix();
	//glTranslatef(m_CameraPos.x,m_CameraPos.y,m_CameraPos.z);
	glRotatef(180.0f, 1.0f, 0.0f, 0.0f);
	glRotatef(Sky->Rotation, 0.0f, 1.0f, 0.0f);
	
	glColor4ub(255, 255, 255, 255);

	// Render
	glBindTexture(GL_TEXTURE_2D, Sky->TextureList[0].Id);
    glBegin(GL_QUADS);
		glTexCoord2f(1.0f, 0.0f); glVertex3f(  Sky->Width, -Sky->Height, -Sky->Length);
		glTexCoord2f(1.0f, 1.0f); glVertex3f(  Sky->Width,  Sky->Height, -Sky->Length); 
		glTexCoord2f(0.0f, 1.0f); glVertex3f( -Sky->Width,  Sky->Height, -Sky->Length);
		glTexCoord2f(0.0f, 0.0f); glVertex3f( -Sky->Width, -Sky->Height, -Sky->Length);
	glEnd();

	glBindTexture(GL_TEXTURE_2D, Sky->TextureList[1].Id);
	glBegin(GL_QUADS);
		glTexCoord2f(1.0f, 0.0f); glVertex3f( -Sky->Width, -Sky->Height, Sky->Length);
		glTexCoord2f(1.0f, 1.0f); glVertex3f( -Sky->Width,  Sky->Height, Sky->Length);
		glTexCoord2f(0.0f, 1.0f); glVertex3f(  Sky->Width,  Sky->Height, Sky->Length); 
		glTexCoord2f(0.0f, 0.0f); glVertex3f(  Sky->Width, -Sky->Height, Sky->Length);
	glEnd();

	glBindTexture(GL_TEXTURE_2D, Sky->TextureList[2].Id);
	glBegin(GL_QUADS);
		glTexCoord2f(0.0f, 1.0f); glVertex3f(  Sky->Width, Sky->Height, -Sky->Length);
		glTexCoord2f(0.0f, 0.0f); glVertex3f(  Sky->Width, Sky->Height,  Sky->Length); 
		glTexCoord2f(1.0f, 0.0f); glVertex3f( -Sky->Width, Sky->Height,  Sky->Length);
	    glTexCoord2f(1.0f, 1.0f); glVertex3f( -Sky->Width, Sky->Height, -Sky->Length);
		
	glEnd();

	glBindTexture(GL_TEXTURE_2D, Sky->TextureList[3].Id);
	glBegin(GL_QUADS);
		glTexCoord2f(1.0f, 1.0f);  glVertex3f( -Sky->Width,  Sky->Height, -Sky->Length);		
		glTexCoord2f(0.0f, 1.0f);  glVertex3f( -Sky->Width,  Sky->Height,  Sky->Length); 
		glTexCoord2f(0.0f, 0.0f);  glVertex3f( -Sky->Width, -Sky->Height,  Sky->Length);
		glTexCoord2f(1.0f, 0.0f);  glVertex3f( -Sky->Width, -Sky->Height, -Sky->Length);	
	glEnd();

	glBindTexture(GL_TEXTURE_2D, Sky->TextureList[4].Id);
	glBegin(GL_QUADS);		
		glTexCoord2f(0.0f, 0.0f); glVertex3f( Sky->Width, -Sky->Height, -Sky->Length);
		glTexCoord2f(1.0f, 0.0f); glVertex3f( Sky->Width, -Sky->Height,  Sky->Length);
		glTexCoord2f(1.0f, 1.0f); glVertex3f( Sky->Width,  Sky->Height,  Sky->Length); 
		glTexCoord2f(0.0f, 1.0f); glVertex3f( Sky->Width,  Sky->Height, -Sky->Length);
	glEnd();
	

    glPopMatrix();

	if (LightingEnabled)
		glEnable(GL_LIGHTING);

	glDisable(GL_TEXTURE_2D);
}

void SkyUpdate(struct SkyType * Sky, struct CameraType * Camera)
{
	// Update rotation
	Sky->Rotation += 0.01f;

	if (Sky->Rotation > 360.0f)
		Sky->Rotation = 0.0f;
}