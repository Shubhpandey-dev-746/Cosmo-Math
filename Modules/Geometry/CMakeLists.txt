
add_library(CosmoMathGeometry INTERFACE)

target_include_directories(CosmoMathGeometry
    INTERFACE
        ${CMAKE_CURRENT_SOURCE_DIR}/Include
)

target_link_libraries(CosmoMathGeometry
    INTERFACE
        CosmoMathVector
        CosmoMathQuaternion
)

target_compile_features(CosmoMathGeometry
    INTERFACE
        c_std_11
)
