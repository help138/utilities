#ifndef ARENA__H
#define ARENA__H 1

#include <stdio.h>
#include <stdlib.h>
#include "bTypes.h"

typedef struct ASAN ASAN;
typedef struct arena arena;
typedef struct arena_info arena_info;

struct arena {
	u64 cap;
	u64 pos;

	u64 flags;
	arena* reserved;
    arena_info* info;
};

typedef struct {
    arena* a;
	u64 base;
} temp_arena;

struct ASAN {
};

struct arena_info {
    ASAN* asan;
};

#define KiB(n) ((u64)(n) << 10)
#define MiB(n) ((u64)(n) << 20)
#define GiB(n) ((u64)(n) << 30)
#define ARENA_SIZE sizeof(arena)

#define PUSH_TYPE(arena, T) (T*)pushMem((arena), sizeof(T))
#define PUSH_ARR(arena, T, n) (T*)pushMem((arena), sizeof(T) * n)

#define DEFAULT_FLAGS                   FLAG_ZERO_OUT
#define FLAG_DEFAULT                    DEFAULT_FLAGS //revers compadablity
#define RESERVE_FLAGS                   FLAG_DEFAULT | FLAG_STRICT_IMPL | FLAG_NO_RESERVE
#define DEBUG_FLAGS                     FLAG_DEBUG | FLAG_ASAN | FLAG_DEFAULT | FLAG_TRACK_TEMP_ARENA | FLAG_TRACK_PUSH | FLAG_STRICT_IMPL
#define TURN_OFF_FLAG(target, flags)    target & (~flags)

#define FLAG_RESERVED_ACTION    ((u64)0x0000000000000001)
#define FLAG_STRICT_IMPL        ((u64)0x0000000000000002)
#define FLAG_ASAN               ((u64)0x0000000000000004) //TODO
#define FLAG_ZERO_OUT           ((u64)0x0000000000000008)
#define FLAG_CLEAN_POP          ((u64)0x0000000000000010) //TODO
#define FLAG_RESERVED_DETACH    ((u64)0x0000000000000020) //TODO
#define FLAG_NO_RESERVE         ((u64)0x0000000000000040)
#define FLAG_TRACK_TEMP_ARENA   ((u64)0x0000000000000080) //TODO
#define FLAG_TRACK_PUSH         ((u64)0x0000000000000100) //TODO
#define FLAG_DEBUG              ((u64)0x0000000000000200) //TODO
#define FLAG_CRYPTO             ((u64)0x0000000000000400) //TODO

//#define flag_         ((u64)0x0000000000000800) 
//#define flag_         ((u64)0x0000000000001000)
//#define flag_         ((u64)0x0000000000002000)
//#define flag_         ((u64)0x0000000000004000)
//#define flag_         ((u64)0x0000000000008000)


void arena_clear(arena* a);
void arena_destroy(arena* a);
void popMem(arena* a, u64 sz);
void* pushMem(arena* a, u64 sz);
void popToMem(arena* a, u64 sz);
void endTempArena(temp_arena t);
temp_arena beginTempArena(arena* a);
arena* arena_create(u64 cap, u64 res, u64 flag);

#endif /* ARENA__H */
