#include "VectorSIMDScalar.h"

/* ============================================================
 * Vector2 F32 Operations
 * ============================================================ */

static CM_Vector2F32 Scalar_Vector2_AddF32(
    CM_Vector2F32 a, CM_Vector2F32 b)
{
    return (CM_Vector2F32){
        .x = a.x + b.x,
        .y = a.y + b.y
    };
}

static CM_Vector2F32 Scalar_Vector2_SubtractF32(
    CM_Vector2F32 a, CM_Vector2F32 b)
{
    return (CM_Vector2F32){
        .x = a.x - b.x,
        .y = a.y - b.y
    };
}

static CM_Vector2F32 Scalar_Vector2_NegateF32(
    CM_Vector2F32 value)
{
    return (CM_Vector2F32){
        .x = -value.x,
        .y = -value.y
    };
}

/* ============================================================
 * Vector2 F64 Operations
 * ============================================================ */

static CM_Vector2F64 Scalar_Vector2_AddF64(
    CM_Vector2F64 a, CM_Vector2F64 b)
{
    return (CM_Vector2F64){
        .x = a.x + b.x,
        .y = a.y + b.y
    };
}

static CM_Vector2F64 Scalar_Vector2_SubtractF64(
    CM_Vector2F64 a, CM_Vector2F64 b)
{
    return (CM_Vector2F64){
        .x = a.x - b.x,
        .y = a.y - b.y
    };
}

static CM_Vector2F64 Scalar_Vector2_NegateF64(
    CM_Vector2F64 value)
{
    return (CM_Vector2F64){
        .x = -value.x,
        .y = -value.y
    };
}

/* ============================================================
 * Vector3 F32 Operations
 * ============================================================ */

static CM_Vector3F32 Scalar_Vector3_AddF32(
    CM_Vector3F32 a, CM_Vector3F32 b)
{
    return (CM_Vector3F32){
        a.x + b.x,
        a.y + b.y,
        a.z + b.z
    };
}

static CM_Vector3F32 Scalar_Vector3_SubtractF32(
    CM_Vector3F32 a, CM_Vector3F32 b)
{
    return (CM_Vector3F32){
        a.x - b.x,
        a.y - b.y,
        a.z - b.z
    };
}

static CM_Vector3F32 Scalar_Vector3_NegateF32(
    CM_Vector3F32 value)
{
    return (CM_Vector3F32){
        -value.x,
        -value.y,
        -value.z
    };
}

/* ============================================================
 * Vector3 F64 Operations
 * ============================================================ */

static CM_Vector3F64 Scalar_Vector3_AddF64(
    CM_Vector3F64 a, CM_Vector3F64 b)
{
    return (CM_Vector3F64){
        a.x + b.x,
        a.y + b.y,
        a.z + b.z
    };
}

static CM_Vector3F64 Scalar_Vector3_SubtractF64(
    CM_Vector3F64 a, CM_Vector3F64 b)
{
    return (CM_Vector3F64){
        a.x - b.x,
        a.y - b.y,
        a.z - b.z
    };
}

static CM_Vector3F64 Scalar_Vector3_NegateF64(
    CM_Vector3F64 value)
{
    return (CM_Vector3F64){
        -value.x,
        -value.y,
        -value.z
    };
}

/* ============================================================
 * Vector4 F32 Operations
 * ============================================================ */

static CM_Vector4F32 Scalar_Vector4_AddF32(
    CM_Vector4F32 a, CM_Vector4F32 b)
{
    return (CM_Vector4F32){
        a.x + b.x,
        a.y + b.y,
        a.z + b.z,
        a.w + b.w
    };
}

static CM_Vector4F32 Scalar_Vector4_SubtractF32(
    CM_Vector4F32 a, CM_Vector4F32 b)
{
    return (CM_Vector4F32){
        a.x - b.x,
        a.y - b.y,
        a.z - b.z,
        a.w - b.w
    };
}

static CM_Vector4F32 Scalar_Vector4_NegateF32(
    CM_Vector4F32 value)
{
    return (CM_Vector4F32){
        -value.x,
        -value.y,
        -value.z,
        -value.w
    };
}

/* ============================================================
 * Vector4 F64 Operations
 * ============================================================ */

static CM_Vector4F64 Scalar_Vector4_AddF64(
    CM_Vector4F64 a, CM_Vector4F64 b)
{
    return (CM_Vector4F64){
        a.x + b.x,
        a.y + b.y,
        a.z + b.z,
        a.w + b.w
    };
}

static CM_Vector4F64 Scalar_Vector4_SubtractF64(
    CM_Vector4F64 a, CM_Vector4F64 b)
{
    return (CM_Vector4F64){
        a.x - b.x,
        a.y - b.y,
        a.z - b.z,
        a.w - b.w
    };
}

static CM_Vector4F64 Scalar_Vector4_NegateF64(
    CM_Vector4F64 value)
{
    return (CM_Vector4F64){
        -value.x,
        -value.y,
        -value.z,
        -value.w
    };
}

/* ============================================================
 * Scalar Backend Operations
 * ============================================================ */

const CM_VectorSIMDOperations*
CM_VectorSIMDScalar_GetOperations(void)
{
    static const CM_VectorSIMDOperations operations =
    {
        .backend = CM_VECTOR_SIMD_BACKEND_SCALAR,

        .addVector2F32 = Scalar_Vector2_AddF32,
        .subtractVector2F32 = Scalar_Vector2_SubtractF32,
        .negateVector2F32 = Scalar_Vector2_NegateF32,

        .addVector2F64 = Scalar_Vector2_AddF64,
        .subtractVector2F64 = Scalar_Vector2_SubtractF64,
        .negateVector2F64 = Scalar_Vector2_NegateF64,

        .addVector3F32 = Scalar_Vector3_AddF32,
        .subtractVector3F32 = Scalar_Vector3_SubtractF32,
        .negateVector3F32 = Scalar_Vector3_NegateF32,

        .addVector3F64 = Scalar_Vector3_AddF64,
        .subtractVector3F64 = Scalar_Vector3_SubtractF64,
        .negateVector3F64 = Scalar_Vector3_NegateF64,

        .addVector4F32 = Scalar_Vector4_AddF32,
        .subtractVector4F32 = Scalar_Vector4_SubtractF32,
        .negateVector4F32 = Scalar_Vector4_NegateF32,

        .addVector4F64 = Scalar_Vector4_AddF64,
        .subtractVector4F64 = Scalar_Vector4_SubtractF64,
        .negateVector4F64 = Scalar_Vector4_NegateF64
    };

    return &operations;
}