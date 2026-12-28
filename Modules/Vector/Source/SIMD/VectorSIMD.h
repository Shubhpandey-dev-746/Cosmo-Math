
#ifndef COSMOMATH_VECTOR_SIMD_VECTOR_SIMD_H
#define COSMOMATH_VECTOR_SIMD_VECTOR_SIMD_H

#include <stdbool.h>

#include "CosmoMath/Vector/Vector.h"

#ifdef __cplusplus
extern "C" {
#endif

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
 * Vector2 Operation Function Types
 * ============================================================ */

typedef CM_Vector2F32 (*CM_Vector2F32BinaryOperation)(
    CM_Vector2F32 a,
    CM_Vector2F32 b
);

typedef CM_Vector2F64 (*CM_Vector2F64BinaryOperation)(
    CM_Vector2F64 a,
    CM_Vector2F64 b
);

typedef CM_Vector2F32 (*CM_Vector2F32UnaryOperation)(
    CM_Vector2F32 value
);

typedef CM_Vector2F64 (*CM_Vector2F64UnaryOperation)(
    CM_Vector2F64 value
);

/* ============================================================
 * Vector3 Operation Function Types
 * ============================================================ */

typedef CM_Vector3F32 (*CM_Vector3F32BinaryOperation)(
    CM_Vector3F32 a,
    CM_Vector3F32 b
);

typedef CM_Vector3F64 (*CM_Vector3F64BinaryOperation)(
    CM_Vector3F64 a,
    CM_Vector3F64 b
);

typedef CM_Vector3F32 (*CM_Vector3F32UnaryOperation)(
    CM_Vector3F32 value
);

typedef CM_Vector3F64 (*CM_Vector3F64UnaryOperation)(
    CM_Vector3F64 value
);

/* ============================================================
 * Vector4 Operation Function Types
 * ============================================================ */

typedef CM_Vector4F32 (*CM_Vector4F32BinaryOperation)(
    CM_Vector4F32 a,
    CM_Vector4F32 b
);

typedef CM_Vector4F64 (*CM_Vector4F64BinaryOperation)(
    CM_Vector4F64 a,
    CM_Vector4F64 b
);

typedef CM_Vector4F32 (*CM_Vector4F32UnaryOperation)(
    CM_Vector4F32 value
);

typedef CM_Vector4F64 (*CM_Vector4F64UnaryOperation)(
    CM_Vector4F64 value
);

/* ============================================================
 * SIMD Backend Interface
 * ============================================================ */

typedef struct CM_VectorSIMDOperations
{
    CM_VectorSIMDBackend backend;

    /* Vector2 F32 */
    CM_Vector2F32BinaryOperation addVector2F32;
    CM_Vector2F32BinaryOperation subtractVector2F32;
    CM_Vector2F32UnaryOperation negateVector2F32;

    /* Vector2 F64 */
    CM_Vector2F64BinaryOperation addVector2F64;
    CM_Vector2F64BinaryOperation subtractVector2F64;
    CM_Vector2F64UnaryOperation negateVector2F64;

    /* Vector3 F32 */
    CM_Vector3F32BinaryOperation addVector3F32;
    CM_Vector3F32BinaryOperation subtractVector3F32;
    CM_Vector3F32UnaryOperation negateVector3F32;

    /* Vector3 F64 */
    CM_Vector3F64BinaryOperation addVector3F64;
    CM_Vector3F64BinaryOperation subtractVector3F64;
    CM_Vector3F64UnaryOperation negateVector3F64;

        /* Vector4 F32 */
    CM_Vector4F32BinaryOperation addVector4F32;
    CM_Vector4F32BinaryOperation subtractVector4F32;
    CM_Vector4F32UnaryOperation negateVector4F32;

    /* Vector4 F64 */
    CM_Vector4F64BinaryOperation addVector4F64;
    CM_Vector4F64BinaryOperation subtractVector4F64;
    CM_Vector4F64UnaryOperation negateVector4F64;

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

#ifdef __cplusplus
}
#endif

#endif /* COSMOMATH_VECTOR_SIMD_VECTOR_SIMD_H */
