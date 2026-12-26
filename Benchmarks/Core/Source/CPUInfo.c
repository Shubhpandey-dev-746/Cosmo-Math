
#include "CosmoMathBenchmark/CPUInfo.h"

#include <string.h>

#if defined(__linux__)
bool CM_BenchmarkCPU_LinuxGetInfo(
    CM_BenchmarkCPUInfo* info);
#endif

#if defined(_WIN32)
bool CM_BenchmarkCPU_WindowsGetInfo(
    CM_BenchmarkCPUInfo* info);
#endif

/* ============================================================
 * Internal Helpers
 * ============================================================ */

static CM_BenchmarkCPUArchitecture
CM_BenchmarkCPU_DetectArchitecture(void)
{
#if defined(__x86_64__) || defined(_M_X64)
    return CM_BENCHMARK_CPU_ARCH_X86_64;
#elif defined(__i386__) || defined(_M_IX86)
    return CM_BENCHMARK_CPU_ARCH_X86;
#elif defined(__aarch64__) || defined(_M_ARM64)
    return CM_BENCHMARK_CPU_ARCH_ARM64;
#elif defined(__arm__) || defined(_M_ARM)
    return CM_BENCHMARK_CPU_ARCH_ARM;
#else
    return CM_BENCHMARK_CPU_ARCH_UNKNOWN;
#endif
}

/* ============================================================
 * CPU Information API
 * ============================================================ */

bool CM_BenchmarkCPU_GetInfo(
    CM_BenchmarkCPUInfo* info)
{
    if (info == NULL)
        return false;

    CM_BenchmarkCPUInfo result;
    memset(&result, 0, sizeof(result));

    result.architecture =
        CM_BenchmarkCPU_DetectArchitecture();

    if (result.architecture == CM_BENCHMARK_CPU_ARCH_UNKNOWN)
        return false;

#if defined(__linux__)

    if (!CM_BenchmarkCPU_LinuxGetInfo(&result))
        return false;

#elif defined(_WIN32)

    if (!CM_BenchmarkCPU_WindowsGetInfo(&result))
        return false;

#else

    return false;

#endif

    *info = result;
    return true;
}
