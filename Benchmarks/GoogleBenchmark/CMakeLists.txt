
# ============================================================
# Scalar Benchmarks
# ============================================================

add_executable(CosmoMathScalarBenchmarks
    Scalar/ScalarBenchmarks.cpp
)

target_link_libraries(CosmoMathScalarBenchmarks
    PRIVATE
        CosmoMathScalar
        benchmark::benchmark
)

target_compile_features(CosmoMathScalarBenchmarks
    PRIVATE
        cxx_std_17
)

# ============================================================
# Vector2 Benchmarks
# ============================================================

add_executable(CosmoMathVector2Benchmarks
    Vector/Vector2Benchmarks.cpp
)

target_link_libraries(CosmoMathVector2Benchmarks
    PRIVATE
        CosmoMathVector
        benchmark::benchmark
)

target_compile_features(CosmoMathVector2Benchmarks
    PRIVATE
        cxx_std_17
)

target_include_directories(CosmoMathVector2Benchmarks
    PRIVATE
        ${CMAKE_SOURCE_DIR}/Modules/Vector/Source/SIMD
)

# ============================================================
# Vector3 Benchmarks
# ============================================================

add_executable(CosmoMathVector3Benchmarks
    Vector/Vector3Benchmarks.cpp
)

target_link_libraries(CosmoMathVector3Benchmarks
    PRIVATE
        CosmoMathVector
        benchmark::benchmark
)

target_compile_features(CosmoMathVector3Benchmarks
    PRIVATE
        cxx_std_17
)

if(WIN32 AND MSVC AND COSMOMATH_BUILD_BENCHMARKS)

    set(_COSMOMATH_LTO_TARGETS
        CosmoMathScalarBenchmarks
        CosmoMathVector2Benchmarks
        CosmoMathVector3Benchmarks
    )

    foreach(target IN LISTS _COSMOMATH_LTO_TARGETS)
        set_property(TARGET ${target} PROPERTY
            INTERPROCEDURAL_OPTIMIZATION_RELEASE TRUE
        )
    endforeach()

endif()
