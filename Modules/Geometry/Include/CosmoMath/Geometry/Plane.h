
#ifndef COSMOMATH_GEOMETRY_PLANE_H
#define COSMOMATH_GEOMETRY_PLANE_H

#include "CosmoMath/Geometry/Point.h"

typedef struct
{
    CM_Point3F32 point;
    CM_Vector3F32 normal;
} CM_PlaneF32;

typedef struct
{
    CM_Point3F64 point;
    CM_Vector3F64 normal;
} CM_PlaneF64;

#endif /* COSMOMATH_GEOMETRY_PLANE_H */
