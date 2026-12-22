
#ifndef COSMOMATH_GEOMETRY_SPHERE_H
#define COSMOMATH_GEOMETRY_SPHERE_H

#include "CosmoMath/Geometry/Point.h"

/*
 * Sphere Types
 */

typedef struct
{
    CM_Point3F32 center;
    CM_Float32 radius;
} CM_SphereF32;

typedef struct
{
    CM_Point3F64 center;
    CM_Float64 radius;
} CM_SphereF64;

/*
 * Sphere Volume Operations
 */

bool CM_Sphere_VolumeF32(
    CM_SphereF32 sphere,
    CM_Float32* result
);

bool CM_Sphere_VolumeF64(
    CM_SphereF64 sphere,
    CM_Float64* result
);

/*
 * Sphere Surface Area Operations
 */

bool CM_Sphere_SurfaceAreaF32(
    CM_SphereF32 sphere,
    CM_Float32* result
);

bool CM_Sphere_SurfaceAreaF64(
    CM_SphereF64 sphere,
    CM_Float64* result
);

/*
 * Sphere Contains Point Operations
 */

bool CM_Sphere_ContainsPointF32(
    CM_SphereF32 sphere,
    CM_Point3F32 point
);

bool CM_Sphere_ContainsPointF64(
    CM_SphereF64 sphere,
    CM_Point3F64 point
);

/*
 * Sphere Closest Point Operations
 */

bool CM_Sphere_ClosestPointF32(
    CM_SphereF32 sphere,
    CM_Point3F32 point,
    CM_Point3F32* result
);

bool CM_Sphere_ClosestPointF64(
    CM_SphereF64 sphere,
    CM_Point3F64 point,
    CM_Point3F64* result
);

/*
 * Sphere Distance To Point Operations
 */

bool CM_Sphere_DistanceToPointF32(
    CM_SphereF32 sphere,
    CM_Point3F32 point,
    CM_Float32* result
);

bool CM_Sphere_DistanceToPointF64(
    CM_SphereF64 sphere,
    CM_Point3F64 point,
    CM_Float64* result
);

/*
 * Sphere Contains Sphere Operations
 */

bool CM_Sphere_ContainsSphereF32(
    CM_SphereF32 sphere,
    CM_SphereF32 other
);

bool CM_Sphere_ContainsSphereF64(
    CM_SphereF64 sphere,
    CM_SphereF64 other
);

/*
 * Sphere Intersection Operations
 */

bool CM_Sphere_IntersectsSphereF32(
    CM_SphereF32 sphere,
    CM_SphereF32 other
);

bool CM_Sphere_IntersectsSphereF64(
    CM_SphereF64 sphere,
    CM_SphereF64 other
);

#endif /* COSMOMATH_GEOMETRY_SPHERE_H */
