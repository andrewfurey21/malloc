#ifndef _HELPERS_H
#define _HELPERS_H

#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>

typedef uint64_t u64;
typedef uint32_t u32;
typedef uint8_t u8;

typedef int64_t i64;
typedef int32_t i32;

typedef uint8_t b8;

#define PANIC_IF(expr) panic_if(expr, __func__, #expr)
static inline void panic_if(b8 expr, char const * func_name, char const * err_msg) {
#ifndef NDEBUG
  if (expr) {
    printf("Error at %s(): %s\n", func_name, err_msg);
    exit(1);
  }
#endif
}

#endif
