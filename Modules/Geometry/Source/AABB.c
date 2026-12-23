#include <math.h>
#include <float.h>

#include "CosmoMath/Geometry/AABB.h"

/*
 * AABB Operations
 */

 /* Validation */

bool CM_AABB2_IsValidF32(CM_AABB2F32 box)
{
    return isfinite(box.min.x) &&
           isfinite(box.min.y) &&
           isfinite(box.max.x) &&
           isfinite(box.max.y) &&
           box.min.x <= box.max.x &&
           box.min.y <= box.max.y;
}

bool CM_AABB2_IsValidF64(CM_AABB2F64 box)
{
    return isfinite(box.min.x) &&
           isfinite(box.min.y) &&
           isfinite(box.max.x) &&
           isfinite(box.max.y) &&
           box.min.x <= box.max.x &&
           box.min.y <= box.max.y;
}

bool CM_AABB3_IsValidF32(CM_AABB3F32 box)
{
    return isfinite(box.min.x) &&
           isfinite(box.min.y) &&
           isfinite(box.min.z) &&
           isfinite(box.max.x) &&
           isfinite(box.max.y) &&
           isfinite(box.max.z) &&
           box.min.x <= box.max.x &&
           box.min.y <= box.max.y &&
           box.min.z <= box.max.z;
}

bool CM_AABB3_IsValidF64(CM_AABB3F64 box)
{
    return isfinite(box.min.x) &&
           isfinite(box.min.y) &&
           isfinite(box.min.z) &&
           isfinite(box.max.x) &&
           isfinite(box.max.y) &&
           isfinite(box.max.z) &&
           box.min.x <= box.max.x &&
           box.min.y <= box.max.y &&
           box.min.z <= box.max.z;
}

/* Size */

bool CM_AABB2_SizeF32(CM_AABB2F32 box, CM_Point2F32* result)
{
    if (result == NULL || !CM_AABB2_IsValidF32(box))
        return false;

    double width = (double)box.max.x - box.min.x;
    double height = (double)box.max.y - box.min.y;

    if (width > FLT_MAX || height > FLT_MAX)
        return false;

    CM_Point2F32 output = {
        (CM_Float32)width,
        (CM_Float32)height
    };

    *result = output;
    return true;
}

bool CM_AABB2_SizeF64(CM_AABB2F64 box, CM_Point2F64* result)
{
    if (result == NULL || !CM_AABB2_IsValidF64(box))
        return false;

    CM_Point2F64 output = {
        box.max.x - box.min.x,
        box.max.y - box.min.y
    };

    if (!isfinite(output.x) || !isfinite(output.y))
        return false;

    *result = output;
    return true;
}

bool CM_AABB3_SizeF32(CM_AABB3F32 box, CM_Point3F32* result)
{
    if (result == NULL || !CM_AABB3_IsValidF32(box))
        return false;

    double width = (double)box.max.x - box.min.x;
    double height = (double)box.max.y - box.min.y;
    double depth = (double)box.max.z - box.min.z;

    if (width > FLT_MAX ||
        height > FLT_MAX ||
        depth > FLT_MAX)
        return false;

    CM_Point3F32 output = {
        (CM_Float32)width,
        (CM_Float32)height,
        (CM_Float32)depth
    };

    *result = output;
    return true;
}

bool CM_AABB3_SizeF64(CM_AABB3F64 box, CM_Point3F64* result)
{
    if (result == NULL || !CM_AABB3_IsValidF64(box))
        return false;

    CM_Point3F64 output = {
        box.max.x - box.min.x,
        box.max.y - box.min.y,
        box.max.z - box.min.z
    };

    if (!isfinite(output.x) ||
        !isfinite(output.y) ||
        !isfinite(output.z))
        return false;

    *result = output;
    return true;
}

static CM_Float64 CM_AABB_MidpointF64(CM_Float64 a, CM_Float64 b)
{
    if (signbit(a) != signbit(b))
        return (a + b) * 0.5;

    return a + (b - a) * 0.5;
}

/* Center */

bool CM_AABB2_CenterF32(CM_AABB2F32 box, CM_Point2F32* result)
{
    if (result == NULL || !CM_AABB2_IsValidF32(box))
        return false;

    CM_Point2F32 output = {
        (CM_Float32)((double)box.min.x +
            ((double)box.max.x - box.min.x) * 0.5),
        (CM_Float32)((double)box.min.y +
            ((double)box.max.y - box.min.y) * 0.5)
    };

    *result = output;
    return true;
}

bool CM_AABB2_CenterF64(CM_AABB2F64 box, CM_Point2F64* result)
{
    if (result == NULL || !CM_AABB2_IsValidF64(box))
        return false;

    CM_Point2F64 output = {
        CM_AABB_MidpointF64(box.min.x, box.max.x),
        CM_AABB_MidpointF64(box.min.y, box.max.y)
    };

    *result = output;
    return true;
}

bool CM_AABB3_CenterF32(CM_AABB3F32 box, CM_Point3F32* result)
{
    if (result == NULL || !CM_AABB3_IsValidF32(box))
        return false;

    CM_Point3F32 output = {
        (CM_Float32)((double)box.min.x +
            ((double)box.max.x - box.min.x) * 0.5),
        (CM_Float32)((double)box.min.y +
            ((double)box.max.y - box.min.y) * 0.5),
        (CM_Float32)((double)box.min.z +
            ((double)box.max.z - box.min.z) * 0.5)
    };

    *result = output;
    return true;
}

bool CM_AABB3_CenterF64(CM_AABB3F64 box, CM_Point3F64* result)
{
    if (result == NULL || !CM_AABB3_IsValidF64(box))
        return false;

    CM_Point3F64 output = {
        CM_AABB_MidpointF64(box.min.x, box.max.x),
        CM_AABB_MidpointF64(box.min.y, box.max.y),
        CM_AABB_MidpointF64(box.min.z, box.max.z)
    };

    *result = output;
    return true;
}

/* Area */

bool CM_AABB2_AreaF32(CM_AABB2F32 box, CM_Float32* result)
{
    if (result == NULL || !CM_AABB2_IsValidF32(box))
        return false;

    double width = (double)box.max.x - box.min.x;
    double height = (double)box.max.y - box.min.y;
    double area = width * height;

    if (!isfinite(area) || area > FLT_MAX)
        return false;

    *result = (CM_Float32)area;
    return true;
}

bool CM_AABB2_AreaF64(CM_AABB2F64 box, CM_Float64* result)
{
    if (result == NULL || !CM_AABB2_IsValidF64(box))
        return false;

    double width = box.max.x - box.min.x;
    double height = box.max.y - box.min.y;
    double area = width * height;

    if (!isfinite(area))
        return false;

    *result = area;
    return true;
}

/* Volume */

bool CM_AABB3_VolumeF32(CM_AABB3F32 box, CM_Float32* result)
{
    if (result == NULL || !CM_AABB3_IsValidF32(box))
        return false;

    double width = (double)box.max.x - box.min.x;
    double height = (double)box.max.y - box.min.y;
    double depth = (double)box.max.z - box.min.z;
    double volume = width * height * depth;

    if (!isfinite(volume) || volume > FLT_MAX)
        return false;

    *result = (CM_Float32)volume;
    return true;
}

bool CM_AABB3_VolumeF64(CM_AABB3F64 box, CM_Float64* result)
{
    if (result == NULL || !CM_AABB3_IsValidF64(box))
        return false;

    double width = box.max.x - box.min.x;
    double height = box.max.y - box.min.y;
    double depth = box.max.z - box.min.z;
    double volume = width * height * depth;

    if (!isfinite(volume))
        return false;

    *result = volume;
    return true;
}

/* Contains Point */

bool CM_AABB2_ContainsPointF32(CM_AABB2F32 box, CM_Point2F32 point)
{
    if (!CM_AABB2_IsValidF32(box) ||
        !isfinite(point.x) || !isfinite(point.y))
        return false;

    return point.x >= box.min.x &&
           point.x <= box.max.x &&
           point.y >= box.min.y &&
           point.y <= box.max.y;
}

bool CM_AABB2_ContainsPointF64(CM_AABB2F64 box, CM_Point2F64 point)
{
    if (!CM_AABB2_IsValidF64(box) ||
        !isfinite(point.x) || !isfinite(point.y))
        return false;

    return point.x >= box.min.x &&
           point.x <= box.max.x &&
           point.y >= box.min.y &&
           point.y <= box.max.y;
}

bool CM_AABB3_ContainsPointF32(CM_AABB3F32 box, CM_Point3F32 point)
{
    if (!CM_AABB3_IsValidF32(box) ||
        !isfinite(point.x) ||
        !isfinite(point.y) ||
        !isfinite(point.z))
        return false;

    return point.x >= box.min.x &&
           point.x <= box.max.x &&
           point.y >= box.min.y &&
           point.y <= box.max.y &&
           point.z >= box.min.z &&
           point.z <= box.max.z;
}

bool CM_AABB3_ContainsPointF64(CM_AABB3F64 box, CM_Point3F64 point)
{
    if (!CM_AABB3_IsValidF64(box) ||
        !isfinite(point.x) ||
        !isfinite(point.y) ||
        !isfinite(point.z))
        return false;

    return point.x >= box.min.x &&
           point.x <= box.max.x &&
           point.y >= box.min.y &&
           point.y <= box.max.y &&
           point.z >= box.min.z &&
           point.z <= box.max.z;
}

/* Closest Point */

bool CM_AABB2_ClosestPointF32(
    CM_AABB2F32 box,
    CM_Point2F32 point,
    CM_Point2F32* result)
{
    if (result == NULL ||
        !CM_AABB2_IsValidF32(box) ||
        !isfinite(point.x) || !isfinite(point.y))
        return false;

    CM_Point2F32 output = {
        fmaxf(box.min.x, fminf(point.x, box.max.x)),
        fmaxf(box.min.y, fminf(point.y, box.max.y))
    };

    *result = output;
    return true;
}

bool CM_AABB2_ClosestPointF64(
    CM_AABB2F64 box,
    CM_Point2F64 point,
    CM_Point2F64* result)
{
    if (result == NULL ||
        !CM_AABB2_IsValidF64(box) ||
        !isfinite(point.x) || !isfinite(point.y))
        return false;

    CM_Point2F64 output = {
        fmax(box.min.x, fmin(point.x, box.max.x)),
        fmax(box.min.y, fmin(point.y, box.max.y))
    };

    *result = output;
    return true;
}

bool CM_AABB3_ClosestPointF32(
    CM_AABB3F32 box,
    CM_Point3F32 point,
    CM_Point3F32* result)
{
    if (result == NULL ||
        !CM_AABB3_IsValidF32(box) ||
        !isfinite(point.x) ||
        !isfinite(point.y) ||
        !isfinite(point.z))
        return false;

    CM_Point3F32 output = {
        fmaxf(box.min.x, fminf(point.x, box.max.x)),
        fmaxf(box.min.y, fminf(point.y, box.max.y)),
        fmaxf(box.min.z, fminf(point.z, box.max.z))
    };

    *result = output;
    return true;
}

bool CM_AABB3_ClosestPointF64(
    CM_AABB3F64 box,
    CM_Point3F64 point,
    CM_Point3F64* result)
{
    if (result == NULL ||
        !CM_AABB3_IsValidF64(box) ||
        !isfinite(point.x) ||
        !isfinite(point.y) ||
        !isfinite(point.z))
        return false;

    CM_Point3F64 output = {
        fmax(box.min.x, fmin(point.x, box.max.x)),
        fmax(box.min.y, fmin(point.y, box.max.y)),
        fmax(box.min.z, fmin(point.z, box.max.z))
    };

    *result = output;
    return true;
}

/* Distance To Point */

bool CM_AABB2_DistanceToPointF32(
    CM_AABB2F32 box,
    CM_Point2F32 point,
    CM_Float32* result)
{
    if (result == NULL)
        return false;

    CM_Point2F32 closest;

    if (!CM_AABB2_ClosestPointF32(box, point, &closest))
        return false;

    double dx = (double)point.x - closest.x;
    double dy = (double)point.y - closest.y;
    double distance = hypot(dx, dy);

    if (!isfinite(distance) || distance > FLT_MAX)
        return false;

    *result = (CM_Float32)distance;
    return true;
}

bool CM_AABB2_DistanceToPointF64(
    CM_AABB2F64 box,
    CM_Point2F64 point,
    CM_Float64* result)
{
    if (result == NULL)
        return false;

    CM_Point2F64 closest;

    if (!CM_AABB2_ClosestPointF64(box, point, &closest))
        return false;

    double dx = point.x - closest.x;
    double dy = point.y - closest.y;
    double distance = hypot(dx, dy);

    if (!isfinite(distance))
        return false;

    *result = distance;
    return true;
}

bool CM_AABB3_DistanceToPointF32(
    CM_AABB3F32 box,
    CM_Point3F32 point,
    CM_Float32* result)
{
    if (result == NULL)
        return false;

    CM_Point3F32 closest;

    if (!CM_AABB3_ClosestPointF32(box, point, &closest))
        return false;

    double dx = (double)point.x - closest.x;
    double dy = (double)point.y - closest.y;
    double dz = (double)point.z - closest.z;

    double distance = hypot(hypot(dx, dy), dz);

    if (!isfinite(distance) || distance > FLT_MAX)
        return false;

    *result = (CM_Float32)distance;
    return true;
}

bool CM_AABB3_DistanceToPointF64(
    CM_AABB3F64 box,
    CM_Point3F64 point,
    CM_Float64* result)
{
    if (result == NULL)
        return false;

    CM_Point3F64 closest;

    if (!CM_AABB3_ClosestPointF64(box, point, &closest))
        return false;

    double dx = point.x - closest.x;
    double dy = point.y - closest.y;
    double dz = point.z - closest.z;

    double distance = hypot(hypot(dx, dy), dz);

    if (!isfinite(distance))
        return false;

    *result = distance;
    return true;
}

/* Contains AABB */

bool CM_AABB2_ContainsAABB_F32(CM_AABB2F32 a, CM_AABB2F32 b)
{
    if (!CM_AABB2_IsValidF32(a) || !CM_AABB2_IsValidF32(b))
        return false;

    return b.min.x >= a.min.x &&
           b.max.x <= a.max.x &&
           b.min.y >= a.min.y &&
           b.max.y <= a.max.y;
}

bool CM_AABB2_ContainsAABB_F64(CM_AABB2F64 a, CM_AABB2F64 b)
{
    if (!CM_AABB2_IsValidF64(a) || !CM_AABB2_IsValidF64(b))
        return false;

    return b.min.x >= a.min.x &&
           b.max.x <= a.max.x &&
           b.min.y >= a.min.y &&
           b.max.y <= a.max.y;
}

bool CM_AABB3_ContainsAABB_F32(CM_AABB3F32 a, CM_AABB3F32 b)
{
    if (!CM_AABB3_IsValidF32(a) || !CM_AABB3_IsValidF32(b))
        return false;

    return b.min.x >= a.min.x &&
           b.max.x <= a.max.x &&
           b.min.y >= a.min.y &&
           b.max.y <= a.max.y &&
           b.min.z >= a.min.z &&
           b.max.z <= a.max.z;
}

bool CM_AABB3_ContainsAABB_F64(CM_AABB3F64 a, CM_AABB3F64 b)
{
    if (!CM_AABB3_IsValidF64(a) || !CM_AABB3_IsValidF64(b))
        return false;

    return b.min.x >= a.min.x &&
           b.max.x <= a.max.x &&
           b.min.y >= a.min.y &&
           b.max.y <= a.max.y &&
           b.min.z >= a.min.z &&
           b.max.z <= a.max.z;
}

/* Intersects AABB */

bool CM_AABB2_IntersectsAABB_F32(CM_AABB2F32 a, CM_AABB2F32 b)
{
    if (!CM_AABB2_IsValidF32(a) || !CM_AABB2_IsValidF32(b))
        return false;

    return a.min.x <= b.max.x &&
           a.max.x >= b.min.x &&
           a.min.y <= b.max.y &&
           a.max.y >= b.min.y;
}

bool CM_AABB2_IntersectsAABB_F64(CM_AABB2F64 a, CM_AABB2F64 b)
{
    if (!CM_AABB2_IsValidF64(a) || !CM_AABB2_IsValidF64(b))
        return false;

    return a.min.x <= b.max.x &&
           a.max.x >= b.min.x &&
           a.min.y <= b.max.y &&
           a.max.y >= b.min.y;
}

bool CM_AABB3_IntersectsAABB_F32(CM_AABB3F32 a, CM_AABB3F32 b)
{
    if (!CM_AABB3_IsValidF32(a) || !CM_AABB3_IsValidF32(b))
        return false;

    return a.min.x <= b.max.x &&
           a.max.x >= b.min.x &&
           a.min.y <= b.max.y &&
           a.max.y >= b.min.y &&
           a.min.z <= b.max.z &&
           a.max.z >= b.min.z;
}

bool CM_AABB3_IntersectsAABB_F64(CM_AABB3F64 a, CM_AABB3F64 b)
{
    if (!CM_AABB3_IsValidF64(a) || !CM_AABB3_IsValidF64(b))
        return false;

    return a.min.x <= b.max.x &&
           a.max.x >= b.min.x &&
           a.min.y <= b.max.y &&
           a.max.y >= b.min.y &&
           a.min.z <= b.max.z &&
           a.max.z >= b.min.z;
}

/* Merge AABB */

bool CM_AABB2_MergeF32(
    CM_AABB2F32 a,
    CM_AABB2F32 b,
    CM_AABB2F32* result)
{
    if (result == NULL ||
        !CM_AABB2_IsValidF32(a) ||
        !CM_AABB2_IsValidF32(b))
        return false;

    CM_AABB2F32 output = {
        .min = {
            fminf(a.min.x, b.min.x),
            fminf(a.min.y, b.min.y)
        },
        .max = {
            fmaxf(a.max.x, b.max.x),
            fmaxf(a.max.y, b.max.y)
        }
    };

    *result = output;
    return true;
}

bool CM_AABB2_MergeF64(
    CM_AABB2F64 a,
    CM_AABB2F64 b,
    CM_AABB2F64* result)
{
    if (result == NULL ||
        !CM_AABB2_IsValidF64(a) ||
        !CM_AABB2_IsValidF64(b))
        return false;

    CM_AABB2F64 output = {
        .min = {
            fmin(a.min.x, b.min.x),
            fmin(a.min.y, b.min.y)
        },
        .max = {
            fmax(a.max.x, b.max.x),
            fmax(a.max.y, b.max.y)
        }
    };

    *result = output;
    return true;
}

bool CM_AABB3_MergeF32(
    CM_AABB3F32 a,
    CM_AABB3F32 b,
    CM_AABB3F32* result)
{
    if (result == NULL ||
        !CM_AABB3_IsValidF32(a) ||
        !CM_AABB3_IsValidF32(b))
        return false;

    CM_AABB3F32 output = {
        .min = {
            fminf(a.min.x, b.min.x),
            fminf(a.min.y, b.min.y),
            fminf(a.min.z, b.min.z)
        },
        .max = {
            fmaxf(a.max.x, b.max.x),
            fmaxf(a.max.y, b.max.y),
            fmaxf(a.max.z, b.max.z)
        }
    };

    *result = output;
    return true;
}

bool CM_AABB3_MergeF64(
    CM_AABB3F64 a,
    CM_AABB3F64 b,
    CM_AABB3F64* result)
{
    if (result == NULL ||
        !CM_AABB3_IsValidF64(a) ||
        !CM_AABB3_IsValidF64(b))
        return false;

    CM_AABB3F64 output = {
        .min = {
            fmin(a.min.x, b.min.x),
            fmin(a.min.y, b.min.y),
            fmin(a.min.z, b.min.z)
        },
        .max = {
            fmax(a.max.x, b.max.x),
            fmax(a.max.y, b.max.y),
            fmax(a.max.z, b.max.z)
        }
    };

    *result = output;
    return true;
}
