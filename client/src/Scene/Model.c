#include <Scene/Model.h>
#include <System/Memory/General.h>

void ModelGenerateSkeletonsForFrame(struct ModelType * Model, int32 FrameIndex);

struct ModelType * ModelCreate()
{
	struct ModelType * Model = (struct ModelType*)(Allocate(sizeof(struct ModelType)));

	if (!Model)
		return NULL;

	Model->AnimationName[0] = NULLCHAR;
	Model->Animation = NULL;
	Model->AnimCursor = 0.0f;

	Model->Joints = NULL;
	Model->JointCount = 0;

	Model->MeshName[0] = NULLCHAR;
	Model->Meshes = NULL;
	Model->MeshCount = 0;

	Model->ElementsSkin		= NULL;
	Model->VertexArraySkin  = NULL;
	Model->NormalArraySkin  = NULL;
	Model->TangentArraySkin = NULL;
	Model->TextureArraySkin = NULL;

	Model->ElementsVBO		= NULL;
	Model->VertexVBO		= NULL;
	Model->NormalVBO		= NULL;
	Model->TextureVBO		= NULL;

	Model->TangentLoc		= 0;

	return Model;
}

void ModelDestroy(struct ModelType * Model)
{
	// todo
	// remember, remove elementskin, vertexarrayskin, normalarray.. cuando ya no se necesiten
}
/*
bool ModelLoad(struct ModelType * Model, char * MeshPath, char * AnimationPath)
{
	if (ModelLoadMesh(Model, MeshPath) && ModelLoadShaders(Model))
	{
		ModelGenerateTangents(Model);
		ModelGenerateVBO(Model);

		if (Model->AnimationName[0] != NULLCHAR)
		{
			Model->Animation = (struct ModelAnimation*)Allocate(sizeof(struct ModelAnimation));

			// todo: set all animation struct -> null
			//Model->Animation
			
			if (!ModelLoadAnim(Model, AnimationPath))
			{
				return false;
			}

			ModelGenerateSkeletons(Model);
		}

		return true;
	}

	return false;
}
	// todo: material loader
*/

/*
void ModelDestroy(struct ModelType * Model)
{
	// delete meshes
	int i;
	for (i = 0; i < Model->meshesCount; i++)
	{
		if (Model->meshes[i]) {
			Deallocate(Model->meshes[i]);
			Model->meshes[i] = NULL;
		}
	}

	if (Model->meshes) {
		Deallocate(Model->meshes);
		Model->meshes = NULL;
	}

	// delete animations
	for (i = 0; i < Model->animsCount; i++)
	{
		if (Model->anims[i]) {
			Deallocate(Model->anims[i]);
			Model->anims[i] = NULL;
	}

	if (Model->anims) {
		Deallocate(Model->anims);
		Model->anims = NULL;
	}

	if (Model->joints) {
		Deallocate(Model->joints);
		Model->joints = NULL;
	}

	if (Model->vertsInfo) {
		Deallocate(Model->vertsInfo);
		Model->vertsInfo = NULL;
	}
}
/*
void ModelLoadMesh(struct ModelType * Model, char * Filename)
{

}

int ModelLoadAnim(struct ModelType * Model, char * Filename)
{

}

void ModelSetAnim(struct ModelType * Model, int animIndex, int frameIndex, float t)
{

}

void ModelSetFrame(struct ModelType * Model, int frameIndex)
{

}

void ModelAnimate(struct ModelType * Model, float dt)
{
	struct Anim * anim;
	int nextFrameIndex;
	
	if (Model->currAnim < 0 || Model->currAnim  > Model->animsCount || !Model->anims[Model->currAnim])
		return;

	anim = Model->anims[Model->currAnim];

	if (Model->currFrame < 0 || Model->currFrame >= anim->numFrames)
		return;

	// compute index of next frame
	nextFrameIndex = (Model->currFrame >= anim->numFrames - 1) ? 0 : Model->currFrame + 1;
	
	// update animation time
	Model->animTime += dt * (float)(anim->frameRate);
	
	if (Model->animTime > 1.0f) {
		while (Model->animTime > 1.0f)
			animTime -= 1.0f;
		
		//setFrame(nextFrameIndex);
		Model->currFrame = nextFrameIndex;
		nextFrameIndex = (Model->currFrame >= anim->numFrames - 1) ? 0 : Model->currFrame + 1;
	}
	/////////////////////////////////////////////////////////////////////////////////////////////////
	// make sure size of storage for interpolated frame is correct
  if ( int(interpFrame.joints.size()) != numJoints )
    interpFrame.joints.resize(numJoints);

  ///// now interpolate between the two frames /////

  Frame &frame     = anim->frames[currFrame],
        &nextFrame = anim->frames[nextFrameIndex];

  // interpolate between the joints of the current frame and those of the next
  // frame and store them in interpFrame
  for ( int i=0; i < numJoints; i++ ) {
    Joint &interpJoint = interpFrame.joints[i];

    // linearly interpolate between joint positions
    float *pos1 = frame.joints[i].pos,
          *pos2 = nextFrame.joints[i].pos;
    interpJoint.pos[0] = pos1[0] + animTime*(pos2[0] - pos1[0]);
    interpJoint.pos[1] = pos1[1] + animTime*(pos2[1] - pos1[1]);
    interpJoint.pos[2] = pos1[2] + animTime*(pos2[2] - pos1[2]);

    interpJoint.quat = slerp(frame.joints[i].quat,
                             nextFrame.joints[i].quat,
                             animTime);
  }

  buildVerts(interpFrame);
  buildTBN();*/
//}

//void ModelRemoveRootTranslation(struct ModelType * Model)
//{

//}

void ModelGenerateSkeletons(struct ModelType * Model)
{
	uint32 i;

	//for (i = 0; i < Model->Animation[m].FrameCount; i++)
	//{
	//	generateSkeletonsForFrame(i);
	//}
}