#ifndef SCENE_SCENEGRAPH_H
#define SCENE_SCENEGRAPH_H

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

#endif // SCENE_SCENEGRAPH_H
