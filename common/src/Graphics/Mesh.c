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
#include <Graphics/Mesh.h>
#include <Graphics/Texture.h>
#include <Graphics/Device.h>

////////////////////////////////////////////////////////////
// Definitions
////////////////////////////////////////////////////////////
#define MESH_MATERIAL_INVALID   UINTEGER_MAX_RANGE

enum MeshLocationId
{
    MESH_POSITION_LOCATION_ID   = 0x00,
    MESH_TEX_COORD_LOCATION_ID  = 0x01,
    MESH_NORMAL_LOCATION_ID     = 0x02,

    MESH_LOCATION_ID_SIZE
};

////////////////////////////////////////////////////////////
// Member data
////////////////////////////////////////////////////////////
struct MeshEntryType
{
    uinteger IndexSize;
    uinteger BaseVertex;
    uinteger BaseIndex;
    uinteger MaterialIndex;
};

////////////////////////////////////////////////////////////
// Methods
////////////////////////////////////////////////////////////

////////////////////////////////////////////////////////////
/// Initialize a mesh entry
////////////////////////////////////////////////////////////
void MeshEntryInitialize(struct MeshEntryType * MeshEntry)
{
    if (MeshEntry)
    {
        MeshEntry->IndexSize = MeshEntry->BaseVertex = MeshEntry->BaseIndex = 0;
        MeshEntry->MaterialIndex = MESH_MATERIAL_INVALID;
    }
}

////////////////////////////////////////////////////////////
/// Initialize a basic static mesh
////////////////////////////////////////////////////////////
void MeshInitialize(struct MeshType * Mesh)
{
    if (Mesh)
    {
        // TODO: Texture list

        #if (MODEL_RENDER_DEFAULT == MODEL_RENDER_GL2)

            Mesh->EBO = 0;
            Mesh->VBO = 0;
            Mesh->UBO = 0;
            Mesh->UBOSize = 0;
            Mesh->BoneMatrixOffset = 0;

        #elif (MODEL_RENDER_DEFAULT == MODEL_RENDER_GL3)

            uinteger i;

            // Initialize buffers
            for (i = 0; i < MESH_VERTEX_BUFFER_ID_SIZE; ++i)
            {
                Mesh->Buffers[i] = 0;
            }

            // Initialize vertex array object
            Mesh->VAO = 0;

        #endif

        // Create texture list
        Mesh->TextureList = VectorNew(sizeof(struct Texture));

        // Create entry list
        Mesh->EntryList = VectorNew(sizeof(struct MeshEntryType));
    }
}

#if 0
////////////////////////////////////////////////////////////
/// Callback for on load static mesh loading
////////////////////////////////////////////////////////////
bool MeshOnLoadCallbackImpl(void * Model, struct ModelLoaderStaticOnLoadCallbackType * Data)
{
    if (Model && Data)
    {
        struct MeshType * Mesh = (struct MeshType *)Model;

        // Initialize meshes...?

    }
    /*
    bool InitFromScene(const aiScene* pScene, const std::string& Filename);
    void InitMesh(const aiMesh* paiMesh,
                  std::vector<Vector3f>& Positions,
                  std::vector<Vector3f>& Normals,
                  std::vector<Vector2f>& TexCoords,
                  std::vector<unsigned int>& Indices);

    bool InitMaterials(const aiScene* pScene, const std::string& Filename);
*/
}
#endif

////////////////////////////////////////////////////////////
/// Load a basic static mesh
////////////////////////////////////////////////////////////
bool MeshLoadFromFile(struct MeshType * Mesh, char * FileName)
{
    if (Mesh && FileName)
    {
        bool Result = false;

        // TODO: ALL

        // Clear mesh if it already exists
        MeshClear(Mesh);

        #if (MODEL_RENDER_DEFAULT == MODEL_RENDER_GL2)

            // ...

        #elif (MODEL_RENDER_DEFAULT == MODEL_RENDER_GL3)

            // Generate the vertex array object
            glGenVertexArrays(1, &Mesh->VAO);
            glBindVertexArray(Mesh->VAO);

            // Create buffers for vertex attributes
            glGenBuffers(MESH_VERTEX_BUFFER_ID_SIZE, Mesh->Buffers);

        #endif

        // Load static mesh from file
        #if 0
        Result = ModelLoaderLoadStaticFromFile((void *)Mesh, FileName, &MeshOnLoadCallbackImpl);
        #endif

        #if (MODEL_RENDER_DEFAULT == MODEL_RENDER_GL2)

            // ...

        #elif (MODEL_RENDER_DEFAULT == MODEL_RENDER_GL3)

            // Disable vertex array object
            glBindVertexArray(0);

        #endif


        return Result;
    }

	return false;
}

////////////////////////////////////////////////////////////
/// Clear a basic static mesh
////////////////////////////////////////////////////////////
void MeshClear(struct MeshType * Mesh)
{
    if (Mesh)
    {
        // TODO: Texture list

        #if (MODEL_RENDER_DEFAULT == MODEL_RENDER_GL2)

            DeviceGetExt()->glDeleteBuffersARB(1, &Mesh->EBO);

        #elif (MODEL_RENDER_DEFAULT == MODEL_RENDER_GL3)
            // Clear index buffer
            if (Mesh->Buffers[MESH_INDEX_BUFFER_ID] != 0)
            {
				DeviceGetExt()->glDeleteBuffersARB(MESH_VERTEX_BUFFER_ID_SIZE, Mesh->Buffers);
            }

            // Clear vertex array object
            if (Mesh->VAO != 0)
            {
                glDeleteVertexArrays(1, &Mesh->VAO);
                Mesh->VAO = 0;
            }
        #endif

        // Clear texture list
        VectorClear(Mesh->TextureList);

        // Clear entry list
        VectorClear(Mesh->EntryList);
    }
}

////////////////////////////////////////////////////////////
/// Destroy a basic static mesh
////////////////////////////////////////////////////////////
void MeshDestroy(struct MeshType * Mesh)
{
    if (Mesh)
    {
        // TODO: Texture list

        // Clear mesh
        MeshClear(Mesh);

        // Destroy texture list
        VectorDestroy(Mesh->TextureList);

        // Destroy entry list
        VectorDestroy(Mesh->EntryList);
    }
}

////////////////////////////////////////////////////////////
/// Render a basic static mesh
////////////////////////////////////////////////////////////
void MeshRender(struct MeshType * Mesh)
{
    if (Mesh)
    {
        // TODO: ALL

        #if (MODEL_RENDER_DEFAULT == MODEL_RENDER_GL2)

            // ...

        #elif (MODEL_RENDER_DEFAULT == MODEL_RENDER_GL3)
            uinteger i;

            // Bind vertex array object
            glBindVertexArray(Mesh->VAO);

            // Iterate through each mesh entry
            for (i = 0; i < VectorSize(Mesh->EntryList); ++i)
            {
                struct MeshEntryType * Entry = (struct MeshEntryType *)VectorAt(Mesh->EntryList, i);

                if (Entry->MaterialIndex < VectorSize(Mesh->TextureList))
                {
                    // Retrieve entry material index
                    struct Texture * MaterialTexture = (struct Texture *)VectorAt(Mesh->TextureList, Entry->MaterialIndex);

                    // Bind material texture
                    if (MaterialTexture)
                    {
                        glActiveTexture(GL_TEXTURE0);

                        TextureBind(MaterialTexture);
                    }

                    // Draw elements
                    glDrawElementsBaseVertex(GL_TRIANGLES,
                                             Entry->IndexSize,
                                             GL_UNSIGNED_INT,
                                             (void *)(sizeof(uinteger) * Entry->BaseIndex), // Not sure if this is legal
                                             Entry->BaseVertex);
                }
            }

            // Disable vertex array object
            glBindVertexArray(0);
        #endif
    }
}

////////////////////////////////////////////////////////////
/// Render a basic static mesh instanced
////////////////////////////////////////////////////////////
void MeshRenderInstanced(struct MeshType * Mesh,
    uinteger Instances, struct Matrix4f * MVPMatrixList, struct Matrix4f * WorldMatrixList)
{
    if (Mesh)
    {
        // TODO: ALL

        #if (MODEL_RENDER_DEFAULT == MODEL_RENDER_GL2)

            // ...

        #elif (MODEL_RENDER_DEFAULT == MODEL_RENDER_GL3)
            uinteger i;

            // Bind world view projection matrix list
            glBindBuffer(GL_ARRAY_BUFFER, Mesh->Buffers[MESH_WVP_MAT_BUFFER_ID]);
            glBufferData(GL_ARRAY_BUFFER, sizeof(struct Matrix4f) * Instances, MVPMatrixList, GL_DYNAMIC_DRAW);

            // Bind world matrix list
            glBindBuffer(GL_ARRAY_BUFFER, Mesh->Buffers[MESH_WORLD_MAT_BUFFER_ID]);
            glBufferData(GL_ARRAY_BUFFER, sizeof(struct Matrix4f) * Instances, WorldMatrixList, GL_DYNAMIC_DRAW);

            // Bind vertex array object
            glBindVertexArray(Mesh->VAO);

            // Iterate through each mesh entry
            for (i = 0; i < VectorSize(Mesh->EntryList); ++i)
            {
                struct MeshEntryType * Entry = (struct MeshEntryType *)VectorAt(Mesh->EntryList, i);

                if (Entry->MaterialIndex < VectorSize(Mesh->TextureList))
                {
                    // Retrieve entry material index
                    struct Texture * MaterialTexture = (struct Texture *)VectorAt(Mesh->TextureList, Entry->MaterialIndex);

                    // Bind material texture
                    if (MaterialTexture)
                    {
                        glActiveTexture(GL_TEXTURE0);

                        TextureBind(MaterialTexture);
                    }

                    // Draw elements instanced
                    glDrawElementsInstancedBaseVertex(GL_TRIANGLES,
                                                      Entry->IndexSize,
                                                      GL_UNSIGNED_INT,
                                                      (void *)(sizeof(uinteger) * Entry->BaseIndex), // Not sure if this is legal
                                                      Instances,
                                                      Entry->BaseVertex);
                }
            }

            // Disable vertex array object
            glBindVertexArray(0);
        #endif
    }
}
