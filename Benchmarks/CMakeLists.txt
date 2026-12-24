
# ============================================================
# Platform Timer Backend
# ============================================================

if(WIN32)
    set(COSMOMATH_BENCHMARK_TIMER_SOURCE
        Core/Source/Platform/Windows/TimerWindows.c
    )
elseif(UNIX)
    set(COSMOMATH_BENCHMARK_TIMER_SOURCE
        Core/Source/Platform/Linux/TimerLinux.c
    )
else()
    message(FATAL_ERROR
        "CosmoMath Benchmark Core: Unsupported platform."
    )
endif()

if(WIN32)
    set(COSMOMATH_BENCHMARK_TIMER_SOURCE
        Core/Source/Platform/Windows/TimerWindows.c
    )

    # Windows CPU backend will be added later.

elseif(UNIX AND NOT APPLE)
    set(COSMOMATH_BENCHMARK_TIMER_SOURCE
        Core/Source/Platform/Linux/TimerLinux.c
    )

    set(COSMOMATH_BENCHMARK_CPU_SOURCE
        Core/Source/Platform/Linux/CPUInfoLinux.c
    )

else()
    message(FATAL_ERROR
        "CosmoMath Benchmark Core: Unsupported platform."
    )
endif()

# ============================================================
# Benchmark Core Library
# ============================================================

add_library(CosmoMathBenchmarkCore STATIC
    ${COSMOMATH_BENCHMARK_TIMER_SOURCE}
    Core/Source/Benchmark.c
    Core/Source/Statistics.c
    Core/Source/Runner.c
    Core/Source/Optimization.c
    Core/Source/CPUInfo.c
    ${COSMOMATH_BENCHMARK_CPU_SOURCE}
)

target_include_directories(CosmoMathBenchmarkCore
    PUBLIC
        Core/Include
)

target_compile_features(CosmoMathBenchmarkCore
    PUBLIC
        c_std_11
)

# ============================================================
# Benchmark Timer Tests
# ============================================================

add_executable(CosmoMathBenchmarkTimerTests
    Core/Source/TimerTests.c
)

target_link_libraries(CosmoMathBenchmarkTimerTests
    PRIVATE
        CosmoMathBenchmarkCore
        m
)

target_compile_features(CosmoMathBenchmarkTimerTests
    PRIVATE
        c_std_11
)

add_test(
    NAME CosmoMathBenchmarkTimerTests
    COMMAND CosmoMathBenchmarkTimerTests
)

# ============================================================
# Benchmark Statistics Tests
# ============================================================

add_executable(CosmoMathBenchmarkStatisticsTests
    Core/Source/StatisticsTests.c
)

target_link_libraries(CosmoMathBenchmarkStatisticsTests
    PRIVATE
        CosmoMathBenchmarkCore
        m
)

target_compile_features(CosmoMathBenchmarkStatisticsTests
    PRIVATE
        c_std_11
)

add_test(
    NAME CosmoMathBenchmarkStatisticsTests
    COMMAND CosmoMathBenchmarkStatisticsTests
)

# ============================================================
# Benchmark Runner Tests
# ============================================================

add_executable(CosmoMathBenchmarkRunnerTests
    Core/Source/RunnerTests.c
)

target_link_libraries(CosmoMathBenchmarkRunnerTests
    PRIVATE
        CosmoMathBenchmarkCore
        m
)

target_compile_features(CosmoMathBenchmarkRunnerTests
    PRIVATE
        c_std_11
)

add_test(
    NAME CosmoMathBenchmarkRunnerTests
    COMMAND CosmoMathBenchmarkRunnerTests
)

# ============================================================
# Benchmark Configuration Tests
# ============================================================

add_executable(CosmoMathBenchmarkConfigTests
    Core/Source/BenchmarkTests.c
)

target_link_libraries(CosmoMathBenchmarkConfigTests
    PRIVATE CosmoMathBenchmarkCore
)

target_compile_features(CosmoMathBenchmarkConfigTests
    PRIVATE c_std_11
)

add_test(
    NAME CosmoMathBenchmarkConfigTests
    COMMAND CosmoMathBenchmarkConfigTests
)

# ============================================================
# Benchmark Optimization Tests
# ============================================================

add_executable(CosmoMathBenchmarkOptimizationTests
    Core/Source/OptimizationTests.c
)

target_link_libraries(CosmoMathBenchmarkOptimizationTests
    PRIVATE CosmoMathBenchmarkCore
)

target_compile_features(CosmoMathBenchmarkOptimizationTests
    PRIVATE c_std_11
)

add_test(
    NAME CosmoMathBenchmarkOptimizationTests
    COMMAND CosmoMathBenchmarkOptimizationTests
)

# ============================================================
# Benchmark CPU Information Tests
# ============================================================

add_executable(CosmoMathBenchmarkCPUInfoTests
    Core/Source/CPUInfoTests.c
)

target_link_libraries(CosmoMathBenchmarkCPUInfoTests
    PRIVATE CosmoMathBenchmarkCore
)

target_compile_features(CosmoMathBenchmarkCPUInfoTests
    PRIVATE c_std_11
)

add_test(
    NAME CosmoMathBenchmarkCPUInfoTests
    COMMAND CosmoMathBenchmarkCPUInfoTests
)

# ============================================================
# Existing Vector Benchmarks
# ============================================================

add_executable(CosmoMathVectorBenchmarks
    VectorBenchmarks.c
)

target_link_libraries(CosmoMathVectorBenchmarks
    PRIVATE
        CosmoMathVector
)

target_compile_features(CosmoMathVectorBenchmarks
    PRIVATE
        c_std_11
)
