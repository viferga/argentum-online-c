/////////////////////////////////////////////////////////////////////////////
//  Argentum Online C by Parra Studios
//
//  A cross-platform mmorpg which keeps the original essence of
//  Argentum Online created by Pablo Ignacio Marquez (Gulfas Morgolock),
//  as combats, magics, guilds, although it has new implementations such as
//  3D graphics engine, new gameplay, and a better performance, among others.
//
//  Copyright (C) 2009-2014 Vicente Ferrer Garcia (Parra) - vic798@gmail.com
//
//  This program is free software: you can redistribute it and/or modify
//  it under the terms of the GNU Affero General Public License as
//  published by the Free Software Foundation, either version 3 of the
//  License, or (at your option) any later version.
//
//  This program is distributed in the hope that it will be useful,
//  but WITHOUT ANY WARRANTY; without even the implied warranty of
//  MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
//  GNU Affero General Public License for more details.
//
//  You should have received a copy of the GNU Affero General Public License
//  along with this program.  If not, see <http://www.gnu.org/licenses/> or
//  <http://www.affero.org/oagpl.html>.
/////////////////////////////////////////////////////////////////////////////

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
#define ENTITY_ARRAY_SIZE		128
#define ENTITY_ARRAY_OFFSET		2		// terrain + model


char				CameraDebugText[255];
uint32				CameraTarget;
struct EntityType * EntityArray[ENTITY_ARRAY_SIZE];
float RotationTest = 0.0f;

float RandomFloat(float min, float max)
{
    float random = ((float) rand()) / (float) RAND_MAX;
    float range = max - min;  
    return (random * range) + min;
}

float ClipTargetToScene(struct EntityType * Entity, float ForwardSpeed, float ElapsedTime)
{
    float BoundZ = OCT_TEST_RADIUS * 2.0f - (float)BoundingBoxAxisDistance(Entity->Box, VECTOR_COORD_Z);
    float BoundX = OCT_TEST_RADIUS * 2.0f - (float)BoundingBoxAxisDistance(Entity->Box, VECTOR_COORD_X);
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
	// todo
	/*
	uint32 i;

	if (!TerrainManagerInitialize("data/terrain/terrain_index.raw"))
			return;

	// Add terrain paths to octree
	EntityArray[0] = EntityCreate(ENTITY_TERRAIN);
	
	TerrainManagerCreate(0, EntityArray[0]->Attr.Terrain);

	TerrainInitialize(TerrainManagerGet(0));

	TerrainAttachCamera(EntityArray[0]->Attr.Terrain, Scene->Camera);

	OctreeAddEntity(Scene->Octree, EntityArray[0]);

	// Add a model to octree
	EntityArray[1] = EntityCreate(ENTITY_MODEL);

	ModelLoad(EntityArray[1]->Attr.Model, "data/models/qshambler.md5mesh", "data/models/qshambler_walk.md5anim");

	OctreeAddEntity(Scene->Octree, EntityArray[1]);

	// Test
	for (i = ENTITY_ARRAY_OFFSET; i < ENTITY_ARRAY_SIZE; i++)
	{
		// Create entity
		EntityArray[i] = EntityCreate(ENTITY_POINT);
		EntityArray[i]->ConstrainedToWorldYAxis = true;
		EntitySetPosition(EntityArray[i], RandomFloat(-OCT_TEST_RADIUS * 2.0f, OCT_TEST_RADIUS * 2.0f),
										  0.0f, // todo: Get height from terrain
										  RandomFloat(-OCT_TEST_RADIUS * 2.0f, OCT_TEST_RADIUS * 2.0f));
		// By default
		BoundingBoxSetRadius(EntityArray[i]->Box, &EntityArray[i]->Position, 3.0f);

		// Add to octree
		OctreeAddEntity(Scene->Octree, EntityArray[i]);
	}

	// Initialize camera target
	CameraTarget = ENTITY_ARRAY_OFFSET - 1;

	// Reset scene
	SceneManagerReset(Scene);
	*/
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
		CameraUpdated = true;
    }

    if (WindowIsKeyPressed(S) || WindowIsKeyPressed(Down))
    {
        ForwardSpeed = -TARGET_FORWARD_SPEED;
		CameraUpdated = true;
    }

    if (WindowIsKeyPressed(D) || WindowIsKeyPressed(Right))
	{
		Pitch = -TARGET_ROLLING_SPEED;
        CameraUpdated = true;
	}

    if (WindowIsKeyPressed(A) || WindowIsKeyPressed(Left))
	{
		Pitch = TARGET_ROLLING_SPEED;
        CameraUpdated = true;
	}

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

	// Test
    if (WindowIsKeyPressed(Y))
	{
        RotationTest += 5.0f;
	//	EntityRotate(EntityArray[CameraTarget], 0.0f, RotationTest, 0.0f);
	}

    if (WindowIsKeyPressed(U))
	{
		//-940;
        RotationTest -= 5.0f;
	//	EntityRotate(EntityArray[CameraTarget], 0.0f, RotationTest, 0.0f);
	}
	// End Test

	if (WindowIsKeyPressed(P))
	{
		SceneManagerReset(Scene);
		Vector3fSetNull(&EntityArray[CameraTarget]->Position);
	}

	if (WindowIsKeyPressed(O))
	{
		
		Color4ubSet(&EntityArray[CameraTarget]->Attr.Point->Color, 255, 0, 255, 127);

		CameraTarget++;

		if (CameraTarget == (ENTITY_ARRAY_SIZE - 1))
			CameraTarget = ENTITY_ARRAY_OFFSET - 1; // for the model

		Color4ubSet(&EntityArray[CameraTarget]->Attr.Point->Color, 0, 255, 0, 127);
	}

	if (CameraUpdated)
	{
		// char TriangleCountStr[255];

		// Update camera target entity
		ForwardSpeed = ClipTargetToScene(EntityArray[CameraTarget], ForwardSpeed, ElapsedTime);

		EntitySetVelocity(EntityArray[CameraTarget], 0.0f, 0.0f, ForwardSpeed);
		
		EntityOrient(EntityArray[CameraTarget], Heading, 0.0f, 0.0f);
		
		EntityRotate(EntityArray[CameraTarget], Pitch, 0.0f, 0.0f);

		{	// todo: improve this
			uint32 x, y;

			x = (uint32)(EntityArray[CameraTarget]->Position.x / EntityArray[0]->Scale.x);
			y = (uint32)(EntityArray[CameraTarget]->Position.z / EntityArray[0]->Scale.z);

			EntitySetPosition(EntityArray[CameraTarget],
							  EntityArray[CameraTarget]->Position.x,
			TerrainGetHeight(TerrainManagerGet(0),
							  (uint32)EntityArray[CameraTarget]->Position.x,
							  (uint32)EntityArray[CameraTarget]->Position.z),
											   //EntityArray[0]->Scale.y),
							  EntityArray[CameraTarget]->Position.z);
		}


		// Update camera
		CameraRotate(Scene->Camera, (ForwardSpeed >= 0.0f) ? Heading : -Heading, 0.0f);
		
		CameraLookAt(Scene->Camera, &EntityArray[CameraTarget]->Position);
		
		CameraUpdate(Scene->Camera, ElapsedTime);

		CameraUpdateFrustum(Scene->Camera);

		// Update sky
		//SkyUpdate(Scene->Sky, Scene->Camera);

		// Update debug
		// PatchDebugTriangles(TriangleCountStr);

		//sprintf(CameraDebugText, "ElapsedTime: %f %s\nPosition: (%f, %f, %f)\nEye: (%f, %f, %f)",
		//		ElapsedTime,
		//		TriangleCountStr,
		//		CameraTarget->Position.x, CameraTarget->Position.y, CameraTarget->Position.z,
		//		Scene->Camera->Eye.x, Scene->Camera->Eye.y, Scene->Camera->Eye.z);
	}

	// Update octree
	OctreeUpdate(Scene->Octree, ElapsedTime);
}

void SceneManagerRenderDebug()
{
	FontRenderText(5, 13, CameraDebugText);
}