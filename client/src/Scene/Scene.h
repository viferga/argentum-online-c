#ifndef TERRAIN_SCENE_H
#define TERRAIN_SCENE_H

////////////////////////////////////////////////////////////
// Headers
////////////////////////////////////////////////////////////
#include <Config.h>

bool SceneInitialize();

void SceneUpdate(struct Event * Evt);

void SceneRender();

bool SceneDestroy();

#endif // TERRAIN_SCENE_H