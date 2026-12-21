
#ifndef COSMOMATH_GEOMETRY_POINT_H
#define COSMOMATH_GEOMETRY_POINT_H

#include "CosmoMath/Vector/Vector.h"

/* Point Types */

typedef CM_Vector2F32 CM_Point2F32;
typedef CM_Vector2F64 CM_Point2F64;

typedef CM_Vector3F32 CM_Point3F32;
typedef CM_Vector3F64 CM_Point3F64;

/* Midpoint Operations */

CM_Point2F32 CM_Point2_MidpointF32(
    CM_Point2F32 a,
    CM_Point2F32 b
);

CM_Point2F64 CM_Point2_MidpointF64(
    CM_Point2F64 a,
    CM_Point2F64 b
);

CM_Point3F32 CM_Point3_MidpointF32(
    CM_Point3F32 a,
    CM_Point3F32 b
);

CM_Point3F64 CM_Point3_MidpointF64(
    CM_Point3F64 a,
    CM_Point3F64 b
);

#endif
