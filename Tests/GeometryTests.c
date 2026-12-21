
#include <assert.h>
#include <float.h>

#include "CosmoMath/Geometry/Geometry.h"

int main(void)
{
    /* Point */
    CM_Point2F32 point2 = {1.0f, 2.0f};
    CM_Point3F32 point3 = {1.0f, 2.0f, 3.0f};

    assert(point2.x == 1.0f);
    assert(point3.z == 3.0f);

    /* Point Midpoint F32 */

    CM_Point2F32 midpoint2f32 = CM_Point2_MidpointF32(
        (CM_Point2F32){2.0f, 4.0f},
        (CM_Point2F32){6.0f, 8.0f}
    );

    assert(midpoint2f32.x == 4.0f);
    assert(midpoint2f32.y == 6.0f);

    CM_Point3F32 midpoint3f32 = CM_Point3_MidpointF32(
        (CM_Point3F32){2.0f, 4.0f, 6.0f},
        (CM_Point3F32){6.0f, 8.0f, 10.0f}
    );

    assert(midpoint3f32.x == 4.0f);
    assert(midpoint3f32.y == 6.0f);
    assert(midpoint3f32.z == 8.0f);

    /* Point Midpoint F64 */

    CM_Point2F64 midpoint2f64 = CM_Point2_MidpointF64(
        (CM_Point2F64){-2.0, -4.0},
        (CM_Point2F64){6.0, 8.0}
    );

    assert(midpoint2f64.x == 2.0);
    assert(midpoint2f64.y == 2.0);

    CM_Point3F64 midpoint3f64 = CM_Point3_MidpointF64(
        (CM_Point3F64){-2.0, 4.0, -6.0},
        (CM_Point3F64){6.0, 8.0, 10.0}
    );

    assert(midpoint3f64.x == 2.0);
    assert(midpoint3f64.y == 6.0);
    assert(midpoint3f64.z == 2.0);

    /* Point Midpoint Extreme F32 */

    CM_Point2F32 extreme2f32 = CM_Point2_MidpointF32(
        (CM_Point2F32){FLT_MAX, -FLT_MAX},
        (CM_Point2F32){FLT_MAX, FLT_MAX}
    );

    assert(extreme2f32.x == FLT_MAX);
    assert(extreme2f32.y == 0.0f);

    /* Point Midpoint Extreme F64 */

    CM_Point2F64 extreme2f64 = CM_Point2_MidpointF64(
        (CM_Point2F64){DBL_MAX, -DBL_MAX},
        (CM_Point2F64){DBL_MAX, DBL_MAX}
    );

    assert(extreme2f64.x == DBL_MAX);
    assert(extreme2f64.y == 0.0);

    /* Line */
    CM_Line2F32 line2 = {
        {0.0f, 0.0f},
        {1.0f, 0.0f}
    };

    assert(line2.direction.x == 1.0f);

    /* Ray */
    CM_Ray3F32 ray3 = {
        {0.0f, 0.0f, 0.0f},
        {0.0f, 0.0f, 1.0f}
    };

    assert(ray3.direction.z == 1.0f);

    /* Plane */
    CM_PlaneF32 plane = {
        {0.0f, 0.0f, 0.0f},
        {0.0f, 1.0f, 0.0f}
    };

    assert(plane.normal.y == 1.0f);

    /* Triangle */
    CM_Triangle2F32 triangle = {
        {0.0f, 0.0f},
        {1.0f, 0.0f},
        {0.0f, 1.0f}
    };

    assert(triangle.c.y == 1.0f);

    /* Circle */
    CM_CircleF32 circle = {
        {0.0f, 0.0f},
        5.0f
    };

    assert(circle.radius == 5.0f);

    /* Sphere */
    CM_SphereF32 sphere = {
        {0.0f, 0.0f, 0.0f},
        3.0f
    };

    assert(sphere.radius == 3.0f);

    /* AABB */
    CM_AABB3F32 aabb = {
        {-1.0f, -1.0f, -1.0f},
        {1.0f, 1.0f, 1.0f}
    };

    assert(aabb.max.x == 1.0f);

    /* OBB */
    CM_OBB3F32 obb = {
        {0.0f, 0.0f, 0.0f},
        {1.0f, 1.0f, 1.0f},
        {0.0f, 0.0f, 0.0f, 1.0f}
    };

    assert(obb.orientation.w == 1.0f);

    return 0;
}
