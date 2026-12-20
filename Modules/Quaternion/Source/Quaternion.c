
#include <math.h>
#include <float.h>

#include "CosmoMath/Quaternion/Quaternion.h"

/* Constants */

CM_QuaternionF32 CM_Quaternion_ZeroF32(void)
{
    return (CM_QuaternionF32){ 0.0f, 0.0f, 0.0f, 0.0f };
}

CM_QuaternionF32 CM_Quaternion_IdentityF32(void)
{
    return (CM_QuaternionF32){ 0.0f, 0.0f, 0.0f, 1.0f };
}

CM_QuaternionF64 CM_Quaternion_ZeroF64(void)
{
    return (CM_QuaternionF64){ 0.0, 0.0, 0.0, 0.0 };
}

CM_QuaternionF64 CM_Quaternion_IdentityF64(void)
{
    return (CM_QuaternionF64){ 0.0, 0.0, 0.0, 1.0 };
}

/* Arithmetic: F32 */

CM_QuaternionF32 CM_Quaternion_AddF32(
    CM_QuaternionF32 a,
    CM_QuaternionF32 b
)
{
    return (CM_QuaternionF32)
    {
        a.x + b.x,
        a.y + b.y,
        a.z + b.z,
        a.w + b.w
    };
}

CM_QuaternionF32 CM_Quaternion_SubtractF32(
    CM_QuaternionF32 a,
    CM_QuaternionF32 b
)
{
    return (CM_QuaternionF32)
    {
        a.x - b.x,
        a.y - b.y,
        a.z - b.z,
        a.w - b.w
    };
}

CM_QuaternionF32 CM_Quaternion_NegateF32(
    CM_QuaternionF32 q
)
{
    return (CM_QuaternionF32)
    {
        -q.x, -q.y, -q.z, -q.w
    };
}

/* Arithmetic: F64 */

CM_QuaternionF64 CM_Quaternion_AddF64(
    CM_QuaternionF64 a,
    CM_QuaternionF64 b
)
{
    return (CM_QuaternionF64)
    {
        a.x + b.x,
        a.y + b.y,
        a.z + b.z,
        a.w + b.w
    };
}

CM_QuaternionF64 CM_Quaternion_SubtractF64(
    CM_QuaternionF64 a,
    CM_QuaternionF64 b
)
{
    return (CM_QuaternionF64)
    {
        a.x - b.x,
        a.y - b.y,
        a.z - b.z,
        a.w - b.w
    };
}

CM_QuaternionF64 CM_Quaternion_NegateF64(
    CM_QuaternionF64 q
)
{
    return (CM_QuaternionF64)
    {
        -q.x, -q.y, -q.z, -q.w
    };
}

/* Multiplication: F32 */

CM_QuaternionF32 CM_Quaternion_MultiplyScalarF32(
    CM_QuaternionF32 q,
    CM_Float32 scalar
)
{
    return (CM_QuaternionF32)
    {
        q.x * scalar,
        q.y * scalar,
        q.z * scalar,
        q.w * scalar
    };
}

CM_QuaternionF32 CM_Quaternion_MultiplyF32(
    CM_QuaternionF32 a,
    CM_QuaternionF32 b
)
{
    return (CM_QuaternionF32)
    {
        a.w * b.x + a.x * b.w + a.y * b.z - a.z * b.y,
        a.w * b.y - a.x * b.z + a.y * b.w + a.z * b.x,
        a.w * b.z + a.x * b.y - a.y * b.x + a.z * b.w,
        a.w * b.w - a.x * b.x - a.y * b.y - a.z * b.z
    };
}

/* Multiplication: F64 */

CM_QuaternionF64 CM_Quaternion_MultiplyScalarF64(
    CM_QuaternionF64 q,
    CM_Float64 scalar
)
{
    return (CM_QuaternionF64)
    {
        q.x * scalar,
        q.y * scalar,
        q.z * scalar,
        q.w * scalar
    };
}

CM_QuaternionF64 CM_Quaternion_MultiplyF64(
    CM_QuaternionF64 a,
    CM_QuaternionF64 b
)
{
    return (CM_QuaternionF64)
    {
        a.w * b.x + a.x * b.w + a.y * b.z - a.z * b.y,
        a.w * b.y - a.x * b.z + a.y * b.w + a.z * b.x,
        a.w * b.z + a.x * b.y - a.y * b.x + a.z * b.w,
        a.w * b.w - a.x * b.x - a.y * b.y - a.z * b.z
    };
}

/* Mathematics: F32 */

CM_Float32 CM_Quaternion_DotF32(
    CM_QuaternionF32 a,
    CM_QuaternionF32 b
)
{
    return
        a.x * b.x +
        a.y * b.y +
        a.z * b.z +
        a.w * b.w;
}

CM_Float32 CM_Quaternion_LengthSquaredF32(
    CM_QuaternionF32 q
)
{
    return CM_Quaternion_DotF32(q, q);
}

CM_Float32 CM_Quaternion_LengthF32(
    CM_QuaternionF32 q
)
{
    return hypotf(
        hypotf(q.x, q.y),
        hypotf(q.z, q.w)
    );
}

/* Mathematics: F64 */

CM_Float64 CM_Quaternion_DotF64(
    CM_QuaternionF64 a,
    CM_QuaternionF64 b
)
{
    return
        a.x * b.x +
        a.y * b.y +
        a.z * b.z +
        a.w * b.w;
}

CM_Float64 CM_Quaternion_LengthSquaredF64(
    CM_QuaternionF64 q
)
{
    return CM_Quaternion_DotF64(q, q);
}

CM_Float64 CM_Quaternion_LengthF64(
    CM_QuaternionF64 q
)
{
    return hypot(
        hypot(q.x, q.y),
        hypot(q.z, q.w)
    );
}

/* Normalization: F32 */

CM_QuaternionF32 CM_Quaternion_NormalizeF32(
    CM_QuaternionF32 q
)
{
    if (!isfinite(q.x) || !isfinite(q.y) ||
        !isfinite(q.z) || !isfinite(q.w))
    {
        return CM_Quaternion_ZeroF32();
    }

    CM_Float32 max_component = fmaxf(
        fmaxf(fabsf(q.x), fabsf(q.y)),
        fmaxf(fabsf(q.z), fabsf(q.w))
    );

    if (max_component == 0.0f)
        return CM_Quaternion_ZeroF32();

    if (!isfinite(max_component))
        return CM_Quaternion_ZeroF32();

    CM_QuaternionF32 scaled =
    {
        q.x / max_component,
        q.y / max_component,
        q.z / max_component,
        q.w / max_component
    };

    CM_Float32 length = sqrtf(
        scaled.x * scaled.x +
        scaled.y * scaled.y +
        scaled.z * scaled.z +
        scaled.w * scaled.w
    );

    CM_Float32 inverse_length = 1.0f / length;

    return CM_Quaternion_MultiplyScalarF32(
        scaled,
        inverse_length
    );
}

/* Normalization: F64 */

CM_QuaternionF64 CM_Quaternion_NormalizeF64(
    CM_QuaternionF64 q
)
{
    if (!isfinite(q.x) || !isfinite(q.y) ||
        !isfinite(q.z) || !isfinite(q.w))
    {
        return CM_Quaternion_ZeroF64();
    }

    CM_Float64 max_component = fmax(
        fmax(fabs(q.x), fabs(q.y)),
        fmax(fabs(q.z), fabs(q.w))
    );

    if (max_component == 0.0)
        return CM_Quaternion_ZeroF64();

    CM_QuaternionF64 scaled =
    {
        q.x / max_component,
        q.y / max_component,
        q.z / max_component,
        q.w / max_component
    };

    CM_Float64 length = sqrt(
        scaled.x * scaled.x +
        scaled.y * scaled.y +
        scaled.z * scaled.z +
        scaled.w * scaled.w
    );

    CM_Float64 inverse_length = 1.0 / length;

    return CM_Quaternion_MultiplyScalarF64(
        scaled,
        inverse_length
    );
}

/* Conjugation and Inverse: F32 */

CM_QuaternionF32 CM_Quaternion_ConjugateF32(
    CM_QuaternionF32 q
)
{
    return (CM_QuaternionF32)
    {
        -q.x,
        -q.y,
        -q.z,
        q.w
    };
}

CM_QuaternionF32 CM_Quaternion_InverseF32(
    CM_QuaternionF32 q
)
{
    if (!isfinite(q.x) || !isfinite(q.y) ||
        !isfinite(q.z) || !isfinite(q.w))
    {
        return CM_Quaternion_ZeroF32();
    }

    CM_Float32 max_component = fmaxf(
        fmaxf(fabsf(q.x), fabsf(q.y)),
        fmaxf(fabsf(q.z), fabsf(q.w))
    );

    if (max_component == 0.0f)
        return CM_Quaternion_ZeroF32();

    CM_QuaternionF32 scaled =
    {
        q.x / max_component,
        q.y / max_component,
        q.z / max_component,
        q.w / max_component
    };

    CM_Float32 scaled_length_squared =
        CM_Quaternion_LengthSquaredF32(scaled);

    CM_QuaternionF32 conjugate =
        CM_Quaternion_ConjugateF32(scaled);

    CM_QuaternionF32 result =
        CM_Quaternion_MultiplyScalarF32(
            conjugate,
            1.0f / scaled_length_squared
        );

    return CM_Quaternion_MultiplyScalarF32(
        result,
        1.0f / max_component
    );
}

/* Conjugation and Inverse: F64 */

CM_QuaternionF64 CM_Quaternion_ConjugateF64(
    CM_QuaternionF64 q
)
{
    return (CM_QuaternionF64)
    {
        -q.x,
        -q.y,
        -q.z,
        q.w
    };
}

CM_QuaternionF64 CM_Quaternion_InverseF64(
    CM_QuaternionF64 q
)
{
    if (!isfinite(q.x) || !isfinite(q.y) ||
        !isfinite(q.z) || !isfinite(q.w))
    {
        return CM_Quaternion_ZeroF64();
    }

    CM_Float64 max_component = fmax(
        fmax(fabs(q.x), fabs(q.y)),
        fmax(fabs(q.z), fabs(q.w))
    );

    if (max_component == 0.0)
        return CM_Quaternion_ZeroF64();

    CM_QuaternionF64 scaled =
    {
        q.x / max_component,
        q.y / max_component,
        q.z / max_component,
        q.w / max_component
    };

    CM_Float64 scaled_length_squared =
        CM_Quaternion_LengthSquaredF64(scaled);

    CM_QuaternionF64 conjugate =
        CM_Quaternion_ConjugateF64(scaled);

    CM_QuaternionF64 result =
        CM_Quaternion_MultiplyScalarF64(
            conjugate,
            1.0 / scaled_length_squared
        );

    return CM_Quaternion_MultiplyScalarF64(
        result,
        1.0 / max_component
    );
}

/* Comparison: F32 */

bool CM_Quaternion_EqualsF32(
    CM_QuaternionF32 a,
    CM_QuaternionF32 b
)
{
    return
        a.x == b.x &&
        a.y == b.y &&
        a.z == b.z &&
        a.w == b.w;
}

bool CM_Quaternion_NotEqualsF32(
    CM_QuaternionF32 a,
    CM_QuaternionF32 b
)
{
    return !CM_Quaternion_EqualsF32(a, b);
}

bool CM_Quaternion_ApproximatelyEqualsF32(
    CM_QuaternionF32 a,
    CM_QuaternionF32 b,
    CM_Float32 tolerance
)
{
    return
        fabsf(a.x - b.x) <= tolerance &&
        fabsf(a.y - b.y) <= tolerance &&
        fabsf(a.z - b.z) <= tolerance &&
        fabsf(a.w - b.w) <= tolerance;
}

/* Comparison: F64 */

bool CM_Quaternion_EqualsF64(
    CM_QuaternionF64 a,
    CM_QuaternionF64 b
)
{
    return
        a.x == b.x &&
        a.y == b.y &&
        a.z == b.z &&
        a.w == b.w;
}

bool CM_Quaternion_NotEqualsF64(
    CM_QuaternionF64 a,
    CM_QuaternionF64 b
)
{
    return !CM_Quaternion_EqualsF64(a, b);
}

bool CM_Quaternion_ApproximatelyEqualsF64(
    CM_QuaternionF64 a,
    CM_QuaternionF64 b,
    CM_Float64 tolerance
)
{
    return
        fabs(a.x - b.x) <= tolerance &&
        fabs(a.y - b.y) <= tolerance &&
        fabs(a.z - b.z) <= tolerance &&
        fabs(a.w - b.w) <= tolerance;
}

/* Rotation: Axis-Angle F32 */

bool CM_Quaternion_FromAxisAngleF32(
    CM_Vector3F32 axis,
    CM_Float32 angle,
    CM_QuaternionF32* result
)
{
    if (result == NULL)
        return false;

    if (!isfinite(axis.x) || !isfinite(axis.y) ||
        !isfinite(axis.z) || !isfinite(angle))
        return false;

    CM_Float32 max_component = fmaxf(
        fmaxf(fabsf(axis.x), fabsf(axis.y)),
        fabsf(axis.z)
    );

    if (max_component == 0.0f)
        return false;

    CM_Vector3F32 scaled =
    {
        axis.x / max_component,
        axis.y / max_component,
        axis.z / max_component
    };

    CM_Float32 scaled_length = sqrtf(
        scaled.x * scaled.x +
        scaled.y * scaled.y +
        scaled.z * scaled.z
    );

    CM_Float32 half_angle = angle * 0.5f;

    CM_Float32 sin_half = sinf(half_angle);
    CM_Float32 cos_half = cosf(half_angle);

    *result = (CM_QuaternionF32)
    {
        (scaled.x / scaled_length) * sin_half,
        (scaled.y / scaled_length) * sin_half,
        (scaled.z / scaled_length) * sin_half,
        cos_half
    };

    return true;
}

/* Rotation: Axis-Angle F64 */

bool CM_Quaternion_FromAxisAngleF64(
    CM_Vector3F64 axis,
    CM_Float64 angle,
    CM_QuaternionF64* result
)
{
    if (result == NULL)
        return false;

    if (!isfinite(axis.x) || !isfinite(axis.y) ||
        !isfinite(axis.z) || !isfinite(angle))
        return false;

    CM_Float64 max_component = fmax(
        fmax(fabs(axis.x), fabs(axis.y)),
        fabs(axis.z)
    );

    if (max_component == 0.0)
        return false;

    CM_Vector3F64 scaled =
    {
        axis.x / max_component,
        axis.y / max_component,
        axis.z / max_component
    };

    CM_Float64 scaled_length = sqrt(
        scaled.x * scaled.x +
        scaled.y * scaled.y +
        scaled.z * scaled.z
    );

    CM_Float64 half_angle = angle * 0.5;

    CM_Float64 sin_half = sin(half_angle);
    CM_Float64 cos_half = cos(half_angle);

    *result = (CM_QuaternionF64)
    {
        (scaled.x / scaled_length) * sin_half,
        (scaled.y / scaled_length) * sin_half,
        (scaled.z / scaled_length) * sin_half,
        cos_half
    };

    return true;
}

/* Rotation: To Axis-Angle F32 */

bool CM_Quaternion_ToAxisAngleF32(
    CM_QuaternionF32 q,
    CM_Vector3F32* axis,
    CM_Float32* angle
)
{
    if (axis == NULL || angle == NULL)
        return false;

    q = CM_Quaternion_NormalizeF32(q);

    if (CM_Quaternion_LengthSquaredF32(q) == 0.0f)
        return false;

    CM_Float32 vector_length = sqrtf(
        q.x * q.x +
        q.y * q.y +
        q.z * q.z
    );

    *angle = 2.0f * atan2f(vector_length, q.w);

    if (vector_length < 1e-6f)
    {
        *axis = (CM_Vector3F32){ 1.0f, 0.0f, 0.0f };
    }
    else
    {
        *axis = (CM_Vector3F32)
        {
            q.x / vector_length,
            q.y / vector_length,
            q.z / vector_length
        };
    }

    return true;
}

/* Rotation: To Axis-Angle F64 */

bool CM_Quaternion_ToAxisAngleF64(
    CM_QuaternionF64 q,
    CM_Vector3F64* axis,
    CM_Float64* angle
)
{
    if (axis == NULL || angle == NULL)
        return false;

    q = CM_Quaternion_NormalizeF64(q);

    if (CM_Quaternion_LengthSquaredF64(q) == 0.0)
        return false;

    CM_Float64 vector_length = sqrt(
        q.x * q.x +
        q.y * q.y +
        q.z * q.z
    );

    *angle = 2.0 * atan2(vector_length, q.w);

    if (vector_length < 1e-12)
    {
        *axis = (CM_Vector3F64){ 1.0, 0.0, 0.0 };
    }
    else
    {
        *axis = (CM_Vector3F64)
        {
            q.x / vector_length,
            q.y / vector_length,
            q.z / vector_length
        };
    }

    return true;
}

/* Vector Rotation: F32 */

bool CM_Quaternion_RotateVector3F32(
    CM_QuaternionF32 q,
    CM_Vector3F32 vector,
    CM_Vector3F32* result
)
{
    if (result == NULL)
        return false;

    if (!isfinite(vector.x) ||
        !isfinite(vector.y) ||
        !isfinite(vector.z))
        return false;

    q = CM_Quaternion_NormalizeF32(q);

    if (CM_Quaternion_LengthSquaredF32(q) == 0.0f)
        return false;

    CM_Float32 max_component = fmaxf(
        fmaxf(fabsf(vector.x), fabsf(vector.y)),
        fabsf(vector.z)
    );

    if (max_component == 0.0f)
    {
        *result = (CM_Vector3F32){ 0.0f, 0.0f, 0.0f };
        return true;
    }

    CM_Vector3F32 scaled_vector =
    {
        vector.x / max_component,
        vector.y / max_component,
        vector.z / max_component
    };

    CM_Vector3F32 u = { q.x, q.y, q.z };

    CM_Vector3F32 t =
    {
        2.0f * (u.y * scaled_vector.z - u.z * scaled_vector.y),
        2.0f * (u.z * scaled_vector.x - u.x * scaled_vector.z),
        2.0f * (u.x * scaled_vector.y - u.y * scaled_vector.x)
    };

    CM_Vector3F32 rotated =
    {
        scaled_vector.x + q.w * t.x + (u.y * t.z - u.z * t.y),
        scaled_vector.y + q.w * t.y + (u.z * t.x - u.x * t.z),
        scaled_vector.z + q.w * t.z + (u.x * t.y - u.y * t.x)
    };

    CM_Vector3F32 final_result =
    {
        rotated.x * max_component,
        rotated.y * max_component,
        rotated.z * max_component
    };

    if (!isfinite(final_result.x) ||
        !isfinite(final_result.y) ||
        !isfinite(final_result.z))
        return false;

    *result = final_result;

    return true;
}

/* Vector Rotation: F64 */

bool CM_Quaternion_RotateVector3F64(
    CM_QuaternionF64 q,
    CM_Vector3F64 vector,
    CM_Vector3F64* result
)
{
    if (result == NULL)
        return false;

    if (!isfinite(vector.x) ||
        !isfinite(vector.y) ||
        !isfinite(vector.z))
        return false;

    q = CM_Quaternion_NormalizeF64(q);

    if (CM_Quaternion_LengthSquaredF64(q) == 0.0)
        return false;

    CM_Float64 max_component = fmax(
        fmax(fabs(vector.x), fabs(vector.y)),
        fabs(vector.z)
    );

    if (max_component == 0.0)
    {
        *result = (CM_Vector3F64){ 0.0, 0.0, 0.0 };
        return true;
    }

    CM_Vector3F64 scaled_vector =
    {
        vector.x / max_component,
        vector.y / max_component,
        vector.z / max_component
    };

    CM_Vector3F64 u = { q.x, q.y, q.z };

    CM_Vector3F64 t =
    {
        2.0 * (u.y * scaled_vector.z - u.z * scaled_vector.y),
        2.0 * (u.z * scaled_vector.x - u.x * scaled_vector.z),
        2.0 * (u.x * scaled_vector.y - u.y * scaled_vector.x)
    };

    CM_Vector3F64 rotated =
    {
        scaled_vector.x + q.w * t.x + (u.y * t.z - u.z * t.y),
        scaled_vector.y + q.w * t.y + (u.z * t.x - u.x * t.z),
        scaled_vector.z + q.w * t.z + (u.x * t.y - u.y * t.x)
    };

    CM_Vector3F64 final_result =
    {
        rotated.x * max_component,
        rotated.y * max_component,
        rotated.z * max_component
    };

    if (!isfinite(final_result.x) ||
        !isfinite(final_result.y) ||
        !isfinite(final_result.z))
        return false;

    *result = final_result;

    return true;
}

/* Interpolation: Nlerp F32 */

CM_QuaternionF32 CM_Quaternion_NlerpF32(
    CM_QuaternionF32 a,
    CM_QuaternionF32 b,
    CM_Float32 t
)
{
    if (!isfinite(t))
        return CM_Quaternion_ZeroF32();

    a = CM_Quaternion_NormalizeF32(a);
    b = CM_Quaternion_NormalizeF32(b);

    if (CM_Quaternion_LengthSquaredF32(a) == 0.0f ||
        CM_Quaternion_LengthSquaredF32(b) == 0.0f)
        return CM_Quaternion_ZeroF32();

    CM_Float32 dot = CM_Quaternion_DotF32(a, b);

    if (dot < 0.0f)
        b = CM_Quaternion_NegateF32(b);

    CM_QuaternionF32 result =
    {
        a.x + (b.x - a.x) * t,
        a.y + (b.y - a.y) * t,
        a.z + (b.z - a.z) * t,
        a.w + (b.w - a.w) * t
    };

    return CM_Quaternion_NormalizeF32(result);
}

/* Interpolation: Nlerp F64 */

CM_QuaternionF64 CM_Quaternion_NlerpF64(
    CM_QuaternionF64 a,
    CM_QuaternionF64 b,
    CM_Float64 t
)
{
    if (!isfinite(t))
        return CM_Quaternion_ZeroF64();

    a = CM_Quaternion_NormalizeF64(a);
    b = CM_Quaternion_NormalizeF64(b);

    if (CM_Quaternion_LengthSquaredF64(a) == 0.0 ||
        CM_Quaternion_LengthSquaredF64(b) == 0.0)
        return CM_Quaternion_ZeroF64();

    CM_Float64 dot = CM_Quaternion_DotF64(a, b);

    if (dot < 0.0)
        b = CM_Quaternion_NegateF64(b);

    CM_QuaternionF64 result =
    {
        a.x + (b.x - a.x) * t,
        a.y + (b.y - a.y) * t,
        a.z + (b.z - a.z) * t,
        a.w + (b.w - a.w) * t
    };

    return CM_Quaternion_NormalizeF64(result);
}

/* Interpolation: Slerp F32 */

CM_QuaternionF32 CM_Quaternion_SlerpF32(
    CM_QuaternionF32 a,
    CM_QuaternionF32 b,
    CM_Float32 t
)
{
    if (!isfinite(t))
        return CM_Quaternion_ZeroF32();

    a = CM_Quaternion_NormalizeF32(a);
    b = CM_Quaternion_NormalizeF32(b);

    if (CM_Quaternion_LengthSquaredF32(a) == 0.0f ||
        CM_Quaternion_LengthSquaredF32(b) == 0.0f)
        return CM_Quaternion_ZeroF32();

    CM_Float32 dot = CM_Quaternion_DotF32(a, b);

    if (dot < 0.0f)
    {
        b = CM_Quaternion_NegateF32(b);
        dot = -dot;
    }

    if (dot > 1.0f)
        dot = 1.0f;

    if (dot < -1.0f)
        dot = -1.0f;

    if (dot > 0.9995f)
        return CM_Quaternion_NlerpF32(a, b, t);

    CM_Float32 theta = acosf(dot);
    CM_Float32 sin_theta = sinf(theta);

    CM_Float32 weight_a =
        sinf((1.0f - t) * theta) / sin_theta;

    CM_Float32 weight_b =
        sinf(t * theta) / sin_theta;

    CM_QuaternionF32 result = CM_Quaternion_AddF32(
        CM_Quaternion_MultiplyScalarF32(a, weight_a),
        CM_Quaternion_MultiplyScalarF32(b, weight_b)
    );

    return CM_Quaternion_NormalizeF32(result);
}

/* Interpolation: Slerp F64 */

CM_QuaternionF64 CM_Quaternion_SlerpF64(
    CM_QuaternionF64 a,
    CM_QuaternionF64 b,
    CM_Float64 t
)
{
    if (!isfinite(t))
        return CM_Quaternion_ZeroF64();

    a = CM_Quaternion_NormalizeF64(a);
    b = CM_Quaternion_NormalizeF64(b);

    if (CM_Quaternion_LengthSquaredF64(a) == 0.0 ||
        CM_Quaternion_LengthSquaredF64(b) == 0.0)
        return CM_Quaternion_ZeroF64();

    CM_Float64 dot = CM_Quaternion_DotF64(a, b);

    if (dot < 0.0)
    {
        b = CM_Quaternion_NegateF64(b);
        dot = -dot;
    }

    if (dot > 1.0)
        dot = 1.0;

    if (dot < -1.0)
        dot = -1.0;

    if (dot > 0.9995)
        return CM_Quaternion_NlerpF64(a, b, t);

    CM_Float64 theta = acos(dot);
    CM_Float64 sin_theta = sin(theta);

    CM_Float64 weight_a =
        sin((1.0 - t) * theta) / sin_theta;

    CM_Float64 weight_b =
        sin(t * theta) / sin_theta;

    CM_QuaternionF64 result = CM_Quaternion_AddF64(
        CM_Quaternion_MultiplyScalarF64(a, weight_a),
        CM_Quaternion_MultiplyScalarF64(b, weight_b)
    );

    return CM_Quaternion_NormalizeF64(result);
}

/* Division: F32 */

CM_QuaternionF32 CM_Quaternion_DivideF32(
    CM_QuaternionF32 a,
    CM_QuaternionF32 b
)
{
    CM_QuaternionF32 inverse =
        CM_Quaternion_InverseF32(b);

    return CM_Quaternion_MultiplyF32(a, inverse);
}

/* Division: F64 */

CM_QuaternionF64 CM_Quaternion_DivideF64(
    CM_QuaternionF64 a,
    CM_QuaternionF64 b
)
{
    CM_QuaternionF64 inverse =
        CM_Quaternion_InverseF64(b);

    return CM_Quaternion_MultiplyF64(a, inverse);
}

