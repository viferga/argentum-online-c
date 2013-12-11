#include <Scene/Light.h>
#include <Graphics/Device.h> //todo: remove this

#define LIGHT_INVALID						0xFE
#define LIGHT_MAX_SIZE						0x08

static GLenum glLightEnum[LIGHT_MAX_SIZE] = { GL_LIGHT0, GL_LIGHT1, GL_LIGHT2, GL_LIGHT3,
											  GL_LIGHT4, GL_LIGHT5, GL_LIGHT6, GL_LIGHT7 };

#define LIGHT_GET_IMPL(Id) (Id < LIGHT_MAX_SIZE) ? glLightEnum[Id] : LIGHT_INVALID
#define LIGHT_GET_ID(Id) (Id < LIGHT_MAX_SIZE) ? 0x00 << 0x##Id : LIGHT_INVALID