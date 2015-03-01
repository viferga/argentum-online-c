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
#include <World/OctreeRender.h>
#include <World/EntityRender.h>
#include <Graphics/Device.h>

////////////////////////////////////////////////////////////
// Methods
////////////////////////////////////////////////////////////

////////////////////////////////////////////////////////////
/// Render bounding box of a octree
////////////////////////////////////////////////////////////
void OctreeRenderDebug(struct Vector3f * Center, float Radius)
{
	glLineWidth(2.0f);

	glTranslatef(-Center->x, -Center->y, -Center->z);

	glPolygonMode(GL_FRONT_AND_BACK, GL_LINE);

	// Back
	glBegin(GL_POLYGON);
	glVertex3f(Radius, -Radius, Radius);
	glVertex3f(Radius, Radius, Radius);
	glVertex3f(-Radius, Radius, Radius);
	glVertex3f(-Radius, -Radius, Radius);
	glEnd();

	// Right
	glBegin(GL_POLYGON);
	glVertex3f(Radius, -Radius, -Radius);
	glVertex3f(Radius, Radius, -Radius);
	glVertex3f(Radius, Radius, Radius);
	glVertex3f(Radius, -Radius, Radius);
	glEnd();

	// Left
	glBegin(GL_POLYGON);
	glVertex3f(-Radius, -Radius, Radius);
	glVertex3f(-Radius, Radius, Radius);
	glVertex3f(-Radius, Radius, -Radius);
	glVertex3f(-Radius, -Radius, -Radius);
	glEnd();

	// Top
	glBegin(GL_POLYGON);
	glVertex3f(Radius, Radius, Radius);
	glVertex3f(Radius, Radius, -Radius);
	glVertex3f(-Radius, Radius, -Radius);
	glVertex3f(-Radius, Radius, Radius);
	glEnd();

	// Bottom
	glBegin(GL_POLYGON);
	glVertex3f(Radius, -Radius, -Radius);
	glVertex3f(Radius, -Radius, Radius);
	glVertex3f(-Radius, -Radius, Radius);
	glVertex3f(-Radius, -Radius, -Radius);
	glEnd();

	glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);

	glTranslatef(Center->x, Center->y, Center->z);
}

////////////////////////////////////////////////////////////
/// Render octree from a specified camera point of view
////////////////////////////////////////////////////////////
void OctreeRender(struct OctreeType * Octree, struct CameraType * Camera)
{
	if (Octree && Camera)
	{
		struct FrustumType Frustum;
		
		CameraGetFrustum(Camera, &Frustum);

		if (!OctreeHasChildren(Octree))
		{
			ListIterator Iterator;

			ListForEach(Octree->EntityIdRefList, Iterator)
			{
				struct EntityIdPairType * EntityPairRef = ListItDataPtr(Iterator, struct EntityIdPairType);

				struct EntityType * EntityRef = EntityGet(EntityPairRef->Type, EntityPairRef->Id);

				if (EntityCollisionComponentCollide(EntityRef, (struct ComponentCollisionData *)&Frustum, COMPONENT_DATA_COLLISION_FRUSTUM))
				{
					EntityRender(EntityRef);
				}
			}
		}
		else
		{
			uint32 Result = FrustumCheckBoundingBox(&Frustum, Octree->Box,
				FRUSTUM_OVERLAP_TOP | FRUSTUM_OVERLAP_BOTTOM | FRUSTUM_OVERLAP_RIGHT |
				FRUSTUM_OVERLAP_LEFT | FRUSTUM_OVERLAP_NEAR | FRUSTUM_OVERLAP_FAR);

			// todo: check this
			// if (Result & FRUSTUM_INSIDE || Result & FRUSTUM_OVERLAP)
			{
				uint32 i;

				for (i = 0; i < OCTREE_CHILD_COUNT; ++i)
				{
					if (Octree->Child[i])
					{
						OctreeRender(Octree->Child[i], Camera);
					}
				}

				#if COMPILE_TYPE == DEBUG_MODE
				{
					double Radius = 0.0;
					
					BoundingBoxLongestAxis(Octree->Box, &Radius);

					if (Octree->EntityIdRefList && !ListEmpty(Octree->EntityIdRefList))
					{
						// Render with red color if contains entities
						glColor3f(1.0f, 0.0f, 0.0f);
					}
					else
					{
						// Render with white color if not
						glColor3f(1.0f, 1.0f, 1.0f);
					}

					OctreeRenderDebug(&Octree->Box->Center, (float)Radius * 0.5f);
				}
				#endif
			}

		}
	}
}

