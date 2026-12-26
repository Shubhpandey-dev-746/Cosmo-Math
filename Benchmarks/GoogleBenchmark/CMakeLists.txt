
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
