
#include "CosmoMathBenchmark/CPUInfo.h"

#include <windows.h>
#include <intrin.h>

#include <string.h>

#if defined(_M_IX86) || defined(_M_X64)

#pragma intrinsic(__cpuid)
#pragma intrinsic(__cpuidex)
#pragma intrinsic(_xgetbv)

#endif

/* ============================================================
 * Internal Helpers
 * ============================================================ */

static uint32_t CM_BenchmarkCPU_GetLogicalProcessorCount(void)
{
    DWORD count = GetActiveProcessorCount(ALL_PROCESSOR_GROUPS);

    return (count > 0) ? (uint32_t)count : 0;
}

/* ============================================================
 * CPU Vendor and Brand
 * ============================================================ */

static bool CM_BenchmarkCPU_GetVendorAndBrand(
    CM_BenchmarkCPUInfo* info)
{
    #if defined(_M_IX86) || defined(_M_X64)

        int registers[4] = {0};

        __cpuid(registers, 0);

        /* Vendor string: EBX, EDX, ECX */
        memcpy(info->vendor, &registers[1], 4);
        memcpy(info->vendor + 4, &registers[3], 4);
        memcpy(info->vendor + 8, &registers[2], 4);

        info->vendor[12] = '\0';

        /* Extended CPUID information */
        __cpuid(registers, (int)0x80000000);

        unsigned int max_extended_leaf =
            (unsigned int)registers[0];

        if (max_extended_leaf >= 0x80000004)
        {
            char brand[49] = {0};

            for (unsigned int leaf = 0; leaf < 3; ++leaf)
            {
                __cpuid(
                    registers,
                    (int)(0x80000002 + leaf));

                memcpy(
                    brand + (leaf * 16),
                    registers,
                    16);
            }

            memcpy(info->brand, brand, sizeof(brand));
            info->brand[48] = '\0';
        }

        return info->vendor[0] != '\0';

    #else

        (void)info;
        return false;

    #endif
}

/* ============================================================
 * SIMD Capability Detection
 * ============================================================ */

static void CM_BenchmarkCPU_DetectSIMD(
    CM_BenchmarkCPUInfo* info)
{
#if defined(_M_IX86) || defined(_M_X64)

    int registers[4] = {0};

    __cpuid(registers, 0);

    int max_basic_leaf = registers[0];

    if (max_basic_leaf < 1)
        return;

    __cpuidex(registers, 1, 0);

    unsigned int ecx = (unsigned int)registers[2];
    unsigned int edx = (unsigned int)registers[3];

    /* SSE family */
    info->sse   = (edx & (1u << 25)) != 0;
    info->sse2  = (edx & (1u << 26)) != 0;

    info->sse3  = (ecx & (1u << 0)) != 0;
    info->ssse3 = (ecx & (1u << 9)) != 0;
    info->sse41 = (ecx & (1u << 19)) != 0;
    info->sse42 = (ecx & (1u << 20)) != 0;

    /*
     * AVX requires both hardware support and
     * OS-enabled extended register state.
     */
    bool hardware_avx = (ecx & (1u << 28)) != 0;
    bool osxsave = (ecx & (1u << 27)) != 0;

    bool avx_usable = false;
    unsigned __int64 xcr0 = 0;

    if (hardware_avx && osxsave)
    {
        xcr0 = _xgetbv(0);

        avx_usable = (xcr0 & 0x6) == 0x6;
    }

    info->avx = avx_usable;

    /* AVX2 and AVX-512 require CPUID leaf 7. */
    if (max_basic_leaf >= 7)
    {
        __cpuidex(registers, 7, 0);

        unsigned int ebx = (unsigned int)registers[1];

        info->avx2 =
            avx_usable && ((ebx & (1u << 5)) != 0);

        bool avx512_os_state =
            (xcr0 & 0xE6) == 0xE6;

        info->avx512f =
            avx_usable &&
            avx512_os_state &&
            ((ebx & (1u << 16)) != 0);
    }

#endif
}

/* ============================================================
 * Windows CPU Information API
 * ============================================================ */

bool CM_BenchmarkCPU_WindowsGetInfo(
    CM_BenchmarkCPUInfo* info)
{
    if (info == NULL)
        return false;

    CM_BenchmarkCPUInfo result;
    memset(&result, 0, sizeof(result));
    #if defined(_M_X64)
        result.architecture = CM_BENCHMARK_CPU_ARCH_X86_64;
    #elif defined(_M_IX86)
        result.architecture = CM_BENCHMARK_CPU_ARCH_X86;
    #elif defined(_M_ARM64)
        result.architecture = CM_BENCHMARK_CPU_ARCH_ARM64;
    #elif defined(_M_ARM)
        result.architecture = CM_BENCHMARK_CPU_ARCH_ARM;
    #else
        result.architecture = CM_BENCHMARK_CPU_ARCH_UNKNOWN;
    #endif

    if (!CM_BenchmarkCPU_GetVendorAndBrand(&result))
        return false;

    result.logical_processor_count =
        CM_BenchmarkCPU_GetLogicalProcessorCount();

    if (result.logical_processor_count == 0)
        return false;

    CM_BenchmarkCPU_DetectSIMD(&result);

    *info = result;

    return true;
}
