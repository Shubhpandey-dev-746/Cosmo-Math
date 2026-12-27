
#include "VectorSIMD.h"

#include <string.h>
#include "Scalar/VectorSIMDScalar.h"

#if defined(_M_X64) || defined(__x86_64__)
    #include "SSE2/VectorSIMDSSE2.h"
    #define CM_VECTOR_HAS_SSE2_BACKEND 1
#endif

#if defined(_WIN32)
    #include "Platform/Windows/VectorSIMDPlatformWindows.h"
#elif defined(__linux__)
    #include "Platform/Linux/VectorSIMDPlatformLinux.h"
#endif

/* ============================================================
 * Backend Operations
 * ============================================================ */

static const CM_VectorSIMDOperations* gScalarOperations(void)
{
    return CM_VectorSIMDScalar_GetOperations();
}

/* ============================================================
 * CPU Capability Detection
 * ============================================================ */

bool CM_VectorSIMD_DetectCapabilities(
    CM_VectorSIMDCapabilities* capabilities)
{
    if (capabilities == NULL)
        return false;

    memset(capabilities, 0, sizeof(*capabilities));

#if defined(_WIN32) || defined(__linux__)
    return CM_VectorSIMD_PlatformDetectCapabilities(capabilities);
#else
    return true;
#endif
}

/* ============================================================
 * Backend Support Validation
 * ============================================================ */

bool CM_VectorSIMD_IsBackendSupported(
    CM_VectorSIMDBackend backend,
    const CM_VectorSIMDCapabilities* capabilities)
{
    if (backend == CM_VECTOR_SIMD_BACKEND_SCALAR)
        return true;

    if (capabilities == NULL)
        return false;

    switch (backend)
    {
        case CM_VECTOR_SIMD_BACKEND_SSE2:
            return capabilities->sse2;

        case CM_VECTOR_SIMD_BACKEND_SSE41:
            return capabilities->sse41;

        case CM_VECTOR_SIMD_BACKEND_AVX2:
            return capabilities->avx2 &&
                   capabilities->avxOSState;

        default:
            return false;
    }
}

/* ============================================================
 * Automatic Backend Selection
 * ============================================================ */

CM_VectorSIMDBackend CM_VectorSIMD_SelectBackend(
    const CM_VectorSIMDCapabilities* capabilities)
{
    if (capabilities == NULL)
        return CM_VECTOR_SIMD_BACKEND_UNSUPPORTED;

    if (CM_VectorSIMD_IsBackendSupported(
            CM_VECTOR_SIMD_BACKEND_AVX2, capabilities))
        return CM_VECTOR_SIMD_BACKEND_AVX2;

    if (CM_VectorSIMD_IsBackendSupported(
            CM_VECTOR_SIMD_BACKEND_SSE41, capabilities))
        return CM_VECTOR_SIMD_BACKEND_SSE41;

    if (CM_VectorSIMD_IsBackendSupported(
            CM_VECTOR_SIMD_BACKEND_SSE2, capabilities))
        return CM_VECTOR_SIMD_BACKEND_SSE2;

    return CM_VECTOR_SIMD_BACKEND_SCALAR;
}

/* ============================================================
 * Backend Operations Lookup
 * ============================================================ */

static const CM_VectorSIMDOperations*
CM_VectorSIMD_GetBackendOperations(CM_VectorSIMDBackend backend)
{
    switch (backend)
    {
        case CM_VECTOR_SIMD_BACKEND_SCALAR:
            return gScalarOperations();

        #if defined(CM_VECTOR_HAS_SSE2_BACKEND)
                case CM_VECTOR_SIMD_BACKEND_SSE2:
                    return CM_VectorSIMDSSE2_GetOperations();
        #endif

        default:
            return NULL;
    }
}

/* ============================================================
 * Compile-Time Backend Override
 * ============================================================ */

const CM_VectorSIMDOperations*
CM_VectorSIMD_GetOperations(void)
{
    CM_VectorSIMDCapabilities capabilities;

    if (!CM_VectorSIMD_DetectCapabilities(&capabilities))
        return NULL;

#if defined(COSMOMATH_VECTOR_SIMD_SCALAR)

    return CM_VectorSIMD_GetBackendOperations(
        CM_VECTOR_SIMD_BACKEND_SCALAR
    );

#elif defined(COSMOMATH_VECTOR_SIMD_AUTO)

#if defined(CM_VECTOR_HAS_SSE2_BACKEND)

    const CM_VectorSIMDBackend selectedBackend =
        CM_VectorSIMD_IsBackendSupported(
            CM_VECTOR_SIMD_BACKEND_SSE2,
            &capabilities
        )
            ? CM_VECTOR_SIMD_BACKEND_SSE2
            : CM_VECTOR_SIMD_BACKEND_SCALAR;

#else

    const CM_VectorSIMDBackend selectedBackend =
        CM_VECTOR_SIMD_BACKEND_SCALAR;

#endif

    return CM_VectorSIMD_GetBackendOperations(selectedBackend);

#elif defined(COSMOMATH_VECTOR_SIMD_SSE2)

    if (!CM_VectorSIMD_IsBackendSupported(
            CM_VECTOR_SIMD_BACKEND_SSE2,
            &capabilities))
        return NULL;

    return CM_VectorSIMD_GetBackendOperations(
        CM_VECTOR_SIMD_BACKEND_SSE2
    );

#elif defined(COSMOMATH_VECTOR_SIMD_SSE41) || \
      defined(COSMOMATH_VECTOR_SIMD_AVX2)

    return NULL;

#else

    return NULL;

#endif
}
