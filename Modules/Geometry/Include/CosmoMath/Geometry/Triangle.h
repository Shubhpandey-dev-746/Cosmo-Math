
#ifndef COSMOMATH_GEOMETRY_TRIANGLE_H
#define COSMOMATH_GEOMETRY_TRIANGLE_H

#include "CosmoMath/Geometry/Point.h"

/*
 * 2D Triangle Types
 */

typedef struct
{
    CM_Point2F32 a;
    CM_Point2F32 b;
    CM_Point2F32 c;
} CM_Triangle2F32;

typedef struct
{
    CM_Point2F64 a;
    CM_Point2F64 b;
    CM_Point2F64 c;
} CM_Triangle2F64;

/*
 * 3D Triangle Types
 */

typedef struct
{
    CM_Point3F32 a;
    CM_Point3F32 b;
    CM_Point3F32 c;
} CM_Triangle3F32;

typedef struct
{
    CM_Point3F64 a;
    CM_Point3F64 b;
    CM_Point3F64 c;
} CM_Triangle3F64;

#endif /* COSMOMATH_GEOMETRY_TRIANGLE_H */
