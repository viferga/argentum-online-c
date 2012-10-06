#include <System/MemoryPool.h>

struct mempool* mempool_create(uint32 initial_size, void* start_ptr) {

	return NULL;
}

void mempool_destroy(struct mempool* pool) {

}

void* mempool_alloc(struct mempool* pool, uint32 size) {

	return NULL;
}

void* mempool_calloc(struct mempool* pool, uint32 element_count, uint32 element_size) {

	return NULL;
}

void mempool_free(struct mempool* pool, void* addr, uint32 size) {

}

void* mempool_resize(struct mempool* pool, void* old_addr, uint32 old_size, uint32 new_size) {

	return NULL;
}
