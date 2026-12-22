
#include <math.h>
#include <float.h>

#include "CosmoMath/Geometry/Ray.h"

bool CM_Ray2_PointAtParameterF32(
    CM_Ray2F32 ray,
    CM_Float32 t,
    CM_Point2F32* result
)
{
    if (result == NULL)
        return false;

    if (!isfinite(t) || t < 0.0f)
        return false;

    if (!isfinite(ray.origin.x) ||
        !isfinite(ray.origin.y) ||
        !isfinite(ray.direction.x) ||
        !isfinite(ray.direction.y))
        return false;

    if (ray.direction.x == 0.0f &&
        ray.direction.y == 0.0f)
        return false;

    /* Calculate using double precision */

    CM_Float64 x =
        (CM_Float64)ray.origin.x +
        (CM_Float64)t * ray.direction.x;

    CM_Float64 y =
        (CM_Float64)ray.origin.y +
        (CM_Float64)t * ray.direction.y;

    if (!isfinite(x) || !isfinite(y))
        return false;

    if (fabs(x) > FLT_MAX || fabs(y) > FLT_MAX)
        return false;

    CM_Point2F32 temp =
    {
        (CM_Float32)x,
        (CM_Float32)y
    };

    *result = temp;

    return true;
}

bool CM_Ray2_PointAtParameterF64(
    CM_Ray2F64 ray,
    CM_Float64 t,
    CM_Point2F64* result
)
{
    if (result == NULL)
        return false;

    if (!isfinite(t) || t < 0.0)
        return false;

    if (!isfinite(ray.origin.x) ||
        !isfinite(ray.origin.y) ||
        !isfinite(ray.direction.x) ||
        !isfinite(ray.direction.y))
        return false;

    if (ray.direction.x == 0.0 &&
        ray.direction.y == 0.0)
        return false;

    /* Calculate using double precision */

    CM_Float64 x =
        ray.origin.x + t * ray.direction.x;

    CM_Float64 y =
        ray.origin.y + t * ray.direction.y;

    if (!isfinite(x) || !isfinite(y))
        return false;

    CM_Point2F64 temp =
    {
        x,
        y
    };

    *result = temp;

    return true;
}

bool CM_Ray3_PointAtParameterF32(
    CM_Ray3F32 ray,
    CM_Float32 t,
    CM_Point3F32* result
)
{
    if (result == NULL)
        return false;

    if (!isfinite(t) || t < 0.0f)
        return false;

    if (!isfinite(ray.origin.x) ||
        !isfinite(ray.origin.y) ||
        !isfinite(ray.origin.z) ||
        !isfinite(ray.direction.x) ||
        !isfinite(ray.direction.y) ||
        !isfinite(ray.direction.z))
        return false;

    if (ray.direction.x == 0.0f &&
        ray.direction.y == 0.0f &&
        ray.direction.z == 0.0f)
        return false;

    /* Calculate using double precision */

    CM_Float64 x =
        (CM_Float64)ray.origin.x +
        (CM_Float64)t * ray.direction.x;

    CM_Float64 y =
        (CM_Float64)ray.origin.y +
        (CM_Float64)t * ray.direction.y;

    CM_Float64 z =
        (CM_Float64)ray.origin.z +
        (CM_Float64)t * ray.direction.z;

    if (!isfinite(x) ||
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

bool CM_Ray3_PointAtParameterF64(
    CM_Ray3F64 ray,
    CM_Float64 t,
    CM_Point3F64* result
)
{
    if (result == NULL)
        return false;

    if (!isfinite(t) || t < 0.0)
        return false;

    if (!isfinite(ray.origin.x) ||
        !isfinite(ray.origin.y) ||
        !isfinite(ray.origin.z) ||
        !isfinite(ray.direction.x) ||
        !isfinite(ray.direction.y) ||
        !isfinite(ray.direction.z))
        return false;

    if (ray.direction.x == 0.0 &&
        ray.direction.y == 0.0 &&
        ray.direction.z == 0.0)
        return false;

    CM_Float64 x =
        ray.origin.x + t * ray.direction.x;

    CM_Float64 y =
        ray.origin.y + t * ray.direction.y;

    CM_Float64 z =
        ray.origin.z + t * ray.direction.z;

    if (!isfinite(x) ||
        !isfinite(y) ||
        !isfinite(z))
        return false;

    CM_Point3F64 temp =
    {
        x,
        y,
        z
    };

    *result = temp;

    return true;
}

bool CM_Ray2_ClosestPointF32(
    CM_Ray2F32 ray,
    CM_Point2F32 point,
    CM_Point2F32* result
)
{
    if (result == NULL)
        return false;

    if (!isfinite(ray.origin.x) ||
        !isfinite(ray.origin.y) ||
        !isfinite(ray.direction.x) ||
        !isfinite(ray.direction.y) ||
        !isfinite(point.x) ||
        !isfinite(point.y))
        return false;

    if (ray.direction.x == 0.0f &&
        ray.direction.y == 0.0f)
        return false;

    /* Calculate using double precision */

    CM_Float64 dx =
        (CM_Float64)point.x - ray.origin.x;

    CM_Float64 dy =
        (CM_Float64)point.y - ray.origin.y;

    CM_Float64 dir_x = ray.direction.x;
    CM_Float64 dir_y = ray.direction.y;

    CM_Float64 denominator =
        dir_x * dir_x + dir_y * dir_y;

    CM_Float64 t =
        (dx * dir_x + dy * dir_y) / denominator;

    if (!isfinite(t))
        return false;

    if (t < 0.0)
        t = 0.0;

    CM_Float64 x =
        ray.origin.x + t * dir_x;

    CM_Float64 y =
        ray.origin.y + t * dir_y;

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

bool CM_Ray2_ClosestPointF64(
    CM_Ray2F64 ray,
    CM_Point2F64 point,
    CM_Point2F64* result
)
{
    if (result == NULL)
        return false;

    if (!isfinite(ray.origin.x) ||
        !isfinite(ray.origin.y) ||
        !isfinite(ray.direction.x) ||
        !isfinite(ray.direction.y) ||
        !isfinite(point.x) ||
        !isfinite(point.y))
        return false;

    if (ray.direction.x == 0.0 &&
        ray.direction.y == 0.0)
        return false;

    /* Scale direction to avoid overflow */

    CM_Float64 scale = fmax(
        fabs(ray.direction.x),
        fabs(ray.direction.y)
    );

    CM_Float64 dir_x = ray.direction.x / scale;
    CM_Float64 dir_y = ray.direction.y / scale;

    CM_Float64 dx = point.x - ray.origin.x;
    CM_Float64 dy = point.y - ray.origin.y;

    CM_Float64 denominator =
        dir_x * dir_x + dir_y * dir_y;

    CM_Float64 t =
        (dx * dir_x + dy * dir_y) / denominator;

    if (!isfinite(t))
        return false;

    if (t < 0.0)
        t = 0.0;

    CM_Float64 distance = t;

    CM_Float64 x =
        ray.origin.x + distance * dir_x;

    CM_Float64 y =
        ray.origin.y + distance * dir_y;

    if (!isfinite(x) || !isfinite(y))
        return false;

    CM_Point2F64 temp = {
        x,
        y
    };

    *result = temp;

    return true;
}

bool CM_Ray3_ClosestPointF32(
    CM_Ray3F32 ray,
    CM_Point3F32 point,
    CM_Point3F32* result
)
{
    if (result == NULL)
        return false;

    if (!isfinite(ray.origin.x) ||
        !isfinite(ray.origin.y) ||
        !isfinite(ray.origin.z) ||
        !isfinite(ray.direction.x) ||
        !isfinite(ray.direction.y) ||
        !isfinite(ray.direction.z) ||
        !isfinite(point.x) ||
        !isfinite(point.y) ||
        !isfinite(point.z))
        return false;

    if (ray.direction.x == 0.0f &&
        ray.direction.y == 0.0f &&
        ray.direction.z == 0.0f)
        return false;

    /* Calculate using double precision */

    CM_Float64 dx =
        (CM_Float64)point.x - ray.origin.x;

    CM_Float64 dy =
        (CM_Float64)point.y - ray.origin.y;

    CM_Float64 dz =
        (CM_Float64)point.z - ray.origin.z;

    CM_Float64 dir_x = ray.direction.x;
    CM_Float64 dir_y = ray.direction.y;
    CM_Float64 dir_z = ray.direction.z;

    CM_Float64 denominator =
        dir_x * dir_x +
        dir_y * dir_y +
        dir_z * dir_z;

    CM_Float64 t =
        (dx * dir_x +
         dy * dir_y +
         dz * dir_z) / denominator;

    if (!isfinite(t))
        return false;

    if (t < 0.0)
        t = 0.0;

    CM_Float64 x = ray.origin.x + t * dir_x;
    CM_Float64 y = ray.origin.y + t * dir_y;
    CM_Float64 z = ray.origin.z + t * dir_z;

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

bool CM_Ray3_ClosestPointF64(
    CM_Ray3F64 ray,
    CM_Point3F64 point,
    CM_Point3F64* result
)
{
    if (result == NULL)
        return false;

    if (!isfinite(ray.origin.x) ||
        !isfinite(ray.origin.y) ||
        !isfinite(ray.origin.z) ||
        !isfinite(ray.direction.x) ||
        !isfinite(ray.direction.y) ||
        !isfinite(ray.direction.z) ||
        !isfinite(point.x) ||
        !isfinite(point.y) ||
        !isfinite(point.z))
        return false;

    if (ray.direction.x == 0.0 &&
        ray.direction.y == 0.0 &&
        ray.direction.z == 0.0)
        return false;

    /* Scale direction to avoid overflow */

    CM_Float64 scale = fmax(
        fmax(fabs(ray.direction.x), fabs(ray.direction.y)),
        fabs(ray.direction.z)
    );

    CM_Float64 dir_x = ray.direction.x / scale;
    CM_Float64 dir_y = ray.direction.y / scale;
    CM_Float64 dir_z = ray.direction.z / scale;

    CM_Float64 dx = point.x - ray.origin.x;
    CM_Float64 dy = point.y - ray.origin.y;
    CM_Float64 dz = point.z - ray.origin.z;

    CM_Float64 denominator =
        dir_x * dir_x +
        dir_y * dir_y +
        dir_z * dir_z;

    CM_Float64 t =
        (dx * dir_x +
         dy * dir_y +
         dz * dir_z) / denominator;

    if (!isfinite(t))
        return false;

    if (t < 0.0)
        t = 0.0;

    CM_Float64 x = ray.origin.x + t * dir_x;
    CM_Float64 y = ray.origin.y + t * dir_y;
    CM_Float64 z = ray.origin.z + t * dir_z;

    if (!isfinite(x) ||
        !isfinite(y) ||
        !isfinite(z))
        return false;

    CM_Point3F64 temp = {
        x,
        y,
        z
    };

    *result = temp;

    return true;
}

bool CM_Ray2_DistanceToPointF32(
    CM_Ray2F32 ray,
    CM_Point2F32 point,
    CM_Float32* result
)
{
    if (result == NULL)
        return false;

    CM_Point2F32 closest;

    if (!CM_Ray2_ClosestPointF32(ray, point, &closest))
        return false;

    CM_Float64 dx =
        (CM_Float64)point.x - closest.x;

    CM_Float64 dy =
        (CM_Float64)point.y - closest.y;

    CM_Float64 distance = hypot(dx, dy);

    if (!isfinite(distance) || distance > FLT_MAX)
        return false;

    CM_Float32 temp = (CM_Float32)distance;

    *result = temp;

    return true;
}

bool CM_Ray2_DistanceToPointF64(
    CM_Ray2F64 ray,
    CM_Point2F64 point,
    CM_Float64* result
)
{
    if (result == NULL)
        return false;

    CM_Point2F64 closest;

    if (!CM_Ray2_ClosestPointF64(ray, point, &closest))
        return false;

    CM_Float64 dx = point.x - closest.x;
    CM_Float64 dy = point.y - closest.y;

    CM_Float64 distance = hypot(dx, dy);

    if (!isfinite(distance))
        return false;

    *result = distance;

    return true;
}

bool CM_Ray3_DistanceToPointF32(
    CM_Ray3F32 ray,
    CM_Point3F32 point,
    CM_Float32* result
)
{
    if (result == NULL)
        return false;

    CM_Point3F32 closest;

    if (!CM_Ray3_ClosestPointF32(ray, point, &closest))
        return false;

    CM_Float64 dx =
        (CM_Float64)point.x - closest.x;

    CM_Float64 dy =
        (CM_Float64)point.y - closest.y;

    CM_Float64 dz =
        (CM_Float64)point.z - closest.z;

    CM_Float64 distance = hypot(hypot(dx, dy), dz);

    if (!isfinite(distance) || distance > FLT_MAX)
        return false;

    CM_Float32 temp = (CM_Float32)distance;

    *result = temp;

    return true;
}

bool CM_Ray3_DistanceToPointF64(
    CM_Ray3F64 ray,
    CM_Point3F64 point,
    CM_Float64* result
)
{
    if (result == NULL)
        return false;

    CM_Point3F64 closest;

    if (!CM_Ray3_ClosestPointF64(ray, point, &closest))
        return false;

    CM_Float64 dx = point.x - closest.x;
    CM_Float64 dy = point.y - closest.y;
    CM_Float64 dz = point.z - closest.z;

    CM_Float64 distance = hypot(hypot(dx, dy), dz);

    if (!isfinite(distance))
        return false;

    *result = distance;

    return true;
}

