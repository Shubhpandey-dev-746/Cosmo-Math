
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

bool CM_Line2_ClosestPointF32(
    CM_Line2F32 line,
    CM_Point2F32 point,
    CM_Point2F32* result
)
{
    if (result == NULL)
        return false;

    if (!isfinite(line.origin.x) ||
        !isfinite(line.origin.y) ||
        !isfinite(line.direction.x) ||
        !isfinite(line.direction.y) ||
        !isfinite(point.x) ||
        !isfinite(point.y))
        return false;

    CM_Float64 dx = line.direction.x;
    CM_Float64 dy = line.direction.y;

    CM_Float64 scale = fmax(fabs(dx), fabs(dy));

    if (scale == 0.0)
        return false;

    dx /= scale;
    dy /= scale;

    CM_Float64 px =
        (CM_Float64)point.x - line.origin.x;

    CM_Float64 py =
        (CM_Float64)point.y - line.origin.y;

    CM_Float64 denominator =
        dx * dx + dy * dy;

    CM_Float64 t =
        ((px * dx + py * dy) / denominator) / scale;

    CM_Float64 x =
        (CM_Float64)line.origin.x +
        t * line.direction.x;

    CM_Float64 y =
        (CM_Float64)line.origin.y +
        t * line.direction.y;

    if (!isfinite(t) ||
        !isfinite(x) ||
        !isfinite(y))
        return false;

    if (fabs(x) > FLT_MAX ||
        fabs(y) > FLT_MAX)
        return false;

    CM_Point2F32 temp =
    {
        (CM_Float32)x,
        (CM_Float32)y
    };

    *result = temp;

    return true;
}

bool CM_Line2_ClosestPointF64(
    CM_Line2F64 line,
    CM_Point2F64 point,
    CM_Point2F64* result
)
{
    if (result == NULL)
        return false;

    /* Validate inputs */

    if (!isfinite(line.origin.x) ||
        !isfinite(line.origin.y) ||
        !isfinite(line.direction.x) ||
        !isfinite(line.direction.y) ||
        !isfinite(point.x) ||
        !isfinite(point.y))
        return false;

    /* Scale direction to avoid overflow and underflow */

    CM_Float64 direction_scale = fmax(
        fabs(line.direction.x),
        fabs(line.direction.y)
    );

    if (direction_scale == 0.0)
        return false;

    CM_Float64 dx =
        line.direction.x / direction_scale;

    CM_Float64 dy =
        line.direction.y / direction_scale;

    CM_Float64 direction_length = hypot(dx, dy);

    CM_Float64 ux = dx / direction_length;
    CM_Float64 uy = dy / direction_length;

    /* Scale coordinates before subtraction */

    CM_Float64 coordinate_scale = fmax(
        fmax(fabs(line.origin.x), fabs(line.origin.y)),
        fmax(fabs(point.x), fabs(point.y))
    );

    if (coordinate_scale == 0.0)
    {
        CM_Point2F64 temp = { 0.0, 0.0 };
        *result = temp;
        return true;
    }

    CM_Float64 ox =
        line.origin.x / coordinate_scale;

    CM_Float64 oy =
        line.origin.y / coordinate_scale;

    CM_Float64 px =
        point.x / coordinate_scale;

    CM_Float64 py =
        point.y / coordinate_scale;

    /* Calculate normalized displacement */

    CM_Float64 vx = px - ox;
    CM_Float64 vy = py - oy;

    /* Project displacement onto the line direction */

    CM_Float64 projection =
        vx * ux + vy * uy;

    /* Calculate normalized closest point */

    CM_Float64 x =
        ox + projection * ux;

    CM_Float64 y =
        oy + projection * uy;

    /* Restore original coordinate scale */

    x *= coordinate_scale;
    y *= coordinate_scale;

    if (!isfinite(x) || !isfinite(y))
        return false;

    CM_Point2F64 temp = { x, y };

    *result = temp;

    return true;
}

bool CM_Line3_ClosestPointF32(
    CM_Line3F32 line,
    CM_Point3F32 point,
    CM_Point3F32* result
)
{
    if (result == NULL)
        return false;

    /* Validate inputs */

    if (!isfinite(line.origin.x) ||
        !isfinite(line.origin.y) ||
        !isfinite(line.origin.z) ||
        !isfinite(line.direction.x) ||
        !isfinite(line.direction.y) ||
        !isfinite(line.direction.z) ||
        !isfinite(point.x) ||
        !isfinite(point.y) ||
        !isfinite(point.z))
        return false;

    /* Scale direction */

    CM_Float64 scale = fmax(
        fabs((CM_Float64)line.direction.x),
        fmax(
            fabs((CM_Float64)line.direction.y),
            fabs((CM_Float64)line.direction.z)
        )
    );

    if (scale == 0.0)
        return false;

    CM_Float64 dx = line.direction.x / scale;
    CM_Float64 dy = line.direction.y / scale;
    CM_Float64 dz = line.direction.z / scale;

    /* Normalize direction */

    CM_Float64 length = hypot(dx, hypot(dy, dz));

    CM_Float64 ux = dx / length;
    CM_Float64 uy = dy / length;
    CM_Float64 uz = dz / length;

    /* Calculate displacement */

    CM_Float64 px =
        (CM_Float64)point.x - line.origin.x;

    CM_Float64 py =
        (CM_Float64)point.y - line.origin.y;

    CM_Float64 pz =
        (CM_Float64)point.z - line.origin.z;

    /* Project onto line */

    CM_Float64 projection =
        px * ux + py * uy + pz * uz;

    CM_Float64 x =
        line.origin.x + projection * ux;

    CM_Float64 y =
        line.origin.y + projection * uy;

    CM_Float64 z =
        line.origin.z + projection * uz;

    if (!isfinite(projection) ||
        !isfinite(x) ||
        !isfinite(y) ||
        !isfinite(z))
        return false;

    if (fabs(x) > FLT_MAX ||
        fabs(y) > FLT_MAX ||
        fabs(z) > FLT_MAX)
        return false;

    CM_Point3F32 temp =
    {
        (CM_Float32)x,
        (CM_Float32)y,
        (CM_Float32)z
    };

    *result = temp;

    return true;
}

bool CM_Line3_ClosestPointF64(
    CM_Line3F64 line,
    CM_Point3F64 point,
    CM_Point3F64* result
)
{
    if (result == NULL)
        return false;

    /* Validate inputs */

    if (!isfinite(line.origin.x) ||
        !isfinite(line.origin.y) ||
        !isfinite(line.origin.z) ||
        !isfinite(line.direction.x) ||
        !isfinite(line.direction.y) ||
        !isfinite(line.direction.z) ||
        !isfinite(point.x) ||
        !isfinite(point.y) ||
        !isfinite(point.z))
        return false;

    /* Scale direction */

    CM_Float64 direction_scale = fmax(
        fabs(line.direction.x),
        fmax(
            fabs(line.direction.y),
            fabs(line.direction.z)
        )
    );

    if (direction_scale == 0.0)
        return false;

    CM_Float64 dx = line.direction.x / direction_scale;
    CM_Float64 dy = line.direction.y / direction_scale;
    CM_Float64 dz = line.direction.z / direction_scale;

    /* Normalize direction */

    CM_Float64 direction_length =
        hypot(dx, hypot(dy, dz));

    CM_Float64 ux = dx / direction_length;
    CM_Float64 uy = dy / direction_length;
    CM_Float64 uz = dz / direction_length;

    /* Scale coordinates */

    CM_Float64 coordinate_scale = fmax(
        fmax(fabs(line.origin.x), fabs(line.origin.y)),
        fmax(
            fabs(line.origin.z),
            fmax(
                fabs(point.x),
                fmax(fabs(point.y), fabs(point.z))
            )
        )
    );

    if (coordinate_scale == 0.0)
    {
        CM_Point3F64 temp = { 0.0, 0.0, 0.0 };
        *result = temp;
        return true;
    }

    CM_Float64 ox = line.origin.x / coordinate_scale;
    CM_Float64 oy = line.origin.y / coordinate_scale;
    CM_Float64 oz = line.origin.z / coordinate_scale;

    CM_Float64 px = point.x / coordinate_scale;
    CM_Float64 py = point.y / coordinate_scale;
    CM_Float64 pz = point.z / coordinate_scale;

    /* Calculate normalized displacement */

    CM_Float64 vx = px - ox;
    CM_Float64 vy = py - oy;
    CM_Float64 vz = pz - oz;

    /* Project onto line direction */

    CM_Float64 projection =
        vx * ux + vy * uy + vz * uz;

    /* Calculate normalized closest point */

    CM_Float64 x = ox + projection * ux;
    CM_Float64 y = oy + projection * uy;
    CM_Float64 z = oz + projection * uz;

    /* Restore coordinate scale */

    x *= coordinate_scale;
    y *= coordinate_scale;
    z *= coordinate_scale;

    if (!isfinite(x) ||
        !isfinite(y) ||
        !isfinite(z))
        return false;

    CM_Point3F64 temp = { x, y, z };

    *result = temp;

    return true;
}

bool CM_Line2_DistanceToPointF32(
    CM_Line2F32 line,
    CM_Point2F32 point,
    CM_Float32* result
)
{
    if (result == NULL)
        return false;

    CM_Point2F32 closest_point;

    if (!CM_Line2_ClosestPointF32(
            line,
            point,
            &closest_point))
        return false;

    /* Calculate distance using double precision */

    CM_Float64 dx =
        (CM_Float64)point.x - closest_point.x;

    CM_Float64 dy =
        (CM_Float64)point.y - closest_point.y;

    CM_Float64 distance = hypot(dx, dy);

    if (!isfinite(distance) || distance > FLT_MAX)
        return false;

    CM_Float32 temp = (CM_Float32)distance;

    *result = temp;

    return true;
}

/* Line2 Distance To Point - F64 */

bool CM_Line2_DistanceToPointF64(
    CM_Line2F64 line,
    CM_Point2F64 point,
    CM_Float64* result
)
{
    if (result == NULL)
        return false;

    CM_Point2F64 closest_point;

    if (!CM_Line2_ClosestPointF64(
            line,
            point,
            &closest_point))
        return false;

    /* Calculate distance using hypot */

    CM_Float64 dx = point.x - closest_point.x;
    CM_Float64 dy = point.y - closest_point.y;

    CM_Float64 distance = hypot(dx, dy);

    if (!isfinite(distance))
        return false;

    CM_Float64 temp = distance;

    *result = temp;

    return true;
}

/* Line3 Distance To Point - F32 */

bool CM_Line3_DistanceToPointF32(
    CM_Line3F32 line,
    CM_Point3F32 point,
    CM_Float32* result
)
{
    if (result == NULL)
        return false;

    CM_Point3F32 closest_point;

    if (!CM_Line3_ClosestPointF32(
            line,
            point,
            &closest_point))
        return false;

    /* Calculate distance using double precision */

    CM_Float64 dx =
        (CM_Float64)point.x - closest_point.x;

    CM_Float64 dy =
        (CM_Float64)point.y - closest_point.y;

    CM_Float64 dz =
        (CM_Float64)point.z - closest_point.z;

    CM_Float64 distance = hypot(dx, hypot(dy, dz));

    if (!isfinite(distance) || distance > FLT_MAX)
        return false;

    CM_Float32 temp = (CM_Float32)distance;

    *result = temp;

    return true;
}

/* Line3 Distance To Point - F64 */

bool CM_Line3_DistanceToPointF64(
    CM_Line3F64 line,
    CM_Point3F64 point,
    CM_Float64* result
)
{
    if (result == NULL)
        return false;

    CM_Point3F64 closest_point;

    if (!CM_Line3_ClosestPointF64(
            line,
            point,
            &closest_point))
        return false;

    /* Calculate distance using hypot */

    CM_Float64 dx = point.x - closest_point.x;
    CM_Float64 dy = point.y - closest_point.y;
    CM_Float64 dz = point.z - closest_point.z;

    CM_Float64 distance = hypot(dx, hypot(dy, dz));

    if (!isfinite(distance))
        return false;

    CM_Float64 temp = distance;

    *result = temp;

    return true;
}
