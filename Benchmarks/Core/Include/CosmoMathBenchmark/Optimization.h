
#ifndef COSMOMATH_BENCHMARK_OPTIMIZATION_H
#define COSMOMATH_BENCHMARK_OPTIMIZATION_H

#include <stddef.h>

#ifdef __cplusplus
extern "C" {
#endif

/*
 * Makes the supplied object's bytes observable
 * to the compiler.
 */
void CM_Benchmark_DoNotOptimize(
    const void* value,
    size_t size
);

/* Compiler memory barrier. Not a hardware fence. */
void CM_Benchmark_ClobberMemory(void);

#ifdef __cplusplus
}
#endif

#endif
