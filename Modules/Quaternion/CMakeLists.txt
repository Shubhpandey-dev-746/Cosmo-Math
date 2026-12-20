
add_library(CosmoMathQuaternion STATIC
    Source/Quaternion.c
)

target_include_directories(CosmoMathQuaternion
    PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}/Include
)

target_link_libraries(CosmoMathQuaternion
    PUBLIC
        CosmoMathCore
        CosmoMathVector
)

target_compile_features(CosmoMathQuaternion PUBLIC c_std_11)

set_target_properties(CosmoMathQuaternion PROPERTIES
    C_STANDARD 11
    C_STANDARD_REQUIRED ON
    C_EXTENSIONS OFF
)
