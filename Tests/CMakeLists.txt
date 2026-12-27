
add_executable(CosmoMathCoreTests
    CoreTypesTests.c
)

target_link_libraries(CosmoMathCoreTests
    PRIVATE
        CosmoMathCore
)

add_test(
    NAME CosmoMath.Core.Types
    COMMAND CosmoMathCoreTests
)


add_executable(CosmoMathScalarTests
    ScalarTests.c
)

target_link_libraries(CosmoMathScalarTests
    PRIVATE
        CosmoMathScalar
)

add_test(
    NAME CosmoMath.Scalar
    COMMAND CosmoMathScalarTests
)


add_executable(CosmoMathVectorTests
    VectorTests.c
)

target_link_libraries(CosmoMathVectorTests
    PRIVATE
        CosmoMathVector
)

add_test(
    NAME CosmoMath.Vector
    COMMAND CosmoMathVectorTests
)

add_executable(CosmoMathMatrixTests
    MatrixTests.c
)

target_link_libraries(CosmoMathMatrixTests
    PRIVATE
        CosmoMathMatrix
)

add_test(
    NAME CosmoMath.Matrix
    COMMAND CosmoMathMatrixTests
)

add_executable(CosmoMathQuaternionTests
    QuaternionTests.c
)

target_link_libraries(CosmoMathQuaternionTests
    PRIVATE
        CosmoMathQuaternion
)

add_test(
    NAME CosmoMath.Quaternion
    COMMAND CosmoMathQuaternionTests
)

add_executable(CosmoMathGeometryTests
    GeometryTests.c
)

target_link_libraries(CosmoMathGeometryTests
    PRIVATE
        CosmoMathGeometry
)

add_test(
    NAME CosmoMath.Geometry
    COMMAND CosmoMathGeometryTests
)

add_executable(CosmoMathTransformTests
    TransformTests.c
)

target_link_libraries(CosmoMathTransformTests
    PRIVATE
        CosmoMathTransform
)

add_test(
    NAME CosmoMath.Transform
    COMMAND CosmoMathTransformTests
)

add_executable(CosmoMathVectorSIMDTests
    VectorSIMDTests.c
)

target_include_directories(CosmoMathVectorSIMDTests
    PRIVATE
        ${PROJECT_SOURCE_DIR}/Modules/Vector/Source/SIMD
)

target_link_libraries(CosmoMathVectorSIMDTests
    PRIVATE
        CosmoMathVector
)

if(
    CMAKE_SYSTEM_PROCESSOR MATCHES "^(x86_64|AMD64|amd64|x64)$"
    OR CMAKE_GENERATOR_PLATFORM MATCHES "^(Win32|x64)$"
)
    target_compile_definitions(CosmoMathVectorSIMDTests
        PRIVATE
            COSMOMATH_VECTOR_SIMD_X86=1
    )
endif()

add_test(
    NAME CosmoMath.Vector.SIMD
    COMMAND CosmoMathVectorSIMDTests
)