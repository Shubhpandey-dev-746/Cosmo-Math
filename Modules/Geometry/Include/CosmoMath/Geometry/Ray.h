
#ifndef COSMOMATH_GEOMETRY_RAY_H
#define COSMOMATH_GEOMETRY_RAY_H

#include "CosmoMath/Geometry/Point.h"

/*
 * 2D Ray Types
 */

typedef struct
{
    CM_Point2F32 origin;
    CM_Vector2F32 direction;
} CM_Ray2F32;

typedef struct
{
    CM_Point2F64 origin;
    CM_Vector2F64 direction;
} CM_Ray2F64;

/*
 * 3D Ray Types
 */

typedef struct
{
    CM_Point3F32 origin;
    CM_Vector3F32 direction;
} CM_Ray3F32;

typedef struct
{
    CM_Point3F64 origin;
    CM_Vector3F64 direction;
} CM_Ray3F64;

#endif /* COSMOMATH_GEOMETRY_RAY_H */
