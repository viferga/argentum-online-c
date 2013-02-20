
#include <Terrain/Scene.h>
#include <Terrain/Terrain.h>
#include <Terrain/QuadTree.h>
#include <Terrain/Model.h>

#include <Terrain/Camera.h>

#include <Terrain/Fog.h>

#include <System/Platform.h>

#include <Graphics/OpenGLHelper.h>

struct QuadTreeType * QuadTreeRoot;

// Terrain test
struct EntityType * TerrainEntity;

// This has to be changed
extern struct CameraType * TerrainCamera;

// Model test
/*
extern struct ModelType md5file;
extern struct ModelAnim md5Anim; //this should be an array

extern bool animated;

extern struct ModelJoint * Skeleton;
extern struct ModelAnimInfo AnimInfo;

// vertex array related stuff
extern UInt32 MaxVerts;
extern UInt32 MaxTris;

extern vec3_t *vertexArray;
extern GLuint *vertexIndices;
*/

// Position
extern vec3_t UserPos;

// Fog
struct FogType * Fog;

bool SceneInitialize()
{
	// Terrain test
	TerrainEntity = TerrainCreate();

	if (TerrainEntity == NULL)
		return false;

	if (!TerrainInitialize(TerrainEntity->Attr.Terrain, TERRAIN_LOAD_TEXTURE, 0, 0, "data/terrain/heightmap.png"))
		return false;

	// Model test
	/*if (!ModelLoad("data/models/qshambler.md5mesh", &md5file))
		return false;

	ModelVertexAlloc();

	// Load anims
	if (!ModelAnimLoad("data/models/qshambler_walk.md5Anim", &md5Anim))
		return false;

	if (!ModelAnimCheck(&md5file, &md5Anim))
		return false;

	AnimInfo.MaxTime = 1.0f;*/

	// Load fog
	//Fog = FogCreate(GL_EXP, 0.5f, 0.5f, 0.3f, 1.0f, 0.35f, 1.0f, 1000.0f);
	//FogEnable(Fog);

	return true;
}

void SceneUpdate(struct Event * Evt)
{
	// Model test
	/*ModelAnimate(&md5Anim, &AnimInfo, (double)(SystemGetTime() * 0.0000001f));*/

	// Terrain test
	TerrainUpdateCameraAngle(TerrainEntity->Attr.Terrain, Evt, 1.0f);

	TerrainUpdateMovement(TerrainEntity->Attr.Terrain, Evt, 1.0f);
}

void SceneRender()
{
	/*UInt32 i;*/

	// Enable 3D rendering
	// OpenGLEnable3D();

	glEnable( GL_DEPTH_TEST );
	glEnable( GL_LIGHTING );
	glEnable( GL_LIGHT0 );
	glEnable( GL_NORMALIZE );
	glEnable( GL_COLOR_MATERIAL );

	//glPolygonMode( GL_FRONT_AND_BACK, GL_LINE );

	// FogEnable(Fog);

	// Terrain test
	TerrainRenderTest(TerrainEntity->Attr.Terrain);

	// Model test
	/*//glTranslatef(-TerrainCamera->Position.x + 15.0f, -TerrainCamera->Position.y - 15.0f, -TerrainCamera->Position.z + 15.0f);
	glTranslatef(5.0f - UserPos.x + (md5Anim.SkelFrames[AnimInfo.CurrFrame]->Pos.x * 0.03f),
				 0.0f - UserPos.y + (md5Anim.SkelFrames[AnimInfo.CurrFrame]->Pos.y * 0.03f),
				 5.0f - UserPos.z + (md5Anim.SkelFrames[AnimInfo.CurrFrame]->Pos.z * 0.03f));
	glRotatef(90.0f - TerrainCamera->HeadingDegrees, 0.0f, 1.0f, 0.0f);
	glRotatef(-90.0f, 1.0f, 0.0f, 0.0f);

	// if it is an animated mesh
	ModelDrawSkeleton(md5Anim.SkelFrames[AnimInfo.CurrFrame], md5Anim.JointsCount, 0.03f);
	// else if it is only a static mesh without animation
	// DrawSkeleton(md5file.baseSkel, md5file.JointsCount);

	glEnableClientState(GL_VERTEX_ARRAY);

	// Draw each mesh of the model 
	for (i = 0; i < md5file.MeshesCount; ++i)
	{
		// if it is an animated mesh
		ModelPrepareMesh(&md5file.Meshes[i], md5Anim.SkelFrames[AnimInfo.CurrFrame], 0.03f);
		// else if it is only a static mesh without animation
		// PrepareMesh(&md5file.meshes[i], md5file.baseSkel);

		glVertexPointer(3, GL_FLOAT, 0, vertexArray);

		glDrawElements(GL_TRIANGLES, md5file.Meshes[i].TrisCount * 3, GL_UNSIGNED_INT, vertexIndices);


    //glVertexPointer(3, GL_FLOAT, GLsizei(sizeof(Vertex)), md5file.meshes[i].verticespos);
    //glNormalPointer(GL_FLOAT, GLsizei(sizeof(Vertex)), mesh->verts[0].n);
    //glTexCoordPointer(2, GL_FLOAT, GLsizei(sizeof(Vertex)), mesh->verts[0].tc);

    //glDrawElements(GL_TRIANGLES, GLsizei(mesh->tris.size()*3), GL_UNSIGNED_INT, &mesh->tris[0]);
	}

	glDisableClientState(GL_VERTEX_ARRAY);*/

	//glPolygonMode( GL_FRONT_AND_BACK, GL_FILL );

	glDisable( GL_DEPTH_TEST );
	glDisable( GL_LIGHTING );
	glDisable( GL_LIGHT0 );
	glDisable( GL_NORMALIZE );
	glDisable( GL_COLOR_MATERIAL );
}

bool SceneDestroy()
{
	// Model test
	/*ModelDestroy(&md5file);

	ModelVertexDestroy();

	ModelAnimDestroy(&md5Anim);*/

	// Terrain test
	TerrainDestroy(TerrainEntity->Attr.Terrain);

	// Fog
	//FogDestroy(Fog);

	return true;
}