#ifndef SCENE_ENTITY_H
#define SCENE_ENTITY_H

////////////////////////////////////////////////////////////
// Headers
////////////////////////////////////////////////////////////
#include <Math/Geometry/Bounding/Box.h>
#include <Math/Geometry/Matrix.h>
#include <Math/Geometry/Vector.h>
#include <Math/Geometry/Quaternion.h>

#include <Scene/Terrain.h>
//#include <Scene/Trigger.h>
#include <Scene/Model.h>
#include <Scene/Light.h>
#include <Scene/Particle.h>
#include <Scene/Point.h>

////////////////////////////////////////////////////////////
// Definitions
////////////////////////////////////////////////////////////
#define ENTITY_TERRAIN		0x00
#define ENTITY_TRIGGER		0x01
#define ENTITY_MODEL		0x02
#define ENTITY_LIGHT		0x03
#define ENTITY_PARTICLE		0x04
#define ENTITY_POINT		0x05

////////////////////////////////////////////////////////////
// Data structure
////////////////////////////////////////////////////////////
struct EntityType
{
	struct BoundingBox * Box;

	struct Matrix4f		WorldMatrix;
	struct Quaternion	Orientation;
	struct Quaternion	Rotation;
	//struct Vector3f		OffsetRotation;
	struct Vector3f		Scale;
    
	struct Vector3f		Right;
    struct Vector3f		Up;
    struct Vector3f		Forward;
    
    struct Vector3f		Position;
    struct Vector3f		Velocity;
	struct Vector3f		Acceleration;
	struct Vector3f		Force;
	float				Mass;
    struct Vector3f		EulerOrient;
    struct Vector3f		EulerRotate;
    
    bool				ConstrainedToWorldYAxis;

	union
	{
		struct TerrainType *	Terrain;
		struct TriggerType *	Trigger;
		struct ModelType *		Model;
		struct LightType *		Light;
		struct ParticleGroup *	Particle;
		struct PointType *		Point;
	} Attr;

	uint32 Type;
};

struct EntityNode
{
	struct EntityType * Data;
	struct EntityNode * Next;
	// struct EntityNode * Prev;
};

////////////////////////////////////////////////////////////
// Methods
////////////////////////////////////////////////////////////

////////////////////////////////////////////////////////////
/// Create an entity
////////////////////////////////////////////////////////////
struct EntityType * EntityCreate(uint32 Type);

////////////////////////////////////////////////////////////
/// Destroy an entity
////////////////////////////////////////////////////////////
void EntityDestroy(struct EntityType * Entity);

////////////////////////////////////////////////////////////
/// Set velocity of the entity
////////////////////////////////////////////////////////////
void EntitySetVelocity(struct EntityType * Entity, float x, float y, float z);

////////////////////////////////////////////////////////////
/// Set position of the entity
////////////////////////////////////////////////////////////
void EntitySetPosition(struct EntityType * Entity, float x, float y, float z);

////////////////////////////////////////////////////////////
/// Changes the direction the entity is facing. This directly
/// affects the orientation of the entity's right, up, and forward vectors.
/// This is usually called in response to the user's input if the entity
/// is able to be moved by the user.
////////////////////////////////////////////////////////////
void EntityOrient(struct EntityType * Entity, float Heading, float Pitch, float Roll);

////////////////////////////////////////////////////////////
/// EntityRotate does not change the direction the entity is facing. This method
/// allows the entity to deallocately spin around without affecting its orientation
/// and its right, up, and forward vectors. For example, if this entity is
/// a planet, then EntityRotate is used to spin the planet on its y axis. If this
/// entity is an asteroid, then EntityRotate() is used to tumble the asteroid as
/// it moves in space.
////////////////////////////////////////////////////////////
void EntityRotate(struct EntityType * Entity, float Heading, float Pitch, float Roll);

////////////////////////////////////////////////////////////
/// Set scale vector of entity
////////////////////////////////////////////////////////////
void EntityScale(struct EntityType * Entity, float x, float y, float z);

////////////////////////////////////////////////////////////
/// Set world matrix of the entity
////////////////////////////////////////////////////////////
void EntitySetWorldMatrix(struct EntityType * Entity, struct Matrix4f * WorldMatrix);

////////////////////////////////////////////////////////////
/// Update an entity
////////////////////////////////////////////////////////////
void EntityUpdate(struct EntityType * Entity, float ElapsedTime);

////////////////////////////////////////////////////////////
/// Render an entity
////////////////////////////////////////////////////////////
void EntityRender(struct EntityType * Entity);

#endif // SCENE_ENTITY_H
