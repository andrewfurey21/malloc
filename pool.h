#include "helpers.h"

#include <sys/mman.h>
#include <unistd.h>

typedef struct _free_node_t _free_node_t;
struct _free_node_t {
  _free_node_t *_next_free_entry;
};

typedef struct pool_allocator pool_allocator;
struct pool_allocator {
  _free_node_t *_free_entry;
  u64 _chunk_size;
  u64 _num_chunks;
};

pool_allocator *pool_setup(u64 chunk_size, u64 num_chunks);
void pool_reset(pool_allocator *pool);
void pool_release(pool_allocator *pool);
void *pool_chunk_alloc(pool_allocator *pool);
void pool_chunk_free(pool_allocator *pool, void *chunk);

inline pool_allocator *pool_setup(u64 chunk_size, u64 num_chunks) {
  u64 reserve_bytes =
    sizeof(_free_node_t) + (chunk_size + sizeof(_free_node_t)) * num_chunks;

  void *const reserved_address_space =
    mmap(0, reserve_bytes, PROT_READ | PROT_WRITE, MAP_ANON | MAP_PRIVATE, -1, 0);
  PANIC_IF(reserved_address_space == NULL);

  pool_allocator *pool = (pool_allocator *)reserved_address_space;
  pool->_num_chunks = num_chunks;
  pool->_chunk_size = chunk_size;
  pool_reset(pool);
  return pool;
}

inline void pool_reset(pool_allocator *pool) {
  const u64 full_chunk_size = sizeof(_free_node_t) + pool->_chunk_size;

  pool->_free_entry = (_free_node_t *)((u8 *)pool + sizeof(pool_allocator));

  _free_node_t *current = pool->_free_entry;
  for (u64 i = 0; i < pool->_num_chunks; i++) {
    current->_next_free_entry = (_free_node_t *)
      ((u8 *)pool + sizeof(pool_allocator) + full_chunk_size * i);
    current = current->_next_free_entry;
  }
  current->_next_free_entry = NULL;
}

inline void pool_release(pool_allocator *pool) {
  u64 total_bytes =
    sizeof(_free_node_t) + (pool->_chunk_size + sizeof(_free_node_t)) * pool->_num_chunks;
  munmap(pool, total_bytes);
}

inline void *pool_chunk_alloc(pool_allocator *pool) {
  void *memory = (u8 *)pool->_free_entry + sizeof(_free_node_t);
  if (memory != NULL)
    pool->_free_entry = pool->_free_entry->_next_free_entry;
  return memory;
}

inline void pool_chunk_free(pool_allocator *pool, void *chunk) {
  if (chunk == NULL) return;
  // TODO: check chunk pointer modulo some size, and less than total_size
  _free_node_t *header = (_free_node_t *)((u8 *)chunk - sizeof(_free_node_t));
  header->_next_free_entry = pool->_free_entry;
  pool->_free_entry = header;
}
