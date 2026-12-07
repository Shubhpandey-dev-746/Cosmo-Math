add_library(CosmoMathScalar STATIC
    Source/Scalar.c
)

target_include_directories(CosmoMathScalar
    PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}/Include
)

target_link_libraries(CosmoMathScalar
    PUBLIC
        CosmoMathCore
)

target_compile_features(CosmoMathScalar PUBLIC c_std_11)

set_target_properties(CosmoMathScalar PROPERTIES
    C_STANDARD 11
    C_STANDARD_REQUIRED ON
    C_EXTENSIONS OFF
)

if(UNIX)
    target_link_libraries(CosmoMathScalar PUBLIC m)
endif()
