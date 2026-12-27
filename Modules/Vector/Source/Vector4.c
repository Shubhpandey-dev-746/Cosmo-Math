
#include <math.h>

#include "CosmoMath/Vector/Vector.h"
#include "SIMD/VectorSIMD.h"

/* Vector4 F32 Constants */

CM_Vector4F32 CM_Vector4_ZeroF32(void)
{
    return (CM_Vector4F32){0.0f, 0.0f, 0.0f, 0.0f};
}

CM_Vector4F32 CM_Vector4_OneF32(void)
{
    return (CM_Vector4F32){1.0f, 1.0f, 1.0f, 1.0f};
}

CM_Vector4F32 CM_Vector4_UnitXF32(void)
{
    return (CM_Vector4F32){1.0f, 0.0f, 0.0f, 0.0f};
}

CM_Vector4F32 CM_Vector4_UnitYF32(void)
{
    return (CM_Vector4F32){0.0f, 1.0f, 0.0f, 0.0f};
}

CM_Vector4F32 CM_Vector4_UnitZF32(void)
{
    return (CM_Vector4F32){0.0f, 0.0f, 1.0f, 0.0f};
}

CM_Vector4F32 CM_Vector4_UnitWF32(void)
{
    return (CM_Vector4F32){0.0f, 0.0f, 0.0f, 1.0f};
}

CM_Vector4F32 CM_Vector4_NegativeUnitXF32(void)
{
    return (CM_Vector4F32){-1.0f, 0.0f, 0.0f, 0.0f};
}

CM_Vector4F32 CM_Vector4_NegativeUnitYF32(void)
{
    return (CM_Vector4F32){0.0f, -1.0f, 0.0f, 0.0f};
}

CM_Vector4F32 CM_Vector4_NegativeUnitZF32(void)
{
    return (CM_Vector4F32){0.0f, 0.0f, -1.0f, 0.0f};
}

CM_Vector4F32 CM_Vector4_NegativeUnitWF32(void)
{
    return (CM_Vector4F32){0.0f, 0.0f, 0.0f, -1.0f};
}

/* Vector4 F64 Constants */

CM_Vector4F64 CM_Vector4_ZeroF64(void)
{
    return (CM_Vector4F64){0.0, 0.0, 0.0, 0.0};
}

CM_Vector4F64 CM_Vector4_OneF64(void)
{
    return (CM_Vector4F64){1.0, 1.0, 1.0, 1.0};
}

CM_Vector4F64 CM_Vector4_UnitXF64(void)
{
    return (CM_Vector4F64){1.0, 0.0, 0.0, 0.0};
}

CM_Vector4F64 CM_Vector4_UnitYF64(void)
{
    return (CM_Vector4F64){0.0, 1.0, 0.0, 0.0};
}

CM_Vector4F64 CM_Vector4_UnitZF64(void)
{
    return (CM_Vector4F64){0.0, 0.0, 1.0, 0.0};
}

CM_Vector4F64 CM_Vector4_UnitWF64(void)
{
    return (CM_Vector4F64){0.0, 0.0, 0.0, 1.0};
}

CM_Vector4F64 CM_Vector4_NegativeUnitXF64(void)
{
    return (CM_Vector4F64){-1.0, 0.0, 0.0, 0.0};
}

CM_Vector4F64 CM_Vector4_NegativeUnitYF64(void)
{
    return (CM_Vector4F64){0.0, -1.0, 0.0, 0.0};
}

CM_Vector4F64 CM_Vector4_NegativeUnitZF64(void)
{
    return (CM_Vector4F64){0.0, 0.0, -1.0, 0.0};
}

CM_Vector4F64 CM_Vector4_NegativeUnitWF64(void)
{
    return (CM_Vector4F64){0.0, 0.0, 0.0, -1.0};
}


/* Vector4 F32 Arithmetic */

CM_Vector4F32 CM_Vector4_AddF32(
    CM_Vector4F32 a,
    CM_Vector4F32 b)
{
    const CM_VectorSIMDOperations* operations =
        CM_VectorSIMD_GetOperations();

    return operations->addVector4F32(a, b);
}

CM_Vector4F32 CM_Vector4_SubtractF32(
    CM_Vector4F32 a,
    CM_Vector4F32 b)
{
    const CM_VectorSIMDOperations* operations =
        CM_VectorSIMD_GetOperations();

    return operations->subtractVector4F32(a, b);
}

CM_Vector4F32 CM_Vector4_NegateF32(CM_Vector4F32 value)
{
    const CM_VectorSIMDOperations* operations =
        CM_VectorSIMD_GetOperations();

    return operations->negateVector4F32(value);
}

/* Vector4 F64 Arithmetic */

CM_Vector4F64 CM_Vector4_AddF64(
    CM_Vector4F64 a,
    CM_Vector4F64 b)
{
    const CM_VectorSIMDOperations* operations =
        CM_VectorSIMD_GetOperations();

    return operations->addVector4F64(a, b);
}

CM_Vector4F64 CM_Vector4_SubtractF64(
    CM_Vector4F64 a,
    CM_Vector4F64 b)
{
    const CM_VectorSIMDOperations* operations =
        CM_VectorSIMD_GetOperations();

    return operations->subtractVector4F64(a, b);
}

CM_Vector4F64 CM_Vector4_NegateF64(CM_Vector4F64 value)
{
    const CM_VectorSIMDOperations* operations =
        CM_VectorSIMD_GetOperations();

    return operations->negateVector4F64(value);
}


/* Vector4 F32 Multiplication */

CM_Vector4F32 CM_Vector4_MultiplyScalarF32(
    CM_Vector4F32 value,
    CM_Float32 scalar
)
{
    return (CM_Vector4F32){
        value.x * scalar,
        value.y * scalar,
        value.z * scalar,
        value.w * scalar
    };
}

CM_Vector4F32 CM_Vector4_MultiplyF32(
    CM_Vector4F32 a,
    CM_Vector4F32 b
)
{
    return (CM_Vector4F32){
        a.x * b.x,
        a.y * b.y,
        a.z * b.z,
        a.w * b.w
    };
}

/* Vector4 F32 Division */

CM_Vector4F32 CM_Vector4_DivideScalarF32(
    CM_Vector4F32 value,
    CM_Float32 scalar
)
{
    if (scalar == 0.0f)
        return (CM_Vector4F32){NAN, NAN, NAN, NAN};

    return (CM_Vector4F32){
        value.x / scalar,
        value.y / scalar,
        value.z / scalar,
        value.w / scalar
    };
}

CM_Vector4F32 CM_Vector4_DivideF32(
    CM_Vector4F32 a,
    CM_Vector4F32 b
)
{
    return (CM_Vector4F32){
        b.x == 0.0f ? NAN : a.x / b.x,
        b.y == 0.0f ? NAN : a.y / b.y,
        b.z == 0.0f ? NAN : a.z / b.z,
        b.w == 0.0f ? NAN : a.w / b.w
    };
}

/* Vector4 F64 Multiplication */

CM_Vector4F64 CM_Vector4_MultiplyScalarF64(
    CM_Vector4F64 value,
    CM_Float64 scalar
)
{
    return (CM_Vector4F64){
        value.x * scalar,
        value.y * scalar,
        value.z * scalar,
        value.w * scalar
    };
}

CM_Vector4F64 CM_Vector4_MultiplyF64(
    CM_Vector4F64 a,
    CM_Vector4F64 b
)
{
    return (CM_Vector4F64){
        a.x * b.x,
        a.y * b.y,
        a.z * b.z,
        a.w * b.w
    };
}

/* Vector4 F64 Division */

CM_Vector4F64 CM_Vector4_DivideScalarF64(
    CM_Vector4F64 value,
    CM_Float64 scalar
)
{
    if (scalar == 0.0)
        return (CM_Vector4F64){NAN, NAN, NAN, NAN};

    return (CM_Vector4F64){
        value.x / scalar,
        value.y / scalar,
        value.z / scalar,
        value.w / scalar
    };
}

CM_Vector4F64 CM_Vector4_DivideF64(
    CM_Vector4F64 a,
    CM_Vector4F64 b
)
{
    return (CM_Vector4F64){
        b.x == 0.0 ? NAN : a.x / b.x,
        b.y == 0.0 ? NAN : a.y / b.y,
        b.z == 0.0 ? NAN : a.z / b.z,
        b.w == 0.0 ? NAN : a.w / b.w
    };
}


/* Vector4 F32 Dot Product */

CM_Float32 CM_Vector4_DotF32(
    CM_Vector4F32 a,
    CM_Vector4F32 b
)
{
    return (CM_Float32)(
        (CM_Float64)a.x * b.x +
        (CM_Float64)a.y * b.y +
        (CM_Float64)a.z * b.z +
        (CM_Float64)a.w * b.w
    );
}

/* Vector4 F64 Dot Product */

CM_Float64 CM_Vector4_DotF64(
    CM_Vector4F64 a,
    CM_Vector4F64 b
)
{
    return
        a.x * b.x +
        a.y * b.y +
        a.z * b.z +
        a.w * b.w;
}


/* Vector4 F32 Geometry */

CM_Float32 CM_Vector4_LengthSquaredF32(CM_Vector4F32 value)
{
    return
        value.x * value.x +
        value.y * value.y +
        value.z * value.z +
        value.w * value.w;
}

CM_Float32 CM_Vector4_LengthF32(CM_Vector4F32 value)
{
    return hypotf(
        hypotf(value.x, value.y),
        hypotf(value.z, value.w)
    );
}

CM_Float32 CM_Vector4_DistanceF32(
    CM_Vector4F32 a,
    CM_Vector4F32 b
)
{
    return hypotf(
        hypotf(b.x - a.x, b.y - a.y),
        hypotf(b.z - a.z, b.w - a.w)
    );
}

CM_Vector4F32 CM_Vector4_NormalizeF32(CM_Vector4F32 value)
{
    if (isnan(value.x) || isnan(value.y) ||
        isnan(value.z) || isnan(value.w))
        return (CM_Vector4F32){NAN, NAN, NAN, NAN};

    if (isinf(value.x) || isinf(value.y) ||
        isinf(value.z) || isinf(value.w))
        return (CM_Vector4F32){NAN, NAN, NAN, NAN};

    CM_Float32 scale = fmaxf(
        fmaxf(fabsf(value.x), fabsf(value.y)),
        fmaxf(fabsf(value.z), fabsf(value.w))
    );

    if (scale == 0.0f)
        return CM_Vector4_ZeroF32();

    CM_Vector4F32 scaled = {
        value.x / scale,
        value.y / scale,
        value.z / scale,
        value.w / scale
    };

    CM_Float32 length = sqrtf(
        scaled.x * scaled.x +
        scaled.y * scaled.y +
        scaled.z * scaled.z +
        scaled.w * scaled.w
    );

    return (CM_Vector4F32){
        scaled.x / length,
        scaled.y / length,
        scaled.z / length,
        scaled.w / length
    };
}

/* Vector4 F64 Geometry */

CM_Float64 CM_Vector4_LengthSquaredF64(CM_Vector4F64 value)
{
    return
        value.x * value.x +
        value.y * value.y +
        value.z * value.z +
        value.w * value.w;
}

CM_Float64 CM_Vector4_LengthF64(CM_Vector4F64 value)
{
    return hypot(
        hypot(value.x, value.y),
        hypot(value.z, value.w)
    );
}

CM_Float64 CM_Vector4_DistanceF64(
    CM_Vector4F64 a,
    CM_Vector4F64 b
)
{
    return hypot(
        hypot(b.x - a.x, b.y - a.y),
        hypot(b.z - a.z, b.w - a.w)
    );
}

CM_Vector4F64 CM_Vector4_NormalizeF64(CM_Vector4F64 value)
{
    if (isnan(value.x) || isnan(value.y) ||
        isnan(value.z) || isnan(value.w))
        return (CM_Vector4F64){NAN, NAN, NAN, NAN};

    if (isinf(value.x) || isinf(value.y) ||
        isinf(value.z) || isinf(value.w))
        return (CM_Vector4F64){NAN, NAN, NAN, NAN};

    CM_Float64 scale = fmax(
        fmax(fabs(value.x), fabs(value.y)),
        fmax(fabs(value.z), fabs(value.w))
    );

    if (scale == 0.0)
        return CM_Vector4_ZeroF64();

    CM_Vector4F64 scaled = {
        value.x / scale,
        value.y / scale,
        value.z / scale,
        value.w / scale
    };

    CM_Float64 length = sqrt(
        scaled.x * scaled.x +
        scaled.y * scaled.y +
        scaled.z * scaled.z +
        scaled.w * scaled.w
    );

    return (CM_Vector4F64){
        scaled.x / length,
        scaled.y / length,
        scaled.z / length,
        scaled.w / length
    };
}


/* Vector4 F32 Comparison */

bool CM_Vector4_EqualsF32(
    CM_Vector4F32 a,
    CM_Vector4F32 b
)
{
    return
        a.x == b.x &&
        a.y == b.y &&
        a.z == b.z &&
        a.w == b.w;
}

bool CM_Vector4_NotEqualsF32(
    CM_Vector4F32 a,
    CM_Vector4F32 b
)
{
    return !CM_Vector4_EqualsF32(a, b);
}

bool CM_Vector4_ApproximatelyEqualsF32(
    CM_Vector4F32 a,
    CM_Vector4F32 b,
    CM_Float32 epsilon
)
{
    if (isnan(epsilon) || epsilon < 0.0f)
        return false;

    return
        !isnan(a.x) && !isnan(a.y) &&
        !isnan(a.z) && !isnan(a.w) &&
        !isnan(b.x) && !isnan(b.y) &&
        !isnan(b.z) && !isnan(b.w) &&
        fabsf(a.x - b.x) <= epsilon &&
        fabsf(a.y - b.y) <= epsilon &&
        fabsf(a.z - b.z) <= epsilon &&
        fabsf(a.w - b.w) <= epsilon;
}

bool CM_Vector4_ApproximatelyNotEqualsF32(
    CM_Vector4F32 a,
    CM_Vector4F32 b,
    CM_Float32 epsilon
)
{
    if (isnan(epsilon) || epsilon < 0.0f ||
        isnan(a.x) || isnan(a.y) ||
        isnan(a.z) || isnan(a.w) ||
        isnan(b.x) || isnan(b.y) ||
        isnan(b.z) || isnan(b.w))
        return false;

    return !CM_Vector4_ApproximatelyEqualsF32(a, b, epsilon);
}

/* Vector4 F64 Comparison */

bool CM_Vector4_EqualsF64(
    CM_Vector4F64 a,
    CM_Vector4F64 b
)
{
    return
        a.x == b.x &&
        a.y == b.y &&
        a.z == b.z &&
        a.w == b.w;
}

bool CM_Vector4_NotEqualsF64(
    CM_Vector4F64 a,
    CM_Vector4F64 b
)
{
    return !CM_Vector4_EqualsF64(a, b);
}

bool CM_Vector4_ApproximatelyEqualsF64(
    CM_Vector4F64 a,
    CM_Vector4F64 b,
    CM_Float64 epsilon
)
{
    if (isnan(epsilon) || epsilon < 0.0)
        return false;

    return
        !isnan(a.x) && !isnan(a.y) &&
        !isnan(a.z) && !isnan(a.w) &&
        !isnan(b.x) && !isnan(b.y) &&
        !isnan(b.z) && !isnan(b.w) &&
        fabs(a.x - b.x) <= epsilon &&
        fabs(a.y - b.y) <= epsilon &&
        fabs(a.z - b.z) <= epsilon &&
        fabs(a.w - b.w) <= epsilon;
}

bool CM_Vector4_ApproximatelyNotEqualsF64(
    CM_Vector4F64 a,
    CM_Vector4F64 b,
    CM_Float64 epsilon
)
{
    if (isnan(epsilon) || epsilon < 0.0 ||
        isnan(a.x) || isnan(a.y) ||
        isnan(a.z) || isnan(a.w) ||
        isnan(b.x) || isnan(b.y) ||
        isnan(b.z) || isnan(b.w))
        return false;

    return !CM_Vector4_ApproximatelyEqualsF64(a, b, epsilon);
}


/* Vector4 F32 Interpolation */

CM_Vector4F32 CM_Vector4_LerpF32(
    CM_Vector4F32 a,
    CM_Vector4F32 b,
    CM_Float32 t
)
{
    return (CM_Vector4F32){
        a.x + (b.x - a.x) * t,
        a.y + (b.y - a.y) * t,
        a.z + (b.z - a.z) * t,
        a.w + (b.w - a.w) * t
    };
}

CM_Vector4F32 CM_Vector4_NlerpF32(
    CM_Vector4F32 a,
    CM_Vector4F32 b,
    CM_Float32 t
)
{
    return CM_Vector4_NormalizeF32(
        CM_Vector4_LerpF32(a, b, t)
    );
}

/* Vector4 F64 Interpolation */

CM_Vector4F64 CM_Vector4_LerpF64(
    CM_Vector4F64 a,
    CM_Vector4F64 b,
    CM_Float64 t
)
{
    return (CM_Vector4F64){
        a.x + (b.x - a.x) * t,
        a.y + (b.y - a.y) * t,
        a.z + (b.z - a.z) * t,
        a.w + (b.w - a.w) * t
    };
}

CM_Vector4F64 CM_Vector4_NlerpF64(
    CM_Vector4F64 a,
    CM_Vector4F64 b,
    CM_Float64 t
)
{
    return CM_Vector4_NormalizeF64(
        CM_Vector4_LerpF64(a, b, t)
    );
}


/* Vector4 F32 Slerp */

CM_Vector4F32 CM_Vector4_SlerpF32(
    CM_Vector4F32 a,
    CM_Vector4F32 b,
    CM_Float32 t
)
{
    CM_Vector4F32 na = CM_Vector4_NormalizeF32(a);
    CM_Vector4F32 nb = CM_Vector4_NormalizeF32(b);

    if (isnan(na.x) || isnan(na.y) ||
        isnan(na.z) || isnan(na.w) ||
        isnan(nb.x) || isnan(nb.y) ||
        isnan(nb.z) || isnan(nb.w))
        return (CM_Vector4F32){NAN, NAN, NAN, NAN};

    CM_Float32 dot = CM_Vector4_DotF32(na, nb);
    dot = fmaxf(-1.0f, fminf(1.0f, dot));

    if (dot > 0.9995f)
        return CM_Vector4_NlerpF32(na, nb, t);

    CM_Vector4F32 perpendicular;

    if (dot < -0.9995f)
    {
        CM_Float32 ax = fabsf(na.x);
        CM_Float32 ay = fabsf(na.y);
        CM_Float32 az = fabsf(na.z);
        CM_Float32 aw = fabsf(na.w);

        CM_Vector4F32 basis;

        if (ax <= ay && ax <= az && ax <= aw)
            basis = CM_Vector4_UnitXF32();
        else if (ay <= az && ay <= aw)
            basis = CM_Vector4_UnitYF32();
        else if (az <= aw)
            basis = CM_Vector4_UnitZF32();
        else
            basis = CM_Vector4_UnitWF32();

        CM_Float32 projection = CM_Vector4_DotF32(na, basis);

        perpendicular = CM_Vector4_NormalizeF32(
            CM_Vector4_SubtractF32(
                basis,
                CM_Vector4_MultiplyScalarF32(na, projection)
            )
        );

        CM_Float32 angle = (CM_Float32)acos(-1.0) * t;

        return CM_Vector4_NormalizeF32(
            CM_Vector4_AddF32(
                CM_Vector4_MultiplyScalarF32(na, cosf(angle)),
                CM_Vector4_MultiplyScalarF32(perpendicular, sinf(angle))
            )
        );
    }

    CM_Float32 angle = acosf(dot);
    CM_Float32 sinAngle = sinf(angle);

    CM_Float32 weightA = sinf((1.0f - t) * angle) / sinAngle;
    CM_Float32 weightB = sinf(t * angle) / sinAngle;

    return CM_Vector4_NormalizeF32(
        CM_Vector4_AddF32(
            CM_Vector4_MultiplyScalarF32(na, weightA),
            CM_Vector4_MultiplyScalarF32(nb, weightB)
        )
    );
}

/* Vector4 F64 Slerp */

CM_Vector4F64 CM_Vector4_SlerpF64(
    CM_Vector4F64 a,
    CM_Vector4F64 b,
    CM_Float64 t
)
{
    CM_Vector4F64 na = CM_Vector4_NormalizeF64(a);
    CM_Vector4F64 nb = CM_Vector4_NormalizeF64(b);

    if (isnan(na.x) || isnan(na.y) ||
        isnan(na.z) || isnan(na.w) ||
        isnan(nb.x) || isnan(nb.y) ||
        isnan(nb.z) || isnan(nb.w))
        return (CM_Vector4F64){NAN, NAN, NAN, NAN};

    CM_Float64 dot = CM_Vector4_DotF64(na, nb);
    dot = fmax(-1.0, fmin(1.0, dot));

    if (dot > 0.9999995)
        return CM_Vector4_NlerpF64(na, nb, t);

    CM_Vector4F64 perpendicular;

    if (dot < -0.9999995)
    {
        CM_Float64 ax = fabs(na.x);
        CM_Float64 ay = fabs(na.y);
        CM_Float64 az = fabs(na.z);
        CM_Float64 aw = fabs(na.w);

        CM_Vector4F64 basis;

        if (ax <= ay && ax <= az && ax <= aw)
            basis = CM_Vector4_UnitXF64();
        else if (ay <= az && ay <= aw)
            basis = CM_Vector4_UnitYF64();
        else if (az <= aw)
            basis = CM_Vector4_UnitZF64();
        else
            basis = CM_Vector4_UnitWF64();

        CM_Float64 projection = CM_Vector4_DotF64(na, basis);

        perpendicular = CM_Vector4_NormalizeF64(
            CM_Vector4_SubtractF64(
                basis,
                CM_Vector4_MultiplyScalarF64(na, projection)
            )
        );

        CM_Float64 angle = acos(-1.0) * t;

        return CM_Vector4_NormalizeF64(
            CM_Vector4_AddF64(
                CM_Vector4_MultiplyScalarF64(na, cos(angle)),
                CM_Vector4_MultiplyScalarF64(perpendicular, sin(angle))
            )
        );
    }

    CM_Float64 angle = acos(dot);
    CM_Float64 sinAngle = sin(angle);

    CM_Float64 weightA = sin((1.0 - t) * angle) / sinAngle;
    CM_Float64 weightB = sin(t * angle) / sinAngle;

    return CM_Vector4_NormalizeF64(
        CM_Vector4_AddF64(
            CM_Vector4_MultiplyScalarF64(na, weightA),
            CM_Vector4_MultiplyScalarF64(nb, weightB)
        )
    );
}


/* Vector4 F32 Reflect */

CM_Vector4F32 CM_Vector4_ReflectF32(
    CM_Vector4F32 value,
    CM_Vector4F32 normal
)
{
    if (!isfinite(normal.x) || !isfinite(normal.y) ||
        !isfinite(normal.z) || !isfinite(normal.w))
        return (CM_Vector4F32){NAN, NAN, NAN, NAN};

    CM_Float32 normalLengthSquared =
        CM_Vector4_LengthSquaredF32(normal);

    if (normalLengthSquared == 0.0f ||
        !isfinite(normalLengthSquared) ||
        fabsf(normalLengthSquared - 1.0f) > 0.0001f)
        return (CM_Vector4F32){NAN, NAN, NAN, NAN};

    CM_Float32 dot = CM_Vector4_DotF32(value, normal);

    return CM_Vector4_SubtractF32(
        value,
        CM_Vector4_MultiplyScalarF32(normal, 2.0f * dot)
    );
}

/* Vector4 F32 Project */

CM_Vector4F32 CM_Vector4_ProjectF32(
    CM_Vector4F32 value,
    CM_Vector4F32 onto
)
{
    CM_Float32 lengthSquared =
        CM_Vector4_LengthSquaredF32(onto);

    if (lengthSquared == 0.0f)
        return CM_Vector4_ZeroF32();

    if (!isfinite(lengthSquared))
        return (CM_Vector4F32){NAN, NAN, NAN, NAN};

    CM_Float32 dot = CM_Vector4_DotF32(value, onto);

    return CM_Vector4_MultiplyScalarF32(
        onto,
        dot / lengthSquared
    );
}

/* Vector4 F64 Reflect */

CM_Vector4F64 CM_Vector4_ReflectF64(
    CM_Vector4F64 value,
    CM_Vector4F64 normal
)
{
    if (!isfinite(normal.x) || !isfinite(normal.y) ||
        !isfinite(normal.z) || !isfinite(normal.w))
        return (CM_Vector4F64){NAN, NAN, NAN, NAN};

    CM_Float64 normalLengthSquared =
        CM_Vector4_LengthSquaredF64(normal);

    if (normalLengthSquared == 0.0 ||
        !isfinite(normalLengthSquared) ||
        fabs(normalLengthSquared - 1.0) > 1e-12)
        return (CM_Vector4F64){NAN, NAN, NAN, NAN};

    CM_Float64 dot = CM_Vector4_DotF64(value, normal);

    return CM_Vector4_SubtractF64(
        value,
        CM_Vector4_MultiplyScalarF64(normal, 2.0 * dot)
    );
}

/* Vector4 F64 Project */

CM_Vector4F64 CM_Vector4_ProjectF64(
    CM_Vector4F64 value,
    CM_Vector4F64 onto
)
{
    CM_Float64 lengthSquared =
        CM_Vector4_LengthSquaredF64(onto);

    if (lengthSquared == 0.0)
        return CM_Vector4_ZeroF64();

    if (!isfinite(lengthSquared))
        return (CM_Vector4F64){NAN, NAN, NAN, NAN};

    CM_Float64 dot = CM_Vector4_DotF64(value, onto);

    return CM_Vector4_MultiplyScalarF64(
        onto,
        dot / lengthSquared
    );
}

/* Vector4 F32 Utilities */

CM_Vector4F32 CM_Vector4_MinF32(
    CM_Vector4F32 a,
    CM_Vector4F32 b
)
{
    return (CM_Vector4F32){
        isnan(a.x) || isnan(b.x) ? NAN : fminf(a.x, b.x),
        isnan(a.y) || isnan(b.y) ? NAN : fminf(a.y, b.y),
        isnan(a.z) || isnan(b.z) ? NAN : fminf(a.z, b.z),
        isnan(a.w) || isnan(b.w) ? NAN : fminf(a.w, b.w)
    };
}

CM_Vector4F32 CM_Vector4_MaxF32(
    CM_Vector4F32 a,
    CM_Vector4F32 b
)
{
    return (CM_Vector4F32){
        isnan(a.x) || isnan(b.x) ? NAN : fmaxf(a.x, b.x),
        isnan(a.y) || isnan(b.y) ? NAN : fmaxf(a.y, b.y),
        isnan(a.z) || isnan(b.z) ? NAN : fmaxf(a.z, b.z),
        isnan(a.w) || isnan(b.w) ? NAN : fmaxf(a.w, b.w)
    };
}

CM_Vector4F32 CM_Vector4_ClampF32(
    CM_Vector4F32 value,
    CM_Vector4F32 min,
    CM_Vector4F32 max
)
{
    return (CM_Vector4F32){
        isnan(value.x) || isnan(min.x) || isnan(max.x) ||
        min.x > max.x ? NAN : fminf(fmaxf(value.x, min.x), max.x),

        isnan(value.y) || isnan(min.y) || isnan(max.y) ||
        min.y > max.y ? NAN : fminf(fmaxf(value.y, min.y), max.y),

        isnan(value.z) || isnan(min.z) || isnan(max.z) ||
        min.z > max.z ? NAN : fminf(fmaxf(value.z, min.z), max.z),

        isnan(value.w) || isnan(min.w) || isnan(max.w) ||
        min.w > max.w ? NAN : fminf(fmaxf(value.w, min.w), max.w)
    };
}

CM_Vector4F32 CM_Vector4_AbsF32(CM_Vector4F32 value)
{
    return (CM_Vector4F32){
        fabsf(value.x),
        fabsf(value.y),
        fabsf(value.z),
        fabsf(value.w)
    };
}

CM_Vector4F32 CM_Vector4_SignF32(CM_Vector4F32 value)
{
    return (CM_Vector4F32){
        isnan(value.x) ? NAN : (value.x > 0.0f) - (value.x < 0.0f),
        isnan(value.y) ? NAN : (value.y > 0.0f) - (value.y < 0.0f),
        isnan(value.z) ? NAN : (value.z > 0.0f) - (value.z < 0.0f),
        isnan(value.w) ? NAN : (value.w > 0.0f) - (value.w < 0.0f)
    };
}

/* Vector4 F64 Utilities */

CM_Vector4F64 CM_Vector4_MinF64(
    CM_Vector4F64 a,
    CM_Vector4F64 b
)
{
    return (CM_Vector4F64){
        isnan(a.x) || isnan(b.x) ? NAN : fmin(a.x, b.x),
        isnan(a.y) || isnan(b.y) ? NAN : fmin(a.y, b.y),
        isnan(a.z) || isnan(b.z) ? NAN : fmin(a.z, b.z),
        isnan(a.w) || isnan(b.w) ? NAN : fmin(a.w, b.w)
    };
}

CM_Vector4F64 CM_Vector4_MaxF64(
    CM_Vector4F64 a,
    CM_Vector4F64 b
)
{
    return (CM_Vector4F64){
        isnan(a.x) || isnan(b.x) ? NAN : fmax(a.x, b.x),
        isnan(a.y) || isnan(b.y) ? NAN : fmax(a.y, b.y),
        isnan(a.z) || isnan(b.z) ? NAN : fmax(a.z, b.z),
        isnan(a.w) || isnan(b.w) ? NAN : fmax(a.w, b.w)
    };
}

CM_Vector4F64 CM_Vector4_ClampF64(
    CM_Vector4F64 value,
    CM_Vector4F64 min,
    CM_Vector4F64 max
)
{
    return (CM_Vector4F64){
        isnan(value.x) || isnan(min.x) || isnan(max.x) ||
        min.x > max.x ? NAN : fmin(fmax(value.x, min.x), max.x),

        isnan(value.y) || isnan(min.y) || isnan(max.y) ||
        min.y > max.y ? NAN : fmin(fmax(value.y, min.y), max.y),

        isnan(value.z) || isnan(min.z) || isnan(max.z) ||
        min.z > max.z ? NAN : fmin(fmax(value.z, min.z), max.z),

        isnan(value.w) || isnan(min.w) || isnan(max.w) ||
        min.w > max.w ? NAN : fmin(fmax(value.w, min.w), max.w)
    };
}

CM_Vector4F64 CM_Vector4_AbsF64(CM_Vector4F64 value)
{
    return (CM_Vector4F64){
        fabs(value.x),
        fabs(value.y),
        fabs(value.z),
        fabs(value.w)
    };
}

CM_Vector4F64 CM_Vector4_SignF64(CM_Vector4F64 value)
{
    return (CM_Vector4F64){
        isnan(value.x) ? NAN : (value.x > 0.0) - (value.x < 0.0),
        isnan(value.y) ? NAN : (value.y > 0.0) - (value.y < 0.0),
        isnan(value.z) ? NAN : (value.z > 0.0) - (value.z < 0.0),
        isnan(value.w) ? NAN : (value.w > 0.0) - (value.w < 0.0)
    };
}


/* Vector4 F32 MoveTowards */

CM_Vector4F32 CM_Vector4_MoveTowardsF32(
    CM_Vector4F32 current,
    CM_Vector4F32 target,
    CM_Float32 maxDistance
)
{
    if (isnan(maxDistance) || maxDistance < 0.0f)
        return (CM_Vector4F32){NAN, NAN, NAN, NAN};

    if (maxDistance == 0.0f)
        return current;

    CM_Vector4F32 difference =
        CM_Vector4_SubtractF32(target, current);

    CM_Float32 distance = CM_Vector4_LengthF32(difference);

    if (distance <= maxDistance)
        return target;

    if (isinf(distance))
        return CM_Vector4_AddF32(
            current,
            CM_Vector4_MultiplyScalarF32(
                CM_Vector4_NormalizeF32(difference),
                maxDistance
            )
        );

    return CM_Vector4_AddF32(
        current,
        CM_Vector4_MultiplyScalarF32(
            difference,
            maxDistance / distance
        )
    );
}

/* Vector4 F32 ClampMagnitude */

CM_Vector4F32 CM_Vector4_ClampMagnitudeF32(
    CM_Vector4F32 value,
    CM_Float32 maxLength
)
{
    if (isnan(maxLength) || maxLength < 0.0f)
        return (CM_Vector4F32){NAN, NAN, NAN, NAN};

    if (maxLength == 0.0f)
        return CM_Vector4_ZeroF32();

    CM_Float32 length = CM_Vector4_LengthF32(value);

    if (isnan(length))
        return (CM_Vector4F32){NAN, NAN, NAN, NAN};

    if (length <= maxLength)
        return value;

    return CM_Vector4_MultiplyScalarF32(
        CM_Vector4_NormalizeF32(value),
        maxLength
    );
}

/* Vector4 F32 Direction */

CM_Vector4F32 CM_Vector4_DirectionF32(
    CM_Vector4F32 from,
    CM_Vector4F32 to
)
{
    return CM_Vector4_NormalizeF32(
        CM_Vector4_SubtractF32(to, from)
    );
}

/* Vector4 F64 MoveTowards */

CM_Vector4F64 CM_Vector4_MoveTowardsF64(
    CM_Vector4F64 current,
    CM_Vector4F64 target,
    CM_Float64 maxDistance
)
{
    if (isnan(maxDistance) || maxDistance < 0.0)
        return (CM_Vector4F64){NAN, NAN, NAN, NAN};

    if (maxDistance == 0.0)
        return current;

    CM_Vector4F64 difference =
        CM_Vector4_SubtractF64(target, current);

    CM_Float64 distance = CM_Vector4_LengthF64(difference);

    if (distance <= maxDistance)
        return target;

    if (isinf(distance))
        return CM_Vector4_AddF64(
            current,
            CM_Vector4_MultiplyScalarF64(
                CM_Vector4_NormalizeF64(difference),
                maxDistance
            )
        );

    return CM_Vector4_AddF64(
        current,
        CM_Vector4_MultiplyScalarF64(
            difference,
            maxDistance / distance
        )
    );
}

/* Vector4 F64 ClampMagnitude */

CM_Vector4F64 CM_Vector4_ClampMagnitudeF64(
    CM_Vector4F64 value,
    CM_Float64 maxLength
)
{
    if (isnan(maxLength) || maxLength < 0.0)
        return (CM_Vector4F64){NAN, NAN, NAN, NAN};

    if (maxLength == 0.0)
        return CM_Vector4_ZeroF64();

    CM_Float64 length = CM_Vector4_LengthF64(value);

    if (isnan(length))
        return (CM_Vector4F64){NAN, NAN, NAN, NAN};

    if (length <= maxLength)
        return value;

    return CM_Vector4_MultiplyScalarF64(
        CM_Vector4_NormalizeF64(value),
        maxLength
    );
}

/* Vector4 F64 Direction */

CM_Vector4F64 CM_Vector4_DirectionF64(
    CM_Vector4F64 from,
    CM_Vector4F64 to
)
{
    return CM_Vector4_NormalizeF64(
        CM_Vector4_SubtractF64(to, from)
    );
}


/* Vector4 F32 Angle Between */

CM_Float32 CM_Vector4_AngleBetweenF32(
    CM_Vector4F32 a,
    CM_Vector4F32 b
)
{
    if ((a.x == 0.0f && a.y == 0.0f &&
         a.z == 0.0f && a.w == 0.0f) ||
        (b.x == 0.0f && b.y == 0.0f &&
         b.z == 0.0f && b.w == 0.0f))
    {
        return NAN;
    }

    CM_Vector4F32 na = CM_Vector4_NormalizeF32(a);
    CM_Vector4F32 nb = CM_Vector4_NormalizeF32(b);

    if (isnan(na.x) || isnan(na.y) ||
        isnan(na.z) || isnan(na.w) ||
        isnan(nb.x) || isnan(nb.y) ||
        isnan(nb.z) || isnan(nb.w))
    {
        return NAN;
    }

    CM_Float32 dot = CM_Vector4_DotF32(na, nb);

    if (dot > 1.0f) dot = 1.0f;
    if (dot < -1.0f) dot = -1.0f;

    return acosf(dot);
}

/* Vector4 F64 Angle Between */

CM_Float64 CM_Vector4_AngleBetweenF64(
    CM_Vector4F64 a,
    CM_Vector4F64 b
)
{
    if ((a.x == 0.0 && a.y == 0.0 &&
         a.z == 0.0 && a.w == 0.0) ||
        (b.x == 0.0 && b.y == 0.0 &&
         b.z == 0.0 && b.w == 0.0))
    {
        return NAN;
    }

    CM_Vector4F64 na = CM_Vector4_NormalizeF64(a);
    CM_Vector4F64 nb = CM_Vector4_NormalizeF64(b);

    if (isnan(na.x) || isnan(na.y) ||
        isnan(na.z) || isnan(na.w) ||
        isnan(nb.x) || isnan(nb.y) ||
        isnan(nb.z) || isnan(nb.w))
    {
        return NAN;
    }

    CM_Float64 dot = CM_Vector4_DotF64(na, nb);

    if (dot > 1.0) dot = 1.0;
    if (dot < -1.0) dot = -1.0;

    return acos(dot);
}
