#include <Scene/SceneManager.h>
#include <Scene/Entity.h>
#include <Scene/TerrainManager.h>
#include <Window/Window.h>
#include <Graphics/Font.h>
#include <System/Memory/General.h>
#include <string.h>

#define TARGET_FORWARD_SPEED	120.0f
#define TARGET_HEADING_SPEED	120.0f / 4.0f
#define TARGET_ROLLING_SPEED	280.0f / 4.0f

#define OCT_TEST_RADIUS			512.0f

char CameraDebugText[255];

struct EntityType * Points[32];
uint32 CameraTarget;

float RandomFloat(float min, float max)
{
    float random = ((float) rand()) / (float) RAND_MAX;
    float range = max - min;  
    return (random * range) + min;
}

float ClipTargetToScene(struct EntityType * Entity, float ForwardSpeed, float ElapsedTime)
{
    float BoundZ = OCT_TEST_RADIUS * 0.5f - (float)BoundingBoxAxisDistance(Entity->Box, 2);
    float BoundX = OCT_TEST_RADIUS * 0.5f - (float)BoundingBoxAxisDistance(Entity->Box, 0);
    float Velocity = ForwardSpeed * ElapsedTime;
	struct Vector3f NewPos;
	
	Vector3fCopy(&NewPos, &Entity->Forward);
	Vector3fMultiply(&NewPos, Velocity);
	Vector3fAdd(&NewPos, &Entity->Position);

    if (NewPos.z > -BoundZ && NewPos.z < BoundZ)
    {
        if (NewPos.x > -BoundX && NewPos.x < BoundX)
            return ForwardSpeed;
    }

    return 0.0f;
}

void SceneManagerInitialize(struct SceneType * Scene)
{
	// Test
	uint32 i;

	for (i = 0; i < 32; i++)
	{
		Points[i] = EntityCreate(ENTITY_POINT);
		Points[i]->ConstrainedToWorldYAxis = true;
		EntitySetPosition(Points[i], RandomFloat(-OCT_TEST_RADIUS, OCT_TEST_RADIUS),
									 RandomFloat(-OCT_TEST_RADIUS, OCT_TEST_RADIUS),
									 RandomFloat(-OCT_TEST_RADIUS, OCT_TEST_RADIUS));
		// by now..
		BoundingBoxSetRadius(Points[i]->Box, &Points[i]->Position, 3.0f);
		OctreeAddEntity(Scene->Octree, Points[i]);
	}

	// Player
	CameraTarget = 0;

	// Reset scene
	SceneManagerReset(Scene);
}

struct SceneType * SceneManagerCreate()
{
	struct SceneType * Scene = (struct SceneType *)Allocate(sizeof(struct SceneType));

	if (Scene)
	{
		struct BoundingBox OctreeDefaultBox;

		BoundingBoxSetRadius(&OctreeDefaultBox, &Vector3fNull, OCT_TEST_RADIUS);

		Scene->Camera = CameraCreate();
		Scene->Octree = OctreeInitialize(OctreeCreate(), NULL, &OctreeDefaultBox, 0, OCT_NODE_TYPE_ROOT);
//		Scene->Sky	  = SkyCreate();

		SceneManagerInitialize(Scene);

		if (!(TerrainManagerInitialize() && TerrainManagerLoad(0)))
			return NULL;

		return Scene;
	}

	return NULL;
}

void SceneManagerDestroy(struct SceneType * Scene)
{
	if (Scene)
	{
		CameraDestroy(Scene->Camera);
		OctreeDestroy(Scene->Octree);
//		SkyDestroy(Scene->Sky);

		TerrainManagerDestroy();

		Deallocate(Scene);
	}
}

void SceneManagerReset(struct SceneType * Scene)
{
	//struct Vector3f DefaultEye = { 0.0f,
	//							   (float)BoundingBoxAxisDistance(CameraTarget->Box, 1) * 1.5f,
	//							   (float)BoundingBoxAxisDistance(CameraTarget->Box, 2) * 4.5f };

	struct Vector3f DefaultEye = { 0.0f, 75.0f, -100.0f };

	CameraPerspective(Scene->Camera, CAMERA_DEFAULT_FOVX, 
					  (float)(WindowWidth) / (float)(WindowHeight),
					  CAMERA_DEFAULT_ZNEAR, CAMERA_DEFAULT_ZFAR);

	CameraLookAtEx(Scene->Camera, &DefaultEye, &Vector3fNull, &Vector3fAxisY);
}

void SceneManagerRender(struct SceneType * Scene)
{
	struct Matrix4f ViewProjection;

	glLoadIdentity();

    glMatrixMode(GL_PROJECTION);

	Matrix4fMultiply(&ViewProjection, &Scene->Camera->ViewMatrix, &Scene->Camera->ProjMatrix);

    glLoadMatrixf(&ViewProjection.m[0][0]);

	glMatrixMode(GL_MODELVIEW);

	// Debug, this has to be in OctreeRender
	// TerrainManagerRender(Scene->Camera);
	
	OctreeRender(Scene->Octree, Scene->Camera, true);

	//SkyRender(Scene->Sky, Scene->Camera);
}

void SceneManagerUpdate(struct SceneType * Scene, float ElapsedTime)
{
	bool CameraUpdated = false;
	float ForwardSpeed = 0.0f, Heading = 0.0f, Pitch = 0.0f;

	if (WindowIsKeyPressed(W) || WindowIsKeyPressed(Up))
    {
        ForwardSpeed = TARGET_FORWARD_SPEED;
        Pitch = -TARGET_ROLLING_SPEED;
		CameraUpdated = true;
    }

    if (WindowIsKeyPressed(S) || WindowIsKeyPressed(Down))
    {
        ForwardSpeed = -TARGET_FORWARD_SPEED;
        Pitch = TARGET_ROLLING_SPEED;
		CameraUpdated = true;
    }
/*
    if (WindowIsKeyPressed(D) || WindowIsKeyPressed(Right))
	{
        Heading = -TARGET_HEADING_SPEED;
		CameraUpdated = true;
	}

    if (WindowIsKeyPressed(A) || WindowIsKeyPressed(Left))
	{
        Heading = TARGET_HEADING_SPEED;
		CameraUpdated = true;
	}
*/

    if (WindowIsKeyPressed(N))
	{
        Heading = -TARGET_HEADING_SPEED;
		CameraUpdated = true;
	}

    if (WindowIsKeyPressed(M))
	{
        Heading = TARGET_HEADING_SPEED;
		CameraUpdated = true;
	}

	if (WindowIsKeyPressed(P))
	{
		SceneManagerReset(Scene);
		Vector3fSetNull(&Points[CameraTarget]->Position);
	}

	if (WindowIsKeyPressed(O))
	{
		if (CameraTarget >= 31)
			CameraTarget = 0;
		
		Color4ubSet(&Points[CameraTarget]->Attr.Point->Color, 255, 0, 255, 127);
		Color4ubSet(&Points[CameraTarget + 1]->Attr.Point->Color, 0, 255, 0, 127);

		CameraTarget++;
	}

	if (CameraUpdated)
	{
		char TriangleCountStr[255];

		ForwardSpeed = ClipTargetToScene(Points[CameraTarget], ForwardSpeed, ElapsedTime);

		// Update camera target
		EntitySetVelocity(Points[CameraTarget], 0.0f, 0.0f, ForwardSpeed);
		EntityOrient(Points[CameraTarget], Heading, 0.0f, 0.0f);
		EntityRotate(Points[CameraTarget], 0.0f, Pitch, 0.0f);

		CameraRotate(Scene->Camera, (ForwardSpeed >= 0.0f) ? Heading : -Heading, 0.0f);
		CameraLookAtEx(Scene->Camera, &Scene->Camera->Eye, &Points[CameraTarget]->Position, &Vector3fAxisY);
		CameraUpdate(Scene->Camera, ElapsedTime);

		CameraUpdateFrustum(Scene->Camera);

		OctreeUpdate(Scene->Octree, ElapsedTime);

//		SkyUpdate(Scene->Sky, Scene->Camera);

		PatchDebugTriangles(TriangleCountStr);

		//sprintf(CameraDebugText, "ElapsedTime: %f %s\nPosition: (%f, %f, %f)\nEye: (%f, %f, %f)",
		//		ElapsedTime,
		//		TriangleCountStr,
		//		CameraTarget->Position.x, CameraTarget->Position.y, CameraTarget->Position.z,
		//		Scene->Camera->Eye.x, Scene->Camera->Eye.y, Scene->Camera->Eye.z);
	}
}

void SceneManagerRenderDebug()
{
	FontRenderText(5, 13, CameraDebugText);
}