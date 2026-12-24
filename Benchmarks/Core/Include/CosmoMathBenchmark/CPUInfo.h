
#ifndef COSMOMATH_BENCHMARK_CPU_INFO_H
#define COSMOMATH_BENCHMARK_CPU_INFO_H

#include <stdbool.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/* ============================================================
 * CPU Architecture
 * ============================================================ */

typedef enum CM_BenchmarkCPUArchitecture
{
    CM_BENCHMARK_CPU_ARCH_UNKNOWN = 0,
    CM_BENCHMARK_CPU_ARCH_X86,
    CM_BENCHMARK_CPU_ARCH_X86_64,
    CM_BENCHMARK_CPU_ARCH_ARM,
    CM_BENCHMARK_CPU_ARCH_ARM64
} CM_BenchmarkCPUArchitecture;

/* ============================================================
 * CPU Information
 * ============================================================ */

typedef struct CM_BenchmarkCPUInfo
{
    char vendor[13];
    char brand[49];

    CM_BenchmarkCPUArchitecture architecture;

    /* Number of online logical processors reported by the OS. */
    uint32_t logical_processor_count;

    /* SIMD capabilities usable by the current process. */
    bool sse;
    bool sse2;
    bool sse3;
    bool ssse3;
    bool sse41;
    bool sse42;

    bool avx;
    bool avx2;

    bool avx512f;

    bool neon;
} CM_BenchmarkCPUInfo;

/* ============================================================
 * CPU Information API
 * ============================================================ */

/*
 * Detects CPU information and supported SIMD capabilities.
 *
 * AVX-family flags must indicate OS-usable support,
 * not merely hardware CPUID support.
 *
 * Returns false if detection fails.
 * The output is modified only on success.
 */
bool CM_BenchmarkCPU_GetInfo(
    CM_BenchmarkCPUInfo* info
);

#ifdef __cplusplus
}
#endif

#endif
