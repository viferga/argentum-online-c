#ifndef SCENE_SCENE_GRAPH_H
#define SCENE_SCENE_GRAPH_H

#include <Scene/Camera.h>
#include <Scene/Octree.h>
// #include <Scene/Sky.h>

struct SceneType
{
	struct CameraType * Camera;
	struct OctreeType * Octree;
//	struct SkyType	  *	Sky;
};

struct SceneType * SceneManagerCreate();

void SceneManagerDestroy(struct SceneType * Scene);

void SceneManagerReset(struct SceneType * Scene);

void SceneManagerRender(struct SceneType * Scene);

void SceneManagerUpdate(struct SceneType * Scene, float ElapsedTime);

void SceneManagerRenderDebug();

#endif // SCENE_SCENE_GRAPH_H