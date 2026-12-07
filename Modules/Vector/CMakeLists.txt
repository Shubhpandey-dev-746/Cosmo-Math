
add_library(CosmoMathVector STATIC
    Source/Vector2.c
    Source/Vector3.c
    Source/Vector4.c
)

if(UNIX)
    target_link_libraries(CosmoMathVector
        PUBLIC
            m
    )
endif()

target_include_directories(CosmoMathVector
    PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}/Include
)

target_link_libraries(CosmoMathVector
    PUBLIC
        CosmoMathCore
)

target_compile_features(CosmoMathVector PUBLIC c_std_11)

set_target_properties(CosmoMathVector PROPERTIES
    C_STANDARD 11
    C_STANDARD_REQUIRED ON
    C_EXTENSIONS OFF
)
