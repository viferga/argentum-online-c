#ifndef TERRAIN_MODELLOADER_H
#define TERRAIN_MODELLOADER_H

#include <Scene/Model.h>

// todo: implement from memory

bool ModelLoadAnim(struct ModelType * Model, char * Filename);

bool ModelLoadMesh(struct ModelType * Model, char * Filename);

bool ModelLoadMaterial(struct ModelType * Model, char * Filename);

#endif // TERRAIN_MODELLOADER_H