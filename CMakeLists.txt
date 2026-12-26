
cmake_minimum_required(VERSION 3.25)

project(CosmoMath
    VERSION 0.1.0
    DESCRIPTION "A modular mathematics library for simulations, space games and AI."
    LANGUAGES C
)

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_C_EXTENSIONS OFF)

option(COSMOMATH_BUILD_TESTS "Build CosmoMath tests" ON)
option(COSMOMATH_BUILD_BENCHMARKS "Build benchmarks" OFF)
option(COSMOMATH_BUILD_EXAMPLES "Build examples" ON)

include(CTest)

add_subdirectory(Modules/Core)
add_subdirectory(Modules/Scalar)
add_subdirectory(Modules/Vector)
add_subdirectory(Modules/Matrix)
add_subdirectory(Modules/Quaternion)
add_subdirectory(Modules/Geometry)
add_subdirectory(Modules/Transform)

if(COSMOMATH_BUILD_BENCHMARKS)
    enable_language(CXX)
    add_subdirectory(Benchmarks)
endif()

if(BUILD_TESTING AND COSMOMATH_BUILD_TESTS)
    add_subdirectory(Tests)
endif()
