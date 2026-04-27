#ifndef _ARENA_H
#define _ARENA_H

#include "helpers.h"

#include <unistd.h>
#include <sys/mman.h>

#define MAX(a, b) (a > b) ? a : b
#define MIN(a, b) (a < b) ? a : b

typedef struct arena_allocator arena_allocator;
struct arena_allocator {
  u64 _reserved;
  u64 _capacity;
  u64 _position;
  u64 _alignment;

  u8 __padding[32];
};

arena_allocator *arena_setup(u64 reserve_bytes, u64 alignment);
void arena_release(arena_allocator *arena);
void *arena_alloc_noalign(arena_allocator *arena, u64 num_bytes);
void *arena_alloc_align(arena_allocator *arena, u64 num_bytes);
void *arena_alloc(arena_allocator *arena, u64 num_bytes);

inline void *arena_alloc(arena_allocator *arena, u64 num_bytes) {
  return arena_alloc_align(arena, num_bytes);
  // return arena_alloc_noalign(arena, num_bytes);
}

inline arena_allocator *arena_setup(u64 reserve_bytes, u64 alignment) {
  panic_if(alignment & (alignment - 1), __func__, "alignment not power of 2.");
  void *const reserved_address_space =
    mmap(0, reserve_bytes, PROT_NONE, MAP_ANON | MAP_PRIVATE, -1, 0);
  PANIC_IF(reserved_address_space == NULL);

  const i32 err =
    mprotect(reserved_address_space, getpagesize(), PROT_READ | PROT_WRITE);
  PANIC_IF(err != 0);

  u8 *memory = (u8*)reserved_address_space + sizeof(arena_allocator) + 32;

  arena_allocator *arena = (arena_allocator *)reserved_address_space;
  arena->_reserved = reserve_bytes;
  arena->_capacity = getpagesize();
  arena->_position = sizeof(arena_allocator);
  arena->_alignment = alignment;

  return arena;
}

inline void arena_release(arena_allocator *arena) {
  munmap(arena, arena->_reserved);
}

inline void *arena_alloc_noalign(arena_allocator *arena, u64 num_bytes) {

  const u64 leftover = arena->_capacity - arena->_position;
  if (leftover < num_bytes) {
    const u64 new_committed_bytes =
      ((num_bytes - leftover) / getpagesize() + 1) * getpagesize();
    arena->_capacity += new_committed_bytes;
    PANIC_IF(arena->_capacity > arena->_reserved);
    mprotect(arena, arena->_capacity, PROT_READ | PROT_WRITE);
  }

  void *memory = (u8 *)arena + arena->_position;
  arena->_position += num_bytes;
  return memory;
}

inline void *arena_alloc_align(arena_allocator *arena, u64 num_bytes) {
  const u64 extra = arena->_alignment - arena->_position % arena->_alignment;
  const u64 leftover = arena->_capacity - (arena->_position + extra);
  const u64 total_bytes = num_bytes + extra;

  if (leftover < total_bytes) {
    const u64 new_committed_bytes =
      ((total_bytes - leftover) / getpagesize() + 1) * getpagesize();
    arena->_capacity += new_committed_bytes;
    PANIC_IF(arena->_capacity > arena->_reserved);
    mprotect(arena, arena->_capacity, PROT_READ | PROT_WRITE);
  }

  void *memory = (u8 *)arena + arena->_position + extra;
  arena->_position += total_bytes;
  return memory;
}

#endif
