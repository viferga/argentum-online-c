#ifndef TERRAIN_MODEL_LOADER_H
#define TERRAIN_MODEL_LOADER_H

#include <Scene/Model.h>

bool ModelLoadAnim(struct ModelType * Model, char * Filename);

bool ModelLoadMesh(struct ModelType * Model, char * Filename);

// todo: implement from memory

#endif // TERRAIN_MODEL_LOADER_H