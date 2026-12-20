
#ifndef COSMOMATH_GEOMETRY_AABB_H
#define COSMOMATH_GEOMETRY_AABB_H

#include "CosmoMath/Geometry/Point.h"

/*
 * 2D AABB Types
 */

typedef struct
{
    CM_Point2F32 min;
    CM_Point2F32 max;
} CM_AABB2F32;

typedef struct
{
    CM_Point2F64 min;
    CM_Point2F64 max;
} CM_AABB2F64;

/*
 * 3D AABB Types
 */

typedef struct
{
    CM_Point3F32 min;
    CM_Point3F32 max;
} CM_AABB3F32;

typedef struct
{
    CM_Point3F64 min;
    CM_Point3F64 max;
} CM_AABB3F64;

#endif /* COSMOMATH_GEOMETRY_AABB_H */
