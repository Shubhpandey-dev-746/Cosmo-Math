
add_executable(CosmoMathVectorBenchmarks
    VectorBenchmarks.c
)

target_link_libraries(CosmoMathVectorBenchmarks
    PRIVATE CosmoMathVector
)

target_compile_features(CosmoMathVectorBenchmarks
    PRIVATE c_std_11
)
