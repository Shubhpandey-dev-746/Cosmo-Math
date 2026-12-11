
add_library(CosmoMathMatrix STATIC
    Source/Matrix2.c
    Source/Matrix3.c
    Source/Matrix4.c
)

target_include_directories(CosmoMathMatrix
    PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}/Include
)

target_link_libraries(CosmoMathMatrix
    PUBLIC
        CosmoMathCore
        CosmoMathVector
)

target_compile_features(CosmoMathMatrix PUBLIC c_std_11)

set_target_properties(CosmoMathMatrix PROPERTIES
    C_STANDARD 11
    C_STANDARD_REQUIRED ON
    C_EXTENSIONS OFF
)
