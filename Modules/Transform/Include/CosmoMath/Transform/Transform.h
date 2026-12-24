/*
 * CosmoMath Transform Module
 *
 * Provides 2D and 3D position, rotation, and scale transforms
 * using single-precision and double-precision floating-point values.
 *
 * General conventions:
 *
 * - Matrices use column-major storage.
 * - Vectors are treated as column vectors.
 * - Transform matrices use Translation * Rotation * Scale (T * R * S).
 * - Points are affected by translation, rotation, and scale.
 * - Directions are affected by rotation and scale, but not translation.
 * - Combine(parent, local) applies the local transform relative to
 *   the parent transform.
 *
 * Numerical and failure behavior:
 *
 * - Functions returning bool report success or failure.
 * - Invalid inputs and non-finite results are rejected.
 * - Output pointers must not be NULL.
 * - Output values are modified only when an operation succeeds.
 * - Combine and Inverse may fail when the resulting transformation
 *   cannot be represented by position, rotation, and scale alone.
 *
 * Rotation:
 *
 * - 2D rotation is expressed in radians.
 * - 3D rotation is represented by a quaternion.
 *
 */

#ifndef COSMOMATH_TRANSFORM_TRANSFORM_H
#define COSMOMATH_TRANSFORM_TRANSFORM_H

#include <stdbool.h>

#include "CosmoMath/Vector/Vector.h"
#include "CosmoMath/Quaternion/Quaternion.h"
#include "CosmoMath/Matrix/Matrix.h"

/* ============================================================
 * Transform 2D Types
 * Rotation is represented in radians.
 * ============================================================ */

typedef struct CM_Transform2F32
{
    CM_Vector2F32 position;
    CM_Float32 rotation;
    CM_Vector2F32 scale;
} CM_Transform2F32;

typedef struct CM_Transform2F64
{
    CM_Vector2F64 position;
    CM_Float64 rotation;
    CM_Vector2F64 scale;
} CM_Transform2F64;

/* ============================================================
 * Transform 3D Types
 * Rotation is represented by a quaternion.
 * ============================================================ */

typedef struct CM_Transform3F32
{
    CM_Vector3F32 position;
    CM_QuaternionF32 rotation;
    CM_Vector3F32 scale;
} CM_Transform3F32;

typedef struct CM_Transform3F64
{
    CM_Vector3F64 position;
    CM_QuaternionF64 rotation;
    CM_Vector3F64 scale;
} CM_Transform3F64;

/* ============================================================
 * Transform 2D F32
 * ============================================================ */

CM_Transform2F32 CM_Transform2_IdentityF32(void);

bool CM_Transform2_IsValidF32(CM_Transform2F32 transform);

bool CM_Transform2_ToMatrixF32(
    CM_Transform2F32 transform,
    CM_Matrix3F32* result
);

bool CM_Transform2_TransformPointF32(
    CM_Transform2F32 transform,
    CM_Vector2F32 point,
    CM_Vector2F32* result
);

bool CM_Transform2_TransformDirectionF32(
    CM_Transform2F32 transform,
    CM_Vector2F32 direction,
    CM_Vector2F32* result
);

bool CM_Transform2_CombineF32(
    CM_Transform2F32 parent,
    CM_Transform2F32 local,
    CM_Transform2F32* result
);

bool CM_Transform2_InverseF32(
    CM_Transform2F32 transform,
    CM_Transform2F32* result
);

/* ============================================================
 * Transform 2D F64
 * ============================================================ */

CM_Transform2F64 CM_Transform2_IdentityF64(void);

bool CM_Transform2_IsValidF64(CM_Transform2F64 transform);

bool CM_Transform2_ToMatrixF64(
    CM_Transform2F64 transform,
    CM_Matrix3F64* result
);

bool CM_Transform2_TransformPointF64(
    CM_Transform2F64 transform,
    CM_Vector2F64 point,
    CM_Vector2F64* result
);

bool CM_Transform2_TransformDirectionF64(
    CM_Transform2F64 transform,
    CM_Vector2F64 direction,
    CM_Vector2F64* result
);

bool CM_Transform2_CombineF64(
    CM_Transform2F64 parent,
    CM_Transform2F64 local,
    CM_Transform2F64* result
);

bool CM_Transform2_InverseF64(
    CM_Transform2F64 transform,
    CM_Transform2F64* result
);

/* ============================================================
 * Transform 3D F32
 * ============================================================ */

CM_Transform3F32 CM_Transform3_IdentityF32(void);

bool CM_Transform3_IsValidF32(CM_Transform3F32 transform);

bool CM_Transform3_ToMatrixF32(
    CM_Transform3F32 transform,
    CM_Matrix4F32* result
);

bool CM_Transform3_TransformPointF32(
    CM_Transform3F32 transform,
    CM_Vector3F32 point,
    CM_Vector3F32* result
);

bool CM_Transform3_TransformDirectionF32(
    CM_Transform3F32 transform,
    CM_Vector3F32 direction,
    CM_Vector3F32* result
);

bool CM_Transform3_CombineF32(
    CM_Transform3F32 parent,
    CM_Transform3F32 local,
    CM_Transform3F32* result
);

bool CM_Transform3_InverseF32(
    CM_Transform3F32 transform,
    CM_Transform3F32* result
);

/* ============================================================
 * Transform 3D F64
 * ============================================================ */

CM_Transform3F64 CM_Transform3_IdentityF64(void);

bool CM_Transform3_IsValidF64(CM_Transform3F64 transform);

bool CM_Transform3_ToMatrixF64(
    CM_Transform3F64 transform,
    CM_Matrix4F64* result
);

bool CM_Transform3_TransformPointF64(
    CM_Transform3F64 transform,
    CM_Vector3F64 point,
    CM_Vector3F64* result
);

bool CM_Transform3_TransformDirectionF64(
    CM_Transform3F64 transform,
    CM_Vector3F64 direction,
    CM_Vector3F64* result
);

bool CM_Transform3_CombineF64(
    CM_Transform3F64 parent,
    CM_Transform3F64 local,
    CM_Transform3F64* result
);

bool CM_Transform3_InverseF64(
    CM_Transform3F64 transform,
    CM_Transform3F64* result
);

#endif /* COSMOMATH_TRANSFORM_TRANSFORM_H */
