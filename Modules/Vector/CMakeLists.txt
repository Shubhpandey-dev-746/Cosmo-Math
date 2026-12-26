
add_library(CosmoMathVector STATIC
    Source/Vector2.c
    Source/Vector3.c
    Source/Vector4.c
    Source/SIMD/VectorSIMD.c
    Source/SIMD/Scalar/VectorSIMDScalar.c
)

if(WIN32)
    target_sources(CosmoMathVector PRIVATE
        Source/SIMD/Platform/Windows/VectorSIMDPlatformWindows.c
    )
elseif(CMAKE_SYSTEM_NAME STREQUAL "Linux")
    target_sources(CosmoMathVector PRIVATE
        Source/SIMD/Platform/Linux/VectorSIMDPlatformLinux.c
    )
endif()

if(UNIX)
    target_link_libraries(CosmoMathVector
        PUBLIC
            m
    )
endif()

target_include_directories(CosmoMathVector
    PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}/Include
    PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}/Source/SIMD
)

target_link_libraries(CosmoMathVector
    PUBLIC
        CosmoMathCore
)

target_compile_definitions(CosmoMathVector
    PRIVATE
        COSMOMATH_VECTOR_SIMD_${COSMOMATH_VECTOR_SIMD}=1
)

target_compile_features(CosmoMathVector PUBLIC c_std_11)

set_target_properties(CosmoMathVector PROPERTIES
    C_STANDARD 11
    C_STANDARD_REQUIRED ON
    C_EXTENSIONS OFF
)
