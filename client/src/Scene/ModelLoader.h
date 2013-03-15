#ifndef TERRAIN_MODELLOADER_H
#define TERRAIN_MODELLOADER_H

#include <Scene/Model.h>

// todo: implement from memory

bool ModelLoadAnim(struct ModelType * Model, char * Filename);

bool ModelLoadMesh(struct ModelType * Model, char * Filename);

bool ModelLoadShaders(struct ModelType * Model);

#endif // TERRAIN_MODELLOADER_H