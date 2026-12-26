
#include "VectorSIMD.h"

#include <string.h>

#if defined(_WIN32)
    #include "Platform/Windows/VectorSIMDPlatformWindows.h"
#elif defined(__linux__)
    #include "Platform/Linux/VectorSIMDPlatformLinux.h"
#endif

/* ============================================================
 * Backend Descriptors
 * ============================================================ */

static const CM_VectorSIMDOperations gScalarOperations = {
    CM_VECTOR_SIMD_BACKEND_SCALAR
};

static const CM_VectorSIMDOperations gSSE2Operations = {
    CM_VECTOR_SIMD_BACKEND_SSE2
};

static const CM_VectorSIMDOperations gSSE41Operations = {
    CM_VECTOR_SIMD_BACKEND_SSE41
};

static const CM_VectorSIMDOperations gAVX2Operations = {
    CM_VECTOR_SIMD_BACKEND_AVX2
};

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

static const CM_VectorSIMDOperations* CM_VectorSIMD_GetBackendOperations(
    CM_VectorSIMDBackend backend)
{
    switch (backend)
    {
        case CM_VECTOR_SIMD_BACKEND_SCALAR:
            return &gScalarOperations;

        case CM_VECTOR_SIMD_BACKEND_SSE2:
            return &gSSE2Operations;

        case CM_VECTOR_SIMD_BACKEND_SSE41:
            return &gSSE41Operations;

        case CM_VECTOR_SIMD_BACKEND_AVX2:
            return &gAVX2Operations;

        default:
            return NULL;
    }
}

/* ============================================================
 * Compile-Time Backend Override
 * ============================================================ */

const CM_VectorSIMDOperations* CM_VectorSIMD_GetOperations(void)
{
    CM_VectorSIMDCapabilities capabilities;

    if (!CM_VectorSIMD_DetectCapabilities(&capabilities))
        return NULL;

#if defined(COSMOMATH_VECTOR_SIMD_SCALAR)

    return &gScalarOperations;

#elif defined(COSMOMATH_VECTOR_SIMD_SSE2)

    if (!CM_VectorSIMD_IsBackendSupported(
            CM_VECTOR_SIMD_BACKEND_SSE2, &capabilities))
        return NULL;

    return &gSSE2Operations;

#elif defined(COSMOMATH_VECTOR_SIMD_SSE41)

    if (!CM_VectorSIMD_IsBackendSupported(
            CM_VECTOR_SIMD_BACKEND_SSE41, &capabilities))
        return NULL;

    return &gSSE41Operations;

#elif defined(COSMOMATH_VECTOR_SIMD_AVX2)

    if (!CM_VectorSIMD_IsBackendSupported(
            CM_VECTOR_SIMD_BACKEND_AVX2, &capabilities))
        return NULL;

    return &gAVX2Operations;

#elif defined(COSMOMATH_VECTOR_SIMD_AUTO)

    return CM_VectorSIMD_GetBackendOperations(
        CM_VectorSIMD_SelectBackend(&capabilities));

#else

    return NULL;

#endif
}
