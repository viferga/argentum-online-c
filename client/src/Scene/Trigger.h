#ifndef TERRAIN_TRIGGER_H
#define TERRAIN_TRIGGER_H

////////////////////////////////////////////////////////////
// Headers
////////////////////////////////////////////////////////////
#include <Config.h>
#include <Math/gl-matrix/gl-matrix.h>

struct TriggerType
{
	float Radius;
	UInt32 Type;
};

#include <Terrain/Entity.h>

struct EntityType * TriggerCreate(vec3_t * Position, float Radius, UInt32 Type);

void TriggerDestroy(struct TriggerType * Trigger);

bool TriggerCheckCollision(struct EntityType * Entity, vec3_t * Point);

void TriggerUpdate(struct TriggerType * Trigger);

#endif // TERRAIN_TRIGGER_H