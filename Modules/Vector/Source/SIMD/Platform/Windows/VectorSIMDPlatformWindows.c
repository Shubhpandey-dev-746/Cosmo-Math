
#include "VectorSIMDPlatformWindows.h"

#include <intrin.h>
#include <string.h>

#if defined(_M_IX86) || defined(_M_X64)

#pragma intrinsic(__cpuid)
#pragma intrinsic(__cpuidex)
#pragma intrinsic(_xgetbv)

#endif

bool CM_VectorSIMD_PlatformDetectCapabilities(
    CM_VectorSIMDCapabilities* capabilities)
{
    if (capabilities == NULL)
        return false;

    memset(capabilities, 0, sizeof(*capabilities));

#if defined(_M_IX86) || defined(_M_X64)

    int registers[4] = { 0, 0, 0, 0 };

    __cpuid(registers, 0);

    const int maxLeaf = registers[0];

    if (maxLeaf < 1)
        return true;

    /* CPUID leaf 1 */
    __cpuidex(registers, 1, 0);

    const unsigned int ecx = (unsigned int)registers[2];
    const unsigned int edx = (unsigned int)registers[3];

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
        const unsigned __int64 xcr0 = _xgetbv(0);

        capabilities->avxOSState =
            (xcr0 & 0x6) == 0x6;
    }

    /* CPUID leaf 7: AVX2 */
    if (maxLeaf >= 7)
    {
        __cpuidex(registers, 7, 0);

        const unsigned int ebx =
            (unsigned int)registers[1];

        capabilities->avx2 =
            (ebx & (1u << 5)) != 0;
    }

#endif

    return true;
}
