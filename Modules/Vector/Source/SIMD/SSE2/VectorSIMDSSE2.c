
#include "VectorSIMDSSE2.h"

#include <emmintrin.h>

static CM_Vector2F32
SSE2_Vector2_AddF32(CM_Vector2F32 a, CM_Vector2F32 b)
{
    const __m128 va = _mm_setr_ps(a.x, a.y, 0.0f, 0.0f);
    const __m128 vb = _mm_setr_ps(b.x, b.y, 0.0f, 0.0f);

    const __m128 result = _mm_add_ps(va, vb);

    CM_Float32 components[4];
    _mm_storeu_ps(components, result);

    CM_Vector2F32 output =
    {
        components[0],
        components[1]
    };

    return output;
}

static CM_Vector2F32
SSE2_Vector2_SubtractF32(CM_Vector2F32 a, CM_Vector2F32 b)
{
    const __m128 va = _mm_setr_ps(a.x, a.y, 0.0f, 0.0f);
    const __m128 vb = _mm_setr_ps(b.x, b.y, 0.0f, 0.0f);

    const __m128 result = _mm_sub_ps(va, vb);

    CM_Float32 components[4];
    _mm_storeu_ps(components, result);

    CM_Vector2F32 output =
    {
        components[0],
        components[1]
    };

    return output;
}

static CM_Vector2F32
SSE2_Vector2_NegateF32(CM_Vector2F32 value)
{
    const __m128 vector = _mm_setr_ps(value.x, value.y, 0.0f, 0.0f);

    const __m128 signMask = _mm_set1_ps(-0.0f);
    const __m128 result = _mm_xor_ps(vector, signMask);

    CM_Float32 components[4];
    _mm_storeu_ps(components, result);

    CM_Vector2F32 output =
    {
        components[0],
        components[1]
    };

    return output;
}

static CM_Vector2F64
SSE2_Vector2_AddF64(CM_Vector2F64 a, CM_Vector2F64 b)
{
    const __m128d va = _mm_setr_pd(a.x, a.y);
    const __m128d vb = _mm_setr_pd(b.x, b.y);

    const __m128d result = _mm_add_pd(va, vb);

    CM_Float64 components[2];
    _mm_storeu_pd(components, result);

    CM_Vector2F64 output = { components[0], components[1] };
    return output;
}

static CM_Vector2F64
SSE2_Vector2_SubtractF64(CM_Vector2F64 a, CM_Vector2F64 b)
{
    const __m128d va = _mm_setr_pd(a.x, a.y);
    const __m128d vb = _mm_setr_pd(b.x, b.y);

    const __m128d result = _mm_sub_pd(va, vb);

    CM_Float64 components[2];
    _mm_storeu_pd(components, result);

    CM_Vector2F64 output = { components[0], components[1] };
    return output;
}

static CM_Vector2F64
SSE2_Vector2_NegateF64(CM_Vector2F64 value)
{
    const __m128d vector = _mm_setr_pd(value.x, value.y);
    const __m128d signMask = _mm_set1_pd(-0.0);
    const __m128d result = _mm_xor_pd(vector, signMask);

    CM_Float64 components[2];
    _mm_storeu_pd(components, result);

    CM_Vector2F64 output = { components[0], components[1] };
    return output;
}

static CM_Vector3F32
SSE2_Vector3_AddF32(CM_Vector3F32 a, CM_Vector3F32 b)
{
    const __m128 va = _mm_setr_ps(a.x, a.y, a.z, 0.0f);
    const __m128 vb = _mm_setr_ps(b.x, b.y, b.z, 0.0f);

    const __m128 result = _mm_add_ps(va, vb);

    CM_Float32 components[4];
    _mm_storeu_ps(components, result);

    CM_Vector3F32 output =
    {
        components[0],
        components[1],
        components[2]
    };

    return output;
}

static CM_Vector3F32
SSE2_Vector3_SubtractF32(CM_Vector3F32 a, CM_Vector3F32 b)
{
    const __m128 va = _mm_setr_ps(a.x, a.y, a.z, 0.0f);
    const __m128 vb = _mm_setr_ps(b.x, b.y, b.z, 0.0f);

    const __m128 result = _mm_sub_ps(va, vb);

    CM_Float32 components[4];
    _mm_storeu_ps(components, result);

    CM_Vector3F32 output =
    {
        components[0],
        components[1],
        components[2]
    };

    return output;
}

static CM_Vector3F32
SSE2_Vector3_NegateF32(CM_Vector3F32 value)
{
    const __m128 vector = _mm_setr_ps(value.x, value.y, value.z, 0.0f);
    const __m128 signMask = _mm_set1_ps(-0.0f);
    const __m128 result = _mm_xor_ps(vector, signMask);

    CM_Float32 components[4];
    _mm_storeu_ps(components, result);

    CM_Vector3F32 output =
    {
        components[0],
        components[1],
        components[2]
    };

    return output;
}

static CM_Vector3F64
SSE2_Vector3_AddF64(CM_Vector3F64 a, CM_Vector3F64 b)
{
    const __m128d va0 = _mm_setr_pd(a.x, a.y);
    const __m128d vb0 = _mm_setr_pd(b.x, b.y);

    const __m128d va1 = _mm_set_sd(a.z);
    const __m128d vb1 = _mm_set_sd(b.z);

    const __m128d result0 = _mm_add_pd(va0, vb0);
    const __m128d result1 = _mm_add_sd(va1, vb1);

    CM_Float64 components[2];
    _mm_storeu_pd(components, result0);

    CM_Vector3F64 output =
    {
        components[0],
        components[1],
        _mm_cvtsd_f64(result1)
    };

    return output;
}

static CM_Vector3F64
SSE2_Vector3_SubtractF64(CM_Vector3F64 a, CM_Vector3F64 b)
{
    const __m128d va0 = _mm_setr_pd(a.x, a.y);
    const __m128d vb0 = _mm_setr_pd(b.x, b.y);

    const __m128d va1 = _mm_set_sd(a.z);
    const __m128d vb1 = _mm_set_sd(b.z);

    const __m128d result0 = _mm_sub_pd(va0, vb0);
    const __m128d result1 = _mm_sub_sd(va1, vb1);

    CM_Float64 components[2];
    _mm_storeu_pd(components, result0);

    CM_Vector3F64 output =
    {
        components[0],
        components[1],
        _mm_cvtsd_f64(result1)
    };

    return output;
}

static CM_Vector3F64
SSE2_Vector3_NegateF64(CM_Vector3F64 value)
{
    const __m128d vector0 = _mm_setr_pd(value.x, value.y);
    const __m128d vector1 = _mm_set_sd(value.z);

    const __m128d signMask = _mm_set1_pd(-0.0);
    const __m128d result0 = _mm_xor_pd(vector0, signMask);
    const __m128d result1 = _mm_xor_pd(vector1, signMask);

    CM_Float64 components[2];
    _mm_storeu_pd(components, result0);

    CM_Vector3F64 output =
    {
        components[0],
        components[1],
        _mm_cvtsd_f64(result1)
    };

    return output;
}

static CM_Vector4F32
SSE2_Vector4_AddF32(CM_Vector4F32 a, CM_Vector4F32 b)
{
    const __m128 va = _mm_setr_ps(a.x, a.y, a.z, a.w);
    const __m128 vb = _mm_setr_ps(b.x, b.y, b.z, b.w);

    const __m128 result = _mm_add_ps(va, vb);

    CM_Float32 components[4];
    _mm_storeu_ps(components, result);

    CM_Vector4F32 output =
    {
        components[0], components[1],
        components[2], components[3]
    };

    return output;
}

static CM_Vector4F32
SSE2_Vector4_SubtractF32(CM_Vector4F32 a, CM_Vector4F32 b)
{
    const __m128 va = _mm_setr_ps(a.x, a.y, a.z, a.w);
    const __m128 vb = _mm_setr_ps(b.x, b.y, b.z, b.w);

    const __m128 result = _mm_sub_ps(va, vb);

    CM_Float32 components[4];
    _mm_storeu_ps(components, result);

    CM_Vector4F32 output =
    {
        components[0], components[1],
        components[2], components[3]
    };

    return output;
}

static CM_Vector4F32
SSE2_Vector4_NegateF32(CM_Vector4F32 value)
{
    const __m128 vector =
        _mm_setr_ps(value.x, value.y, value.z, value.w);

    const __m128 signMask = _mm_set1_ps(-0.0f);
    const __m128 result = _mm_xor_ps(vector, signMask);

    CM_Float32 components[4];
    _mm_storeu_ps(components, result);

    CM_Vector4F32 output =
    {
        components[0], components[1],
        components[2], components[3]
    };

    return output;
}

static CM_Vector4F64
SSE2_Vector4_AddF64(CM_Vector4F64 a, CM_Vector4F64 b)
{
    const __m128d va0 = _mm_setr_pd(a.x, a.y);
    const __m128d vb0 = _mm_setr_pd(b.x, b.y);
    const __m128d va1 = _mm_setr_pd(a.z, a.w);
    const __m128d vb1 = _mm_setr_pd(b.z, b.w);

    const __m128d result0 = _mm_add_pd(va0, vb0);
    const __m128d result1 = _mm_add_pd(va1, vb1);

    CM_Float64 components0[2];
    CM_Float64 components1[2];

    _mm_storeu_pd(components0, result0);
    _mm_storeu_pd(components1, result1);

    CM_Vector4F64 output =
    {
        components0[0], components0[1],
        components1[0], components1[1]
    };

    return output;
}

static CM_Vector4F64
SSE2_Vector4_SubtractF64(CM_Vector4F64 a, CM_Vector4F64 b)
{
    const __m128d va0 = _mm_setr_pd(a.x, a.y);
    const __m128d vb0 = _mm_setr_pd(b.x, b.y);
    const __m128d va1 = _mm_setr_pd(a.z, a.w);
    const __m128d vb1 = _mm_setr_pd(b.z, b.w);

    const __m128d result0 = _mm_sub_pd(va0, vb0);
    const __m128d result1 = _mm_sub_pd(va1, vb1);

    CM_Float64 components0[2];
    CM_Float64 components1[2];

    _mm_storeu_pd(components0, result0);
    _mm_storeu_pd(components1, result1);

    CM_Vector4F64 output =
    {
        components0[0], components0[1],
        components1[0], components1[1]
    };

    return output;
}

static CM_Vector4F64
SSE2_Vector4_NegateF64(CM_Vector4F64 value)
{
    const __m128d vector0 = _mm_setr_pd(value.x, value.y);
    const __m128d vector1 = _mm_setr_pd(value.z, value.w);

    const __m128d signMask = _mm_set1_pd(-0.0);
    const __m128d result0 = _mm_xor_pd(vector0, signMask);
    const __m128d result1 = _mm_xor_pd(vector1, signMask);

    CM_Float64 components0[2];
    CM_Float64 components1[2];

    _mm_storeu_pd(components0, result0);
    _mm_storeu_pd(components1, result1);

    CM_Vector4F64 output =
    {
        components0[0], components0[1],
        components1[0], components1[1]
    };

    return output;
}

const CM_VectorSIMDOperations*
CM_VectorSIMDSSE2_GetOperations(void)
{
    static const CM_VectorSIMDOperations operations =
    {
        .backend = CM_VECTOR_SIMD_BACKEND_SSE2,

        /* Vector2 F32 */
        .addVector2F32 = SSE2_Vector2_AddF32,
        .subtractVector2F32 = SSE2_Vector2_SubtractF32,
        .negateVector2F32 = SSE2_Vector2_NegateF32,

        /* Vector2 F64 */
        .addVector2F64 = SSE2_Vector2_AddF64,
        .subtractVector2F64 = SSE2_Vector2_SubtractF64,
        .negateVector2F64 = SSE2_Vector2_NegateF64,

        /* Vector3 F32 */
        .addVector3F32 = SSE2_Vector3_AddF32,
        .subtractVector3F32 = SSE2_Vector3_SubtractF32,
        .negateVector3F32 = SSE2_Vector3_NegateF32,

        /* Vector3 F64 */
        .addVector3F64 = SSE2_Vector3_AddF64,
        .subtractVector3F64 = SSE2_Vector3_SubtractF64,
        .negateVector3F64 = SSE2_Vector3_NegateF64,

        /* Vector4 F32 */
        .addVector4F32 = SSE2_Vector4_AddF32,
        .subtractVector4F32 = SSE2_Vector4_SubtractF32,
        .negateVector4F32 = SSE2_Vector4_NegateF32,

        /* Vector4 F64 */
        .addVector4F64 = SSE2_Vector4_AddF64,
        .subtractVector4F64 = SSE2_Vector4_SubtractF64,
        .negateVector4F64 = SSE2_Vector4_NegateF64
    };

    return &operations;
}
