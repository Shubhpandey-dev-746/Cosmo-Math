
#include "CosmoMath/Geometry/OBB.h"

#include <math.h>
#include <float.h>

/* Internal Validation Helpers */

static bool CM_OBB_IsFinite2F32(CM_Float32 x, CM_Float32 y)
{
    return isfinite(x) && isfinite(y);
}

static bool CM_OBB_IsFinite2F64(CM_Float64 x, CM_Float64 y)
{
    return isfinite(x) && isfinite(y);
}

static bool CM_OBB_IsFinite3F32(CM_Float32 x, CM_Float32 y, CM_Float32 z)
{
    return isfinite(x) && isfinite(y) && isfinite(z);
}

static bool CM_OBB_IsFinite3F64(CM_Float64 x, CM_Float64 y, CM_Float64 z)
{
    return isfinite(x) && isfinite(y) && isfinite(z);
}

/* 2D OBB Validation */

bool CM_OBB2_IsValidF32(CM_OBB2F32 box)
{
    return
        CM_OBB_IsFinite2F32(box.center.x, box.center.y) &&
        CM_OBB_IsFinite2F32(box.half_extents.x, box.half_extents.y) &&
        box.half_extents.x >= 0.0f &&
        box.half_extents.y >= 0.0f &&
        isfinite(box.rotation);
}

bool CM_OBB2_IsValidF64(CM_OBB2F64 box)
{
    return
        CM_OBB_IsFinite2F64(box.center.x, box.center.y) &&
        CM_OBB_IsFinite2F64(box.half_extents.x, box.half_extents.y) &&
        box.half_extents.x >= 0.0 &&
        box.half_extents.y >= 0.0 &&
        isfinite(box.rotation);
}

/* 3D OBB Validation */

bool CM_OBB3_IsValidF32(CM_OBB3F32 box)
{
    if (!CM_OBB_IsFinite3F32(
            box.center.x,
            box.center.y,
            box.center.z))
        return false;

    if (!CM_OBB_IsFinite3F32(
            box.half_extents.x,
            box.half_extents.y,
            box.half_extents.z))
        return false;

    if (box.half_extents.x < 0.0f ||
        box.half_extents.y < 0.0f ||
        box.half_extents.z < 0.0f)
        return false;

    if (!CM_OBB_IsFinite3F32(
            box.orientation.x,
            box.orientation.y,
            box.orientation.z) ||
        !isfinite(box.orientation.w))
        return false;

    return
        box.orientation.x != 0.0f ||
        box.orientation.y != 0.0f ||
        box.orientation.z != 0.0f ||
        box.orientation.w != 0.0f;
}

bool CM_OBB3_IsValidF64(CM_OBB3F64 box)
{
    if (!CM_OBB_IsFinite3F64(
            box.center.x,
            box.center.y,
            box.center.z))
        return false;

    if (!CM_OBB_IsFinite3F64(
            box.half_extents.x,
            box.half_extents.y,
            box.half_extents.z))
        return false;

    if (box.half_extents.x < 0.0 ||
        box.half_extents.y < 0.0 ||
        box.half_extents.z < 0.0)
        return false;

    if (!CM_OBB_IsFinite3F64(
            box.orientation.x,
            box.orientation.y,
            box.orientation.z) ||
        !isfinite(box.orientation.w))
        return false;

    return
        box.orientation.x != 0.0 ||
        box.orientation.y != 0.0 ||
        box.orientation.z != 0.0 ||
        box.orientation.w != 0.0;
}


/* 2D OBB Internal Helpers */

typedef struct
{
    double x;
    double y;
} CM_OBB_Vector2D;

static bool CM_OBB2F32_ToLocal(
    CM_OBB2F32 box,
    CM_Point2F32 point,
    CM_OBB_Vector2D* result)
{
    if (result == NULL ||
        !CM_OBB2_IsValidF32(box) ||
        !CM_OBB_IsFinite2F32(point.x, point.y))
        return false;

    double dx = (double)point.x - box.center.x;
    double dy = (double)point.y - box.center.y;

    double c = cos((double)box.rotation);
    double s = sin((double)box.rotation);

    CM_OBB_Vector2D output = {
        dx * c + dy * s,
        -dx * s + dy * c
    };

    if (!isfinite(output.x) || !isfinite(output.y))
        return false;

    *result = output;
    return true;
}

static bool CM_OBB2F32_ToWorld(
    CM_OBB2F32 box,
    CM_OBB_Vector2D local,
    CM_Point2F32* result)
{
    if (result == NULL ||
        !CM_OBB2_IsValidF32(box) ||
        !isfinite(local.x) ||
        !isfinite(local.y))
        return false;

    double c = cos((double)box.rotation);
    double s = sin((double)box.rotation);

    double x =
        local.x * c -
        local.y * s +
        box.center.x;

    double y =
        local.x * s +
        local.y * c +
        box.center.y;

    if (!isfinite(x) || !isfinite(y) ||
        fabs(x) > FLT_MAX || fabs(y) > FLT_MAX)
        return false;

    CM_Point2F32 output = {
        (float)x,
        (float)y
    };

    *result = output;
    return true;
}

static bool CM_OBB2F64_ToLocal(
    CM_OBB2F64 box,
    CM_Point2F64 point,
    CM_Point2F64* result)
{
    if (result == NULL ||
        !CM_OBB2_IsValidF64(box) ||
        !CM_OBB_IsFinite2F64(point.x, point.y))
        return false;

    double dx = point.x - box.center.x;
    double dy = point.y - box.center.y;

    if (!isfinite(dx) || !isfinite(dy))
    {
        double scale = fmax(
            fmax(fabs(point.x), fabs(box.center.x)),
            fmax(fabs(point.y), fabs(box.center.y)));

        if (!isfinite(scale) || scale == 0.0)
            return false;

        dx = (point.x / scale - box.center.x / scale) * scale;
        dy = (point.y / scale - box.center.y / scale) * scale;
    }

    double c = cos(box.rotation);
    double s = sin(box.rotation);

    double x = dx * c + dy * s;
    double y = -dx * s + dy * c;

    if (!isfinite(x) || !isfinite(y))
        return false;

    CM_Point2F64 output = { x, y };

    *result = output;
    return true;
}

static bool CM_OBB2F64_ToWorld(
    CM_OBB2F64 box,
    CM_Point2F64 local,
    CM_Point2F64* result)
{
    if (result == NULL ||
        !CM_OBB2_IsValidF64(box) ||
        !CM_OBB_IsFinite2F64(local.x, local.y))
        return false;

    double c = cos(box.rotation);
    double s = sin(box.rotation);

    double x = box.center.x + local.x * c - local.y * s;
    double y = box.center.y + local.x * s + local.y * c;

    if (!isfinite(x) || !isfinite(y))
        return false;

    CM_Point2F64 output = { x, y };

    *result = output;
    return true;
}

/* 2D Point Containment */

bool CM_OBB2_ContainsPointF32(
    CM_OBB2F32 box,
    CM_Point2F32 point)
{
    CM_OBB_Vector2D local;

    if (!CM_OBB2F32_ToLocal(box, point, &local))
        return false;

    return
        fabs(local.x) <= (double)box.half_extents.x &&
        fabs(local.y) <= (double)box.half_extents.y;
}

bool CM_OBB2_ContainsPointF64(
    CM_OBB2F64 box,
    CM_Point2F64 point)
{
    CM_Point2F64 local;

    if (!CM_OBB2F64_ToLocal(box, point, &local))
        return false;

    return
        fabs(local.x) <= box.half_extents.x &&
        fabs(local.y) <= box.half_extents.y;
}

/* 2D Closest Point */

bool CM_OBB2_ClosestPointF32(
    CM_OBB2F32 box,
    CM_Point2F32 point,
    CM_Point2F32* result)
{
    if (result == NULL)
        return false;

    CM_OBB_Vector2D local;

    if (!CM_OBB2F32_ToLocal(box, point, &local))
        return false;

    local.x = fmax(
        -(double)box.half_extents.x,
        fmin(local.x, (double)box.half_extents.x));

    local.y = fmax(
        -(double)box.half_extents.y,
        fmin(local.y, (double)box.half_extents.y));

    CM_Point2F32 world;

    if (!CM_OBB2F32_ToWorld(box, local, &world))
        return false;

    *result = world;
    return true;
}

bool CM_OBB2_ClosestPointF64(
    CM_OBB2F64 box,
    CM_Point2F64 point,
    CM_Point2F64* result)
{
    if (result == NULL)
        return false;

    CM_Point2F64 local;

    if (!CM_OBB2F64_ToLocal(box, point, &local))
        return false;

    local.x = fmax(
        -box.half_extents.x,
        fmin(local.x, box.half_extents.x));

    local.y = fmax(
        -box.half_extents.y,
        fmin(local.y, box.half_extents.y));

    CM_Point2F64 world;

    if (!CM_OBB2F64_ToWorld(box, local, &world))
        return false;

    *result = world;
    return true;
}

/* 2D Distance To Point */

bool CM_OBB2_DistanceToPointF32(
    CM_OBB2F32 box,
    CM_Point2F32 point,
    CM_Float32* result)
{
    if (result == NULL)
        return false;

    CM_OBB_Vector2D local;

    if (!CM_OBB2F32_ToLocal(box, point, &local))
        return false;

    double dx = local.x -
        fmax(-(double)box.half_extents.x,
        fmin(local.x, (double)box.half_extents.x));

    double dy = local.y -
        fmax(-(double)box.half_extents.y,
        fmin(local.y, (double)box.half_extents.y));

    double distance = hypot(dx, dy);

    if (!isfinite(distance) || distance > FLT_MAX)
        return false;

    *result = (CM_Float32)distance;
    return true;
}

bool CM_OBB2_DistanceToPointF64(
    CM_OBB2F64 box,
    CM_Point2F64 point,
    CM_Float64* result)
{
    if (result == NULL)
        return false;

    CM_Point2F64 local;

    if (!CM_OBB2F64_ToLocal(box, point, &local))
        return false;

    double dx = local.x -
        fmax(-box.half_extents.x,
        fmin(local.x, box.half_extents.x));

    double dy = local.y -
        fmax(-box.half_extents.y,
        fmin(local.y, box.half_extents.y));

    double distance = hypot(dx, dy);

    if (!isfinite(distance))
        return false;

    *result = distance;
    return true;
}

typedef struct
{
    double x;
    double y;
    double z;
} CM_OBB_Vector3D;

static bool CM_OBB3_RotateScaled(
    CM_QuaternionF64 q,
    CM_OBB_Vector3D v,
    bool inverse,
    CM_OBB_Vector3D* result)
{
    if (result == NULL ||
        !isfinite(v.x) ||
        !isfinite(v.y) ||
        !isfinite(v.z))
        return false;

    double qScale = fmax(
        fmax(fabs(q.x), fabs(q.y)),
        fmax(fabs(q.z), fabs(q.w)));

    if (!isfinite(qScale) || qScale == 0.0)
        return false;

    double x = q.x / qScale;
    double y = q.y / qScale;
    double z = q.z / qScale;
    double w = q.w / qScale;

    double qLength = sqrt(
        x*x + y*y + z*z + w*w);

    if (!isfinite(qLength) || qLength == 0.0)
        return false;

    x /= qLength;
    y /= qLength;
    z /= qLength;
    w /= qLength;

    if (inverse)
    {
        x = -x;
        y = -y;
        z = -z;
    }

    double vScale = fmax(
        fabs(v.x),
        fmax(fabs(v.y), fabs(v.z)));

    if (vScale == 0.0)
    {
        *result = (CM_OBB_Vector3D){ 0.0, 0.0, 0.0 };
        return true;
    }

    double vx = v.x / vScale;
    double vy = v.y / vScale;
    double vz = v.z / vScale;

    double tx = 2.0 * (y * vz - z * vy);
    double ty = 2.0 * (z * vx - x * vz);
    double tz = 2.0 * (x * vy - y * vx);

    CM_OBB_Vector3D rotated = {
        vx + w * tx + (y * tz - z * ty),
        vy + w * ty + (z * tx - x * tz),
        vz + w * tz + (x * ty - y * tx)
    };

    rotated.x *= vScale;
    rotated.y *= vScale;
    rotated.z *= vScale;

    if (!isfinite(rotated.x) ||
        !isfinite(rotated.y) ||
        !isfinite(rotated.z))
        return false;

    *result = rotated;
    return true;
}

/* 3D Quaternion Rotation Helpers */

static bool CM_OBB3_RotateF32(
    CM_QuaternionF32 q,
    CM_Point3F32 v,
    bool inverse,
    CM_Point3F32* result)
{
    if (result == NULL)
        return false;

    CM_QuaternionF64 q64 = {
        q.x, q.y, q.z, q.w
    };

    CM_OBB_Vector3D input = {
        v.x, v.y, v.z
    };

    CM_OBB_Vector3D rotated;

    if (!CM_OBB3_RotateScaled(
            q64, input, inverse, &rotated))
        return false;

    if (fabs(rotated.x) > FLT_MAX ||
        fabs(rotated.y) > FLT_MAX ||
        fabs(rotated.z) > FLT_MAX)
        return false;

    CM_Point3F32 output = {
        (float)rotated.x,
        (float)rotated.y,
        (float)rotated.z
    };

    *result = output;
    return true;
}

static bool CM_OBB3_RotateF64(
    CM_QuaternionF64 q,
    CM_Point3F64 v,
    bool inverse,
    CM_Point3F64* result)
{
    if (result == NULL)
        return false;

    CM_OBB_Vector3D input = {
        v.x, v.y, v.z
    };

    CM_OBB_Vector3D rotated;

    if (!CM_OBB3_RotateScaled(
            q, input, inverse, &rotated))
        return false;

    CM_Point3F64 output = {
        rotated.x,
        rotated.y,
        rotated.z
    };

    *result = output;
    return true;
}

/* 3D Local / World Transform */


static bool CM_OBB3F32_ToLocal(
    CM_OBB3F32 box,
    CM_Point3F32 point,
    CM_OBB_Vector3D* result)
{
    if (result == NULL ||
        !CM_OBB3_IsValidF32(box) ||
        !CM_OBB_IsFinite3F32(point.x, point.y, point.z))
        return false;

    CM_OBB_Vector3D difference = {
        (double)point.x - box.center.x,
        (double)point.y - box.center.y,
        (double)point.z - box.center.z
    };

    CM_QuaternionF64 orientation = {
        box.orientation.x,
        box.orientation.y,
        box.orientation.z,
        box.orientation.w
    };

    CM_OBB_Vector3D local;

    if (!CM_OBB3_RotateScaled(
            orientation, difference, true, &local))
        return false;

    *result = local;
    return true;
}

static bool CM_OBB3F32_ToWorld(
    CM_OBB3F32 box,
    CM_OBB_Vector3D local,
    CM_Point3F32* result)
{
    if (result == NULL ||
        !CM_OBB3_IsValidF32(box) ||
        !isfinite(local.x) ||
        !isfinite(local.y) ||
        !isfinite(local.z))
        return false;

    CM_QuaternionF64 orientation = {
        box.orientation.x,
        box.orientation.y,
        box.orientation.z,
        box.orientation.w
    };

    CM_OBB_Vector3D rotated;

    if (!CM_OBB3_RotateScaled(
            orientation, local, false, &rotated))
        return false;

    double x = (double)box.center.x + rotated.x;
    double y = (double)box.center.y + rotated.y;
    double z = (double)box.center.z + rotated.z;

    if (!isfinite(x) || !isfinite(y) || !isfinite(z) ||
        fabs(x) > FLT_MAX ||
        fabs(y) > FLT_MAX ||
        fabs(z) > FLT_MAX)
        return false;

    CM_Point3F32 output = {
        (float)x, (float)y, (float)z
    };

    *result = output;
    return true;
}

static bool CM_OBB3F64_ToLocal(
    CM_OBB3F64 box,
    CM_Point3F64 point,
    CM_Point3F64* result)
{
    if (result == NULL ||
        !CM_OBB3_IsValidF64(box) ||
        !CM_OBB_IsFinite3F64(point.x, point.y, point.z))
        return false;

    CM_OBB_Vector3D difference = {
        point.x - box.center.x,
        point.y - box.center.y,
        point.z - box.center.z
    };

    /*
     * Opposite-sign extreme coordinates may overflow
     * during subtraction. Normalize before subtracting.
     */

    if (!isfinite(difference.x) ||
        !isfinite(difference.y) ||
        !isfinite(difference.z))
    {
        double scale = fmax(
            fmax(fabs(point.x), fabs(box.center.x)),
            fmax(
                fmax(fabs(point.y), fabs(box.center.y)),
                fmax(fabs(point.z), fabs(box.center.z))));

        if (!isfinite(scale) || scale == 0.0)
            return false;

        difference.x =
            (point.x / scale - box.center.x / scale) * scale;
        difference.y =
            (point.y / scale - box.center.y / scale) * scale;
        difference.z =
            (point.z / scale - box.center.z / scale) * scale;
    }

    CM_OBB_Vector3D local;

    if (!CM_OBB3_RotateScaled(
            box.orientation, difference, true, &local))
        return false;

    CM_Point3F64 output = {
        local.x, local.y, local.z
    };

    *result = output;
    return true;
}

static bool CM_OBB3F64_ToWorld(
    CM_OBB3F64 box,
    CM_Point3F64 local,
    CM_Point3F64* result)
{
    if (result == NULL ||
        !CM_OBB3_IsValidF64(box) ||
        !CM_OBB_IsFinite3F64(local.x, local.y, local.z))
        return false;

    CM_OBB_Vector3D input = {
        local.x, local.y, local.z
    };

    CM_OBB_Vector3D rotated;

    if (!CM_OBB3_RotateScaled(
            box.orientation, input, false, &rotated))
        return false;

    CM_Point3F64 output = {
        box.center.x + rotated.x,
        box.center.y + rotated.y,
        box.center.z + rotated.z
    };

    if (!CM_OBB_IsFinite3F64(
            output.x, output.y, output.z))
        return false;

    *result = output;
    return true;
}

/* 3D Point Containment */


bool CM_OBB3_ContainsPointF32(
    CM_OBB3F32 box,
    CM_Point3F32 point)
{
    CM_OBB_Vector3D local;

    if (!CM_OBB3F32_ToLocal(box, point, &local))
        return false;

    return
        fabs(local.x) <= box.half_extents.x &&
        fabs(local.y) <= box.half_extents.y &&
        fabs(local.z) <= box.half_extents.z;
}

bool CM_OBB3_ContainsPointF64(
    CM_OBB3F64 box,
    CM_Point3F64 point)
{
    CM_Point3F64 local;

    if (!CM_OBB3F64_ToLocal(box, point, &local))
        return false;

    return
        fabs(local.x) <= box.half_extents.x &&
        fabs(local.y) <= box.half_extents.y &&
        fabs(local.z) <= box.half_extents.z;
}

/* 3D Closest Point */


bool CM_OBB3_ClosestPointF32(
    CM_OBB3F32 box,
    CM_Point3F32 point,
    CM_Point3F32* result)
{
    if (result == NULL)
        return false;

    CM_OBB_Vector3D local;

    if (!CM_OBB3F32_ToLocal(box, point, &local))
        return false;

    local.x = fmax(
        -(double)box.half_extents.x,
        fmin(local.x, (double)box.half_extents.x));

    local.y = fmax(
        -(double)box.half_extents.y,
        fmin(local.y, (double)box.half_extents.y));

    local.z = fmax(
        -(double)box.half_extents.z,
        fmin(local.z, (double)box.half_extents.z));

    CM_Point3F32 world;

    if (!CM_OBB3F32_ToWorld(box, local, &world))
        return false;

    *result = world;
    return true;
}

bool CM_OBB3_ClosestPointF64(
    CM_OBB3F64 box,
    CM_Point3F64 point,
    CM_Point3F64* result)
{
    if (result == NULL)
        return false;

    CM_Point3F64 local;

    if (!CM_OBB3F64_ToLocal(box, point, &local))
        return false;

    local.x = fmax(-box.half_extents.x,
        fmin(local.x, box.half_extents.x));

    local.y = fmax(-box.half_extents.y,
        fmin(local.y, box.half_extents.y));

    local.z = fmax(-box.half_extents.z,
        fmin(local.z, box.half_extents.z));

    CM_Point3F64 world;

    if (!CM_OBB3F64_ToWorld(box, local, &world))
        return false;

    *result = world;
    return true;
}

/* 3D Distance To Point */

bool CM_OBB3_DistanceToPointF32(
    CM_OBB3F32 box,
    CM_Point3F32 point,
    CM_Float32* result)
{
    if (result == NULL)
        return false;

    CM_OBB_Vector3D local;

    if (!CM_OBB3F32_ToLocal(box, point, &local))
        return false;

    double dx = local.x -
        fmax(-(double)box.half_extents.x,
        fmin(local.x, (double)box.half_extents.x));

    double dy = local.y -
        fmax(-(double)box.half_extents.y,
        fmin(local.y, (double)box.half_extents.y));

    double dz = local.z -
        fmax(-(double)box.half_extents.z,
        fmin(local.z, (double)box.half_extents.z));

    double distance = hypot(hypot(dx, dy), dz);

    if (!isfinite(distance) || distance > FLT_MAX)
        return false;

    *result = (CM_Float32)distance;
    return true;
}

bool CM_OBB3_DistanceToPointF64(
    CM_OBB3F64 box,
    CM_Point3F64 point,
    CM_Float64* result)
{
    if (result == NULL)
        return false;

    CM_Point3F64 closest;

    if (!CM_OBB3_ClosestPointF64(box, point, &closest))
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

/* 2D OBB Containment */

bool CM_OBB2_ContainsOBB_F32(CM_OBB2F32 a, CM_OBB2F32 b)
{
    if (!CM_OBB2_IsValidF32(a) ||
        !CM_OBB2_IsValidF32(b))
        return false;

    double cosA = cos((double)a.rotation);
    double sinA = sin((double)a.rotation);

    double cosB = cos((double)b.rotation);
    double sinB = sin((double)b.rotation);

    double centerX = (double)b.center.x - a.center.x;
    double centerY = (double)b.center.y - a.center.y;

    const double sx[4] = {
        -(double)b.half_extents.x,
         (double)b.half_extents.x,
         (double)b.half_extents.x,
        -(double)b.half_extents.x
    };

    const double sy[4] = {
        -(double)b.half_extents.y,
        -(double)b.half_extents.y,
         (double)b.half_extents.y,
         (double)b.half_extents.y
    };

    for (int i = 0; i < 4; ++i)
    {
        double dx =
            centerX +
            sx[i] * cosB -
            sy[i] * sinB;

        double dy =
            centerY +
            sx[i] * sinB +
            sy[i] * cosB;

        double localX = dx * cosA + dy * sinA;
        double localY = -dx * sinA + dy * cosA;

        if (!isfinite(localX) || !isfinite(localY))
            return false;

        if (fabs(localX) > (double)a.half_extents.x ||
            fabs(localY) > (double)a.half_extents.y)
            return false;
    }

    return true;
}

bool CM_OBB2_ContainsOBB_F64(CM_OBB2F64 a, CM_OBB2F64 b)
{
    if (!CM_OBB2_IsValidF64(a) ||
        !CM_OBB2_IsValidF64(b))
        return false;

    double scale = fmax(
        fmax(fabs(a.center.x), fabs(a.center.y)),
        fmax(fabs(b.center.x), fabs(b.center.y)));

    scale = fmax(scale,
        fmax(a.half_extents.x, a.half_extents.y));

    scale = fmax(scale,
        fmax(b.half_extents.x, b.half_extents.y));

    if (scale == 0.0)
        return true;

    double ax = a.center.x / scale;
    double ay = a.center.y / scale;

    double bx = b.center.x / scale;
    double by = b.center.y / scale;

    double ahx = a.half_extents.x / scale;
    double ahy = a.half_extents.y / scale;

    double bhx = b.half_extents.x / scale;
    double bhy = b.half_extents.y / scale;

    double cosA = cos(a.rotation);
    double sinA = sin(a.rotation);

    double cosB = cos(b.rotation);
    double sinB = sin(b.rotation);

    double centerX = bx - ax;
    double centerY = by - ay;

    const double sx[4] = {
        -bhx, bhx, bhx, -bhx
    };

    const double sy[4] = {
        -bhy, -bhy, bhy, bhy
    };

    for (int i = 0; i < 4; ++i)
    {
        double offsetX =
            sx[i] * cosB - sy[i] * sinB;

        double offsetY =
            sx[i] * sinB + sy[i] * cosB;

        double dx = centerX + offsetX;
        double dy = centerY + offsetY;

        double localX =
            dx * cosA + dy * sinA;

        double localY =
            -dx * sinA + dy * cosA;

        if (!isfinite(localX) || !isfinite(localY))
            return false;

        if (fabs(localX) > ahx ||
            fabs(localY) > ahy)
            return false;
    }

    return true;
}

/* 2D OBB SAT Intersection */

static bool CM_OBB2_IntersectsSAT(
    double ax, double ay,
    double ahx, double ahy, double ar,
    double bx, double by,
    double bhx, double bhy, double br,
    double tolerance)
{
    double ac = cos(ar);
    double as = sin(ar);
    double bc = cos(br);
    double bs = sin(br);

    double dx = bx - ax;
    double dy = by - ay;

    /*
     * Handle subtraction overflow for extreme
     * finite coordinates.
     */

    if (!isfinite(dx) || !isfinite(dy))
    {
        double coordinateScale = fmax(
            fmax(fabs(ax), fabs(bx)),
            fmax(fabs(ay), fabs(by)));

        coordinateScale = fmax(
            coordinateScale,
            fmax(
                fmax(ahx, ahy),
                fmax(bhx, bhy)));

        if (!isfinite(coordinateScale) ||
            coordinateScale == 0.0)
            return false;

        dx = bx / coordinateScale -
             ax / coordinateScale;

        dy = by / coordinateScale -
             ay / coordinateScale;

        ahx /= coordinateScale;
        ahy /= coordinateScale;
        bhx /= coordinateScale;
        bhy /= coordinateScale;
    }

    if (!isfinite(dx) || !isfinite(dy))
        return false;

    /*
     * Normalize all projection magnitudes.
     * This prevents overflow when adding large
     * but individually finite extents.
     */

    double scale = fmax(
        fmax(fabs(dx), fabs(dy)),
        fmax(
            fmax(ahx, ahy),
            fmax(bhx, bhy)));

    if (!isfinite(scale))
        return false;

    if (scale == 0.0)
        return true;

    dx /= scale;
    dy /= scale;

    ahx /= scale;
    ahy /= scale;
    bhx /= scale;
    bhy /= scale;

    double axes[4][2] = {
        { ac, as },
        { -as, ac },
        { bc, bs },
        { -bs, bc }
    };

    for (int i = 0; i < 4; ++i)
    {
        double ux = axes[i][0];
        double uy = axes[i][1];

        double distance = fabs(dx * ux + dy * uy);

        double radiusA =
            ahx * fabs(ac * ux + as * uy) +
            ahy * fabs(-as * ux + ac * uy);

        double radiusB =
            bhx * fabs(bc * ux + bs * uy) +
            bhy * fabs(-bs * ux + bc * uy);

        if (!isfinite(distance) ||
            !isfinite(radiusA) ||
            !isfinite(radiusB))
            return false;

        double radius = radiusA + radiusB;

        double allowed = radius +
            tolerance * (distance + radius);

        if (!isfinite(allowed))
            return false;

        if (distance > allowed)
            return false;
    }

    return true;
}

bool CM_OBB2_IntersectsOBB_F32(CM_OBB2F32 a, CM_OBB2F32 b)
{
    if (!CM_OBB2_IsValidF32(a) || !CM_OBB2_IsValidF32(b))
        return false;

    return CM_OBB2_IntersectsSAT(
        a.center.x, a.center.y,
        a.half_extents.x, a.half_extents.y, a.rotation,
        b.center.x, b.center.y,
        b.half_extents.x, b.half_extents.y, b.rotation, 8.0 * 1.1920928955078125e-7);
}

bool CM_OBB2_IntersectsOBB_F64(CM_OBB2F64 a, CM_OBB2F64 b)
{
    if (!CM_OBB2_IsValidF64(a) || !CM_OBB2_IsValidF64(b))
        return false;

    return CM_OBB2_IntersectsSAT(
        a.center.x, a.center.y,
        a.half_extents.x, a.half_extents.y, a.rotation,
        b.center.x, b.center.y,
        b.half_extents.x, b.half_extents.y, b.rotation, 32.0 * 2.2204460492503131e-16);
}


/* 3D OBB Containment */

bool CM_OBB3_ContainsOBB_F32(CM_OBB3F32 a, CM_OBB3F32 b)
{
    if (!CM_OBB3_IsValidF32(a) ||
        !CM_OBB3_IsValidF32(b))
        return false;

    CM_QuaternionF64 orientationA = {
        a.orientation.x,
        a.orientation.y,
        a.orientation.z,
        a.orientation.w
    };

    CM_QuaternionF64 orientationB = {
        b.orientation.x,
        b.orientation.y,
        b.orientation.z,
        b.orientation.w
    };

    CM_OBB_Vector3D centerDifference = {
        (double)b.center.x - (double)a.center.x,
        (double)b.center.y - (double)a.center.y,
        (double)b.center.z - (double)a.center.z
    };

    CM_OBB_Vector3D centerLocalA;

    if (!CM_OBB3_RotateScaled(
            orientationA,
            centerDifference,
            true,
            &centerLocalA))
        return false;

    for (int x = -1; x <= 1; x += 2)
    {
        for (int y = -1; y <= 1; y += 2)
        {
            for (int z = -1; z <= 1; z += 2)
            {
                CM_OBB_Vector3D localB = {
                    x * (double)b.half_extents.x,
                    y * (double)b.half_extents.y,
                    z * (double)b.half_extents.z
                };

                CM_OBB_Vector3D rotatedB;

                if (!CM_OBB3_RotateScaled(
                        orientationB,
                        localB,
                        false,
                        &rotatedB))
                    return false;

                CM_OBB_Vector3D rotatedIntoA;

                if (!CM_OBB3_RotateScaled(
                        orientationA,
                        rotatedB,
                        true,
                        &rotatedIntoA))
                    return false;

                CM_OBB_Vector3D localA = {
                    centerLocalA.x + rotatedIntoA.x,
                    centerLocalA.y + rotatedIntoA.y,
                    centerLocalA.z + rotatedIntoA.z
                };

                if (!CM_OBB_IsFinite3F64(
                        localA.x, localA.y, localA.z))
                    return false;

                if (fabs(localA.x) > (double)a.half_extents.x ||
                    fabs(localA.y) > (double)a.half_extents.y ||
                    fabs(localA.z) > (double)a.half_extents.z)
                    return false;
            }
        }
    }

    return true;
}

bool CM_OBB3_ContainsOBB_F64(CM_OBB3F64 a, CM_OBB3F64 b)
{
    if (!CM_OBB3_IsValidF64(a) ||
        !CM_OBB3_IsValidF64(b))
        return false;

    CM_Point3F64 centerLocalA;

    if (!CM_OBB3F64_ToLocal(a, b.center, &centerLocalA))
        return false;

    CM_OBB_Vector3D centerA = {
        centerLocalA.x,
        centerLocalA.y,
        centerLocalA.z
    };

    for (int x = -1; x <= 1; x += 2)
    {
        for (int y = -1; y <= 1; y += 2)
        {
            for (int z = -1; z <= 1; z += 2)
            {
                CM_OBB_Vector3D localB = {
                    x * b.half_extents.x,
                    y * b.half_extents.y,
                    z * b.half_extents.z
                };

                CM_OBB_Vector3D rotatedB;

                if (!CM_OBB3_RotateScaled(
                        b.orientation,
                        localB,
                        false,
                        &rotatedB))
                    return false;

                CM_OBB_Vector3D rotatedIntoA;

                if (!CM_OBB3_RotateScaled(
                        a.orientation,
                        rotatedB,
                        true,
                        &rotatedIntoA))
                    return false;

                CM_OBB_Vector3D localA = {
                    centerA.x + rotatedIntoA.x,
                    centerA.y + rotatedIntoA.y,
                    centerA.z + rotatedIntoA.z
                };

                if (!CM_OBB_IsFinite3F64(
                        localA.x, localA.y, localA.z))
                    return false;

                if (fabs(localA.x) > a.half_extents.x ||
                    fabs(localA.y) > a.half_extents.y ||
                    fabs(localA.z) > a.half_extents.z)
                    return false;
            }
        }
    }

    return true;
}

/* 3D SAT Internal Helpers */

typedef struct
{
    double x;
    double y;
    double z;
} CM_OBB_Axis3;

static double CM_OBB_Dot3(CM_OBB_Axis3 a, CM_OBB_Axis3 b)
{
    return a.x * b.x + a.y * b.y + a.z * b.z;
}

static CM_OBB_Axis3 CM_OBB_Cross3(CM_OBB_Axis3 a, CM_OBB_Axis3 b)
{
    CM_OBB_Axis3 result = {
        a.y * b.z - a.z * b.y,
        a.z * b.x - a.x * b.z,
        a.x * b.y - a.y * b.x
    };

    return result;
}

static bool CM_OBB_IsFiniteAxis(CM_OBB_Axis3 axis)
{
    return
        isfinite(axis.x) &&
        isfinite(axis.y) &&
        isfinite(axis.z);
}



static bool CM_OBB3_TestAxis(
    CM_OBB_Axis3 axis,
    CM_OBB_Axis3 direction,
    const CM_OBB_Axis3 axesA[3],
    const CM_OBB_Axis3 axesB[3],
    const double extentsA[3],
    const double extentsB[3],
    double tolerance)
{
    if (!CM_OBB_IsFiniteAxis(axis) ||
        !CM_OBB_IsFiniteAxis(direction))
        return false;

    double maxAxisComponent = fmax(
        fabs(axis.x),
        fmax(fabs(axis.y), fabs(axis.z)));

    if (maxAxisComponent == 0.0)
        return true;

    CM_OBB_Axis3 scaledAxis = {
        axis.x / maxAxisComponent,
        axis.y / maxAxisComponent,
        axis.z / maxAxisComponent
    };

    double axisLength = sqrt(
        CM_OBB_Dot3(scaledAxis, scaledAxis));

    if (!isfinite(axisLength) || axisLength == 0.0)
        return false;

    CM_OBB_Axis3 normalizedAxis = {
        scaledAxis.x / axisLength,
        scaledAxis.y / axisLength,
        scaledAxis.z / axisLength
    };

    /*
     * Scale all projection inputs before calculating
     * distances and projected radii.
     */

    double scale = fmax(
        fmax(fabs(direction.x),
             fmax(fabs(direction.y), fabs(direction.z))),
        0.0);

    for (int i = 0; i < 3; ++i)
    {
        scale = fmax(scale, extentsA[i]);
        scale = fmax(scale, extentsB[i]);
    }

    if (!isfinite(scale))
        return false;

    if (scale == 0.0)
        return true;

    CM_OBB_Axis3 scaledDirection = {
        direction.x / scale,
        direction.y / scale,
        direction.z / scale
    };

    double distance = fabs(
        CM_OBB_Dot3(scaledDirection, normalizedAxis));

    double radiusA = 0.0;
    double radiusB = 0.0;

    for (int i = 0; i < 3; ++i)
    {
        double extentA = extentsA[i] / scale;
        double extentB = extentsB[i] / scale;

        radiusA += extentA *
            fabs(CM_OBB_Dot3(axesA[i], normalizedAxis));

        radiusB += extentB *
            fabs(CM_OBB_Dot3(axesB[i], normalizedAxis));
    }

    double radius = radiusA + radiusB;

    if (!isfinite(distance) || !isfinite(radius))
        return false;

    double allowed = radius +
        tolerance * (distance + radius);

    if (!isfinite(allowed))
        return false;

    return distance <= allowed;
}

/* 3D Separating Axis Theorem */

static bool CM_OBB3_IntersectsSAT(
    CM_OBB_Axis3 axesA[3],
    CM_OBB_Axis3 axesB[3],
    double extentsA[3],
    double extentsB[3],
    CM_OBB_Axis3 direction,
    double tolerance)
{
    /* 3 axes belonging to box A. */

    for (int i = 0; i < 3; ++i)
    {
        if (!CM_OBB3_TestAxis(
                axesA[i], direction,
                axesA, axesB,
                extentsA, extentsB,
                tolerance))
            return false;
    }

    /* 3 axes belonging to box B. */

    for (int i = 0; i < 3; ++i)
    {
        if (!CM_OBB3_TestAxis(
                axesB[i], direction,
                axesA, axesB,
                extentsA, extentsB,
                tolerance))
            return false;
    }

    /* 9 cross-product axes. */

    for (int i = 0; i < 3; ++i)
    {
        for (int j = 0; j < 3; ++j)
        {
            CM_OBB_Axis3 axis =
                CM_OBB_Cross3(axesA[i], axesB[j]);

            if (!CM_OBB3_TestAxis(
                    axis, direction,
                    axesA, axesB,
                    extentsA, extentsB,
                    tolerance))
                return false;
        }
    }

    return true;
}

/* 3D OBB Basis Construction */

static bool CM_OBB3F32_GetAxes(
    CM_OBB3F32 box,
    CM_OBB_Axis3 axes[3])
{
    CM_Point3F32 unit[3] = {
        { 1.0f, 0.0f, 0.0f },
        { 0.0f, 1.0f, 0.0f },
        { 0.0f, 0.0f, 1.0f }
    };

    for (int i = 0; i < 3; ++i)
    {
        CM_Point3F32 rotated;

        if (!CM_OBB3_RotateF32(
                box.orientation, unit[i], false, &rotated))
            return false;

        axes[i].x = rotated.x;
        axes[i].y = rotated.y;
        axes[i].z = rotated.z;

        if (!CM_OBB_IsFiniteAxis(axes[i]))
            return false;
    }

    return true;
}

static bool CM_OBB3F64_GetAxes(
    CM_OBB3F64 box,
    CM_OBB_Axis3 axes[3])
{
    CM_Point3F64 unit[3] = {
        { 1.0, 0.0, 0.0 },
        { 0.0, 1.0, 0.0 },
        { 0.0, 0.0, 1.0 }
    };

    for (int i = 0; i < 3; ++i)
    {
        CM_Point3F64 rotated;

        if (!CM_OBB3_RotateF64(
                box.orientation, unit[i], false, &rotated))
            return false;

        axes[i].x = rotated.x;
        axes[i].y = rotated.y;
        axes[i].z = rotated.z;

        if (!CM_OBB_IsFiniteAxis(axes[i]))
            return false;
    }

    return true;
}

/* 3D OBB Intersection */

bool CM_OBB3_IntersectsOBB_F32(CM_OBB3F32 a, CM_OBB3F32 b)
{
    if (!CM_OBB3_IsValidF32(a) || !CM_OBB3_IsValidF32(b))
        return false;

    CM_OBB_Axis3 axesA[3];
    CM_OBB_Axis3 axesB[3];

    if (!CM_OBB3F32_GetAxes(a, axesA) ||
        !CM_OBB3F32_GetAxes(b, axesB))
        return false;

    CM_OBB_Axis3 direction = {
        (double)b.center.x - a.center.x,
        (double)b.center.y - a.center.y,
        (double)b.center.z - a.center.z
    };

    if (!CM_OBB_IsFiniteAxis(direction))
        return false;

    double extentsA[3] = {
        a.half_extents.x,
        a.half_extents.y,
        a.half_extents.z
    };

    double extentsB[3] = {
        b.half_extents.x,
        b.half_extents.y,
        b.half_extents.z
    };

    return CM_OBB3_IntersectsSAT(
        axesA, axesB,
        extentsA, extentsB,
        direction,
        8.0 * 1.1920928955078125e-7);
}

bool CM_OBB3_IntersectsOBB_F64(CM_OBB3F64 a, CM_OBB3F64 b)
{
    if (!CM_OBB3_IsValidF64(a) || !CM_OBB3_IsValidF64(b))
        return false;

    CM_OBB_Axis3 axesA[3];
    CM_OBB_Axis3 axesB[3];

    if (!CM_OBB3F64_GetAxes(a, axesA) ||
        !CM_OBB3F64_GetAxes(b, axesB))
        return false;

    CM_OBB_Axis3 direction = {
        b.center.x - a.center.x,
        b.center.y - a.center.y,
        b.center.z - a.center.z
    };

    double coordinateScale = 0.0;

    if (!CM_OBB_IsFiniteAxis(direction))
    {
        coordinateScale = fmax(
            fmax(fabs(a.center.x), fabs(b.center.x)),
            fmax(
                fmax(fabs(a.center.y), fabs(b.center.y)),
                fmax(fabs(a.center.z), fabs(b.center.z))));
    
        coordinateScale = fmax(
            coordinateScale,
            fmax(
                fmax(a.half_extents.x, a.half_extents.y),
                fmax(
                    a.half_extents.z,
                    fmax(
                        fmax(b.half_extents.x, b.half_extents.y),
                        b.half_extents.z))));

        if (!isfinite(coordinateScale) ||
            coordinateScale == 0.0)
            return false;

        direction.x =
            b.center.x / coordinateScale -
            a.center.x / coordinateScale;

        direction.y =
            b.center.y / coordinateScale -
            a.center.y / coordinateScale;

        direction.z =
            b.center.z / coordinateScale -
            a.center.z / coordinateScale;
    }

    double extentsA[3] = {
        a.half_extents.x,
        a.half_extents.y,
        a.half_extents.z
    };

    double extentsB[3] = {
        b.half_extents.x,
        b.half_extents.y,
        b.half_extents.z
    };

    if (coordinateScale > 0.0)
    {
        for (int i = 0; i < 3; ++i)
        {
            extentsA[i] /= coordinateScale;
            extentsB[i] /= coordinateScale;
        }
    }

    return CM_OBB3_IntersectsSAT(
        axesA, axesB,
        extentsA, extentsB,
        direction,
        32.0 * 2.2204460492503131e-16);
}
