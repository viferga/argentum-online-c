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