add_library(CosmoMathCore STATIC
    Source/Core.c
)

target_include_directories(CosmoMathCore
    PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}/Include
)

target_compile_features(CosmoMathCore PUBLIC c_std_11)

set_target_properties(CosmoMathCore PROPERTIES
    C_STANDARD 11
    C_STANDARD_REQUIRED ON
    C_EXTENSIONS OFF
)
