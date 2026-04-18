#ifndef ARENA_H
#define ARENA_H
#include "include.h"
#include <sys/mman.h>

#define KiB(n) ((u64)(n) << 10)
#define MiB(n) ((u64)(n) << 20)
#define GiB(n) ((u64)(n) << 30)

#define ALIGN_UP_POW2(n, p) (((u64)(n) + ((u64)(p) - 1)) & (~((u64)(p) - 1)))

#define ARENA_BASE_POS (sizeof(Arena))
#define ARENA_ALGIN (sizeof(void *))

#define PUSH_STRUCT(arena, T) (T *)arena_push((arena), sizeof(T), false);
#define PUSH_STRUCT_NZ(arena, T) (T *)arena_push((arena), sizeof(T), true);
#define PUSH_ARRAY(arena, T, n)                                                \
  (T *)arena_push((arena), sizeof(T) * (n), false);
#define PUSH_ARRAY_NZ(arena, T, n)                                             \
  (T *)arena_push((arena), sizeof(T) * (n), true);

typedef struct {
  u64 capacity;
  u64 pos;
} Arena;

Arena *arena_create(u64 capacity);
void arena_destory(Arena *arena);
void *arena_push(Arena *arena, u64 size, bool non_zero);
void arena_pop(Arena *arena, u64 size);
void arena_pop_to(Arena *arena, u64 pos);
void arena_clear(Arena *arena);

#endif
