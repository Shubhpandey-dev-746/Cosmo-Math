#include <math.h>
#include <float.h>

#include "CosmoMath/Geometry/Sphere.h"

bool CM_Sphere_VolumeF32(
    CM_SphereF32 sphere,
    CM_Float32* result
)
{
    if (result == NULL)
        return false;

    if (!isfinite(sphere.center.x) ||
        !isfinite(sphere.center.y) ||
        !isfinite(sphere.center.z) ||
        !isfinite(sphere.radius))
        return false;

    if (sphere.radius < 0.0f)
        return false;

    /* Calculate using double precision */

    CM_Float64 radius = sphere.radius;

    CM_Float64 volume =
        (4.0 / 3.0) * 3.14159265358979323846 *
        radius * radius * radius;

    if (!isfinite(volume) || volume > FLT_MAX)
        return false;

    CM_Float32 temp = (CM_Float32)volume;

    *result = temp;

    return true;
}

bool CM_Sphere_VolumeF64(
    CM_SphereF64 sphere,
    CM_Float64* result
)
{
    if (result == NULL)
        return false;

    if (!isfinite(sphere.center.x) ||
        !isfinite(sphere.center.y) ||
        !isfinite(sphere.center.z) ||
        !isfinite(sphere.radius))
        return false;

    if (sphere.radius < 0.0)
        return false;

    const CM_Float64 coefficient =
        (4.0 / 3.0) * 3.14159265358979323846;

    const CM_Float64 maximum_radius =
        cbrt(DBL_MAX / coefficient);

    if (sphere.radius > maximum_radius)
        return false;

    CM_Float64 volume =
        coefficient * sphere.radius *
        sphere.radius * sphere.radius;

    if (!isfinite(volume))
        return false;

    *result = volume;

    return true;
}

bool CM_Sphere_SurfaceAreaF32(
    CM_SphereF32 sphere,
    CM_Float32* result
)
{
    if (result == NULL)
        return false;

    if (!isfinite(sphere.center.x) ||
        !isfinite(sphere.center.y) ||
        !isfinite(sphere.center.z) ||
        !isfinite(sphere.radius))
        return false;

    if (sphere.radius < 0.0f)
        return false;

    const CM_Float64 coefficient =
        4.0 * 3.14159265358979323846;

    const CM_Float64 maximum_radius =
        sqrt((CM_Float64)FLT_MAX / coefficient);

    CM_Float64 radius = sphere.radius;

    if (radius > maximum_radius)
        return false;

    CM_Float64 area =
        coefficient * radius * radius;

    if (!isfinite(area) || area > FLT_MAX)
        return false;

    CM_Float32 temp = (CM_Float32)area;

    *result = temp;

    return true;
}

bool CM_Sphere_SurfaceAreaF64(
    CM_SphereF64 sphere,
    CM_Float64* result
)
{
    if (result == NULL)
        return false;

    if (!isfinite(sphere.center.x) ||
        !isfinite(sphere.center.y) ||
        !isfinite(sphere.center.z) ||
        !isfinite(sphere.radius))
        return false;

    if (sphere.radius < 0.0)
        return false;

    const CM_Float64 coefficient =
        4.0 * 3.14159265358979323846;

    const CM_Float64 maximum_radius =
        sqrt(DBL_MAX / coefficient);

    if (sphere.radius > maximum_radius)
        return false;

    CM_Float64 area =
        coefficient * sphere.radius * sphere.radius;

    if (!isfinite(area))
        return false;

    *result = area;

    return true;
}

bool CM_Sphere_ContainsPointF32(
    CM_SphereF32 sphere,
    CM_Point3F32 point
)
{
    if (!isfinite(sphere.center.x) ||
        !isfinite(sphere.center.y) ||
        !isfinite(sphere.center.z) ||
        !isfinite(sphere.radius) ||
        !isfinite(point.x) ||
        !isfinite(point.y) ||
        !isfinite(point.z))
        return false;

    if (sphere.radius < 0.0f)
        return false;

    CM_Float64 dx = (CM_Float64)point.x - sphere.center.x;
    CM_Float64 dy = (CM_Float64)point.y - sphere.center.y;
    CM_Float64 dz = (CM_Float64)point.z - sphere.center.z;

    CM_Float64 distance =
        hypot(hypot(dx, dy), dz);

    return distance <= (CM_Float64)sphere.radius;
}

bool CM_Sphere_ContainsPointF64(
    CM_SphereF64 sphere,
    CM_Point3F64 point
)
{
    if (!isfinite(sphere.center.x) ||
        !isfinite(sphere.center.y) ||
        !isfinite(sphere.center.z) ||
        !isfinite(sphere.radius) ||
        !isfinite(point.x) ||
        !isfinite(point.y) ||
        !isfinite(point.z))
        return false;

    if (sphere.radius < 0.0)
        return false;

    CM_Float64 dx = point.x - sphere.center.x;
    CM_Float64 dy = point.y - sphere.center.y;
    CM_Float64 dz = point.z - sphere.center.z;

    if (!isfinite(dx) ||
        !isfinite(dy) ||
        !isfinite(dz))
        return false;

    CM_Float64 distance =
        hypot(hypot(dx, dy), dz);

    return distance <= sphere.radius;
}

bool CM_Sphere_ClosestPointF32(
    CM_SphereF32 sphere,
    CM_Point3F32 point,
    CM_Point3F32* result
)
{
    if (result == NULL)
        return false;

    if (!isfinite(sphere.center.x) ||
        !isfinite(sphere.center.y) ||
        !isfinite(sphere.center.z) ||
        !isfinite(sphere.radius) ||
        !isfinite(point.x) ||
        !isfinite(point.y) ||
        !isfinite(point.z))
        return false;

    if (sphere.radius < 0.0f)
        return false;

    CM_Float64 dx = (CM_Float64)point.x - sphere.center.x;
    CM_Float64 dy = (CM_Float64)point.y - sphere.center.y;
    CM_Float64 dz = (CM_Float64)point.z - sphere.center.z;

    CM_Float64 distance =
        hypot(hypot(dx, dy), dz);

    CM_Point3F32 temp;

    if (distance == 0.0)
    {

        CM_Float64 x = (CM_Float64)sphere.center.x + sphere.radius;

        if (!isfinite(x) || x > FLT_MAX || x < -FLT_MAX)
            return false;

        temp.x = (CM_Float32)x;
        temp.y = sphere.center.y;
        temp.z = sphere.center.z;
    }
    else
    {
        CM_Float64 scale =
            (CM_Float64)sphere.radius / distance;

        temp.x = (CM_Float32)(sphere.center.x + dx * scale);
        temp.y = (CM_Float32)(sphere.center.y + dy * scale);
        temp.z = (CM_Float32)(sphere.center.z + dz * scale);
    }

    if (!isfinite(temp.x) ||
        !isfinite(temp.y) ||
        !isfinite(temp.z))
        return false;

    *result = temp;

    return true;
}

bool CM_Sphere_ClosestPointF64(
    CM_SphereF64 sphere,
    CM_Point3F64 point,
    CM_Point3F64* result
)
{
    if (result == NULL)
        return false;

    if (!isfinite(sphere.center.x) ||
        !isfinite(sphere.center.y) ||
        !isfinite(sphere.center.z) ||
        !isfinite(sphere.radius) ||
        !isfinite(point.x) ||
        !isfinite(point.y) ||
        !isfinite(point.z))
        return false;

    if (sphere.radius < 0.0)
        return false;

    CM_Float64 dx = point.x - sphere.center.x;
    CM_Float64 dy = point.y - sphere.center.y;
    CM_Float64 dz = point.z - sphere.center.z;

    CM_Float64 distance =
        hypot(hypot(dx, dy), dz);

    if (!isfinite(distance))
        return false;

    CM_Point3F64 temp;

    if (distance == 0.0)
    {
        temp.x = sphere.center.x + sphere.radius;
        temp.y = sphere.center.y;
        temp.z = sphere.center.z;
    }
    else
    {
        CM_Float64 scale = sphere.radius / distance;

        temp.x = sphere.center.x + dx * scale;
        temp.y = sphere.center.y + dy * scale;
        temp.z = sphere.center.z + dz * scale;
    }

    if (!isfinite(temp.x) ||
        !isfinite(temp.y) ||
        !isfinite(temp.z))
        return false;

    *result = temp;

    return true;
}

bool CM_Sphere_DistanceToPointF32(
    CM_SphereF32 sphere,
    CM_Point3F32 point,
    CM_Float32* result
)
{
    if (result == NULL)
        return false;

    if (!isfinite(sphere.center.x) ||
        !isfinite(sphere.center.y) ||
        !isfinite(sphere.center.z) ||
        !isfinite(sphere.radius) ||
        !isfinite(point.x) ||
        !isfinite(point.y) ||
        !isfinite(point.z))
        return false;

    if (sphere.radius < 0.0f)
        return false;

    CM_Float64 dx = (CM_Float64)point.x - sphere.center.x;
    CM_Float64 dy = (CM_Float64)point.y - sphere.center.y;
    CM_Float64 dz = (CM_Float64)point.z - sphere.center.z;

    CM_Float64 distance =
        hypot(hypot(dx, dy), dz);

    CM_Float64 surface_distance =
        distance - (CM_Float64)sphere.radius;

    if (surface_distance < 0.0)
        surface_distance = 0.0;

    if (!isfinite(surface_distance) ||
        surface_distance > FLT_MAX)
        return false;

    CM_Float32 temp = (CM_Float32)surface_distance;

    *result = temp;

    return true;
}

bool CM_Sphere_DistanceToPointF64(
    CM_SphereF64 sphere,
    CM_Point3F64 point,
    CM_Float64* result
)
{
    if (result == NULL)
        return false;

    if (!isfinite(sphere.center.x) ||
        !isfinite(sphere.center.y) ||
        !isfinite(sphere.center.z) ||
        !isfinite(sphere.radius) ||
        !isfinite(point.x) ||
        !isfinite(point.y) ||
        !isfinite(point.z))
        return false;

    if (sphere.radius < 0.0)
        return false;

    CM_Float64 dx = point.x - sphere.center.x;
    CM_Float64 dy = point.y - sphere.center.y;
    CM_Float64 dz = point.z - sphere.center.z;

    if (!isfinite(dx) ||
        !isfinite(dy) ||
        !isfinite(dz))
        return false;

    CM_Float64 distance =
        hypot(hypot(dx, dy), dz);

    if (!isfinite(distance))
        return false;

    CM_Float64 surface_distance =
        distance - sphere.radius;

    if (surface_distance < 0.0)
        surface_distance = 0.0;

    if (!isfinite(surface_distance))
        return false;

    *result = surface_distance;

    return true;
}

bool CM_Sphere_ContainsSphereF32(
    CM_SphereF32 sphere,
    CM_SphereF32 other
)
{
    if (!isfinite(sphere.center.x) ||
        !isfinite(sphere.center.y) ||
        !isfinite(sphere.center.z) ||
        !isfinite(sphere.radius) ||
        !isfinite(other.center.x) ||
        !isfinite(other.center.y) ||
        !isfinite(other.center.z) ||
        !isfinite(other.radius))
        return false;

    if (sphere.radius < 0.0f ||
        other.radius < 0.0f)
        return false;

    CM_Float64 dx =
        (CM_Float64)other.center.x - sphere.center.x;

    CM_Float64 dy =
        (CM_Float64)other.center.y - sphere.center.y;

    CM_Float64 dz =
        (CM_Float64)other.center.z - sphere.center.z;

    CM_Float64 distance =
        hypot(hypot(dx, dy), dz);

    return distance + (CM_Float64)other.radius
        <= (CM_Float64)sphere.radius;
}

bool CM_Sphere_ContainsSphereF64(
    CM_SphereF64 sphere,
    CM_SphereF64 other
)
{
    if (!isfinite(sphere.center.x) ||
        !isfinite(sphere.center.y) ||
        !isfinite(sphere.center.z) ||
        !isfinite(sphere.radius) ||
        !isfinite(other.center.x) ||
        !isfinite(other.center.y) ||
        !isfinite(other.center.z) ||
        !isfinite(other.radius))
        return false;

    if (sphere.radius < 0.0 ||
        other.radius < 0.0)
        return false;

    CM_Float64 dx = other.center.x - sphere.center.x;
    CM_Float64 dy = other.center.y - sphere.center.y;
    CM_Float64 dz = other.center.z - sphere.center.z;

    CM_Float64 distance =
        hypot(hypot(dx, dy), dz);

    return distance + other.radius <= sphere.radius;
}

bool CM_Sphere_IntersectsSphereF32(
    CM_SphereF32 sphere,
    CM_SphereF32 other
)
{
    if (!isfinite(sphere.center.x) ||
        !isfinite(sphere.center.y) ||
        !isfinite(sphere.center.z) ||
        !isfinite(sphere.radius) ||
        !isfinite(other.center.x) ||
        !isfinite(other.center.y) ||
        !isfinite(other.center.z) ||
        !isfinite(other.radius))
        return false;

    if (sphere.radius < 0.0f ||
        other.radius < 0.0f)
        return false;

    CM_Float64 dx =
        (CM_Float64)other.center.x - sphere.center.x;

    CM_Float64 dy =
        (CM_Float64)other.center.y - sphere.center.y;

    CM_Float64 dz =
        (CM_Float64)other.center.z - sphere.center.z;

    CM_Float64 distance =
        hypot(hypot(dx, dy), dz);

    return distance <=
        (CM_Float64)sphere.radius + other.radius;
}

bool CM_Sphere_IntersectsSphereF64(
    CM_SphereF64 sphere,
    CM_SphereF64 other
)
{
    if (!isfinite(sphere.center.x) ||
        !isfinite(sphere.center.y) ||
        !isfinite(sphere.center.z) ||
        !isfinite(sphere.radius) ||
        !isfinite(other.center.x) ||
        !isfinite(other.center.y) ||
        !isfinite(other.center.z) ||
        !isfinite(other.radius))
        return false;

    if (sphere.radius < 0.0 ||
        other.radius < 0.0)
        return false;

    CM_Float64 dx = other.center.x - sphere.center.x;
    CM_Float64 dy = other.center.y - sphere.center.y;
    CM_Float64 dz = other.center.z - sphere.center.z;

    CM_Float64 distance =
        hypot(hypot(dx, dy), dz);

    if (sphere.radius >= distance)
        return true;

    return other.radius >= distance - sphere.radius;
}
