
#include "CosmoMathBenchmark/CPUInfo.h"

#include <stdio.h>
#include <string.h>
#include <unistd.h>

/* ============================================================
 * Linux CPU Information
 * ============================================================ */

static bool CM_BenchmarkCPU_ReadProcCPUInfo(
    CM_BenchmarkCPUInfo* info)
{
    FILE* file = fopen("/proc/cpuinfo", "r");

    if (file == NULL)
        return false;

    char line[512];

    while (fgets(line, sizeof(line), file) != NULL)
    {
        char* separator = strchr(line, ':');

        if (separator == NULL)
            continue;

        *separator = '\0';

        char* key = line;

        size_t key_length = strlen(key);

        while (key_length > 0 &&
               (key[key_length - 1] == ' ' ||
                key[key_length - 1] == '\t'))
        {
            key[--key_length] = '\0';
        }

        char* value = separator + 1;

        while (*value == ' ' || *value == '\t')
            ++value;

        value[strcspn(value, "\r\n")] = '\0';

        if (strcmp(key, "vendor_id") == 0)
        {
            snprintf(info->vendor, sizeof(info->vendor), "%s", value);
        }
        else if (strcmp(key, "model name") == 0)
        {
            snprintf(info->brand, sizeof(info->brand), "%s", value);
        }

        if (info->vendor[0] != '\0' &&
            info->brand[0] != '\0')
            break;
    }

    fclose(file);

    if (info->vendor[0] == '\0' ||
        info->brand[0] == '\0')
    {
        return false;
    }

    return true;
}

/* ============================================================
 * Logical Processor Count
 * ============================================================ */

static bool CM_BenchmarkCPU_GetLogicalProcessorCount(
    CM_BenchmarkCPUInfo* info)
{
    long count = sysconf(_SC_NPROCESSORS_ONLN);

    if (count <= 0)
        return false;

    info->logical_processor_count = (uint32_t)count;

    return true;
}

/* ============================================================
 * SIMD Feature Detection
 * ============================================================ */

static void CM_BenchmarkCPU_DetectSIMD(
    CM_BenchmarkCPUInfo* info)
{
#if defined(__x86_64__) || defined(__i386__)

    __builtin_cpu_init();

    info->sse    = __builtin_cpu_supports("sse");
    info->sse2   = __builtin_cpu_supports("sse2");
    info->sse3   = __builtin_cpu_supports("sse3");
    info->ssse3  = __builtin_cpu_supports("ssse3");
    info->sse41  = __builtin_cpu_supports("sse4.1");
    info->sse42  = __builtin_cpu_supports("sse4.2");

    info->avx    = __builtin_cpu_supports("avx");
    info->avx2   = __builtin_cpu_supports("avx2");

    info->avx512f =
        __builtin_cpu_supports("avx512f");

#elif defined(__aarch64__)

    info->neon = true;

#elif defined(__arm__) && defined(__linux__)

    #if defined(__ARM_NEON)
        info->neon = true;
    #else
        info->neon = false;
    #endif

#endif

}

/* ============================================================
 * Linux Backend API
 * ============================================================ */

bool CM_BenchmarkCPU_LinuxGetInfo(
    CM_BenchmarkCPUInfo* info)
{
    if (info == NULL)
        return false;

    if (!CM_BenchmarkCPU_ReadProcCPUInfo(info))
        return false;

    if (!CM_BenchmarkCPU_GetLogicalProcessorCount(info))
        return false;

    CM_BenchmarkCPU_DetectSIMD(info);

    return true;
}
