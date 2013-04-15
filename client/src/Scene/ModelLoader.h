#ifndef SCENE_MODELLOADER_H
#define SCENE_MODELLOADER_H

#include <Scene/Model.h>

// todo: implement from memory

bool ModelLoadAnim(struct ModelType * Model, char * Filename);

bool ModelLoadMesh(struct ModelType * Model, char * Filename);

bool ModelLoadShaders(struct ModelType * Model);

#endif // SCENE_MODELLOADER_H
