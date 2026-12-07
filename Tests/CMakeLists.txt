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