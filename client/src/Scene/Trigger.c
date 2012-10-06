
#include <Terrain/Trigger.h>
/*
struct EntityType * TriggerCreate(vec3_t * Position, float Radius,  UInt32 Type)
{

	struct EntityType * Entity = EntityCreate(ENTITY_TRIGGER);

	if (Entity == NULL)
		return NULL;

	Entity->Attr.Trigger = (struct TriggerType*)malloc(sizeof(struct TriggerType));

	if (Entity->Attr.Trigger == NULL)
	{
		EntityDestroy(Entity);
		return NULL;
	}

	Entity->Attr.Trigger->Radius = Radius;
	Entity->Attr.Trigger->Type = Type;

	return Entity;
}

void TriggerDestroy(struct TriggerType * Trigger)
{
	Delete(Trigger);
}

bool TriggerCheckCollision(struct EntityType * Entity, vec3_t * Point)
{
	//float Distance = Vector3fDistance(&Entity->Position, Point);

	//return (bool)(Distance <= Entity->Attr.Trigger->Radius);
	return false;
}

void TriggerUpdate(struct TriggerType * Trigger)
{

}
*/