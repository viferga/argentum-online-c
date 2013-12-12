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

#ifndef SCENE_PARTICLE_H
#define SCENE_PARTICLE_H

//#include <Graphics/Color.h>
#include <Math/Geometry/Vector.h>

struct ParticleType
{
	bool			Active;
	float			Life;
	float			Fade;
	struct Vector3f Direction;
	struct Vector3f Gravity;
};

struct ParticleGroup
{
	float			  Radius;
	float			* Dimension;
	struct Vector3f * Position;
	struct Vector3f * Normal;
	//struct Color4ub * Color;
	struct Vector2f * Coords;
	uint32			  Texture;
	uint32			  Count;

	//GLuint			  VertexBuffer[3]; // 0: color, 1: vertices, 2: texture coordinates
};


#endif // SCENE_PARTICLE_H
