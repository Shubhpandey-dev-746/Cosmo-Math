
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

#endif /* COSMOMATH_GEOMETRY_SPHERE_H */
