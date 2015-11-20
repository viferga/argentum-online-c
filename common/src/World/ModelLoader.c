/////////////////////////////////////////////////////////////////////////////
//  Argentum Online C by Parra Studios
//
//  A cross-platform mmorpg which keeps the original essence of
//  Argentum Online created by Pablo Ignacio Marquez (Gulfas Morgolock),
//  as combats, magics, guilds, although it has new implementations such as
//  3D graphics engine, new gameplay, and a better performance, among others.
//
//  Copyright (C) 2009-2015 Vicente Ferrer Garcia (Parra) - vic798@gmail.com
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

////////////////////////////////////////////////////////////
// Headers
////////////////////////////////////////////////////////////
#include <World/ModelLoader.h>
#include <World/ModelResource.h>

////////////////////////////////////////////////////////////
// Definitions
////////////////////////////////////////////////////////////

// ...

////////////////////////////////////////////////////////////
// Member data
////////////////////////////////////////////////////////////
typedef struct ModelLoadRegisterType
{
	Vector CallbackList;

} * ModelLoadRegisterType;

////////////////////////////////////////////////////////////
// Methods
////////////////////////////////////////////////////////////

////////////////////////////////////////////////////////////
///	Retreive the model register manager
////////////////////////////////////////////////////////////
static ModelLoadRegisterType ModelLoadRegister()
{
	static struct ModelLoadRegisterType Register = {
		ExprInit(CallbackList, NULL)
	};

	// Initialize register
	if (Register.CallbackList == NULL)
	{
		Register.CallbackList = VectorNew(sizeof(ModelLoadCallbackFunc));
	}

	return &Register;
}

////////////////////////////////////////////////////////////
/// Register on load callback
////////////////////////////////////////////////////////////
ModelLoadBuildType ModelLoadRegisterCallback(ModelLoadCallbackFunc Callback)
{
	if (Callback)
	{
		static struct ModelLoadBuildType Builder = {
			TypeInit(Build, &ModelLoadRegisterCallback)
		};

		if (ModelLoadRegister()->CallbackList)
		{
			// Register callback
			VectorPushBack(ModelLoadRegister()->CallbackList, &Callback);
		}

		return &Builder;
	}

	return NULL;
}

////////////////////////////////////////////////////////////
/// Unregister on load callback
////////////////////////////////////////////////////////////
void ModelLoadUnregisterCallback(ModelLoadCallbackFunc Callback)
{
	uinteger i;

	// Iterate through each callback
	for (i = 0; i < VectorSize(ModelLoadRegister()->CallbackList) && Callback != NULL; ++i)
	{
		ModelLoadCallbackFunc * Iterator = (ModelLoadCallbackFunc *)VectorAt(ModelLoadRegister()->CallbackList, i);

		if (Callback == *Iterator)
		{
			// Remove current callback
			VectorErase(ModelLoadRegister()->CallbackList, i);

			// Break
			Callback = NULL;
		}
	}

	// Clear callback list if empty
	if (VectorEmpty(ModelLoadRegister()->CallbackList))
	{
		VectorDestroy(ModelLoadRegister()->CallbackList);
	}
}

////////////////////////////////////////////////////////////
///	Execute all callbacks of the register manager
////////////////////////////////////////////////////////////
void ModelLoadRegisterExecute(struct ModelResourceImplType * ModelResource)
{
	if (ModelResource)
	{
		uinteger i;

		// Iterate through each callback
		for (i = 0; i < VectorSize(ModelLoadRegister()->CallbackList); ++i)
		{
			struct ModelLoadCallbackType OnLoadCallback;

			// Retreive the function callback
			OnLoadCallback.Func = VectorAtT(ModelLoadRegister()->CallbackList, i, ModelLoadCallbackFunc);

			// Set resource
			// ..


			// Execute the callback
			if (OnLoadCallback.Func(&OnLoadCallback) == false)
			{
				// Error
			}
		}
	}
}

////////////////////////////////////////////////////////////
/// Load model from file
////////////////////////////////////////////////////////////
bool ModelLoadFromFile(char * FileName)
{
	if (FileName)
	{
		FILE * File;

		if (fopen(&File, FileName, "rb"))
		{
			struct ModelResourceImplType ModelResource;

			// Parse model
			if (ModelResourceRead(&ModelResource, File))
			{
				// Load meshes
				if (ModelResource.Header->MeshSize > 0 && !ModelResourceLoadMeshes(&ModelResource))
				{
					return false;
				}

				// Load animations
				if (ModelResource.Header->AnimSize > 0 && !ModelResourceLoadAnims(&ModelResource))
				{
					return false;
				}

				// Load comments
				if (ModelResource.Header->CommentSize > 0)
				{
					// TODO
				}

				// Load extensions
				if (ModelResource.Header->ExtensionSize > 0)
				{
					// TODO
				}

				// Execute callbacks
				ModelLoadRegisterExecute(&ModelResource);

				// Clear model resource
				ModelResourceDestroy(&ModelResource);

				return true;
			}
			else
			{
				// Close file handle
				fclose(File);
			}
		}
	}

	return false;
}
