
#include "CosmoMath/Geometry/Point.h"

/* Internal Midpoint Helpers */

static CM_Float32 CM_Point_MidpointScalarF32(
    CM_Float32 a,
    CM_Float32 b
)
{
    if ((a < 0.0f && b > 0.0f) ||
        (a > 0.0f && b < 0.0f))
    {
        return (a + b) * 0.5f;
    }

    return a + (b - a) * 0.5f;
}

static CM_Float64 CM_Point_MidpointScalarF64(
    CM_Float64 a,
    CM_Float64 b
)
{
    if ((a < 0.0 && b > 0.0) ||
        (a > 0.0 && b < 0.0))
    {
        return (a + b) * 0.5;
    }

    return a + (b - a) * 0.5;
}

/* Point2 Midpoint */

CM_Point2F32 CM_Point2_MidpointF32(
    CM_Point2F32 a,
    CM_Point2F32 b
)
{
    CM_Point2F32 result;

    result.x = CM_Point_MidpointScalarF32(a.x, b.x);
    result.y = CM_Point_MidpointScalarF32(a.y, b.y);

    return result;
}

CM_Point2F64 CM_Point2_MidpointF64(
    CM_Point2F64 a,
    CM_Point2F64 b
)
{
    CM_Point2F64 result;

    result.x = CM_Point_MidpointScalarF64(a.x, b.x);
    result.y = CM_Point_MidpointScalarF64(a.y, b.y);

    return result;
}

/* Point3 Midpoint */

CM_Point3F32 CM_Point3_MidpointF32(
    CM_Point3F32 a,
    CM_Point3F32 b
)
{
    CM_Point3F32 result;

    result.x = CM_Point_MidpointScalarF32(a.x, b.x);
    result.y = CM_Point_MidpointScalarF32(a.y, b.y);
    result.z = CM_Point_MidpointScalarF32(a.z, b.z);

    return result;
}

CM_Point3F64 CM_Point3_MidpointF64(
    CM_Point3F64 a,
    CM_Point3F64 b
)
{
    CM_Point3F64 result;

    result.x = CM_Point_MidpointScalarF64(a.x, b.x);
    result.y = CM_Point_MidpointScalarF64(a.y, b.y);
    result.z = CM_Point_MidpointScalarF64(a.z, b.z);

    return result;
}
