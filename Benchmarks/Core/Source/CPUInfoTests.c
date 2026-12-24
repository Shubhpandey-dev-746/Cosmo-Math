
#include "CosmoMathBenchmark/CPUInfo.h"

#include <stdio.h>
#include <string.h>

#define CHECK(condition, code) \
    do { if (!(condition)) return (code); } while (0)

int main(void)
{
    CM_BenchmarkCPUInfo info;
    memset(&info, 0, sizeof(info));

    CHECK(CM_BenchmarkCPU_GetInfo(&info), 1);

    /* Architecture */

    CHECK(
        info.architecture != CM_BENCHMARK_CPU_ARCH_UNKNOWN,
        2
    );

    /* Logical processors */

    CHECK(info.logical_processor_count > 0, 3);

    /* Strings must be null-terminated. */

    CHECK(
        memchr(info.vendor, '\0', sizeof(info.vendor)) != NULL,
        4
    );

    CHECK(
        memchr(info.brand, '\0', sizeof(info.brand)) != NULL,
        5
    );

    /* Invalid argument */

    CHECK(CM_BenchmarkCPU_GetInfo(NULL) == false, 6);

    CHECK(info.vendor[0] != '\0', 7);
    CHECK(info.brand[0] != '\0', 8);

    printf("Benchmark CPU information tests passed.\n");
    printf("Logical processors: %u\n",
        info.logical_processor_count);

    printf("Architecture: %d\n",
        (int)info.architecture);

    printf("Vendor: %s\n", info.vendor);
    printf("Brand: %s\n", info.brand);

    printf("SIMD: SSE=%d SSE2=%d AVX=%d AVX2=%d AVX512F=%d NEON=%d\n",
        info.sse,
        info.sse2,
        info.avx,
        info.avx2,
        info.avx512f,
        info.neon
    );

    return 0;
}
