#include "arena.h"
#include "include.h"
#include <sys/mman.h>

Arena *arena_create(u64 capacity) {
  // vurtual memory allocation
  Arena *arena = (Arena *)mmap(NULL, capacity, PROT_READ | PROT_WRITE,
                               MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);
  arena->capacity = capacity;
  arena->pos = ARENA_BASE_POS;
  return arena;
}

void arena_destory(Arena *arena) { munmap(arena, arena->capacity); }

void *arena_push(Arena *arena, u64 size, bool non_zero) {

  u64 pos_aligned = ALIGN_UP_POW2(arena->pos, ARENA_ALGIN);
  u64 new_pos = pos_aligned + size;

  if (new_pos > arena->capacity) {
    return NULL;
  }

  arena->pos = new_pos;
  u8 *out = (u8 *)arena + pos_aligned;

  if (!non_zero) {
    memset(out, 0, size);
  }

  return out;
}

void arena_pop(Arena *arena, u64 size) {
  size = MIN(size, arena->pos - ARENA_BASE_POS);
  arena->pos -= size;
}

void arena_pop_to(Arena *arena, u64 pos) {
  u64 size = pos < arena->pos ? arena->pos - pos : 0;
  arena_pop(arena, size);
}

void arena_clear(Arena *arena) { arena_pop_to(arena, ARENA_BASE_POS); }
