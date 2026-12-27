
#include <math.h>

#include "CosmoMath/Vector/Vector.h"
#include "SIMD/VectorSIMD.h"

/* Vector3 F32 Constants */

CM_Vector3F32 CM_Vector3_ZeroF32(void)
{
    return (CM_Vector3F32){0.0f, 0.0f, 0.0f};
}

CM_Vector3F32 CM_Vector3_OneF32(void)
{
    return (CM_Vector3F32){1.0f, 1.0f, 1.0f};
}

CM_Vector3F32 CM_Vector3_UnitXF32(void)
{
    return (CM_Vector3F32){1.0f, 0.0f, 0.0f};
}

CM_Vector3F32 CM_Vector3_UnitYF32(void)
{
    return (CM_Vector3F32){0.0f, 1.0f, 0.0f};
}

CM_Vector3F32 CM_Vector3_UnitZF32(void)
{
    return (CM_Vector3F32){0.0f, 0.0f, 1.0f};
}

CM_Vector3F32 CM_Vector3_NegativeUnitXF32(void)
{
    return (CM_Vector3F32){-1.0f, 0.0f, 0.0f};
}

CM_Vector3F32 CM_Vector3_NegativeUnitYF32(void)
{
    return (CM_Vector3F32){0.0f, -1.0f, 0.0f};
}

CM_Vector3F32 CM_Vector3_NegativeUnitZF32(void)
{
    return (CM_Vector3F32){0.0f, 0.0f, -1.0f};
}

/* Vector3 F64 Constants */

CM_Vector3F64 CM_Vector3_ZeroF64(void)
{
    return (CM_Vector3F64){0.0, 0.0, 0.0};
}

CM_Vector3F64 CM_Vector3_OneF64(void)
{
    return (CM_Vector3F64){1.0, 1.0, 1.0};
}

CM_Vector3F64 CM_Vector3_UnitXF64(void)
{
    return (CM_Vector3F64){1.0, 0.0, 0.0};
}

CM_Vector3F64 CM_Vector3_UnitYF64(void)
{
    return (CM_Vector3F64){0.0, 1.0, 0.0};
}

CM_Vector3F64 CM_Vector3_UnitZF64(void)
{
    return (CM_Vector3F64){0.0, 0.0, 1.0};
}

CM_Vector3F64 CM_Vector3_NegativeUnitXF64(void)
{
    return (CM_Vector3F64){-1.0, 0.0, 0.0};
}

CM_Vector3F64 CM_Vector3_NegativeUnitYF64(void)
{
    return (CM_Vector3F64){0.0, -1.0, 0.0};
}

CM_Vector3F64 CM_Vector3_NegativeUnitZF64(void)
{
    return (CM_Vector3F64){0.0, 0.0, -1.0};
}

/* Vector3 F32 Arithmetic */

CM_Vector3F32 CM_Vector3_AddF32(
    CM_Vector3F32 a,
    CM_Vector3F32 b)
{
    const CM_VectorSIMDOperations* operations =
        CM_VectorSIMD_GetOperations();

    return operations->addVector3F32(a, b);
}

CM_Vector3F32 CM_Vector3_SubtractF32(
    CM_Vector3F32 a,
    CM_Vector3F32 b)
{
    const CM_VectorSIMDOperations* operations =
        CM_VectorSIMD_GetOperations();

    return operations->subtractVector3F32(a, b);
}

CM_Vector3F32 CM_Vector3_NegateF32(CM_Vector3F32 value)
{
    const CM_VectorSIMDOperations* operations =
        CM_VectorSIMD_GetOperations();

    return operations->negateVector3F32(value);
}

/* Vector3 F64 Arithmetic */

CM_Vector3F64 CM_Vector3_AddF64(
    CM_Vector3F64 a,
    CM_Vector3F64 b)
{
    const CM_VectorSIMDOperations* operations =
        CM_VectorSIMD_GetOperations();

    return operations->addVector3F64(a, b);
}

CM_Vector3F64 CM_Vector3_SubtractF64(
    CM_Vector3F64 a,
    CM_Vector3F64 b)
{
    const CM_VectorSIMDOperations* operations =
        CM_VectorSIMD_GetOperations();

    return operations->subtractVector3F64(a, b);
}

CM_Vector3F64 CM_Vector3_NegateF64(CM_Vector3F64 value)
{
    const CM_VectorSIMDOperations* operations =
        CM_VectorSIMD_GetOperations();

    return operations->negateVector3F64(value);
}

/* Vector3 F32 Multiplication */

CM_Vector3F32 CM_Vector3_MultiplyScalarF32(CM_Vector3F32 value, CM_Float32 scalar)
{
    return (CM_Vector3F32){
        value.x * scalar,
        value.y * scalar,
        value.z * scalar
    };
}

CM_Vector3F32 CM_Vector3_MultiplyF32(CM_Vector3F32 a, CM_Vector3F32 b)
{
    return (CM_Vector3F32){
        a.x * b.x,
        a.y * b.y,
        a.z * b.z
    };
}

/* Vector3 F64 Multiplication */

CM_Vector3F64 CM_Vector3_MultiplyScalarF64(CM_Vector3F64 value, CM_Float64 scalar)
{
    return (CM_Vector3F64){
        value.x * scalar,
        value.y * scalar,
        value.z * scalar
    };
}

CM_Vector3F64 CM_Vector3_MultiplyF64(CM_Vector3F64 a, CM_Vector3F64 b)
{
    return (CM_Vector3F64){
        a.x * b.x,
        a.y * b.y,
        a.z * b.z
    };
}

/* Vector3 F32 Division */

CM_Vector3F32 CM_Vector3_DivideScalarF32(CM_Vector3F32 value, CM_Float32 scalar)
{
    if (scalar == 0.0f)
    {
        return (CM_Vector3F32){NAN, NAN, NAN};
    }

    return (CM_Vector3F32){
        value.x / scalar,
        value.y / scalar,
        value.z / scalar
    };
}

CM_Vector3F32 CM_Vector3_DivideF32(CM_Vector3F32 a, CM_Vector3F32 b)
{
    return (CM_Vector3F32){
        b.x == 0.0f ? NAN : a.x / b.x,
        b.y == 0.0f ? NAN : a.y / b.y,
        b.z == 0.0f ? NAN : a.z / b.z
    };
}

/* Vector3 F64 Division */

CM_Vector3F64 CM_Vector3_DivideScalarF64(CM_Vector3F64 value, CM_Float64 scalar)
{
    if (scalar == 0.0)
    {
        return (CM_Vector3F64){NAN, NAN, NAN};
    }

    return (CM_Vector3F64){
        value.x / scalar,
        value.y / scalar,
        value.z / scalar
    };
}

CM_Vector3F64 CM_Vector3_DivideF64(CM_Vector3F64 a, CM_Vector3F64 b)
{
    return (CM_Vector3F64){
        b.x == 0.0 ? NAN : a.x / b.x,
        b.y == 0.0 ? NAN : a.y / b.y,
        b.z == 0.0 ? NAN : a.z / b.z
    };
}

/* Vector3 F32 Dot and Cross */

CM_Float32 CM_Vector3_DotF32(CM_Vector3F32 a, CM_Vector3F32 b)
{
    CM_Float64 result =
        (CM_Float64)a.x * b.x +
        (CM_Float64)a.y * b.y +
        (CM_Float64)a.z * b.z;

    return (CM_Float32)result;
}

CM_Vector3F32 CM_Vector3_CrossF32(CM_Vector3F32 a, CM_Vector3F32 b)
{
    return (CM_Vector3F32){
        a.y * b.z - a.z * b.y,
        a.z * b.x - a.x * b.z,
        a.x * b.y - a.y * b.x
    };
}

/* Vector3 F64 Dot and Cross */

CM_Float64 CM_Vector3_DotF64(CM_Vector3F64 a, CM_Vector3F64 b)
{
    return
        a.x * b.x +
        a.y * b.y +
        a.z * b.z;
}

CM_Vector3F64 CM_Vector3_CrossF64(CM_Vector3F64 a, CM_Vector3F64 b)
{
    return (CM_Vector3F64){
        a.y * b.z - a.z * b.y,
        a.z * b.x - a.x * b.z,
        a.x * b.y - a.y * b.x
    };
}

/* Vector3 F32 Geometry */

CM_Float32 CM_Vector3_LengthSquaredF32(CM_Vector3F32 value)
{
    return value.x * value.x +
           value.y * value.y +
           value.z * value.z;
}

CM_Float32 CM_Vector3_LengthF32(CM_Vector3F32 value)
{
    return hypotf(hypotf(value.x, value.y), value.z);
}

CM_Float32 CM_Vector3_DistanceF32(CM_Vector3F32 a, CM_Vector3F32 b)
{
    return hypotf(
        hypotf(b.x - a.x, b.y - a.y),
        b.z - a.z
    );
}

CM_Vector3F32 CM_Vector3_NormalizeF32(CM_Vector3F32 value)
{
    if (isnan(value.x) || isnan(value.y) || isnan(value.z))
        return (CM_Vector3F32){NAN, NAN, NAN};

    if (isinf(value.x) || isinf(value.y) || isinf(value.z))
        return (CM_Vector3F32){NAN, NAN, NAN};

    CM_Float32 scale = fmaxf(
        fmaxf(fabsf(value.x), fabsf(value.y)),
        fabsf(value.z)
    );

    if (scale == 0.0f)
        return (CM_Vector3F32){0.0f, 0.0f, 0.0f};

    CM_Vector3F32 scaled = {
        value.x / scale,
        value.y / scale,
        value.z / scale
    };

    CM_Float32 length = hypotf(
        hypotf(scaled.x, scaled.y),
        scaled.z
    );

    return (CM_Vector3F32){
        scaled.x / length,
        scaled.y / length,
        scaled.z / length
    };
}

/* Vector3 F64 Geometry */

CM_Float64 CM_Vector3_LengthSquaredF64(CM_Vector3F64 value)
{
    return value.x * value.x +
           value.y * value.y +
           value.z * value.z;
}

CM_Float64 CM_Vector3_LengthF64(CM_Vector3F64 value)
{
    return hypot(hypot(value.x, value.y), value.z);
}

CM_Float64 CM_Vector3_DistanceF64(CM_Vector3F64 a, CM_Vector3F64 b)
{
    return hypot(
        hypot(b.x - a.x, b.y - a.y),
        b.z - a.z
    );
}

CM_Vector3F64 CM_Vector3_NormalizeF64(CM_Vector3F64 value)
{
    if (isnan(value.x) || isnan(value.y) || isnan(value.z))
        return (CM_Vector3F64){NAN, NAN, NAN};

    if (isinf(value.x) || isinf(value.y) || isinf(value.z))
        return (CM_Vector3F64){NAN, NAN, NAN};

    CM_Float64 scale = fmax(
        fmax(fabs(value.x), fabs(value.y)),
        fabs(value.z)
    );

    if (scale == 0.0)
        return (CM_Vector3F64){0.0, 0.0, 0.0};

    CM_Vector3F64 scaled = {
        value.x / scale,
        value.y / scale,
        value.z / scale
    };

    CM_Float64 length = hypot(
        hypot(scaled.x, scaled.y),
        scaled.z
    );

    return (CM_Vector3F64){
        scaled.x / length,
        scaled.y / length,
        scaled.z / length
    };
}

/* Vector3 F32 Comparison */

bool CM_Vector3_EqualsF32(CM_Vector3F32 a, CM_Vector3F32 b)
{
    return a.x == b.x &&
           a.y == b.y &&
           a.z == b.z;
}

bool CM_Vector3_NotEqualsF32(CM_Vector3F32 a, CM_Vector3F32 b)
{
    return !CM_Vector3_EqualsF32(a, b);
}

bool CM_Vector3_ApproximatelyEqualsF32(
    CM_Vector3F32 a,
    CM_Vector3F32 b,
    CM_Float32 epsilon
)
{
    if (isnan(epsilon) || epsilon < 0.0f)
        return false;

    return fabsf(a.x - b.x) <= epsilon &&
           fabsf(a.y - b.y) <= epsilon &&
           fabsf(a.z - b.z) <= epsilon;
}

bool CM_Vector3_ApproximatelyNotEqualsF32(
    CM_Vector3F32 a,
    CM_Vector3F32 b,
    CM_Float32 epsilon
)
{
    if (isnan(epsilon) || epsilon < 0.0f)
        return false;

    if (isnan(a.x) || isnan(a.y) || isnan(a.z) ||
        isnan(b.x) || isnan(b.y) || isnan(b.z))
        return false;

    return !CM_Vector3_ApproximatelyEqualsF32(a, b, epsilon);
}

/* Vector3 F64 Comparison */

bool CM_Vector3_EqualsF64(CM_Vector3F64 a, CM_Vector3F64 b)
{
    return a.x == b.x &&
           a.y == b.y &&
           a.z == b.z;
}

bool CM_Vector3_NotEqualsF64(CM_Vector3F64 a, CM_Vector3F64 b)
{
    return !CM_Vector3_EqualsF64(a, b);
}

bool CM_Vector3_ApproximatelyEqualsF64(
    CM_Vector3F64 a,
    CM_Vector3F64 b,
    CM_Float64 epsilon
)
{
    if (isnan(epsilon) || epsilon < 0.0)
        return false;

    return fabs(a.x - b.x) <= epsilon &&
           fabs(a.y - b.y) <= epsilon &&
           fabs(a.z - b.z) <= epsilon;
}

bool CM_Vector3_ApproximatelyNotEqualsF64(
    CM_Vector3F64 a,
    CM_Vector3F64 b,
    CM_Float64 epsilon
)
{
    if (isnan(epsilon) || epsilon < 0.0)
        return false;

    if (isnan(a.x) || isnan(a.y) || isnan(a.z) ||
        isnan(b.x) || isnan(b.y) || isnan(b.z))
        return false;

    return !CM_Vector3_ApproximatelyEqualsF64(a, b, epsilon);
}

/* Vector3 F32 Interpolation */

CM_Vector3F32 CM_Vector3_LerpF32(
    CM_Vector3F32 a,
    CM_Vector3F32 b,
    CM_Float32 t
)
{
    return (CM_Vector3F32){
        a.x + (b.x - a.x) * t,
        a.y + (b.y - a.y) * t,
        a.z + (b.z - a.z) * t
    };
}

CM_Vector3F32 CM_Vector3_NlerpF32(
    CM_Vector3F32 a,
    CM_Vector3F32 b,
    CM_Float32 t
)
{
    return CM_Vector3_NormalizeF32(
        CM_Vector3_LerpF32(a, b, t)
    );
}

/* Vector3 F64 Interpolation */

CM_Vector3F64 CM_Vector3_LerpF64(
    CM_Vector3F64 a,
    CM_Vector3F64 b,
    CM_Float64 t
)
{
    return (CM_Vector3F64){
        a.x + (b.x - a.x) * t,
        a.y + (b.y - a.y) * t,
        a.z + (b.z - a.z) * t
    };
}

CM_Vector3F64 CM_Vector3_NlerpF64(
    CM_Vector3F64 a,
    CM_Vector3F64 b,
    CM_Float64 t
)
{
    return CM_Vector3_NormalizeF64(
        CM_Vector3_LerpF64(a, b, t)
    );
}

/* Vector3 F32 Slerp */

CM_Vector3F32 CM_Vector3_SlerpF32(
    CM_Vector3F32 a,
    CM_Vector3F32 b,
    CM_Float32 t
)
{
    CM_Vector3F32 na = CM_Vector3_NormalizeF32(a);
    CM_Vector3F32 nb = CM_Vector3_NormalizeF32(b);

    if (isnan(na.x) || isnan(na.y) || isnan(na.z) ||
        isnan(nb.x) || isnan(nb.y) || isnan(nb.z))
        return (CM_Vector3F32){NAN, NAN, NAN};

    CM_Float32 dot = CM_Vector3_DotF32(na, nb);
    dot = fmaxf(-1.0f, fminf(1.0f, dot));

    if (dot > 0.9995f)
        return CM_Vector3_NormalizeF32(
            CM_Vector3_LerpF32(na, nb, t)
        );

    if (dot < -0.9995f)
    {
        CM_Vector3F32 axis;

        if (fabsf(na.x) <= fabsf(na.y) &&
            fabsf(na.x) <= fabsf(na.z))
            axis = (CM_Vector3F32){1.0f, 0.0f, 0.0f};
        else if (fabsf(na.y) <= fabsf(na.z))
            axis = (CM_Vector3F32){0.0f, 1.0f, 0.0f};
        else
            axis = (CM_Vector3F32){0.0f, 0.0f, 1.0f};

        CM_Vector3F32 perpendicular =
            CM_Vector3_NormalizeF32(
                CM_Vector3_CrossF32(na, axis)
            );

        CM_Float32 angle = 3.14159265358979323846f * t;

        return CM_Vector3_NormalizeF32(
            CM_Vector3_AddF32(
                CM_Vector3_MultiplyScalarF32(na, cosf(angle)),
                CM_Vector3_MultiplyScalarF32(perpendicular, sinf(angle))
            )
        );
    }

    CM_Float32 angle = acosf(dot);
    CM_Float32 sinAngle = sinf(angle);

    CM_Float32 weightA = sinf((1.0f - t) * angle) / sinAngle;
    CM_Float32 weightB = sinf(t * angle) / sinAngle;

    return CM_Vector3_NormalizeF32(
        CM_Vector3_AddF32(
            CM_Vector3_MultiplyScalarF32(na, weightA),
            CM_Vector3_MultiplyScalarF32(nb, weightB)
        )
    );
}

/* Vector3 F64 Slerp */

CM_Vector3F64 CM_Vector3_SlerpF64(
    CM_Vector3F64 a,
    CM_Vector3F64 b,
    CM_Float64 t
)
{
    CM_Vector3F64 na = CM_Vector3_NormalizeF64(a);
    CM_Vector3F64 nb = CM_Vector3_NormalizeF64(b);

    if (isnan(na.x) || isnan(na.y) || isnan(na.z) ||
        isnan(nb.x) || isnan(nb.y) || isnan(nb.z))
        return (CM_Vector3F64){NAN, NAN, NAN};

    CM_Float64 dot = CM_Vector3_DotF64(na, nb);
    dot = fmax(-1.0, fmin(1.0, dot));

    if (dot > 0.9999995)
        return CM_Vector3_NormalizeF64(
            CM_Vector3_LerpF64(na, nb, t)
        );

    if (dot < -0.9999995)
    {
        CM_Vector3F64 axis;

        if (fabs(na.x) <= fabs(na.y) &&
            fabs(na.x) <= fabs(na.z))
            axis = (CM_Vector3F64){1.0, 0.0, 0.0};
        else if (fabs(na.y) <= fabs(na.z))
            axis = (CM_Vector3F64){0.0, 1.0, 0.0};
        else
            axis = (CM_Vector3F64){0.0, 0.0, 1.0};

        CM_Vector3F64 perpendicular =
            CM_Vector3_NormalizeF64(
                CM_Vector3_CrossF64(na, axis)
            );

        CM_Float64 angle = 3.14159265358979323846 * t;

        return CM_Vector3_NormalizeF64(
            CM_Vector3_AddF64(
                CM_Vector3_MultiplyScalarF64(na, cos(angle)),
                CM_Vector3_MultiplyScalarF64(perpendicular, sin(angle))
            )
        );
    }

    CM_Float64 angle = acos(dot);
    CM_Float64 sinAngle = sin(angle);

    CM_Float64 weightA = sin((1.0 - t) * angle) / sinAngle;
    CM_Float64 weightB = sin(t * angle) / sinAngle;

    return CM_Vector3_NormalizeF64(
        CM_Vector3_AddF64(
            CM_Vector3_MultiplyScalarF64(na, weightA),
            CM_Vector3_MultiplyScalarF64(nb, weightB)
        )
    );
}

CM_Vector3F32 CM_Vector3_ReflectF32(
    CM_Vector3F32 value,
    CM_Vector3F32 normal
)
{
    if (!isfinite(normal.x) ||
        !isfinite(normal.y) ||
        !isfinite(normal.z))
        return (CM_Vector3F32){NAN, NAN, NAN};

    CM_Float32 normalLengthSquared =
        CM_Vector3_LengthSquaredF32(normal);

    if (normalLengthSquared == 0.0f)
        return (CM_Vector3F32){NAN, NAN, NAN};

    if (fabsf(normalLengthSquared - 1.0f) > 0.0001f)
        return (CM_Vector3F32){NAN, NAN, NAN};

    CM_Float32 dot = CM_Vector3_DotF32(value, normal);

    return CM_Vector3_SubtractF32(
        value,
        CM_Vector3_MultiplyScalarF32(normal, 2.0f * dot)
    );
}

CM_Vector3F32 CM_Vector3_ProjectF32(
    CM_Vector3F32 value,
    CM_Vector3F32 onto
)
{
    CM_Float32 lengthSquared =
        CM_Vector3_LengthSquaredF32(onto);

    if (lengthSquared == 0.0f)
        return (CM_Vector3F32){0.0f, 0.0f, 0.0f};

    if (!isfinite(lengthSquared))
        return (CM_Vector3F32){NAN, NAN, NAN};

    CM_Float32 dot = CM_Vector3_DotF32(value, onto);

    return CM_Vector3_MultiplyScalarF32(
        onto,
        dot / lengthSquared
    );
}

/* Vector3 F64 Reflect and Project */

CM_Vector3F64 CM_Vector3_ReflectF64(
    CM_Vector3F64 value,
    CM_Vector3F64 normal
)
{
    if (!isfinite(normal.x) ||
        !isfinite(normal.y) ||
        !isfinite(normal.z))
        return (CM_Vector3F64){NAN, NAN, NAN};

    CM_Float64 normalLengthSquared =
        CM_Vector3_LengthSquaredF64(normal);

    if (normalLengthSquared == 0.0)
        return (CM_Vector3F64){NAN, NAN, NAN};

    if (fabs(normalLengthSquared - 1.0) > 0.000000000001)
        return (CM_Vector3F64){NAN, NAN, NAN};

    CM_Float64 dot = CM_Vector3_DotF64(value, normal);

    return CM_Vector3_SubtractF64(
        value,
        CM_Vector3_MultiplyScalarF64(normal, 2.0 * dot)
    );
}

CM_Vector3F64 CM_Vector3_ProjectF64(
    CM_Vector3F64 value,
    CM_Vector3F64 onto
)
{
    CM_Float64 lengthSquared =
        CM_Vector3_LengthSquaredF64(onto);

    if (lengthSquared == 0.0)
        return (CM_Vector3F64){0.0, 0.0, 0.0};

    if (!isfinite(lengthSquared))
        return (CM_Vector3F64){NAN, NAN, NAN};

    CM_Float64 dot = CM_Vector3_DotF64(value, onto);

    return CM_Vector3_MultiplyScalarF64(
        onto,
        dot / lengthSquared
    );
}

/* Vector3 F32 AngleBetween */
CM_Float32 CM_Vector3_AngleBetweenF32
(
    CM_Vector3F32 a,
    CM_Vector3F32 b
)
{
    if ((a.x == 0.0f && a.y == 0.0f && a.z == 0.0f) ||
    (b.x == 0.0f && b.y == 0.0f && b.z == 0.0f))
    return NAN;

    CM_Vector3F32 na = CM_Vector3_NormalizeF32(a);
    CM_Vector3F32 nb = CM_Vector3_NormalizeF32(b);

    if (isnan(na.x) || isnan(na.y) || isnan(na.z) ||
        isnan(nb.x) || isnan(nb.y) || isnan(nb.z))
        return NAN;

    CM_Float32 dot = CM_Vector3_DotF32(na, nb);

    dot = fmaxf(-1.0f, fminf(1.0f, dot));

    return acosf(dot);
}

/* Vector3 F64 AngleBetween */

CM_Float64 CM_Vector3_AngleBetweenF64(
    CM_Vector3F64 a,
    CM_Vector3F64 b
)
{
    if ((a.x == 0.0 && a.y == 0.0 && a.z == 0.0) ||
    (b.x == 0.0 && b.y == 0.0 && b.z == 0.0))
    return NAN;

    CM_Vector3F64 na = CM_Vector3_NormalizeF64(a);
    CM_Vector3F64 nb = CM_Vector3_NormalizeF64(b);

    if (isnan(na.x) || isnan(na.y) || isnan(na.z) ||
        isnan(nb.x) || isnan(nb.y) || isnan(nb.z))
        return NAN;

    CM_Float64 dot = CM_Vector3_DotF64(na, nb);

    dot = fmax(-1.0, fmin(1.0, dot));

    return acos(dot);
}

/* Vector3 F32 Utilities */

CM_Vector3F32 CM_Vector3_MinF32(
    CM_Vector3F32 a,
    CM_Vector3F32 b
)
{
    return (CM_Vector3F32){
        isnan(a.x) || isnan(b.x) ? NAN : fminf(a.x, b.x),
        isnan(a.y) || isnan(b.y) ? NAN : fminf(a.y, b.y),
        isnan(a.z) || isnan(b.z) ? NAN : fminf(a.z, b.z)
    };
}

CM_Vector3F32 CM_Vector3_MaxF32(
    CM_Vector3F32 a,
    CM_Vector3F32 b
)
{
    return (CM_Vector3F32){
        isnan(a.x) || isnan(b.x) ? NAN : fmaxf(a.x, b.x),
        isnan(a.y) || isnan(b.y) ? NAN : fmaxf(a.y, b.y),
        isnan(a.z) || isnan(b.z) ? NAN : fmaxf(a.z, b.z)
    };
}

CM_Vector3F32 CM_Vector3_ClampF32(
    CM_Vector3F32 value,
    CM_Vector3F32 min,
    CM_Vector3F32 max
)
{
    return (CM_Vector3F32){
        isnan(value.x) || isnan(min.x) || isnan(max.x) ||
        min.x > max.x ? NAN : fminf(fmaxf(value.x, min.x), max.x),

        isnan(value.y) || isnan(min.y) || isnan(max.y) ||
        min.y > max.y ? NAN : fminf(fmaxf(value.y, min.y), max.y),

        isnan(value.z) || isnan(min.z) || isnan(max.z) ||
        min.z > max.z ? NAN : fminf(fmaxf(value.z, min.z), max.z)
    };
}


CM_Vector3F32 CM_Vector3_AbsF32(CM_Vector3F32 value)
{
    return (CM_Vector3F32){
        fabsf(value.x),
        fabsf(value.y),
        fabsf(value.z)
    };
}

CM_Vector3F32 CM_Vector3_SignF32(CM_Vector3F32 value)
{
    return (CM_Vector3F32){
        isnan(value.x) ? NAN : (value.x > 0.0f) - (value.x < 0.0f),
        isnan(value.y) ? NAN : (value.y > 0.0f) - (value.y < 0.0f),
        isnan(value.z) ? NAN : (value.z > 0.0f) - (value.z < 0.0f)
    };
}

/* Vector3 F64 Utilities */

CM_Vector3F64 CM_Vector3_MinF64(
    CM_Vector3F64 a,
    CM_Vector3F64 b
)
{
    return (CM_Vector3F64){
        isnan(a.x) || isnan(b.x) ? NAN : fmin(a.x, b.x),
        isnan(a.y) || isnan(b.y) ? NAN : fmin(a.y, b.y),
        isnan(a.z) || isnan(b.z) ? NAN : fmin(a.z, b.z)
    };
}

CM_Vector3F64 CM_Vector3_MaxF64(
    CM_Vector3F64 a,
    CM_Vector3F64 b
)
{
    return (CM_Vector3F64){
        isnan(a.x) || isnan(b.x) ? NAN : fmax(a.x, b.x),
        isnan(a.y) || isnan(b.y) ? NAN : fmax(a.y, b.y),
        isnan(a.z) || isnan(b.z) ? NAN : fmax(a.z, b.z)
    };
}

CM_Vector3F64 CM_Vector3_ClampF64(
    CM_Vector3F64 value,
    CM_Vector3F64 min,
    CM_Vector3F64 max
)
{
    return (CM_Vector3F64){
        isnan(value.x) || isnan(min.x) || isnan(max.x) ||
        min.x > max.x ? NAN : fmin(fmax(value.x, min.x), max.x),

        isnan(value.y) || isnan(min.y) || isnan(max.y) ||
        min.y > max.y ? NAN : fmin(fmax(value.y, min.y), max.y),

        isnan(value.z) || isnan(min.z) || isnan(max.z) ||
        min.z > max.z ? NAN : fmin(fmax(value.z, min.z), max.z)
    };
}

CM_Vector3F64 CM_Vector3_AbsF64(CM_Vector3F64 value)
{
    return (CM_Vector3F64){
        fabs(value.x),
        fabs(value.y),
        fabs(value.z)
    };
}

CM_Vector3F64 CM_Vector3_SignF64(CM_Vector3F64 value)
{
    return (CM_Vector3F64){
        isnan(value.x) ? NAN : (value.x > 0.0) - (value.x < 0.0),
        isnan(value.y) ? NAN : (value.y > 0.0) - (value.y < 0.0),
        isnan(value.z) ? NAN : (value.z > 0.0) - (value.z < 0.0)
    };
}

/* Vector3 F32 MoveTowards */

CM_Vector3F32 CM_Vector3_MoveTowardsF32(
    CM_Vector3F32 current,
    CM_Vector3F32 target,
    CM_Float32 maxDistance
)
{
    if (isnan(maxDistance) || maxDistance < 0.0f)
        return (CM_Vector3F32){NAN, NAN, NAN};

    if (maxDistance == 0.0f)
        return current;

    CM_Vector3F32 difference = CM_Vector3_SubtractF32(target, current);
    CM_Float32 distance = CM_Vector3_LengthF32(difference);

    if (isnan(distance))
        return (CM_Vector3F32){NAN, NAN, NAN};

    if (distance <= maxDistance)
        return target;

    if (isinf(distance))
        return CM_Vector3_AddF32(
            current,
            CM_Vector3_MultiplyScalarF32(
                CM_Vector3_NormalizeF32(difference),
                maxDistance
            )
        );

    return CM_Vector3_AddF32(
        current,
        CM_Vector3_MultiplyScalarF32(
            difference,
            maxDistance / distance
        )
    );
}

/* Vector3 F64 MoveTowards */

CM_Vector3F64 CM_Vector3_MoveTowardsF64(
    CM_Vector3F64 current,
    CM_Vector3F64 target,
    CM_Float64 maxDistance
)
{
    if (isnan(maxDistance) || maxDistance < 0.0)
        return (CM_Vector3F64){NAN, NAN, NAN};

    if (maxDistance == 0.0)
        return current;

    CM_Vector3F64 difference = CM_Vector3_SubtractF64(target, current);
    CM_Float64 distance = CM_Vector3_LengthF64(difference);

    if (isnan(distance))
        return (CM_Vector3F64){NAN, NAN, NAN};

    if (distance <= maxDistance)
        return target;

    if (isinf(distance))
        return CM_Vector3_AddF64(
            current,
            CM_Vector3_MultiplyScalarF64(
                CM_Vector3_NormalizeF64(difference),
                maxDistance
            )
        );

    return CM_Vector3_AddF64(
        current,
        CM_Vector3_MultiplyScalarF64(
            difference,
            maxDistance / distance
        )
    );
}

/* Vector3 F32 ClampMagnitude */

CM_Vector3F32 CM_Vector3_ClampMagnitudeF32(
    CM_Vector3F32 value,
    CM_Float32 maxMagnitude
)
{
    if (isnan(maxMagnitude) || maxMagnitude < 0.0f)
        return (CM_Vector3F32){NAN, NAN, NAN};

    if (maxMagnitude == 0.0f)
        return CM_Vector3_ZeroF32();

    CM_Float32 length = CM_Vector3_LengthF32(value);

    if (isnan(length))
        return (CM_Vector3F32){NAN, NAN, NAN};

    if (length <= maxMagnitude)
        return value;

    return CM_Vector3_MultiplyScalarF32(
        CM_Vector3_NormalizeF32(value),
        maxMagnitude
    );
}

/* Vector3 F64 ClampMagnitude */

CM_Vector3F64 CM_Vector3_ClampMagnitudeF64(
    CM_Vector3F64 value,
    CM_Float64 maxMagnitude
)
{
    if (isnan(maxMagnitude) || maxMagnitude < 0.0)
        return (CM_Vector3F64){NAN, NAN, NAN};

    if (maxMagnitude == 0.0)
        return CM_Vector3_ZeroF64();

    CM_Float64 length = CM_Vector3_LengthF64(value);

    if (isnan(length))
        return (CM_Vector3F64){NAN, NAN, NAN};

    if (length <= maxMagnitude)
        return value;

    return CM_Vector3_MultiplyScalarF64(
        CM_Vector3_NormalizeF64(value),
        maxMagnitude
    );
}

/* Vector3 F32 Direction */

CM_Vector3F32 CM_Vector3_DirectionF32(
    CM_Vector3F32 from,
    CM_Vector3F32 to
)
{
    CM_Vector3F32 difference = CM_Vector3_SubtractF32(to, from);

    return CM_Vector3_NormalizeF32(difference);
}

/* Vector3 F64 Direction */

CM_Vector3F64 CM_Vector3_DirectionF64(
    CM_Vector3F64 from,
    CM_Vector3F64 to
)
{
    CM_Vector3F64 difference = CM_Vector3_SubtractF64(to, from);

    return CM_Vector3_NormalizeF64(difference);
}
