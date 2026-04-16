
#ifndef BETTER_TYPES__H
#define BETTER_TYPES__H

#include <stdatomic.h>
#include <stdbool.h>
#include <stdint.h>

#define WORD_SIZE (__WORDSIZE/8)

#ifdef __NO_INLINE__
#define STATIC_OR_INLINE static
#define INLINE inline __attribute__((always_inline))
#else
#define STATIC_OR_INLINE inline
#define INLINE inline
#endif

#define V(T) T volatile
#define R(T) T restrict
#define A(T) _Atomic T


#if __WORDSIZE == 64
typedef uint64_t* ptr_t;
#elif __WORDSIZE == 32
typedef uint32_t* ptr_t;
#else
typedef uint16_t* ptr_t;
#endif

typedef long double f128;
typedef uint8_t byte;
typedef uint16_t u16;
typedef uint32_t u32;
typedef uint64_t u64;
typedef int16_t i16;
typedef int32_t i32;
typedef int64_t i64;
typedef double f64;
typedef int8_t i8;
typedef float f32;
typedef byte u8;

#endif /* BETTER_TYPES__H */
