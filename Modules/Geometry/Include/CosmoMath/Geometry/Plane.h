
#ifndef COSMOMATH_GEOMETRY_PLANE_H
#define COSMOMATH_GEOMETRY_PLANE_H

#include <stdbool.h>
#include "CosmoMath/Core/Types.h"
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

/*
 * Plane Operations
 */

/* Distance To Point */

bool CM_Plane_DistanceToPointF32(
    CM_PlaneF32 plane,
    CM_Point3F32 point,
    CM_Float32* result
);

bool CM_Plane_DistanceToPointF64(
    CM_PlaneF64 plane,
    CM_Point3F64 point,
    CM_Float64* result
);

/* Closest Point */

bool CM_Plane_ClosestPointF32(
    CM_PlaneF32 plane,
    CM_Point3F32 point,
    CM_Point3F32* result
);

bool CM_Plane_ClosestPointF64(
    CM_PlaneF64 plane,
    CM_Point3F64 point,
    CM_Point3F64* result
);

/* Contains Point */

bool CM_Plane_ContainsPointF32(
    CM_PlaneF32 plane,
    CM_Point3F32 point,
    CM_Float32 tolerance
);

bool CM_Plane_ContainsPointF64(
    CM_PlaneF64 plane,
    CM_Point3F64 point,
    CM_Float64 tolerance
);

/* Signed Distance To Point */

bool CM_Plane_SignedDistanceToPointF32(
    CM_PlaneF32 plane,
    CM_Point3F32 point,
    CM_Float32* result
);

bool CM_Plane_SignedDistanceToPointF64(
    CM_PlaneF64 plane,
    CM_Point3F64 point,
    CM_Float64* result
);

/* Project Point */

bool CM_Plane_ProjectPointF32(
    CM_PlaneF32 plane,
    CM_Point3F32 point,
    CM_Point3F32* result
);

bool CM_Plane_ProjectPointF64(
    CM_PlaneF64 plane,
    CM_Point3F64 point,
    CM_Point3F64* result
);



#endif /* COSMOMATH_GEOMETRY_PLANE_H */
