
#include "VectorSIMDPlatformLinux.h"

#include <string.h>

#if defined(__i386__) || defined(__x86_64__)
#include <cpuid.h>
#endif

bool CM_VectorSIMD_PlatformDetectCapabilities(
    CM_VectorSIMDCapabilities* capabilities)
{
    if (capabilities == NULL)
        return false;

    memset(capabilities, 0, sizeof(*capabilities));

#if defined(__i386__) || defined(__x86_64__)

    unsigned int eax = 0;
    unsigned int ebx = 0;
    unsigned int ecx = 0;
    unsigned int edx = 0;

    const unsigned int maxLeaf = __get_cpuid_max(0, NULL);

    if (maxLeaf < 1)
        return true;

    /* CPUID leaf 1 */
    if (!__get_cpuid(1, &eax, &ebx, &ecx, &edx))
        return true;

    capabilities->sse2 =
        (edx & (1u << 26)) != 0;

    capabilities->sse41 =
        (ecx & (1u << 19)) != 0;

    const bool osxsave =
        (ecx & (1u << 27)) != 0;

    const bool avx =
        (ecx & (1u << 28)) != 0;

    /* Verify OS-managed XMM/YMM state */
    if (osxsave && avx)
    {
        unsigned int xcr0Low = 0;
        unsigned int xcr0High = 0;

        __asm__ volatile(
            "xgetbv"
            : "=a"(xcr0Low), "=d"(xcr0High)
            : "c"(0)
        );

        (void)xcr0High;

        capabilities->avxOSState =
            (xcr0Low & 0x6u) == 0x6u;
    }

    /* CPUID leaf 7: AVX2 */
    if (maxLeaf >= 7)
    {
        if (__get_cpuid_count(
                7, 0, &eax, &ebx, &ecx, &edx))
        {
            capabilities->avx2 =
                (ebx & (1u << 5)) != 0;
        }
    }

#endif

    return true;
}
