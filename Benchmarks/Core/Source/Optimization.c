
#include "CosmoMathBenchmark/Optimization.h"

#if defined(__clang__) || defined(__GNUC__)

void CM_Benchmark_DoNotOptimize(
    const void* value,
    size_t size)
{
    if (value == NULL || size == 0)
        return;

    __asm__ __volatile__(
        ""
        :
        : "m" (*(const unsigned char (*)[size])value)
        : "memory"
    );
}

void CM_Benchmark_ClobberMemory(void)
{
    __asm__ __volatile__("" : : : "memory");
}

#elif defined(_MSC_VER)

#include <intrin.h>

#pragma intrinsic(_ReadWriteBarrier)

void CM_Benchmark_DoNotOptimize(
    const void* value,
    size_t size)
{
    if (value == NULL || size == 0)
        return;

    volatile const unsigned char* bytes =
        (volatile const unsigned char*)value;

    unsigned char observable = 0;

    for (size_t i = 0; i < size; ++i)
        observable ^= bytes[i];

    (void)observable;

    _ReadWriteBarrier();
}

void CM_Benchmark_ClobberMemory(void)
{
    _ReadWriteBarrier();
}

#else

#error "CosmoMath Benchmark: Unsupported compiler."

#endif
