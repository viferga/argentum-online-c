#ifndef TERRAIN_MODELLOADER_H
#define TERRAIN_MODELLOADER_H

#include <Scene/Model.h>

bool ModelLoadAnim(struct ModelType * Model, char * Filename);

bool ModelLoadMesh(struct ModelType * Model, char * Filename);

// todo: implement from memory

#endif // TERRAIN_MODELLOADER_H