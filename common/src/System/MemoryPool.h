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

#ifndef SYSTEM_MEMORYPOOL_H
#define SYSTEM_MEMORYPOOL_H

#include <Types.h>

struct mempool {
	//uint32 flags;
	uint32 max_size;
	uint32 free_size;
	uint32 alloc_size;

	//struct chunk {
		
	//};
};

struct mempool* mempool_create(uint32 initial_size, void* start_ptr);

void mempool_destroy(struct mempool* pool);

void* mempool_alloc(struct mempool* pool, uint32 size);

void* mempool_calloc(struct mempool* pool, uint32 element_count, uint32 element_size);

void mempool_free(struct mempool* pool, void* addr, uint32 size);

void* mempool_resize(struct mempool* pool, void* old_addr, uint32 old_size, uint32 new_size);

#endif // SYSTEM_MEMORYPOOL_H