
#include <math.h>
#include <float.h>

#include "CosmoMath/Geometry/Plane.h"

bool CM_Plane_SignedDistanceToPointF32(
    CM_PlaneF32 plane,
    CM_Point3F32 point,
    CM_Float32* result
)
{
    if (result == NULL)
        return false;

    if (!isfinite(plane.point.x) ||
        !isfinite(plane.point.y) ||
        !isfinite(plane.point.z) ||
        !isfinite(plane.normal.x) ||
        !isfinite(plane.normal.y) ||
        !isfinite(plane.normal.z) ||
        !isfinite(point.x) ||
        !isfinite(point.y) ||
        !isfinite(point.z))
        return false;

    CM_Float64 nx = plane.normal.x;
    CM_Float64 ny = plane.normal.y;
    CM_Float64 nz = plane.normal.z;

    CM_Float64 normalLength = hypot(hypot(nx, ny), nz);

    if (normalLength == 0.0)
        return false;

    CM_Float64 dx = (CM_Float64)point.x - plane.point.x;
    CM_Float64 dy = (CM_Float64)point.y - plane.point.y;
    CM_Float64 dz = (CM_Float64)point.z - plane.point.z;

    CM_Float64 unitX = nx / normalLength;
    CM_Float64 unitY = ny / normalLength;
    CM_Float64 unitZ = nz / normalLength;

    CM_Float64 signedDistance =
        dx * unitX +
        dy * unitY +
        dz * unitZ;

    if (!isfinite(signedDistance) ||
        signedDistance > FLT_MAX ||
        signedDistance < -FLT_MAX)
        return false;

    CM_Float32 temp = (CM_Float32)signedDistance;

    *result = temp;

    return true;
}

bool CM_Plane_SignedDistanceToPointF64(
    CM_PlaneF64 plane,
    CM_Point3F64 point,
    CM_Float64* result
)
{
    if (result == NULL)
        return false;

    if (!isfinite(plane.point.x) ||
        !isfinite(plane.point.y) ||
        !isfinite(plane.point.z) ||
        !isfinite(plane.normal.x) ||
        !isfinite(plane.normal.y) ||
        !isfinite(plane.normal.z) ||
        !isfinite(point.x) ||
        !isfinite(point.y) ||
        !isfinite(point.z))
        return false;

    CM_Float64 normalScale = fmax(
        fabs(plane.normal.x),
        fmax(fabs(plane.normal.y), fabs(plane.normal.z))
    );

    if (normalScale == 0.0)
        return false;

    CM_Float64 nx = plane.normal.x / normalScale;
    CM_Float64 ny = plane.normal.y / normalScale;
    CM_Float64 nz = plane.normal.z / normalScale;

    CM_Float64 normalLength = hypot(hypot(nx, ny), nz);

    nx /= normalLength;
    ny /= normalLength;
    nz /= normalLength;

    CM_Float64 dx = point.x - plane.point.x;
    CM_Float64 dy = point.y - plane.point.y;
    CM_Float64 dz = point.z - plane.point.z;

    if (!isfinite(dx) || !isfinite(dy) || !isfinite(dz))
        return false;

    CM_Float64 distanceScale = fmax(
        fabs(dx),
        fmax(fabs(dy), fabs(dz))
    );

    if (distanceScale == 0.0)
    {
        *result = 0.0;
        return true;
    }

    CM_Float64 signedDistance =
        ((dx / distanceScale) * nx +
         (dy / distanceScale) * ny +
         (dz / distanceScale) * nz) * distanceScale;

    if (!isfinite(signedDistance))
        return false;

    *result = signedDistance;

    return true;
}

bool CM_Plane_DistanceToPointF32(
    CM_PlaneF32 plane,
    CM_Point3F32 point,
    CM_Float32* result
)
{
    if (result == NULL)
        return false;

    CM_Float32 signedDistance;

    if (!CM_Plane_SignedDistanceToPointF32(
        plane,
        point,
        &signedDistance
    ))
        return false;

    *result = fabsf(signedDistance);

    return true;
}

bool CM_Plane_DistanceToPointF64(
    CM_PlaneF64 plane,
    CM_Point3F64 point,
    CM_Float64* result
)
{
    if (result == NULL)
        return false;

    CM_Float64 signedDistance;

    if (!CM_Plane_SignedDistanceToPointF64(
        plane,
        point,
        &signedDistance
    ))
        return false;

    *result = fabs(signedDistance);

    return true;
}

bool CM_Plane_ClosestPointF32(
    CM_PlaneF32 plane,
    CM_Point3F32 point,
    CM_Point3F32* result
)
{
    if (result == NULL)
        return false;

    if (!isfinite(plane.point.x) ||
        !isfinite(plane.point.y) ||
        !isfinite(plane.point.z) ||
        !isfinite(plane.normal.x) ||
        !isfinite(plane.normal.y) ||
        !isfinite(plane.normal.z) ||
        !isfinite(point.x) ||
        !isfinite(point.y) ||
        !isfinite(point.z))
        return false;

    CM_Float64 normalScale = fmax(
        fabs((CM_Float64)plane.normal.x),
        fmax(
            fabs((CM_Float64)plane.normal.y),
            fabs((CM_Float64)plane.normal.z)
        )
    );

    if (normalScale == 0.0)
        return false;

    CM_Float64 nx = plane.normal.x / normalScale;
    CM_Float64 ny = plane.normal.y / normalScale;
    CM_Float64 nz = plane.normal.z / normalScale;

    CM_Float64 normalLengthSquared =
        nx * nx + ny * ny + nz * nz;

    CM_Float64 dx =
        (CM_Float64)point.x - (CM_Float64)plane.point.x;

    CM_Float64 dy =
        (CM_Float64)point.y - (CM_Float64)plane.point.y;

    CM_Float64 dz =
        (CM_Float64)point.z - (CM_Float64)plane.point.z;

    CM_Float64 distance = (dx * nx + dy * ny + dz * nz) / normalLengthSquared;

    CM_Float64 x = (CM_Float64)plane.point.x + (dx - distance * nx);

    CM_Float64 y = (CM_Float64)plane.point.y + (dy - distance * ny);

    CM_Float64 z = (CM_Float64)plane.point.z + (dz - distance * nz);

    if (!isfinite(x) || !isfinite(y) || !isfinite(z) ||
        fabs(x) > FLT_MAX ||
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

bool CM_Plane_ClosestPointF64(
    CM_PlaneF64 plane,
    CM_Point3F64 point,
    CM_Point3F64* result
)
{
    if (result == NULL)
        return false;

    if (!isfinite(plane.point.x) ||
        !isfinite(plane.point.y) ||
        !isfinite(plane.point.z) ||
        !isfinite(plane.normal.x) ||
        !isfinite(plane.normal.y) ||
        !isfinite(plane.normal.z) ||
        !isfinite(point.x) ||
        !isfinite(point.y) ||
        !isfinite(point.z))
        return false;

    CM_Float64 normalScale = fmax(
        fabs(plane.normal.x),
        fmax(fabs(plane.normal.y), fabs(plane.normal.z))
    );

    if (normalScale == 0.0)
        return false;

    CM_Float64 nx = plane.normal.x / normalScale;
    CM_Float64 ny = plane.normal.y / normalScale;
    CM_Float64 nz = plane.normal.z / normalScale;

    CM_Float64 normalLengthSquared = nx * nx + ny * ny + nz * nz;

    CM_Float64 dx = point.x - plane.point.x;
    CM_Float64 dy = point.y - plane.point.y;
    CM_Float64 dz = point.z - plane.point.z;

    if (!isfinite(dx) || !isfinite(dy) || !isfinite(dz))
        return false;

    CM_Float64 deltaScale = fmax(
        fabs(dx),
        fmax(fabs(dy), fabs(dz))
    );

    if (deltaScale == 0.0)
    {
        *result = plane.point;
        return true;
    }

    CM_Float64 scaledX = dx / deltaScale;
    CM_Float64 scaledY = dy / deltaScale;
    CM_Float64 scaledZ = dz / deltaScale;

    CM_Float64 scaledDistance = (scaledX * nx + scaledY * ny + scaledZ * nz) / normalLengthSquared;

    CM_Float64 offsetX = (scaledX - scaledDistance * nx) * deltaScale;

    CM_Float64 offsetY = (scaledY - scaledDistance * ny) * deltaScale;

    CM_Float64 offsetZ = (scaledZ - scaledDistance * nz) * deltaScale;

    CM_Float64 x = plane.point.x + offsetX;
    CM_Float64 y = plane.point.y + offsetY;
    CM_Float64 z = plane.point.z + offsetZ;

    if (!isfinite(x) || !isfinite(y) || !isfinite(z))
        return false;

    CM_Point3F64 temp = {x, y, z};

    *result = temp;

    return true;
}

bool CM_Plane_ProjectPointF32(
    CM_PlaneF32 plane,
    CM_Point3F32 point,
    CM_Point3F32 *result
)
{
    return CM_Plane_ClosestPointF32(
        plane,
        point,
        result
    );
}

bool CM_Plane_ProjectPointF64(
    CM_PlaneF64 plane,
    CM_Point3F64 point,
    CM_Point3F64 *result
)
{
    return CM_Plane_ClosestPointF64(
        plane,
        point,
        result
    );
}

bool CM_Plane_ContainsPointF32(
    CM_PlaneF32 plane,
    CM_Point3F32 point,
    CM_Float32 tolerance
)
{
    if (!isfinite(tolerance) || tolerance < 0.0f)
        return false;

    CM_Float32 signedDistance;

    if (!CM_Plane_SignedDistanceToPointF32(
        plane,
        point,
        &signedDistance
    ))
        return false;

    return fabsf(signedDistance) <= tolerance;
}

bool CM_Plane_ContainsPointF64(
    CM_PlaneF64 plane,
    CM_Point3F64 point,
    CM_Float64 tolerance
)
{
    if (!isfinite(tolerance) || tolerance < 0.0)
        return false;

    CM_Float64 signedDistance;

    if (!CM_Plane_SignedDistanceToPointF64(
        plane,
        point,
        &signedDistance
    ))
        return false;

    return fabs(signedDistance) <= tolerance;
}
