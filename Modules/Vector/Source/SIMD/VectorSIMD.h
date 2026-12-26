
#ifndef COSMOMATH_VECTOR_SIMD_VECTOR_SIMD_H
#define COSMOMATH_VECTOR_SIMD_VECTOR_SIMD_H

#include <stdbool.h>

#include "CosmoMath/Core/Types.h"

/* ============================================================
 * SIMD Backend Identification
 * ============================================================ */

typedef enum CM_VectorSIMDBackend
{
    CM_VECTOR_SIMD_BACKEND_SCALAR = 0,
    CM_VECTOR_SIMD_BACKEND_SSE2,
    CM_VECTOR_SIMD_BACKEND_SSE41,
    CM_VECTOR_SIMD_BACKEND_AVX2,
    CM_VECTOR_SIMD_BACKEND_UNSUPPORTED
} CM_VectorSIMDBackend;

/* ============================================================
 * SIMD Capability Information
 * ============================================================ */

typedef struct CM_VectorSIMDCapabilities
{
    bool sse2;
    bool sse41;

    /* CPU hardware support */
    bool avx2;

    /* OSXSAVE and XGETBV state validation */
    bool avxOSState;

} CM_VectorSIMDCapabilities;

/* ============================================================
 * SIMD Backend Interface
 * ============================================================ */

typedef struct CM_VectorSIMDOperations
{
    CM_VectorSIMDBackend backend;

} CM_VectorSIMDOperations;

/* ============================================================
 * Runtime CPU Detection and Backend Selection
 * ============================================================ */

bool CM_VectorSIMD_DetectCapabilities(
    CM_VectorSIMDCapabilities* capabilities
);

bool CM_VectorSIMD_IsBackendSupported(
    CM_VectorSIMDBackend backend,
    const CM_VectorSIMDCapabilities* capabilities
);

CM_VectorSIMDBackend CM_VectorSIMD_SelectBackend(
    const CM_VectorSIMDCapabilities* capabilities
);

const CM_VectorSIMDOperations* CM_VectorSIMD_GetOperations(void);

#endif /* COSMOMATH_VECTOR_SIMD_VECTOR_SIMD_H */
