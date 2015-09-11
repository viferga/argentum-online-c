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

////////////////////////////////////////////////////////////
// Headers
////////////////////////////////////////////////////////////
#include <World/Terrain.h>
#include <World/Camera.h>
#include <Math/General.h>
#include <Graphics/Device.h>

////////////////////////////////////////////////////////////
// Definitions
////////////////////////////////////////////////////////////
#define TERRAIN_RENDER_QUADTREE_FACTOR			4
#define TERRAIN_RENDER_INVALID_VERTEX_INDEX		UINT16_SUFFIX(0xFFFF)
#define TERRAIN_RENDER_VERTEX_STRIDE			8

////////////////////////////////////////////////////////////
// Type definitions
////////////////////////////////////////////////////////////
typedef enum
{
	TERRAIN_RENDER_PATCH_ERROR_MAX = 0x00,
	TERRAIN_RENDER_PATCH_ERROR_AVERAGE = 0x01
} TerrainRenderPatchErrorComputeType;

////////////////////////////////////////////////////////////
// Macros
////////////////////////////////////////////////////////////

////////////////////////////////////////////////////////////
///	Return a pointer to the vertex array for a patch
////////////////////////////////////////////////////////////
#define TerrainRenderPatchVertexPtr(RenderData, Node)		(RenderData->PatchVertexPtr + Node)

////////////////////////////////////////////////////////////
///	Return a pointer to the index array for a patch
////////////////////////////////////////////////////////////
#define TerrainRenderPatchIndexPtr(RenderData, Node)		(RenderData->PatchIndexPtr + Node)

////////////////////////////////////////////////////////////
// Method prototypes
////////////////////////////////////////////////////////////

////////////////////////////////////////////////////////////
/// Create render component in a entity terrain
////////////////////////////////////////////////////////////
struct EntityType * TerrainRenderCreate(struct EntityType * Entity);

////////////////////////////////////////////////////////////
/// Destroy a terrain render component
////////////////////////////////////////////////////////////
void TerrainRenderDestroy(struct EntityType * Entity);

////////////////////////////////////////////////////////////
/// Render a terrain
////////////////////////////////////////////////////////////
void TerrainRender(struct EntityType * Entity);

////////////////////////////////////////////////////////////
/// Set current reference to camera
////////////////////////////////////////////////////////////
void TerrainRenderSetCameraTarget(struct EntityType * Entity, EntityIdType CameraId);

////////////////////////////////////////////////////////////
/// Set the error metric for the current field of view and window height
////////////////////////////////////////////////////////////
void TerrainRenderSetErrorMetric(struct EntityType * Entity, float FovX, uinteger Height);

////////////////////////////////////////////////////////////
/// Create the patch error arrays
////////////////////////////////////////////////////////////
void TerrainRenderPatchErrorInitialize(struct EntityType * Entity);

////////////////////////////////////////////////////////////
/// Create the index array that will be used to access
///	patch vertex arrays in row major order
////////////////////////////////////////////////////////////
void TerrainRenderPatchIndexInitialize(struct TerrainComponentBaseData * BaseData, struct TerrainComponentRenderData * RenderData);

////////////////////////////////////////////////////////////
/// Create the vertex array with vertexes in mip level order
////////////////////////////////////////////////////////////
void TerrainRenderPatchVertexInitialize(struct TerrainComponentBaseData * BaseData, struct TerrainComponentRenderData * RenderData,
	uinteger NodeIndex, uinteger Left, uinteger Right, uinteger Top, uinteger Bottom, float * VertexArray);

////////////////////////////////////////////////////////////
/// Return the cached vertex array for a patch
////////////////////////////////////////////////////////////
float * TerrainRenderPatchVertex(struct TerrainComponentBaseData * BaseData, struct TerrainComponentRenderData * RenderData,
	uinteger NodeIndex, uinteger Left, uinteger Right, uinteger Top, uinteger Bottom);

////////////////////////////////////////////////////////////
/// Set the geo-mip level for the visible parts of the terrain
////////////////////////////////////////////////////////////
void TerrainRenderSetMipLevel(struct EntityType * Entity);

////////////////////////////////////////////////////////////
/// Force all patches to a given geo-mip level
////////////////////////////////////////////////////////////
void TerrainRenderForceMipLevel(struct EntityType * Entity, uinteger Level);

////////////////////////////////////////////////////////////
/// Initialize terrain render quadtree
////////////////////////////////////////////////////////////
void TerrainRenderQuadtreeInitialize(struct EntityType * Entity);

////////////////////////////////////////////////////////////
// Methods
////////////////////////////////////////////////////////////

////////////////////////////////////////////////////////////
/// Initialize terrain render components
////////////////////////////////////////////////////////////
bool TerrainFactoryInitializeRender()
{
	if (!EntityFactoryCreateComponents(TerrainFactoryGet(),
		COMPONENT_DATA_RENDER, sizeof(struct TerrainComponentRenderData)))
	{
		// Error: Invalid render allocation
		return false;
	}

	return true;
}

////////////////////////////////////////////////////////////
/// Destroy render component pool of terrain factory
////////////////////////////////////////////////////////////
void TerrainFactoryDestroyRender()
{
	// Destroy render components
	EntityFactoryDestroyComponents(TerrainFactoryGet(), COMPONENT_DATA_RENDER);
}

////////////////////////////////////////////////////////////
/// Return the terrain render implementation attributes
////////////////////////////////////////////////////////////
const struct ComponentRenderType * TerrainComponentRenderAttr()
{
	static const struct TerrainComponentRenderType TerrainComponentRenderImplAttr = {
		TypeInit(SetCameraTarget, &TerrainRenderSetCameraTarget),
		TypeInit(SetErrorMetric, &TerrainRenderSetErrorMetric),
		TypeInit(PatchErrorInitialize, &TerrainRenderPatchErrorInitialize),
		TypeInit(SetMipLevel, &TerrainRenderSetMipLevel),
		TypeInit(ForceMipLevel, &TerrainRenderForceMipLevel),
		TypeInit(QuadtreeInitialize, &TerrainRenderQuadtreeInitialize),
	};

	static const struct ComponentRenderType TerrainComponentRenderAttr = {
        TypeInit(Draw, &TerrainRender),
        TypeInit(TypeImpl, (const void *)&TerrainComponentRenderImplAttr)
	};

	return (const void *)&TerrainComponentRenderAttr;
}

////////////////////////////////////////////////////////////
/// Return the terrain render implementation
////////////////////////////////////////////////////////////
const struct ComponentImplType * TerrainComponentRenderImpl()
{
	static const struct ComponentImplType TerrainComponentRenderTypeImpl = {
		ExprInit(Base, TypeInit(Create, &TerrainRenderCreate), TypeInit(Destroy, &TerrainRenderDestroy)),
		TypeInit(Type, COMPONENT_TYPE_RENDER),
		UnionInit(Attributtes, Render, &TerrainComponentRenderAttr)
	};

	return &TerrainComponentRenderTypeImpl;
}

////////////////////////////////////////////////////////////
/// Create render component in a entity terrain
////////////////////////////////////////////////////////////
struct EntityType * TerrainRenderCreate(struct EntityType * Entity)
{
	if (Entity)
	{
		// Obtain render component data reference
		struct ComponentType * Render = EntityComponentRender(Entity);
		struct TerrainComponentRenderData * RenderData = ComponentDataDerived(Render, struct TerrainComponentRenderData);


        // ...


		return Entity;
	}

	return NULL;
}

////////////////////////////////////////////////////////////
/// Destroy a terrain render component
////////////////////////////////////////////////////////////
void TerrainRenderDestroy(struct EntityType * Entity)
{
	if (Entity)
	{
		// Get render component
		struct ComponentType * Render = EntityComponentRender(Entity);
		struct TerrainComponentRenderData * RenderData = ComponentDataDerived(Render, struct TerrainComponentRenderData);


		// ...


	}
}

////////////////////////////////////////////////////////////
/// Render a terrain
////////////////////////////////////////////////////////////
void TerrainRender(struct EntityType * Entity)
{
	if (Entity)
	{
		// Get base component and obtain data reference
		struct ComponentType * Base = EntityComponentBase(Entity);
		struct TerrainComponentBaseData * BaseData = ComponentDataDerived(Base, struct TerrainComponentBaseData);

		// Get render component and obtain data reference
		struct ComponentType * Render = EntityComponentRender(Entity);
		struct TerrainComponentRenderData * RenderData = ComponentDataDerived(Render, struct TerrainComponentRenderData);

		// Get transform component and obtain data reference
		struct ComponentType * Transform = EntityComponentTransform(Entity);
		struct ComponentTransformData * TransformData = ComponentDataTransform(Transform);

		// Get collision sphere component and obtain data reference
		struct ComponentType * Collision = EntityComponentCollision(Entity);
		struct TerrainComponentCollisionData * CollisionData = ComponentDataDerived(Collision, struct TerrainComponentCollisionData);


        // ...


	}
}

////////////////////////////////////////////////////////////
/// Set current reference to camera
////////////////////////////////////////////////////////////
void TerrainRenderSetCameraTarget(struct EntityType * Entity, EntityIdType CameraId)
{
	if (Entity && EntityGet(ENTITY_TYPE_CAMERA, CameraId))
	{
		// Get render component and obtain data reference
		struct ComponentType * Render = EntityComponentRender(Entity);
		struct TerrainComponentRenderData * RenderData = ComponentDataDerived(Render, struct TerrainComponentRenderData);

		// Set the camera id
		RenderData->CameraEntityId = CameraId;
	}
}

////////////////////////////////////////////////////////////
/// Set the error metric for the current field of view and window height
////////////////////////////////////////////////////////////
void TerrainRenderSetErrorMetric(struct EntityType * Entity, float FovX, uinteger Height)
{
	if (Entity)
	{
		// Get render component and obtain data reference
		struct ComponentType * Render = EntityComponentRender(Entity);
		struct TerrainComponentRenderData * RenderData = ComponentDataDerived(Render, struct TerrainComponentRenderData);

		FovX = clamp(FovX, 0.0f, 179.99f);

		RenderData->ErrorMetric = (float)tan(degtorad(FovX / 2.0f)) / (float)Height;
	}
}

////////////////////////////////////////////////////////////
/// Return number of vertex for a patch size at desired mip level
////////////////////////////////////////////////////////////
uinteger TerrainRenderPatchVertexSize(struct TerrainComponentBaseData * BaseData, uinteger Level)
{
	if (BaseData)
	{
		return sqr((BaseData->PatchSize >> Level) + 1);
	}

	return TERRAIN_RENDER_TRIANGLE_SIZE_INVALID;
}

////////////////////////////////////////////////////////////
/// Return number of triangles for a patch size at desired mip level
////////////////////////////////////////////////////////////
uinteger TerrainRenderPatchTriangleSize(struct TerrainComponentBaseData * BaseData, uinteger Level)
{
	if (BaseData)
	{
		return sqr(BaseData->PatchSize >> Level) * 2;
	}

	return TERRAIN_RENDER_VERTEX_SIZE_INVALID;
}

////////////////////////////////////////////////////////////
/// Return a pointer to the patch
////////////////////////////////////////////////////////////
struct TerrainPatchRenderData * TerrainRenderPatch(struct TerrainComponentBaseData * BaseData, struct TerrainComponentRenderData * RenderData, uinteger X, uinteger Y)
{
	if (BaseData && RenderData)
	{
		return &RenderData->Patches[X + Y * BaseData->PatchTile * BaseData->HeightMapTile];
	}

	return NULL;
}

////////////////////////////////////////////////////////////
/// Return a pointer to the error array
////////////////////////////////////////////////////////////
float * TerrainRenderPatchError(struct TerrainComponentRenderData * RenderData, uinteger Node)
{
	if (RenderData)
	{
		return (float *)(((uint8 *)RenderData->PatchErrorArray) + Node * RenderData->PatchErrorArraySize);
	}

	return NULL;
}

////////////////////////////////////////////////////////////
/// Calculate the error for a patch at a given level
////////////////////////////////////////////////////////////
float TerrainRenderPatchErrorCompute(struct TerrainComponentBaseData * BaseData, struct TerrainComponentRenderData * RenderData,
	uinteger Level, float * VertexArray, TerrainRenderPatchErrorComputeType ComputeType)
{
	if (BaseData && RenderData && Level > 0 && VertexArray)
	{
		uinteger Count = 0;
		uinteger Step = 1 << Level;
		float Error = 0.0f;
		uinteger i0, i1, i2, j0, j1, j2;

		for (j0 = 0; j0 < BaseData->PatchSize; j0 = j1)
		{
			uinteger LimitX, LimitY;

			j1 = j0 + Step;

			if (j1 == BaseData->PatchSize)
			{
				LimitY = Step + 1;
			}
			else
			{
				LimitY = Step;
			}

			for (i0 = 0; i0 < BaseData->PatchSize; i0 = i1)
			{
				float HeightMapZ[TERRAIN_RENDER_QUADTREE_FACTOR];
				float LeftEdgeZ, RightEdgeZ;
				float LeftLerpedEdgeZ, RightLerpedEdgeZ;
				float InterpolantZ, LerpedZ, RealZ;

				i1 = i0 + Step;

				if (i1 == BaseData->PatchSize)
				{
					LimitX = Step + 1;
				}
				else
				{
					LimitX = Step;
				}

				// Heightmap z for patch points for mip level
				HeightMapZ[0] = VertexArray[TERRAIN_RENDER_VERTEX_STRIDE * RenderData->PatchIndex[j0 * (BaseData->PatchSize + 1) + i0] + 2];
				HeightMapZ[1] = VertexArray[TERRAIN_RENDER_VERTEX_STRIDE * RenderData->PatchIndex[j1 * (BaseData->PatchSize + 1) + i0] + 2];
				HeightMapZ[2] = VertexArray[TERRAIN_RENDER_VERTEX_STRIDE * RenderData->PatchIndex[j0 * (BaseData->PatchSize + 1) + i1] + 2];
				HeightMapZ[3] = VertexArray[TERRAIN_RENDER_VERTEX_STRIDE * RenderData->PatchIndex[j1 * (BaseData->PatchSize + 1) + i1] + 2];

				// Left & right edge interpolants
				LeftEdgeZ = (HeightMapZ[1] - HeightMapZ[0]) / (float)Step;
				RightEdgeZ = (HeightMapZ[3] - HeightMapZ[2]) / (float)Step;

				for (j2 = 0; j2 < LimitY; ++j2)
				{
					// Lerped left & right edge z
					LeftLerpedEdgeZ = HeightMapZ[0] + (float)j2 * LeftEdgeZ;
					RightLerpedEdgeZ = HeightMapZ[2] + (float)j2 * RightEdgeZ;

					InterpolantZ = (RightLerpedEdgeZ - LeftLerpedEdgeZ) / (float)Step;

					for (i2 = 0; i2 < LimitX; ++i2)
					{
						// Lerped z for patch point
						LerpedZ = LeftLerpedEdgeZ + (float)i2 * InterpolantZ;

						// Real heightmap z for patch point
						RealZ = VertexArray[TERRAIN_RENDER_VERTEX_STRIDE * RenderData->PatchIndex[(j0 + j2) * (BaseData->PatchSize + 1) + i0 + i2] + 2];

						if (ComputeType == TERRAIN_RENDER_PATCH_ERROR_MAX)
						{
							// Max error
							if ((float)fabs(LerpedZ - RealZ) > Error)
								Error = (float)fabs(LerpedZ - RealZ);
						}
						else if (ComputeType == TERRAIN_RENDER_PATCH_ERROR_AVERAGE)
						{
							// Average error
							Error += (float)fabs(LerpedZ - RealZ);
							++Count;
						}
					}
				}
			}
		}

		if (ComputeType == TERRAIN_RENDER_PATCH_ERROR_AVERAGE)
		{
			if (Count > 0)
				Error /= (float)Count;
		}

		return Error;
	}

	return 0.0f;
}

////////////////////////////////////////////////////////////
/// Recursively create the patch error arrays
////////////////////////////////////////////////////////////
void TerrainRenderPatchErrorInitializeRecursive(struct TerrainComponentBaseData * BaseData, struct TerrainComponentRenderData * RenderData,
	uinteger NodeIndex, uinteger Left, uinteger Right, uinteger Top, uinteger Bottom)
{
	if (RenderData)
	{
		if (Left - Right > BaseData->PatchSize)
		{
			// Node case, recurse until leafs
			uinteger X, Y;

			X = (Left + Right) >> 1;
			Y = (Top + Bottom) >> 1;

			TerrainRenderPatchErrorInitializeRecursive(BaseData, RenderData, TerrainQuadtreeBottomLeft(NodeIndex), Left, X, Top, Y);
			TerrainRenderPatchErrorInitializeRecursive(BaseData, RenderData, TerrainQuadtreeBottomRight(NodeIndex), X, Right, Top, Y);
			TerrainRenderPatchErrorInitializeRecursive(BaseData, RenderData, TerrainQuadtreeTopLeft(NodeIndex), Left, X, Y, Bottom);
			TerrainRenderPatchErrorInitializeRecursive(BaseData, RenderData, TerrainQuadtreeTopRight(NodeIndex), X, Right, Y, Bottom);
		}
		else
		{
			// Leaf case, set up patch vertex
			float * VertexArray = TerrainRenderPatchVertex(BaseData, RenderData, NodeIndex, Left, Right, Top, Bottom);
			float * ErrorArray = TerrainRenderPatchError(RenderData, NodeIndex);
			uinteger Level = 0;

			ErrorArray[Level++] = 0.0f;

			while (Level < RenderData->PatchLevels)
			{
				float Error = TerrainRenderPatchErrorCompute(BaseData, RenderData, Level, VertexArray, TERRAIN_RENDER_PATCH_ERROR_MAX);

				ErrorArray[Level] = ErrorArray[Level - 1];

				if (Error > ErrorArray[Level])
				{
					ErrorArray[Level] = Error;
				}

				++Level;
			}
		}
	}
}

////////////////////////////////////////////////////////////
/// Create the patch error arrays
////////////////////////////////////////////////////////////
void TerrainRenderPatchErrorInitialize(struct EntityType * Entity)
{
	if (Entity)
	{
		// Get base component and obtain data reference
		struct ComponentType * Base = EntityComponentBase(Entity);
		struct TerrainComponentBaseData * BaseData = ComponentDataDerived(Base, struct TerrainComponentBaseData);

		// Get render component and obtain data reference
		struct ComponentType * Render = EntityComponentRender(Entity);
		struct TerrainComponentRenderData * RenderData = ComponentDataDerived(Render, struct TerrainComponentRenderData);

		TerrainRenderPatchErrorInitializeRecursive(BaseData, RenderData,
			0,
			0, BaseData->HeightMapSize,
			0, BaseData->HeightMapSize);
	}
}

////////////////////////////////////////////////////////////
/// Create the index array that will be used to access
///	patch vertex arrays in row major order
////////////////////////////////////////////////////////////
void TerrainRenderPatchIndexInitialize(struct TerrainComponentBaseData * BaseData, struct TerrainComponentRenderData * RenderData)
{
	uinteger Step = BaseData->PatchSize;
	uinteger i;

	// Initialize all index
	for (i = 0; i < sqr(BaseData->PatchSize + 1); ++i)
	{
		RenderData->PatchIndex[i] = TERRAIN_RENDER_INVALID_VERTEX_INDEX;
	}

	// Convert to row major order
	while (Step > 0)
	{
		uinteger j, k = 0;

		for (j = 0; j <= BaseData->PatchSize; j += Step)
		{
			for (i = 0; i <= BaseData->PatchSize; i += Step)
			{
				uint16 * Index = &RenderData->PatchIndex[j * (BaseData->PatchSize + 1) + i];

				if (*Index == TERRAIN_RENDER_INVALID_VERTEX_INDEX)
				{
					*Index = k++;
				}
			}
		}

		Step >>= 1;
	}

}

////////////////////////////////////////////////////////////
/// Create the vertex array with vertexes in mip level order
////////////////////////////////////////////////////////////
void TerrainRenderPatchVertexInitialize(struct TerrainComponentBaseData * BaseData, struct TerrainComponentRenderData * RenderData,
	uinteger NodeIndex, uinteger Left, uinteger Right, uinteger Top, uinteger Bottom, float * VertexArray)
{
	if (BaseData && RenderData && VertexArray)
	{
		float TextureScale = (float)(RenderData->TextureTile / BaseData->HeightMapSize);
		float BaseTextureScale = (float)(RenderData->BaseTextureTile / BaseData->HeightMapSize);
		uinteger CoordS = Left % (BaseData->HeightMapSize / RenderData->TextureTile);
		uinteger CoordT = Top % (BaseData->HeightMapSize / RenderData->TextureTile);
		uint8 * HeightMap = NULL;
		uinteger i, j;

		if (BaseData->HeightMap)
		{
			HeightMap = &BaseData->HeightMap[Left + Top * (BaseData->HeightMapSize + 1)];
		}

		for (j = 0; j <= BaseData->PatchSize; ++j)
		{
			for (i = 0; i <= BaseData->PatchSize; ++i)
			{
				uinteger k = RenderData->PatchIndex[j * (BaseData->PatchSize + 1) + i];
				struct Vector3f Vertex;

				Vertex.x = (float)(i + Left);
				Vertex.y = (float)(j + Top);

				// Texture 0
				VertexArray[TERRAIN_RENDER_VERTEX_STRIDE * k + 4] = (CoordS + i) * TextureScale;
				VertexArray[TERRAIN_RENDER_VERTEX_STRIDE * k + 5] = (CoordT + j) * TextureScale;

				// Texture 1
				VertexArray[TERRAIN_RENDER_VERTEX_STRIDE * k + 6] = Vertex.x * BaseTextureScale;
				VertexArray[TERRAIN_RENDER_VERTEX_STRIDE * k + 7] = Vertex.y * BaseTextureScale;

				// Height vertex
				if (HeightMap)
				{
					Vertex.z = HeightMap[j * (BaseData->HeightMapSize + 1) + i];
				}
				else
				{
					Vertex.z = 0.0f;
				}

				// Scale the vector
				Vector3fMultiplyVectorEx(&Vertex, &Vertex, &BaseData->Scale);

				// Copy the vertex to the array
				VertexArray[TERRAIN_RENDER_VERTEX_STRIDE * k + 0] = Vertex.x;
				VertexArray[TERRAIN_RENDER_VERTEX_STRIDE * k + 1] = Vertex.y;
				VertexArray[TERRAIN_RENDER_VERTEX_STRIDE * k + 2] = Vertex.z;
			}
		}
	}
}

////////////////////////////////////////////////////////////
/// Return the cached vertex array for a patch
////////////////////////////////////////////////////////////
float * TerrainRenderPatchVertex(struct TerrainComponentBaseData * BaseData, struct TerrainComponentRenderData * RenderData,
	uinteger NodeIndex, uinteger Left, uinteger Right, uinteger Top, uinteger Bottom)
{
	if (BaseData && RenderData)
	{
		struct CacheObjectType ** Object = TerrainRenderPatchVertexPtr(RenderData, NodeIndex);
		float * VertexArray;

		// todo: don't always use level 0, check error array first to get
		//		lowest mip level needed, don't forget dependence of build error
		//		array on get vertex array

		// Check if this cache object is valid
		if (*Object == NULL || (*Object)->Owner != Object)
		{
			// Stride = 8 for vertex array (incl 2 sets of texture coords)
			uinteger Size = (TerrainRenderPatchVertexSize(BaseData, 0) * TERRAIN_RENDER_VERTEX_STRIDE * sizeof(float));

			// Allocate cache object
			VertexArray = (float *)CacheAllocate(&RenderData->PatchVertexCache, Size, Object);

			// Rebuild array
			if (VertexArray != NULL)
			{
				// todo: replace '/ Size' and '% Size' with shift and mask (in whole code)
				Left %= BaseData->HeightMapSize;
				Right %= BaseData->HeightMapSize;
				Top %= BaseData->HeightMapSize;
				Bottom %= BaseData->HeightMapSize;

				// Initialize vertex array
				TerrainRenderPatchVertexInitialize(BaseData, RenderData,
					NodeIndex, Left, Right, Top, Bottom, VertexArray);
			}
		}
		else
		{
			VertexArray = (float *)((*Object)->Data);
		}

		return VertexArray;
	}

	return NULL;
}

////////////////////////////////////////////////////////////
/// Write a horizontal triangle strip into a patch index array
////////////////////////////////////////////////////////////
static uinteger TerrainRenderPatchIndexStripAcross(uint16 * PatchIndex, uinteger PatchSize,
	uint16 * TriangleIndex, uinteger * Index, uinteger X, uinteger Y, uinteger Step, uinteger End)
{
	uint16 TriangleCount = 0;
	uinteger i, j0 = Y, j1 = Y + Step, k = *Index;

	for (i = X; i < End; i += Step)
	{
		TriangleIndex[k++] = PatchIndex[j1 * (PatchSize + 1) + i];
		TriangleIndex[k++] = PatchIndex[j0 * (PatchSize + 1) + i];
		TriangleIndex[k++] = PatchIndex[j1 * (PatchSize + 1) + i + Step];
		
		TriangleIndex[k++] = PatchIndex[j0 * (PatchSize + 1) + i + Step];
		TriangleIndex[k] = TriangleIndex[k - 2];
		k++;
		TriangleIndex[k] = TriangleIndex[k - 4];
		k++;

		TriangleCount += 2;
	}

	*Index = k;

	return TriangleCount;
}

////////////////////////////////////////////////////////////
/// Write a vertical triangle strip into a patch index array
////////////////////////////////////////////////////////////
static uint16 TerrainRenderPatchIndexStripDown(uint16 * PatchIndex, uinteger PatchSize,
	uint16 * TriangleIndex, uinteger * Index, uinteger X, uinteger Y, uinteger Step, uinteger End)
{
	uint16 TriangleCount = 0;
	uinteger i0 = X, i1 = X + Step, j, k = *Index;

	for (j = Y; j < End; j += Step)
	{
		TriangleIndex[k++] = PatchIndex[j * (PatchSize + 1) + i0];
		TriangleIndex[k++] = PatchIndex[j * (PatchSize + 1) + i1];
		TriangleIndex[k++] = PatchIndex[(j + Step) * (PatchSize + 1) + i0];

		TriangleIndex[k++] = PatchIndex[(j + Step) * (PatchSize + 1) + i1];
		TriangleIndex[k] = TriangleIndex[k - 2];
		k++;
		TriangleIndex[k] = TriangleIndex[k - 4];
		k++;

		TriangleCount += 2;
	}

	*Index = k;

	return TriangleCount;
}

////////////////////////////////////////////////////////////
/// Write the bottom row of triangle fans into a patch
/// index array, to glue the patch to a neighbour at
/// a higher mip level
////////////////////////////////////////////////////////////
static uint16 TerrainRenderPatchIndexFansBottom(uint16 * PatchIndex, uinteger PatchSize,
	uint16 * TriangleIndex, uinteger * Index, uinteger MinLevel, uinteger MaxLevel)
{
	uint16 TriangleCount = 0;
	uinteger MaxStep = 1 << MaxLevel;
	uinteger MinStep = 1 << MinLevel;
	uinteger i = 0, k = *Index;

	while (i < PatchSize)
	{
		uinteger j0, j1;

		for (j0 = MinStep, j1 = 2 * MinStep; j0 < (i + MaxStep) && j0 < (PatchSize - MinStep); j1 += MinStep)
		{
			TriangleIndex[k++] = PatchIndex[i];
			TriangleIndex[k++] = PatchIndex[MinStep * (PatchSize + 1) + j1];
			TriangleIndex[k++] = PatchIndex[MinStep * (PatchSize + 1) + j0];

			j0 = j1;

			++TriangleCount;
		}

		TriangleIndex[k++] = PatchIndex[i];
		i += MaxStep;
		TriangleIndex[k++] = PatchIndex[i];
		TriangleIndex[k++] = PatchIndex[MinStep * (PatchSize + 1) + j0];

		++TriangleCount;
	}

	*Index = k;

	return TriangleCount;
}

////////////////////////////////////////////////////////////
/// Write the top row of triangle fans into a patch
/// index array, to glue the patch to a neighbour at
/// a higher mip level
////////////////////////////////////////////////////////////
static uint16 TerrainRenderPatchIndexFansTop(uint16 * PatchIndex, uinteger PatchSize,
	uint16 * TriangleIndex, uinteger * Index, uinteger MinLevel, uinteger MaxLevel)
{
	uint16 TriangleCount = 0;
	uinteger MaxStep = 1 << MaxLevel;
	uinteger MinStep = 1 << MinLevel;
	uinteger i = 0, k = *Index;

	while (i < PatchSize)
	{
		uinteger PatchSizeSqr = sqr(PatchSize);
		uinteger j0, j1;

		for (j0 = MinStep, j1 = 2 * MinStep; j0 < (i + MaxStep) && j0 < (PatchSize - MinStep); j1 += MinStep)
		{
			TriangleIndex[k++] = PatchIndex[PatchSizeSqr + PatchSize + i];
			TriangleIndex[k++] = PatchIndex[(PatchSize - MinStep) * (PatchSize + 1) + j0];
			TriangleIndex[k++] = PatchIndex[(PatchSize - MinStep) * (PatchSize + 1) + j1];

			j0 = j1;

			++TriangleCount;
		}

		TriangleIndex[k++] = PatchIndex[PatchSizeSqr + PatchSize + i];
		TriangleIndex[k++] = PatchIndex[(PatchSize - MinStep) * (PatchSize + 1) + j0];
		i += MaxStep;
		TriangleIndex[k++] = PatchIndex[PatchSizeSqr + PatchSize + i];

		++TriangleCount;
	}

	*Index = k;

	return TriangleCount;
}

////////////////////////////////////////////////////////////
/// Write the right column of triangle fans into a patch
/// index array, to glue the patch to a neighbour at
/// a higher mip level
////////////////////////////////////////////////////////////
static uint16 TerrainRenderPatchIndexFansRight(uint16 * PatchIndex, uinteger PatchSize,
	uint16 * TriangleIndex, uinteger * Index, uinteger MinLevel, uinteger MaxLevel)
{
	uint16 TriangleCount = 0;
	uinteger MaxStep = 1 << MaxLevel;
	uinteger MinStep = 1 << MinLevel;
	uinteger i = 0, k = *Index;

	while (i < PatchSize)
	{
		uinteger j0, j1;

		for (j0 = MinStep, j1 = 2 * MinStep; j0 < (i + MaxStep) && j0 < (PatchSize - MinStep); j1 += MinStep)
		{
			TriangleIndex[k++] = PatchIndex[PatchSize + i * (PatchSize + 1)];
			TriangleIndex[k++] = PatchIndex[PatchSize - MinStep + (PatchSize + 1) * j1];
			TriangleIndex[k++] = PatchIndex[PatchSize - MinStep + (PatchSize + 1) * j0];

			j0 = j1;

			++TriangleCount;
		}

		TriangleIndex[k++] = PatchIndex[PatchSize + i * (PatchSize + 1)];
		i += MaxStep;
		TriangleIndex[k++] = PatchIndex[PatchSize + i * (PatchSize + 1)];
		TriangleIndex[k++] = PatchIndex[PatchSize - MinStep * j0 * (PatchSize + 1)];

		++TriangleCount;
	}

	*Index = k;

	return TriangleCount;
}

////////////////////////////////////////////////////////////
///	Write the left column of triangle fans into a patch
/// index array, to glue the patch to a neighbour at
/// a higher mip level
////////////////////////////////////////////////////////////
static uint16 TerrainRenderPatchIndexFansLeft(uint16 * PatchIndex, uinteger PatchSize,
	uint16 * TriangleIndex, uinteger * Index, uinteger MinLevel, uinteger MaxLevel)
{
	uint16 TriangleCount = 0;
	uinteger MaxStep = 1 << MaxLevel;
	uinteger MinStep = 1 << MinLevel;
	uinteger i = 0, k = *Index;

	while (i < PatchSize)
	{
		uinteger j0, j1;

		for (j0 = MinStep, j1 = 2 * MinStep; j0 < (i + MaxStep) && j0 < (PatchSize - MinStep); j1 += MinStep)
		{
			TriangleIndex[k++] = PatchIndex[i * (PatchSize + 1)];
			TriangleIndex[k++] = PatchIndex[MinStep + (PatchSize + 1) * j0];
			TriangleIndex[k++] = PatchIndex[MinStep + (PatchSize + 1) * j1];

			j0 = j1;

			++TriangleCount;
		}

		TriangleIndex[k++] = PatchIndex[i * (PatchSize + 1)];
		TriangleIndex[k++] = PatchIndex[MinStep + (PatchSize + 1) * j0];
		i += MaxStep;
		TriangleIndex[k++] = PatchIndex[i * (PatchSize + 1)];

		++TriangleCount;
	}

	*Index = k;

	return TriangleCount;
}

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////


////////////////////////////////////////////////////////////
/// Calculate the index array for patch at geomip level,
///	taking into account the mip levels of its neighbour patches
////////////////////////////////////////////////////////////
void TerrainRenderPatchIndexArrayInitialize(struct TerrainComponentBaseData * BaseData, struct TerrainComponentRenderData * RenderData,
	uinteger NodeIndex, uinteger Level, uinteger NeighbourLevel, uint16 * IndexArray)
{
	uinteger j, k = 1;
	uinteger Step = 1 << Level;
	uint16 TriangleCount = 0;
	uinteger EdgeMask = 0;

	// Calculate edge mask
	for (j = 0; j < 4; ++j)
	{
		if (((NeighbourLevel >> (j * 8)) & 0xFF) > Level)
		{
			EdgeMask |= 0x01 << j;
		}
	}

	// If all neighbours at same or lower level
	if (EdgeMask == 0)
	{
		// Output all triangle strips
		for (j = 0; j < BaseData->PatchSize; j += Step)
		{
			TriangleCount += TerrainRenderPatchIndexStripAcross(
				RenderData->PatchIndex, BaseData->PatchSize,
				IndexArray, &k,
				0, j,
				Step, BaseData->PatchSize);
		}
	}
	else
	{
		// Output triangle strips for patch middle
		for (j = Step; j < BaseData->PatchSize - Step; j += Step)
		{
			TriangleCount += TerrainRenderPatchIndexStripAcross(
				RenderData->PatchIndex, BaseData->PatchSize,
				IndexArray, &k,
				Step, j,
				Step, BaseData->PatchSize - Step);
		}

		// Patch left edge
		if (EdgeMask & 0x01)
		{
			// Output triangle fans
			TriangleCount += TerrainRenderPatchIndexFansLeft(
				RenderData->PatchIndex, BaseData->PatchSize,
				IndexArray, &k,
				Level, NeighbourLevel & 0xFF);
		}
		else
		{
			// Output triangle strip
			IndexArray[k++] = RenderData->PatchIndex[0];
			IndexArray[k++] = RenderData->PatchIndex[Step * (BaseData->PatchSize + 2)];
			IndexArray[k++] = RenderData->PatchIndex[Step * (BaseData->PatchSize + 1)];

			++TriangleCount;

			TriangleCount += TerrainRenderPatchIndexStripDown(
				RenderData->PatchIndex, BaseData->PatchSize,
				IndexArray, &k,
				0, Step,
				Step, BaseData->PatchSize - Step);

			IndexArray[k++] = RenderData->PatchIndex[(BaseData->PatchSize - Step) * (BaseData->PatchSize + 1)];
			IndexArray[k++] = RenderData->PatchIndex[BaseData->PatchSize * (BaseData->PatchSize + 1 - Step)];
			IndexArray[k++] = RenderData->PatchIndex[BaseData->PatchSize * (BaseData->PatchSize + 1)];

			++TriangleCount;
		}

		// Patch right edge
		if (EdgeMask & 0x02)
		{
			// Output triangle fans
			TriangleCount += TerrainRenderPatchIndexFansRight(
				RenderData->PatchIndex, BaseData->PatchSize,
				IndexArray, &k,
				Level, (NeighbourLevel >> 8) & 0xFF);
		}
		else
		{
			// Output triangle strip
			IndexArray[k++] = RenderData->PatchIndex[BaseData->PatchSize];
			IndexArray[k++] = RenderData->PatchIndex[BaseData->PatchSize * (Step + 1) + Step];
			IndexArray[k++] = RenderData->PatchIndex[(Step + 1)* BaseData->PatchSize];

			++TriangleCount;

			TriangleCount += TerrainRenderPatchIndexStripDown(
				RenderData->PatchIndex, BaseData->PatchSize,
				IndexArray, &k,
				BaseData->PatchSize - Step, Step,
				Step, BaseData->PatchSize - Step);

			IndexArray[k++] = RenderData->PatchIndex[BaseData->PatchSize * (BaseData->PatchSize + 2)];
			IndexArray[k++] = RenderData->PatchIndex[(BaseData->PatchSize - Step) * (BaseData->PatchSize + 2)];
			IndexArray[k++] = RenderData->PatchIndex[BaseData->PatchSize * (BaseData->PatchSize + 2 - Step) - Step];

			++TriangleCount;
		}

		// Patch top edge
		if (EdgeMask & 0x04)
		{
			// Output triangle fans
			TriangleCount = TerrainRenderPatchIndexFansTop(
				RenderData->PatchIndex, BaseData->PatchSize,
				IndexArray, &k,
				Level, (NeighbourLevel >> 16) & 0xFF);
		}
		else
		{
			// Output triangle strip
			IndexArray[k++] = RenderData->PatchIndex[BaseData->PatchSize * (BaseData->PatchSize + 1) + Step];
			IndexArray[k++] = RenderData->PatchIndex[BaseData->PatchSize * (BaseData->PatchSize + 1)];
			IndexArray[k++] = RenderData->PatchIndex[BaseData->PatchSize * (BaseData->PatchSize + 1 - Step)];

			++TriangleCount;

			TriangleCount += TerrainRenderPatchIndexStripAcross(
				RenderData->PatchIndex, BaseData->PatchSize,
				IndexArray, &k,
				Step, BaseData->PatchSize - Step,
				Step, BaseData->PatchSize - Step);

			IndexArray[k++] = RenderData->PatchIndex[(BaseData->PatchSize - Step) * (BaseData->PatchSize + 2)];
			IndexArray[k++] = RenderData->PatchIndex[BaseData->PatchSize * (BaseData->PatchSize + 2)];
			IndexArray[k++] = RenderData->PatchIndex[BaseData->PatchSize * (BaseData->PatchSize + 2) - Step];

			++TriangleCount;
		}

		// Patch bottom edge
		if (EdgeMask & 0x08)
		{
			// Output triangle fans
			TriangleCount = TerrainRenderPatchIndexFansBottom(
				RenderData->PatchIndex, BaseData->PatchSize,
				IndexArray, &k,
				Level, (NeighbourLevel >> 24) & 0xFF);
		}
		else
		{
			// Output triangle strip
			IndexArray[k++] = RenderData->PatchIndex[Step * (BaseData->PatchSize + 2)];
			IndexArray[k++] = RenderData->PatchIndex[0];
			IndexArray[k++] = RenderData->PatchIndex[Step];

			++TriangleCount;

			TriangleCount += TerrainRenderPatchIndexStripAcross(
				RenderData->PatchIndex, BaseData->PatchSize,
				IndexArray, &k,
				Step, 0,
				Step, BaseData->PatchSize - Step);

			IndexArray[k++] = RenderData->PatchIndex[BaseData->PatchSize - Step];
			IndexArray[k++] = RenderData->PatchIndex[BaseData->PatchSize];
			IndexArray[k++] = RenderData->PatchIndex[(Step + 1) * BaseData->PatchSize];

			++TriangleCount;
		}
	}

	// Set triangle count in the first array element
	IndexArray[0] = TriangleCount;
}

////////////////////////////////////////////////////////////
/// Return the cached index array for a patch
////////////////////////////////////////////////////////////
uint16 * TerrainRenderPatchIndex(struct TerrainComponentBaseData * BaseData, struct TerrainComponentRenderData * RenderData,
	uinteger NodeIndex, uint16 Level, uinteger NeighbourLevel)
{
	if (BaseData && RenderData)
	{
		struct CacheObjectType ** Object = TerrainRenderPatchIndexPtr(RenderData, NodeIndex);
		uint16 * IndexArray;
		bool Alloc = false, Build = false;

		// Check if this cache object is valid
		if ((*Object) == NULL || (*Object)->Owner != Object)
		{
			// Not valid, allocate cache object and rebuild index array
			Alloc = Build = true;
		}
		else
		{
			// Valid, check level and neighbour levels
			IndexArray = (uint16 *)((*Object)->Data);

			if (*IndexArray != Level)
			{
				// Level is wrong
				Alloc = Build = true;
			}

			// Go to next index
			++IndexArray;

			if (*IndexArray != (uint16)(NeighbourLevel & UINT16_SUFFIX(0xFFFF)))
			{
				// Neighbour levels are wrong
				Build = true;
				*IndexArray = (uint16)(NeighbourLevel & UINT16_SUFFIX(0xFFFF));
			}

			// Go to next index
			++IndexArray;
		}

		// Reallocate if need
		if (Alloc)
		{
			// Get a new cache object */
			uinteger Size = ((3 * TerrainRenderPatchTriangleSize(BaseData, Level) + 5) * sizeof(uint16));

			// Allocate cache index array
			IndexArray = (uint16 *)CacheAllocate(&RenderData->PatchIndexCache, Size, Object);

			if (IndexArray != NULL)
			{
				// Set current level
				*IndexArray = Level;
				++IndexArray;

				// Set neighbour level
				*IndexArray = (uint16)(NeighbourLevel & UINT16_SUFFIX(0xFFFF));
				++IndexArray;
			}
			else
			{
				// Invalid vertex array, handle error
			}
		}

		// Rebuild if need
		if (Build)
		{
			TerrainRenderPatchIndexArrayInitialize(BaseData, RenderData, NodeIndex, Level, NeighbourLevel, IndexArray);
		}

		return IndexArray;
	}

	return NULL;
}

////////////////////////////////////////////////////////////
/// Set the geo-mip level for the visible parts of the terrain
////////////////////////////////////////////////////////////
void TerrainRenderSetMipLevelRecursive(struct TerrainComponentBaseData * BaseData, struct TerrainComponentRenderData * RenderData,
	uinteger NodeIndex, uinteger ParentIndex, uinteger Left, uinteger Right, uinteger Top, uinteger Bottom)
{
	if (BaseData && RenderData)
	{
		uinteger Node = RenderData->Quadtree[NodeIndex];
		uinteger ClipFlags = TerrainQuadtreeGetClipFlags(Node);

		// Check if node is outside
		if (ClipFlags != FRUSTUM_OUTSIDE)
		{
			uinteger Width = Right - Left;
			uinteger X, Y;

			X = (Left + Right) >> 1;
			Y = (Top + Bottom) >> 1;

			if (Width > BaseData->HeightMapSize)
			{
				// Root case, start recursion
				TerrainRenderSetMipLevelRecursive(BaseData, RenderData, TerrainQuadtreeBottomLeft(NodeIndex), 0, Left, X, Top, Y);
				TerrainRenderSetMipLevelRecursive(BaseData, RenderData, TerrainQuadtreeBottomRight(NodeIndex), 0, X, Right, Top, Y);
				TerrainRenderSetMipLevelRecursive(BaseData, RenderData, TerrainQuadtreeTopLeft(NodeIndex), 0, Left, X, Y, Bottom);
				TerrainRenderSetMipLevelRecursive(BaseData, RenderData, TerrainQuadtreeTopRight(NodeIndex), 0, X, Right, Y, Bottom);
			}
			else if (Width > BaseData->PatchSize)
			{
				// Node case, recurse until leafs
				TerrainRenderSetMipLevelRecursive(BaseData, RenderData, TerrainQuadtreeBottomLeft(NodeIndex), TerrainQuadtreeBottomLeft(ParentIndex), Left, X, Top, Y);
				TerrainRenderSetMipLevelRecursive(BaseData, RenderData, TerrainQuadtreeBottomRight(NodeIndex), TerrainQuadtreeBottomRight(ParentIndex), X, Right, Top, Y);
				TerrainRenderSetMipLevelRecursive(BaseData, RenderData, TerrainQuadtreeTopLeft(NodeIndex), TerrainQuadtreeTopLeft(ParentIndex), Left, X, Y, Bottom);
				TerrainRenderSetMipLevelRecursive(BaseData, RenderData, TerrainQuadtreeTopRight(NodeIndex), TerrainQuadtreeTopRight(ParentIndex), X, Right, Y, Bottom);
			}
			else
			{
				// Leaf case, set the patch mip level
				struct TerrainPatchRenderData * Patch = TerrainRenderPatch(BaseData, RenderData, Left / BaseData->PatchSize, Top / BaseData->PatchSize);
				
				float * ErrorArray = TerrainRenderPatchError(RenderData, ParentIndex);

				uinteger LevelIt, Level = RenderData->PatchLevels - 1;
				
				struct EntityType * Camera = EntityGet(ENTITY_TYPE_CAMERA, RenderData->CameraEntityId);

				// Obtain camera base component data reference
				struct ComponentType * CameraBase = EntityComponentBase(Camera);
				struct CameraComponentBaseData * CameraBaseData = ComponentDataDerived(CameraBase, struct CameraComponentBaseData);

				float LogDistance, Distance;

				struct Vector3f Middle;

				// Calculate the middle point of the patch bounding box
				Middle.x = X * BaseData->Scale.x;
				Middle.y = Y * BaseData->Scale.y;
				Middle.z = ((TerrainQuadtreeGetMinZ(Node) + TerrainQuadtreeGetMaxZ(Node)) >> 1) * BaseData->Scale.z;

				// Get perpendicular distance between viewpoint and patch middle
				Distance = fabsf(Vector3fDot(&CameraBaseData->Target, &CameraBaseData->Eye) - Vector3fDot(&Middle, &CameraBaseData->Eye));

				Patch->ViewPointDistance = Distance;

				// Get mip level based on log distance
				LogDistance = (CameraBaseData->Far - Distance) / CameraBaseData->Far;

				if (LogDistance <= 0.0f)
				{
					LevelIt = 0;
				}
				else
				{
					LevelIt = (BaseData->PatchSize * (uinteger)LogDistance);

					while (LevelIt)
					{
						--Level;
						LevelIt >>= 1;
					}
				}

				// Get mip level based on screen distortion metric
				Distance *= RenderData->ErrorMetric;

				LevelIt = RenderData->PatchLevels - 1;

				while (LevelIt >= 0 && ErrorArray[LevelIt] > Distance)
				{
					--LevelIt;
				}

				// If screen distortion error allows a higher mip level then use it, e.g. flat patch
				if (LevelIt > Level)
				{
					Level = LevelIt;
				}

				// Set patch level
				Patch->Level = Level;
			}
		}

	}
}

////////////////////////////////////////////////////////////
/// Set the geo-mip level for the visible parts of the terrain
////////////////////////////////////////////////////////////
void TerrainRenderSetMipLevel(struct EntityType * Entity)
{
	if (Entity)
	{
		// Get base component and obtain data reference
		struct ComponentType * Base = EntityComponentBase(Entity);
		struct TerrainComponentBaseData * BaseData = ComponentDataDerived(Base, struct TerrainComponentBaseData);

		// Get render component and obtain data reference
		struct ComponentType * Render = EntityComponentRender(Entity);
		struct TerrainComponentRenderData * RenderData = ComponentDataDerived(Render, struct TerrainComponentRenderData);

		uinteger Size = BaseData->HeightMapSize * BaseData->HeightMapTile;

		// Set recursively the geo-mip level
		TerrainRenderSetMipLevelRecursive(BaseData, RenderData,
			0, 0,
			0, Size, 0, Size);
	}
}

////////////////////////////////////////////////////////////
/// Force all patches to a given geo-mip level
////////////////////////////////////////////////////////////
void TerrainRenderForceMipLevel(struct EntityType * Entity, uinteger Level)
{
	if (Entity)
	{
		// Get base component and obtain data reference
		struct ComponentType * Base = EntityComponentBase(Entity);
		struct TerrainComponentBaseData * BaseData = ComponentDataDerived(Base, struct TerrainComponentBaseData);

		// Get render component and obtain data reference
		struct ComponentType * Render = EntityComponentRender(Entity);
		struct TerrainComponentRenderData * RenderData = ComponentDataDerived(Render, struct TerrainComponentRenderData);

		uinteger PatchCount = BaseData->PatchTile * BaseData->HeightMapTile;
		uinteger i, j;

		for (j = 0; j < PatchCount; ++j)
		{
			for (i = 0; i < PatchCount; ++i)
			{
				struct TerrainPatchRenderData * Patch = TerrainRenderPatch(BaseData, RenderData, i, j);

				// Set the level
				Patch->Level = Level;
			}
		}
	}
}

////////////////////////////////////////////////////////////
/// Recursively initialize terrain render quadtree
////////////////////////////////////////////////////////////
uinteger TerrainRenderQuadtreeInitializeRecursive(struct TerrainComponentBaseData * BaseData, struct TerrainComponentRenderData * RenderData,
	uinteger NodeIndex, uinteger ParentIndex, uinteger Left, uinteger Right, uinteger Top, uinteger Bottom)
{
	if (BaseData && RenderData)
	{
		uinteger Width = Right - Left;
		uinteger X, Y;
		uint8 Z[2] = ExprInit(ArrayInit(0, UINT8_MAX_RANGE), ArrayInit(1, UINT8_MIN_RANGE)); // 0 = Min, 1 = Max

		X = (Left + Right) >> 1;
		Y = (Top + Bottom) >> 1;

		if (Width > BaseData->HeightMapSize)
		{
			// Root case, start recursion
			uinteger i, Quad[TERRAIN_RENDER_QUADTREE_FACTOR];

			Quad[0] = TerrainRenderQuadtreeInitializeRecursive(BaseData, RenderData, TerrainQuadtreeBottomLeft(NodeIndex), 0, Left, X, Top, Y);
			Quad[1] = TerrainRenderQuadtreeInitializeRecursive(BaseData, RenderData, TerrainQuadtreeBottomRight(NodeIndex), 0, X, Right, Top, Y);
			Quad[2] = TerrainRenderQuadtreeInitializeRecursive(BaseData, RenderData, TerrainQuadtreeTopLeft(NodeIndex), 0, Left, X, Y, Bottom);
			Quad[3] = TerrainRenderQuadtreeInitializeRecursive(BaseData, RenderData, TerrainQuadtreeTopRight(NodeIndex), 0, X, Right, Y, Bottom);

			// Get max and min z across all child nodes
			for (i = 0; i < TERRAIN_RENDER_QUADTREE_FACTOR; ++i)
			{
				uint8 MinZ = TerrainQuadtreeGetMinZ(Quad[i]);
				uint8 MaxZ = TerrainQuadtreeGetMaxZ(Quad[i]);

				if (MinZ < Z[0])
				{
					Z[0] = MinZ;
				}

				if (MaxZ > Z[1])
				{
					Z[1] = MaxZ;
				}
			}
		}
		else if (Width > BaseData->PatchSize)
		{
			// Node case, recurse until leafs
			uinteger i, Quad[TERRAIN_RENDER_QUADTREE_FACTOR];

			Quad[0] = TerrainRenderQuadtreeInitializeRecursive(BaseData, RenderData, TerrainQuadtreeBottomLeft(NodeIndex), TerrainQuadtreeBottomLeft(ParentIndex), Left, X, Top, Y);
			Quad[1] = TerrainRenderQuadtreeInitializeRecursive(BaseData, RenderData, TerrainQuadtreeBottomRight(NodeIndex), TerrainQuadtreeBottomRight(ParentIndex), X, Right, Top, Y);
			Quad[2] = TerrainRenderQuadtreeInitializeRecursive(BaseData, RenderData, TerrainQuadtreeTopLeft(NodeIndex), TerrainQuadtreeTopLeft(ParentIndex), Left, X, Y, Bottom);
			Quad[3] = TerrainRenderQuadtreeInitializeRecursive(BaseData, RenderData, TerrainQuadtreeTopRight(NodeIndex), TerrainQuadtreeTopRight(ParentIndex), X, Right, Y, Bottom);

			// Get max and min z across all child nodes
			for (i = 0; i < TERRAIN_RENDER_QUADTREE_FACTOR; ++i)
			{
				uint8 MinZ = TerrainQuadtreeGetMinZ(Quad[i]);
				uint8 MaxZ = TerrainQuadtreeGetMaxZ(Quad[i]);

				if (MinZ < Z[0])
				{
					Z[0] = MinZ;
				}

				if (MaxZ > Z[1])
				{
					Z[1] = MaxZ;
				}
			}
		}
		else
		{
			// Leaf case, get the patch height
			float * VertexArray = TerrainRenderPatchVertex(BaseData, RenderData, ParentIndex, Left, Right, Top, Bottom);
			uinteger i, j;

			// Get max and min z for patch
			for (j = 0; j <= BaseData->PatchSize; ++j)
			{
				for (i = 0; i <= BaseData->PatchSize; i++)
				{
					uinteger k = RenderData->PatchIndex[j * (BaseData->PatchSize + 1) + i];
					uint8 VertexZ = (uint8)(VertexArray[TERRAIN_RENDER_VERTEX_STRIDE * k + 2] / BaseData->Scale.z);

					if (VertexZ < Z[0])
					{
						Z[0] = VertexZ;
					}

					if (VertexZ > Z[1])
					{
						Z[1] = VertexZ;
					}
				}
			}
		}

		// Save max and min z
		RenderData->Quadtree[NodeIndex] = 0;
		RenderData->Quadtree[NodeIndex] = TerrainQuadtreeSetMinZ(RenderData->Quadtree[NodeIndex], Z[0]);
		RenderData->Quadtree[NodeIndex] = TerrainQuadtreeSetMaxZ(RenderData->Quadtree[NodeIndex], Z[1]);

		// Set all clip flags on initially
		RenderData->Quadtree[NodeIndex] = TerrainQuadtreeSetClipFlags(RenderData->Quadtree[NodeIndex], 0x7E);

		return RenderData->Quadtree[NodeIndex];
	}

	return 0;
}

////////////////////////////////////////////////////////////
/// Initialize terrain render quadtree
////////////////////////////////////////////////////////////
void TerrainRenderQuadtreeInitialize(struct EntityType * Entity)
{
	if (Entity)
	{
		// Get base component and obtain data reference
		struct ComponentType * Base = EntityComponentBase(Entity);
		struct TerrainComponentBaseData * BaseData = ComponentDataDerived(Base, struct TerrainComponentBaseData);

		// Get render component and obtain data reference
		struct ComponentType * Render = EntityComponentRender(Entity);
		struct TerrainComponentRenderData * RenderData = ComponentDataDerived(Render, struct TerrainComponentRenderData);

		uinteger Size = BaseData->HeightMapSize * BaseData->HeightMapTile;

		TerrainRenderQuadtreeInitializeRecursive(BaseData, RenderData,
			0, 0,
			0, Size, 0, Size);
	}
}

////////////////////////////////////////////////////////////
/// Recursively clip the terrain quadtree to a view frustum
////////////////////////////////////////////////////////////
void TerrainRenderClipRecursive(struct TerrainComponentBaseData * BaseData, struct TerrainComponentRenderData * RenderData,
	uinteger NodeIndex, uinteger Left, uinteger Right, uinteger Top, uinteger Bottom,
	struct FrustumType * Frustum, uinteger ClipFlags)
{
	if (BaseData && RenderData)
	{
		uinteger Node = RenderData->Quadtree[NodeIndex];
		uinteger ClipFlags = TerrainQuadtreeGetClipFlags(Node);
		uinteger ParentClipFlags = ClipFlags;

		// Test clip flags
		if (FrustumInside(ParentClipFlags))
		{
			// If parent node is in, the children are too
			ClipFlags = FRUSTUM_INSIDE;
		}
		else if (FrustumOutside(ParentClipFlags))
		{
			// If parent node is out, the children are too
			ClipFlags = FRUSTUM_OUTSIDE;
		}
		else
		{
			struct Vector3f Min, Max;
			struct BoundingBox Box;

			// Calculate bounds
			Vector3fSet(&Min, (float)Left, (float)Top, (float)TerrainQuadtreeGetMinZ(Node));
			Vector3fSet(&Max, (float)Right, (float)Bottom, (float)TerrainQuadtreeGetMaxZ(Node));

			// Scale bounds
			Vector3fMultiplyVectorEx(&Min, &Min, &BaseData->Scale);
			Vector3fMultiplyVectorEx(&Max, &Max, &BaseData->Scale);

			// Construct quadtree node bounding box
			BoundingBoxSet(&Box, &Min, &Max);

			// Clip to frustum
			ClipFlags = FrustumCheckBoundingBox(Frustum, &Box, ParentClipFlags);
		}

		// Store the clip flags in the node
		if (ClipFlags != ParentClipFlags)
		{
			Node = TerrainQuadtreeSetClipFlags(Node, ClipFlags);
			RenderData->Quadtree[NodeIndex] = Node;
		}

		// Test clip flags for recursion
		if (FrustumOutside(ClipFlags))
		{
			// If node is outside, don't go more deep
			return;
		}
		else if ((ClipFlags == ParentClipFlags) && FrustumInside(ClipFlags))
		{
			// If clip has not changed and all children nodes are inside,
			// all of them have not changed too
			return;
		}
		else if (Right - Left > BaseData->PatchSize)
		{
			// If this node is not a leaf, go deeper
			uinteger X, Y;

			X = (Left + Right) >> 1;
			Y = (Top + Bottom) >> 1;

			TerrainRenderClipRecursive(BaseData, RenderData, TerrainQuadtreeBottomLeft(NodeIndex), Left, X, Top, Y, Frustum, ClipFlags);
			TerrainRenderClipRecursive(BaseData, RenderData, TerrainQuadtreeBottomRight(NodeIndex), X, Right, Top, Y, Frustum, ClipFlags);
			TerrainRenderClipRecursive(BaseData, RenderData, TerrainQuadtreeTopLeft(NodeIndex), Left, X, Y, Bottom, Frustum, ClipFlags);
			TerrainRenderClipRecursive(BaseData, RenderData, TerrainQuadtreeTopRight(NodeIndex), X, Right, Y, Bottom, Frustum, ClipFlags);
		}
	}
}

////////////////////////////////////////////////////////////
/// Clip the terrain render to a view frustum
////////////////////////////////////////////////////////////
void TerrainRenderClip(struct EntityType * Entity, struct FrustumType * Frustum)
{
	if (Entity && Frustum)
	{
		// Get base component and obtain data reference
		struct ComponentType * Base = EntityComponentBase(Entity);
		struct TerrainComponentBaseData * BaseData = ComponentDataDerived(Base, struct TerrainComponentBaseData);

		// Get render component and obtain data reference
		struct ComponentType * Render = EntityComponentRender(Entity);
		struct TerrainComponentRenderData * RenderData = ComponentDataDerived(Render, struct TerrainComponentRenderData);

		uinteger Size = BaseData->HeightMapSize * BaseData->HeightMapTile;

		TerrainRenderClipRecursive(BaseData, RenderData,
			0,
			0, Size, 0, Size,
			Frustum, FRUSTUM_OVERLAP);
	}
}
