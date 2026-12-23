
add_library(CosmoMathGeometry STATIC

    Source/Point.c
    Source/Line.c
    Source/Ray.c
    Source/Sphere.c
    Source/Plane.c
    Source/Circle.c
    Source/AABB.c
    Source/OBB.c
    Source/Triangle.c
)

target_include_directories(CosmoMathGeometry
    PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}/Include
)

target_link_libraries(CosmoMathGeometry
    PUBLIC
        CosmoMathVector
        CosmoMathQuaternion
)

target_compile_features(CosmoMathGeometry
    PUBLIC
        c_std_11
)
