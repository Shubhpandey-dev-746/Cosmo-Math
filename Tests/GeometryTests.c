
#include <assert.h>

#include "CosmoMath/Geometry/Geometry.h"

int main(void)
{
    /* Point */
    CM_Point2F32 point2 = {1.0f, 2.0f};
    CM_Point3F32 point3 = {1.0f, 2.0f, 3.0f};

    assert(point2.x == 1.0f);
    assert(point3.z == 3.0f);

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
