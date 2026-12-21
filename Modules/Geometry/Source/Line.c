#include <float.h>
#include <math.h>

#include "CosmoMath/Geometry/Line.h"

/* Line2 Point At Parameter - F32 */

bool CM_Line2_PointAtParameterF32(
    CM_Line2F32 line,
    CM_Float32 t,
    CM_Point2F32* result
)
{
    if (result == NULL)
        return false;

    if (!isfinite(line.origin.x) ||
        !isfinite(line.origin.y) ||
        !isfinite(line.direction.x) ||
        !isfinite(line.direction.y) ||
        !isfinite(t))
        return false;

    if (line.direction.x == 0.0f &&
        line.direction.y == 0.0f)
        return false;

    CM_Float64 x =
        (CM_Float64)line.origin.x +
        (CM_Float64)t * line.direction.x;

    CM_Float64 y =
        (CM_Float64)line.origin.y +
        (CM_Float64)t * line.direction.y;

    if (!isfinite(x) || !isfinite(y))
        return false;

    if (fabs(x) > FLT_MAX || fabs(y) > FLT_MAX)
        return false;

    CM_Point2F32 temp = {
        (CM_Float32)x,
        (CM_Float32)y
    };

    *result = temp;

    return true;
}

/* Line2 Point At Parameter - F64 */

bool CM_Line2_PointAtParameterF64(
    CM_Line2F64 line,
    CM_Float64 t,
    CM_Point2F64* result
)
{
    if (result == NULL)
        return false;

    if (!isfinite(line.origin.x) ||
        !isfinite(line.origin.y) ||
        !isfinite(line.direction.x) ||
        !isfinite(line.direction.y) ||
        !isfinite(t))
        return false;

    if (line.direction.x == 0.0 &&
        line.direction.y == 0.0)
        return false;

    CM_Float64 x =
        line.origin.x + t * line.direction.x;

    CM_Float64 y =
        line.origin.y + t * line.direction.y;

    if (!isfinite(x) || !isfinite(y))
        return false;

    CM_Point2F64 temp = { x, y };

    *result = temp;

    return true;
}

/* Line3 Point At Parameter - F32 */

bool CM_Line3_PointAtParameterF32(
    CM_Line3F32 line,
    CM_Float32 t,
    CM_Point3F32* result
)
{
    if (result == NULL)
        return false;

    if (!isfinite(line.origin.x) ||
        !isfinite(line.origin.y) ||
        !isfinite(line.origin.z) ||
        !isfinite(line.direction.x) ||
        !isfinite(line.direction.y) ||
        !isfinite(line.direction.z) ||
        !isfinite(t))
        return false;

    if (line.direction.x == 0.0f &&
        line.direction.y == 0.0f &&
        line.direction.z == 0.0f)
        return false;

    CM_Float64 x =
        (CM_Float64)line.origin.x +
        (CM_Float64)t * line.direction.x;

    CM_Float64 y =
        (CM_Float64)line.origin.y +
        (CM_Float64)t * line.direction.y;

    CM_Float64 z =
        (CM_Float64)line.origin.z +
        (CM_Float64)t * line.direction.z;

    if (!isfinite(x) ||
        !isfinite(y) ||
        !isfinite(z))
        return false;

    if (fabs(x) > FLT_MAX ||
        fabs(y) > FLT_MAX ||
        fabs(z) > FLT_MAX)
        return false;

    CM_Point3F32 temp = {
        (CM_Float32)x,
        (CM_Float32)y,
        (CM_Float32)z
    };

    *result = temp;

    return true;
}

/* Line3 Point At Parameter - F64 */

bool CM_Line3_PointAtParameterF64(
    CM_Line3F64 line,
    CM_Float64 t,
    CM_Point3F64* result
)
{
    if (result == NULL)
        return false;

    if (!isfinite(line.origin.x) ||
        !isfinite(line.origin.y) ||
        !isfinite(line.origin.z) ||
        !isfinite(line.direction.x) ||
        !isfinite(line.direction.y) ||
        !isfinite(line.direction.z) ||
        !isfinite(t))
        return false;

    if (line.direction.x == 0.0 &&
        line.direction.y == 0.0 &&
        line.direction.z == 0.0)
        return false;

    CM_Float64 x =
        line.origin.x + t * line.direction.x;

    CM_Float64 y =
        line.origin.y + t * line.direction.y;

    CM_Float64 z =
        line.origin.z + t * line.direction.z;

    if (!isfinite(x) ||
        !isfinite(y) ||
        !isfinite(z))
        return false;

    CM_Point3F64 temp = { x, y, z };

    *result = temp;

    return true;
}
