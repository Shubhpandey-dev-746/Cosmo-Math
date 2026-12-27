
#include <math.h>

#include "CosmoMath/Vector/Vector.h"
#include "SIMD/VectorSIMD.h"

/* Vector2 F32 Constants */

CM_Vector2F32 CM_Vector2_ZeroF32(void)
{
    return (CM_Vector2F32){0.0f, 0.0f};
}

CM_Vector2F32 CM_Vector2_OneF32(void)
{
    return (CM_Vector2F32){1.0f, 1.0f};
}

CM_Vector2F32 CM_Vector2_UnitXF32(void)
{
    return (CM_Vector2F32){1.0f, 0.0f};
}

CM_Vector2F32 CM_Vector2_UnitYF32(void)
{
    return (CM_Vector2F32){0.0f, 1.0f};
}

CM_Vector2F32 CM_Vector2_NegativeUnitXF32(void)
{
    return (CM_Vector2F32){-1.0f, 0.0f};
}

CM_Vector2F32 CM_Vector2_NegativeUnitYF32(void)
{
    return (CM_Vector2F32){0.0f, -1.0f};
}

/* Vector2 F64 Constants */

CM_Vector2F64 CM_Vector2_ZeroF64(void)
{
    return (CM_Vector2F64){0.0, 0.0};
}

CM_Vector2F64 CM_Vector2_OneF64(void)
{
    return (CM_Vector2F64){1.0, 1.0};
}

CM_Vector2F64 CM_Vector2_UnitXF64(void)
{
    return (CM_Vector2F64){1.0, 0.0};
}

CM_Vector2F64 CM_Vector2_UnitYF64(void)
{
    return (CM_Vector2F64){0.0, 1.0};
}

CM_Vector2F64 CM_Vector2_NegativeUnitXF64(void)
{
    return (CM_Vector2F64){-1.0, 0.0};
}

CM_Vector2F64 CM_Vector2_NegativeUnitYF64(void)
{
    return (CM_Vector2F64){0.0, -1.0};
}

/* Vector2 Arithmetic - F32 */

CM_Vector2F32 CM_Vector2_AddF32(
    CM_Vector2F32 a,
    CM_Vector2F32 b)
{
    const CM_VectorSIMDOperations* operations =
        CM_VectorSIMD_GetOperations();

    return operations->addVector2F32(a, b);
}

CM_Vector2F32 CM_Vector2_SubtractF32(
    CM_Vector2F32 a,
    CM_Vector2F32 b)
{
    const CM_VectorSIMDOperations* operations =
        CM_VectorSIMD_GetOperations();

    return operations->subtractVector2F32(a, b);
}

CM_Vector2F32 CM_Vector2_NegateF32(CM_Vector2F32 value)
{
    const CM_VectorSIMDOperations* operations =
        CM_VectorSIMD_GetOperations();

    return operations->negateVector2F32(value);
}

/* Vector2 Arithmetic - F64 */

CM_Vector2F64 CM_Vector2_AddF64(
    CM_Vector2F64 a,
    CM_Vector2F64 b)
{
    const CM_VectorSIMDOperations* operations =
        CM_VectorSIMD_GetOperations();

    return operations->addVector2F64(a, b);
}

CM_Vector2F64 CM_Vector2_SubtractF64(
    CM_Vector2F64 a,
    CM_Vector2F64 b)
{
    const CM_VectorSIMDOperations* operations =
        CM_VectorSIMD_GetOperations();

    return operations->subtractVector2F64(a, b);
}

CM_Vector2F64 CM_Vector2_NegateF64(CM_Vector2F64 value)
{
    const CM_VectorSIMDOperations* operations =
        CM_VectorSIMD_GetOperations();

    return operations->negateVector2F64(value);
}

/* Vector2 Multiplication and Division - F32 */

CM_Vector2F32 CM_Vector2_MultiplyScalarF32(
    CM_Vector2F32 value, CM_Float32 scalar)
{
    return (CM_Vector2F32)
    {
        .x = value.x * scalar,
        .y = value.y * scalar
    };
}

CM_Vector2F32 CM_Vector2_MultiplyF32(
    CM_Vector2F32 a, CM_Vector2F32 b)
{
    return (CM_Vector2F32)
    {
        .x = a.x * b.x,
        .y = a.y * b.y
    };
}

CM_Vector2F32 CM_Vector2_DivideScalarF32(
    CM_Vector2F32 value, CM_Float32 scalar)
{
    if (scalar == 0.0f)
    {
        return (CM_Vector2F32){NAN, NAN};
    }

    return (CM_Vector2F32)
    {
        .x = value.x / scalar,
        .y = value.y / scalar
    };
}

CM_Vector2F32 CM_Vector2_DivideF32(
    CM_Vector2F32 a, CM_Vector2F32 b)
{
    return (CM_Vector2F32)
    {
        .x = (b.x == 0.0f) ? NAN : a.x / b.x,
        .y = (b.y == 0.0f) ? NAN : a.y / b.y
    };
}

/* Vector2 Multiplication and Division - F64 */

CM_Vector2F64 CM_Vector2_MultiplyScalarF64(
    CM_Vector2F64 value, CM_Float64 scalar)
{
    return (CM_Vector2F64)
    {
        .x = value.x * scalar,
        .y = value.y * scalar
    };
}

CM_Vector2F64 CM_Vector2_MultiplyF64(
    CM_Vector2F64 a, CM_Vector2F64 b)
{
    return (CM_Vector2F64)
    {
        .x = a.x * b.x,
        .y = a.y * b.y
    };
}

CM_Vector2F64 CM_Vector2_DivideScalarF64(
    CM_Vector2F64 value, CM_Float64 scalar)
{
    if (scalar == 0.0)
    {
        return (CM_Vector2F64){NAN, NAN};
    }

    return (CM_Vector2F64)
    {
        .x = value.x / scalar,
        .y = value.y / scalar
    };
}

CM_Vector2F64 CM_Vector2_DivideF64(
    CM_Vector2F64 a, CM_Vector2F64 b)
{
    return (CM_Vector2F64)
    {
        .x = (b.x == 0.0) ? NAN : a.x / b.x,
        .y = (b.y == 0.0) ? NAN : a.y / b.y
    };
}

/* Vector2 Dot Product - F32 */

CM_Float32 CM_Vector2_DotF32(CM_Vector2F32 a, CM_Vector2F32 b)
{
    CM_Float64 result =
        ((CM_Float64)a.x * (CM_Float64)b.x) +
        ((CM_Float64)a.y * (CM_Float64)b.y);

    return (CM_Float32)result;
}


/* Vector2 Dot Product - F64 */

CM_Float64 CM_Vector2_DotF64(CM_Vector2F64 a, CM_Vector2F64 b)
{
    return (a.x * b.x) + (a.y * b.y);
}

/* Vector2 Cross Product - F32 */

CM_Float32 CM_Vector2_CrossF32(CM_Vector2F32 a, CM_Vector2F32 b)
{
    CM_Float64 result =
        ((CM_Float64)a.x * (CM_Float64)b.y) -
        ((CM_Float64)a.y * (CM_Float64)b.x);

    return (CM_Float32)result;
}


/* Vector2 Cross Product - F64 */

CM_Float64 CM_Vector2_CrossF64(CM_Vector2F64 a, CM_Vector2F64 b)
{
    return (a.x * b.y) - (a.y * b.x);
}

/* Vector2 Length Squared - F32 */

CM_Float32 CM_Vector2_LengthSquaredF32(CM_Vector2F32 value)
{
    CM_Float64 result =
        ((CM_Float64)value.x * (CM_Float64)value.x) +
        ((CM_Float64)value.y * (CM_Float64)value.y);

    return (CM_Float32)result;
}


/* Vector2 Length Squared - F64 */

CM_Float64 CM_Vector2_LengthSquaredF64(CM_Vector2F64 value)
{
    return (value.x * value.x) + (value.y * value.y);
}

/* Vector2 Length - F32 */

CM_Float32 CM_Vector2_LengthF32(CM_Vector2F32 value)
{
    return hypotf(value.x, value.y);
}


/* Vector2 Length - F64 */

CM_Float64 CM_Vector2_LengthF64(CM_Vector2F64 value)
{
    return hypot(value.x, value.y);
}

/* Vector2 Distance - F32 */

CM_Float32 CM_Vector2_DistanceF32(
    CM_Vector2F32 a, CM_Vector2F32 b)
{
    return hypotf(b.x - a.x, b.y - a.y);
}


/* Vector2 Distance - F64 */

CM_Float64 CM_Vector2_DistanceF64(
    CM_Vector2F64 a, CM_Vector2F64 b)
{
    return hypot(b.x - a.x, b.y - a.y);
}

/* Vector2 Normalize - F32 */

CM_Vector2F32 CM_Vector2_NormalizeF32(CM_Vector2F32 value)
{
    if (!isfinite(value.x) || !isfinite(value.y))
    {
        return (CM_Vector2F32){NAN, NAN};
    }

    CM_Float32 scale = fmaxf(fabsf(value.x), fabsf(value.y));

    if (scale == 0.0f)
    {
        return (CM_Vector2F32){0.0f, 0.0f};
    }

    CM_Float32 x = value.x / scale;
    CM_Float32 y = value.y / scale;

    CM_Float32 length = hypotf(x, y);

    return (CM_Vector2F32)
    {
        .x = x / length,
        .y = y / length
    };
}


/* Vector2 Normalize - F64 */

CM_Vector2F64 CM_Vector2_NormalizeF64(CM_Vector2F64 value)
{
    if (!isfinite(value.x) || !isfinite(value.y))
    {
        return (CM_Vector2F64){NAN, NAN};
    }

    CM_Float64 scale = fmax(fabs(value.x), fabs(value.y));

    if (scale == 0.0)
    {
        return (CM_Vector2F64){0.0, 0.0};
    }

    CM_Float64 x = value.x / scale;
    CM_Float64 y = value.y / scale;

    CM_Float64 length = hypot(x, y);

    return (CM_Vector2F64)
    {
        .x = x / length,
        .y = y / length
    };
}

/* Vector2 Equality - F32 */

bool CM_Vector2_EqualsF32(CM_Vector2F32 a, CM_Vector2F32 b)
{
    return (a.x == b.x) && (a.y == b.y);
}

bool CM_Vector2_NotEqualsF32(CM_Vector2F32 a, CM_Vector2F32 b)
{
    return !CM_Vector2_EqualsF32(a, b);
}


/* Vector2 Equality - F64 */

bool CM_Vector2_EqualsF64(CM_Vector2F64 a, CM_Vector2F64 b)
{
    return (a.x == b.x) && (a.y == b.y);
}

bool CM_Vector2_NotEqualsF64(CM_Vector2F64 a, CM_Vector2F64 b)
{
    return !CM_Vector2_EqualsF64(a, b);
}

/* Vector2 Approximate Equality - F32 */

bool CM_Vector2_ApproximatelyEqualsF32(
    CM_Vector2F32 a, CM_Vector2F32 b, CM_Float32 epsilon)
{
    if (isnan(epsilon) || epsilon < 0.0f)
    {
        return false;
    }

    if (isnan(a.x) || isnan(a.y) ||
        isnan(b.x) || isnan(b.y))
    {
        return false;
    }

    return (a.x == b.x ||
        (isfinite(a.x) && isfinite(b.x) &&
            fabsf(a.x - b.x) <= epsilon)) &&
        (a.y == b.y ||
            (isfinite(a.y) && isfinite(b.y) &&
            fabsf(a.y - b.y) <= epsilon));
}

bool CM_Vector2_ApproximatelyNotEqualsF32(
    CM_Vector2F32 a, CM_Vector2F32 b, CM_Float32 epsilon)
{
    if (isnan(epsilon) || epsilon < 0.0f ||
        isnan(a.x) || isnan(a.y) ||
        isnan(b.x) || isnan(b.y))
    {
        return false;
    }

    return !CM_Vector2_ApproximatelyEqualsF32(a, b, epsilon);
}


/* Vector2 Approximate Equality - F64 */

bool CM_Vector2_ApproximatelyEqualsF64(
    CM_Vector2F64 a, CM_Vector2F64 b, CM_Float64 epsilon)
{
    if (isnan(epsilon) || epsilon < 0.0)
    {
        return false;
    }

    if (isnan(a.x) || isnan(a.y) ||
        isnan(b.x) || isnan(b.y))
    {
        return false;
    }

    return (a.x == b.x ||
        (isfinite(a.x) && isfinite(b.x) &&
            fabs(a.x - b.x) <= epsilon)) &&
        (a.y == b.y ||
            (isfinite(a.y) && isfinite(b.y) &&
            fabs(a.y - b.y) <= epsilon));
}

bool CM_Vector2_ApproximatelyNotEqualsF64(
    CM_Vector2F64 a, CM_Vector2F64 b, CM_Float64 epsilon)
{
    if (isnan(epsilon) || epsilon < 0.0 ||
        isnan(a.x) || isnan(a.y) ||
        isnan(b.x) || isnan(b.y))
    {
        return false;
    }

    return !CM_Vector2_ApproximatelyEqualsF64(a, b, epsilon);
}

/* Vector2 Linear Interpolation - F32 */

CM_Vector2F32 CM_Vector2_LerpF32(
    CM_Vector2F32 a, CM_Vector2F32 b, CM_Float32 t)
{
    if (t == 0.0f)
        return a;

    if (t == 1.0f)
        return b;

    return (CM_Vector2F32)
    {
        .x = (signbit(a.x) != signbit(b.x))
            ? (1.0f - t) * a.x + t * b.x
            : a.x + (b.x - a.x) * t,

        .y = (signbit(a.y) != signbit(b.y))
            ? (1.0f - t) * a.y + t * b.y
            : a.y + (b.y - a.y) * t
    };
}


/* Vector2 Normalized Linear Interpolation - F32 */

CM_Vector2F32 CM_Vector2_NlerpF32(
    CM_Vector2F32 a, CM_Vector2F32 b, CM_Float32 t)
{
    return CM_Vector2_NormalizeF32(
        CM_Vector2_LerpF32(a, b, t)
    );
}


/* Vector2 Linear Interpolation - F64 */

CM_Vector2F64 CM_Vector2_LerpF64(
    CM_Vector2F64 a, CM_Vector2F64 b, CM_Float64 t)
{
    if (t == 0.0)
        return a;

    if (t == 1.0)
        return b;

    return (CM_Vector2F64)
    {
        .x = (signbit(a.x) != signbit(b.x))
            ? (1.0 - t) * a.x + t * b.x
            : a.x + (b.x - a.x) * t,

        .y = (signbit(a.y) != signbit(b.y))
            ? (1.0 - t) * a.y + t * b.y
            : a.y + (b.y - a.y) * t
    };
}


/* Vector2 Normalized Linear Interpolation - F64 */

CM_Vector2F64 CM_Vector2_NlerpF64(
    CM_Vector2F64 a, CM_Vector2F64 b, CM_Float64 t)
{
    return CM_Vector2_NormalizeF64(
        CM_Vector2_LerpF64(a, b, t)
    );
}

/* Vector2 Spherical Linear Interpolation - F32 */

CM_Vector2F32 CM_Vector2_SlerpF32(
    CM_Vector2F32 a, CM_Vector2F32 b, CM_Float32 t)
{
    const CM_Float32 PI = 3.14159265358979323846f;
    const CM_Float32 PARALLEL_EPSILON = 1.0e-5f;

    if (!isfinite(t))
    {
        return (CM_Vector2F32){NAN, NAN};
    }

    if (!isfinite(a.x) || !isfinite(a.y) ||
        !isfinite(b.x) || !isfinite(b.y))
    {
        return (CM_Vector2F32){NAN, NAN};
    }

    CM_Vector2F32 na = CM_Vector2_NormalizeF32(a);
    CM_Vector2F32 nb = CM_Vector2_NormalizeF32(b);

    if (CM_Vector2_LengthSquaredF32(na) == 0.0f ||
        CM_Vector2_LengthSquaredF32(nb) == 0.0f)
    {
        return (CM_Vector2F32){NAN, NAN};
    }

    CM_Float32 dot = CM_Vector2_DotF32(na, nb);

    dot = fmaxf(-1.0f, fminf(1.0f, dot));

    if (dot > 1.0f - PARALLEL_EPSILON && t >= 0.0f && t <= 1.0f)
    {
        return CM_Vector2_NlerpF32(na, nb, t);
    }

    CM_Float32 cross = CM_Vector2_CrossF32(na, nb);

    CM_Float32 angle = atan2f(cross, dot);

    if (cross == 0.0f && dot < 0.0f)
    {
        angle = PI;
    }

    CM_Float32 period = (2.0f * PI) / angle;
    CM_Float32 reducedT = remainderf(t, period);

    CM_Float32 interpolatedAngle = angle * reducedT;

    CM_Float32 cosine = cosf(interpolatedAngle);
    CM_Float32 sine= sinf(interpolatedAngle);

    return CM_Vector2_NormalizeF32(
        (CM_Vector2F32)
        {
            .x = na.x * cosine - na.y * sine,
            .y = na.x * sine + na.y * cosine
        }
    );
}


/* Vector2 Spherical Linear Interpolation - F64 */

CM_Vector2F64 CM_Vector2_SlerpF64(
    CM_Vector2F64 a, CM_Vector2F64 b, CM_Float64 t)
{
    const CM_Float64 PI = 3.14159265358979323846;
    const CM_Float64 PARALLEL_EPSILON = 1.0e-12;

    if (!isfinite(t))
    {
        return (CM_Vector2F64){NAN, NAN};
    }

    if (!isfinite(a.x) || !isfinite(a.y) ||
        !isfinite(b.x) || !isfinite(b.y))
    {
        return (CM_Vector2F64){NAN, NAN};
    }

    CM_Vector2F64 na = CM_Vector2_NormalizeF64(a);
    CM_Vector2F64 nb = CM_Vector2_NormalizeF64(b);

    if (CM_Vector2_LengthSquaredF64(na) == 0.0 ||
        CM_Vector2_LengthSquaredF64(nb) == 0.0)
    {
        return (CM_Vector2F64){NAN, NAN};
    }

    CM_Float64 dot = CM_Vector2_DotF64(na, nb);

    dot = fmax(-1.0, fmin(1.0, dot));

    if (dot > 1.0 - PARALLEL_EPSILON && t >= 0.0 && t <= 1.0)
    {
        return CM_Vector2_NlerpF64(na, nb, t);
    }

    CM_Float64 cross = CM_Vector2_CrossF64(na, nb);

    CM_Float64 angle = atan2(cross, dot);

    if (cross == 0.0 && dot < 0.0)
    {
        angle = PI;
    }

    CM_Float64 period = (2.0 * PI) / angle;
    CM_Float64 reducedT = remainder(t, period);

    CM_Float64 interpolatedAngle = angle * reducedT;

    CM_Float64 cosine = cos(interpolatedAngle);
    CM_Float64 sine = sin(interpolatedAngle);

    return CM_Vector2_NormalizeF64(
        (CM_Vector2F64)
        {
            .x = na.x * cosine - na.y * sine,
            .y = na.x * sine + na.y * cosine
        }
    );
}

/* Vector2 Reflection - F32 */

CM_Vector2F32 CM_Vector2_ReflectF32(
    CM_Vector2F32 value, CM_Vector2F32 normal)
{
    CM_Vector2F32 unitNormal =
        CM_Vector2_NormalizeF32(normal);

    if (!isfinite(unitNormal.x) ||
        !isfinite(unitNormal.y) ||
        (unitNormal.x == 0.0f && unitNormal.y == 0.0f))
    {
        return (CM_Vector2F32){NAN, NAN};
    }

    if (!isfinite(value.x) || !isfinite(value.y))
    {
        return (CM_Vector2F32){NAN, NAN};
    }

    CM_Float64 dot =
        (CM_Float64)value.x * unitNormal.x +
        (CM_Float64)value.y * unitNormal.y;

    return (CM_Vector2F32)
    {
        .x = (CM_Float32)(
            (CM_Float64)value.x -
            2.0 * dot * unitNormal.x
        ),
        .y = (CM_Float32)(
            (CM_Float64)value.y -
            2.0 * dot * unitNormal.y
        )
    };
}

/* Vector2 Reflection - F64 */

CM_Vector2F64 CM_Vector2_ReflectF64(
    CM_Vector2F64 value, CM_Vector2F64 normal)
{
    CM_Vector2F64 unitNormal =
        CM_Vector2_NormalizeF64(normal);

    if (!isfinite(unitNormal.x) ||
        !isfinite(unitNormal.y) ||
        (unitNormal.x == 0.0 && unitNormal.y == 0.0))
    {
        return (CM_Vector2F64){NAN, NAN};
    }

    if (!isfinite(value.x) || !isfinite(value.y))
    {
        return (CM_Vector2F64){NAN, NAN};
    }

    CM_Float64 valueScale =
        fmax(fabs(value.x), fabs(value.y));

    if (valueScale == 0.0)
    {
        return value;
    }

    CM_Float64 scaledX = value.x / valueScale;
    CM_Float64 scaledY = value.y / valueScale;

    CM_Float64 dot =
        scaledX * unitNormal.x +
        scaledY * unitNormal.y;

    return (CM_Vector2F64)
    {
        .x = (scaledX - 2.0 * dot * unitNormal.x) * valueScale,
        .y = (scaledY - 2.0 * dot * unitNormal.y) * valueScale
    };
}

/* Vector2 Projection - F32 */

CM_Vector2F32 CM_Vector2_ProjectF32(
    CM_Vector2F32 value, CM_Vector2F32 onto)
{
    CM_Vector2F32 unitOnto =
        CM_Vector2_NormalizeF32(onto);

    if (!isfinite(unitOnto.x) ||
        !isfinite(unitOnto.y) ||
        (unitOnto.x == 0.0f && unitOnto.y == 0.0f))
    {
        if (onto.x == 0.0f && onto.y == 0.0f)
        {
            return (CM_Vector2F32){0.0f, 0.0f};
        }

        return (CM_Vector2F32){NAN, NAN};
    }

    if (!isfinite(value.x) || !isfinite(value.y))
    {
        return (CM_Vector2F32){NAN, NAN};
    }

    CM_Float64 dot =
        (CM_Float64)value.x * unitOnto.x +
        (CM_Float64)value.y * unitOnto.y;

    return (CM_Vector2F32)
    {
        .x = (CM_Float32)(dot * unitOnto.x),
        .y = (CM_Float32)(dot * unitOnto.y)
    };
}

/* Vector2 Projection - F64 */

CM_Vector2F64 CM_Vector2_ProjectF64(
    CM_Vector2F64 value, CM_Vector2F64 onto)
{
    CM_Vector2F64 unitOnto =
        CM_Vector2_NormalizeF64(onto);

    if (!isfinite(unitOnto.x) ||
        !isfinite(unitOnto.y) ||
        (unitOnto.x == 0.0 && unitOnto.y == 0.0))
    {
        if (onto.x == 0.0 && onto.y == 0.0)
        {
            return (CM_Vector2F64){0.0, 0.0};
        }

        return (CM_Vector2F64){NAN, NAN};
    }

    if (!isfinite(value.x) || !isfinite(value.y))
    {
        return (CM_Vector2F64){NAN, NAN};
    }

    CM_Float64 valueScale =
        fmax(fabs(value.x), fabs(value.y));

    if (valueScale == 0.0)
    {
        return (CM_Vector2F64){0.0, 0.0};
    }

    CM_Float64 scaledX = value.x / valueScale;
    CM_Float64 scaledY = value.y / valueScale;

    CM_Float64 dot =
        scaledX * unitOnto.x +
        scaledY * unitOnto.y;

    return (CM_Vector2F64)
    {
        .x = (dot * unitOnto.x) * valueScale,
        .y = (dot * unitOnto.y) * valueScale
    };
}

/* Vector2 Angle Between - F32 */

CM_Float32 CM_Vector2_AngleBetweenF32(
    CM_Vector2F32 a, CM_Vector2F32 b)
{
    if (!isfinite(a.x) || !isfinite(a.y) ||
        !isfinite(b.x) || !isfinite(b.y))
    {
        return NAN;
    }

    CM_Vector2F32 na = CM_Vector2_NormalizeF32(a);
    CM_Vector2F32 nb = CM_Vector2_NormalizeF32(b);

    if ((na.x == 0.0f && na.y == 0.0f) ||
        (nb.x == 0.0f && nb.y == 0.0f))
    {
        return NAN;
    }

    CM_Float64 cross =
        (CM_Float64)na.x * nb.y -
        (CM_Float64)na.y * nb.x;

    CM_Float64 dot =
        (CM_Float64)na.x * nb.x +
        (CM_Float64)na.y * nb.y;

    return (CM_Float32)atan2(fabs(cross), dot);
}

/* Vector2 Angle Between - F64 */

CM_Float64 CM_Vector2_AngleBetweenF64(
    CM_Vector2F64 a, CM_Vector2F64 b)
{
    if (!isfinite(a.x) || !isfinite(a.y) ||
        !isfinite(b.x) || !isfinite(b.y))
    {
        return NAN;
    }

    CM_Vector2F64 na = CM_Vector2_NormalizeF64(a);
    CM_Vector2F64 nb = CM_Vector2_NormalizeF64(b);

    if ((na.x == 0.0 && na.y == 0.0) ||
        (nb.x == 0.0 && nb.y == 0.0))
    {
        return NAN;
    }

    CM_Float64 cross =
        na.x * nb.y - na.y * nb.x;

    CM_Float64 dot =
        na.x * nb.x + na.y * nb.y;

    return atan2(fabs(cross), dot);
}

/* Vector2 Signed Angle - F32 */

CM_Float32 CM_Vector2_SignedAngleF32(
    CM_Vector2F32 a, CM_Vector2F32 b)
{
    if (!isfinite(a.x) || !isfinite(a.y) ||
        !isfinite(b.x) || !isfinite(b.y))
    {
        return NAN;
    }

    CM_Vector2F32 na = CM_Vector2_NormalizeF32(a);
    CM_Vector2F32 nb = CM_Vector2_NormalizeF32(b);

    if ((na.x == 0.0f && na.y == 0.0f) ||
        (nb.x == 0.0f && nb.y == 0.0f))
    {
        return NAN;
    }

    CM_Float32 cross = CM_Vector2_CrossF32(na, nb);
    CM_Float32 dot = CM_Vector2_DotF32(na, nb);

    if (cross == 0.0f && dot < 0.0f)
    {
        return 3.14159265358979323846f;
    }

    return atan2f(cross, dot);
}

/* Vector2 Signed Angle - F64 */

CM_Float64 CM_Vector2_SignedAngleF64(
    CM_Vector2F64 a, CM_Vector2F64 b)
{
    if (!isfinite(a.x) || !isfinite(a.y) ||
        !isfinite(b.x) || !isfinite(b.y))
    {
        return NAN;
    }

    CM_Vector2F64 na = CM_Vector2_NormalizeF64(a);
    CM_Vector2F64 nb = CM_Vector2_NormalizeF64(b);

    if ((na.x == 0.0 && na.y == 0.0) ||
        (nb.x == 0.0 && nb.y == 0.0))
    {
        return NAN;
    }

    CM_Float64 cross = CM_Vector2_CrossF64(na, nb);
    CM_Float64 dot = CM_Vector2_DotF64(na, nb);

    if (cross == 0.0 && dot < 0.0)
    {
        return 3.14159265358979323846;
    }

    return atan2(cross, dot);
}

/* Vector2 Perpendicular - F32 */

CM_Vector2F32 CM_Vector2_PerpendicularF32(CM_Vector2F32 value)
{
    return (CM_Vector2F32)
    {
        .x = -value.y,
        .y = value.x
    };
}

/* Vector2 Perpendicular - F64 */

CM_Vector2F64 CM_Vector2_PerpendicularF64(CM_Vector2F64 value)
{
    return (CM_Vector2F64)
    {
        .x = -value.y,
        .y = value.x
    };
}

/* Vector2 Minimum - F32 */

CM_Vector2F32 CM_Vector2_MinF32(
    CM_Vector2F32 a, CM_Vector2F32 b)
{
    return (CM_Vector2F32)
    {
        .x = (isnan(a.x) || isnan(b.x)) ? NAN : fminf(a.x, b.x),
        .y = (isnan(a.y) || isnan(b.y)) ? NAN : fminf(a.y, b.y)
    };
}

/* Vector2 Maximum - F32 */

CM_Vector2F32 CM_Vector2_MaxF32(
    CM_Vector2F32 a, CM_Vector2F32 b)
{
    return (CM_Vector2F32)
    {
        .x = (isnan(a.x) || isnan(b.x)) ? NAN : fmaxf(a.x, b.x),
        .y = (isnan(a.y) || isnan(b.y)) ? NAN : fmaxf(a.y, b.y)
    };
}

/* Vector2 Minimum - F64 */

CM_Vector2F64 CM_Vector2_MinF64(
    CM_Vector2F64 a, CM_Vector2F64 b)
{
    return (CM_Vector2F64)
    {
        .x = (isnan(a.x) || isnan(b.x)) ? NAN : fmin(a.x, b.x),
        .y = (isnan(a.y) || isnan(b.y)) ? NAN : fmin(a.y, b.y)
    };
}

/* Vector2 Maximum - F64 */

CM_Vector2F64 CM_Vector2_MaxF64(
    CM_Vector2F64 a, CM_Vector2F64 b)
{
    return (CM_Vector2F64)
    {
        .x = (isnan(a.x) || isnan(b.x)) ? NAN : fmax(a.x, b.x),
        .y = (isnan(a.y) || isnan(b.y)) ? NAN : fmax(a.y, b.y)
    };
}

/* Vector2 Clamp - F32 */

CM_Vector2F32 CM_Vector2_ClampF32(
    CM_Vector2F32 value,
    CM_Vector2F32 min,
    CM_Vector2F32 max)
{
    return (CM_Vector2F32)
    {
        .x = (isnan(value.x) || isnan(min.x) || isnan(max.x) ||
              min.x > max.x)
            ? NAN
            : fminf(fmaxf(value.x, min.x), max.x),

        .y = (isnan(value.y) || isnan(min.y) || isnan(max.y) ||
              min.y > max.y)
            ? NAN
            : fminf(fmaxf(value.y, min.y), max.y)
    };
}

/* Vector2 Clamp - F64 */

CM_Vector2F64 CM_Vector2_ClampF64(
    CM_Vector2F64 value,
    CM_Vector2F64 min,
    CM_Vector2F64 max)
{
    return (CM_Vector2F64)
    {
        .x = (isnan(value.x) || isnan(min.x) || isnan(max.x) ||
              min.x > max.x)
            ? NAN
            : fmin(fmax(value.x, min.x), max.x),

        .y = (isnan(value.y) || isnan(min.y) || isnan(max.y) ||
              min.y > max.y)
            ? NAN
            : fmin(fmax(value.y, min.y), max.y)
    };
}

/* Vector2 Absolute - F32 */

CM_Vector2F32 CM_Vector2_AbsF32(CM_Vector2F32 value)
{
    return (CM_Vector2F32)
    {
        .x = fabsf(value.x),
        .y = fabsf(value.y)
    };
}

/* Vector2 Absolute - F64 */

CM_Vector2F64 CM_Vector2_AbsF64(CM_Vector2F64 value)
{
    return (CM_Vector2F64)
    {
        .x = fabs(value.x),
        .y = fabs(value.y)
    };
}

/* Vector2 Sign - F32 */

CM_Vector2F32 CM_Vector2_SignF32(CM_Vector2F32 value)
{
    return (CM_Vector2F32)
    {
        .x = isnan(value.x) ? NAN :
             (value.x > 0.0f) - (value.x < 0.0f),

        .y = isnan(value.y) ? NAN :
             (value.y > 0.0f) - (value.y < 0.0f)
    };
}

/* Vector2 Sign - F64 */

CM_Vector2F64 CM_Vector2_SignF64(CM_Vector2F64 value)
{
    return (CM_Vector2F64)
    {
        .x = isnan(value.x) ? NAN :
             (value.x > 0.0) - (value.x < 0.0),

        .y = isnan(value.y) ? NAN :
             (value.y > 0.0) - (value.y < 0.0)
    };
}

/* Vector2 Move Towards - F32 */

CM_Vector2F32 CM_Vector2_MoveTowardsF32(
    CM_Vector2F32 current,
    CM_Vector2F32 target,
    CM_Float32 maxDistance)
{
    if (!isfinite(current.x) || !isfinite(current.y) ||
        !isfinite(target.x) || !isfinite(target.y) ||
        !isfinite(maxDistance) || maxDistance < 0.0f)
    {
        return (CM_Vector2F32){NAN, NAN};
    }

    if (maxDistance == 0.0f)
    {
        return current;
    }

    CM_Float32 scale = fmaxf(
        fmaxf(fabsf(current.x), fabsf(current.y)),
        fmaxf(fabsf(target.x), fabsf(target.y))
    );

    if (scale == 0.0f)
    {
        return target;
    }

    CM_Vector2F32 delta =
    {
        .x = target.x / scale - current.x / scale,
        .y = target.y / scale - current.y / scale
    };

    CM_Float32 scaledDistance = hypotf(delta.x, delta.y);

    if (maxDistance / scale >= scaledDistance)
    {
        return target;
    }

    CM_Vector2F32 direction =
        CM_Vector2_NormalizeF32(delta);

    return CM_Vector2_AddF32(
        current,
        CM_Vector2_MultiplyScalarF32(direction, maxDistance)
    );
}

/* Vector2 Move Towards - F64 */

CM_Vector2F64 CM_Vector2_MoveTowardsF64(
    CM_Vector2F64 current,
    CM_Vector2F64 target,
    CM_Float64 maxDistance)
{
    if (!isfinite(current.x) || !isfinite(current.y) ||
        !isfinite(target.x) || !isfinite(target.y) ||
        !isfinite(maxDistance) || maxDistance < 0.0)
    {
        return (CM_Vector2F64){NAN, NAN};
    }

    if (maxDistance == 0.0)
    {
        return current;
    }

    CM_Float64 scale = fmax(
        fmax(fabs(current.x), fabs(current.y)),
        fmax(fabs(target.x), fabs(target.y))
    );

    if (scale == 0.0)
    {
        return target;
    }

    CM_Vector2F64 delta =
    {
        .x = target.x / scale - current.x / scale,
        .y = target.y / scale - current.y / scale
    };

    CM_Float64 scaledDistance = hypot(delta.x, delta.y);

    if (maxDistance / scale >= scaledDistance)
    {
        return target;
    }

    CM_Vector2F64 direction =
        CM_Vector2_NormalizeF64(delta);

    return CM_Vector2_AddF64(
        current,
        CM_Vector2_MultiplyScalarF64(direction, maxDistance)
    );
}

/* Vector2 Clamp Magnitude - F32 */

CM_Vector2F32 CM_Vector2_ClampMagnitudeF32(
    CM_Vector2F32 value,
    CM_Float32 maxMagnitude)
{
    if (!isfinite(value.x) || !isfinite(value.y) ||
        !isfinite(maxMagnitude) || maxMagnitude < 0.0f)
    {
        return (CM_Vector2F32){NAN, NAN};
    }

    if (maxMagnitude == 0.0f)
    {
        return (CM_Vector2F32){0.0f, 0.0f};
    }

    CM_Float32 length = CM_Vector2_LengthF32(value);

    if (length <= maxMagnitude)
    {
        return value;
    }

    CM_Vector2F32 direction =
        CM_Vector2_NormalizeF32(value);

    return CM_Vector2_MultiplyScalarF32(
        direction,
        maxMagnitude
    );
}

/* Vector2 Clamp Magnitude - F64 */

CM_Vector2F64 CM_Vector2_ClampMagnitudeF64(
    CM_Vector2F64 value,
    CM_Float64 maxMagnitude)
{
    if (!isfinite(value.x) || !isfinite(value.y) ||
        !isfinite(maxMagnitude) || maxMagnitude < 0.0)
    {
        return (CM_Vector2F64){NAN, NAN};
    }

    if (maxMagnitude == 0.0)
    {
        return (CM_Vector2F64){0.0, 0.0};
    }

    CM_Float64 length = CM_Vector2_LengthF64(value);

    if (length <= maxMagnitude)
    {
        return value;
    }

    CM_Vector2F64 direction =
        CM_Vector2_NormalizeF64(value);

    return CM_Vector2_MultiplyScalarF64(
        direction,
        maxMagnitude
    );
}

/* Vector2 Direction - F32 */

CM_Vector2F32 CM_Vector2_DirectionF32(
    CM_Vector2F32 from,
    CM_Vector2F32 to)
{
    if (!isfinite(from.x) || !isfinite(from.y) ||
        !isfinite(to.x) || !isfinite(to.y))
    {
        return (CM_Vector2F32){NAN, NAN};
    }

    CM_Vector2F32 delta =
    {
        .x = to.x - from.x,
        .y = to.y - from.y
    };

    if (!isfinite(delta.x) || !isfinite(delta.y))
    {
        CM_Float32 scale = fmaxf(
            fmaxf(fabsf(from.x), fabsf(from.y)),
            fmaxf(fabsf(to.x), fabsf(to.y))
        );

        delta.x = to.x / scale - from.x / scale;
        delta.y = to.y / scale - from.y / scale;
    }

    return CM_Vector2_NormalizeF32(delta);
}

/* Vector2 Direction - F64 */

CM_Vector2F64 CM_Vector2_DirectionF64(
    CM_Vector2F64 from,
    CM_Vector2F64 to)
{
    if (!isfinite(from.x) || !isfinite(from.y) ||
        !isfinite(to.x) || !isfinite(to.y))
    {
        return (CM_Vector2F64){NAN, NAN};
    }

    CM_Vector2F64 delta =
    {
        .x = to.x - from.x,
        .y = to.y - from.y
    };

    if (!isfinite(delta.x) || !isfinite(delta.y))
    {
        CM_Float64 scale = fmax(
            fmax(fabs(from.x), fabs(from.y)),
            fmax(fabs(to.x), fabs(to.y))
        );

        delta.x = to.x / scale - from.x / scale;
        delta.y = to.y / scale - from.y / scale;
    }

    return CM_Vector2_NormalizeF64(delta);
}

/* Vector2 Rotate - F32 */

CM_Vector2F32 CM_Vector2_RotateF32(
    CM_Vector2F32 value,
    CM_Float32 angle)
{
    if (!isfinite(value.x) || !isfinite(value.y) ||
        !isfinite(angle))
    {
        return (CM_Vector2F32){NAN, NAN};
    }

    CM_Float32 cosine = cosf(angle);
    CM_Float32 sine = sinf(angle);

    return (CM_Vector2F32)
    {
        .x = value.x * cosine - value.y * sine,
        .y = value.x * sine + value.y * cosine
    };
}

/* Vector2 Rotate - F64 */

CM_Vector2F64 CM_Vector2_RotateF64(
    CM_Vector2F64 value,
    CM_Float64 angle)
{
    if (!isfinite(value.x) || !isfinite(value.y) ||
        !isfinite(angle))
    {
        return (CM_Vector2F64){NAN, NAN};
    }

    CM_Float64 cosine = cos(angle);
    CM_Float64 sine = sin(angle);

    return (CM_Vector2F64)
    {
        .x = value.x * cosine - value.y * sine,
        .y = value.x * sine + value.y * cosine
    };
}
