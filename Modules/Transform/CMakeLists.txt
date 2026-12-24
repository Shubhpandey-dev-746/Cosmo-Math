
add_library(CosmoMathTransform STATIC
    Source/Transform2D.c
    Source/Transform3D.c
)

target_include_directories(CosmoMathTransform
    PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}/Include
)

target_link_libraries(CosmoMathTransform
    PUBLIC
        CosmoMathCore
        CosmoMathScalar
        CosmoMathVector
        CosmoMathMatrix
        CosmoMathQuaternion
)

target_compile_features(CosmoMathTransform
    PUBLIC
        c_std_11
)

set_target_properties(CosmoMathTransform PROPERTIES
    C_STANDARD 11
    C_STANDARD_REQUIRED ON
    C_EXTENSIONS OFF
)
