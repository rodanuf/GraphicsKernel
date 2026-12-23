add_library(Physics STATIC
    PhysicalEngine.cpp
    Mechanical/MechanicalModel.cpp
    Mechanical/MechanicalSolver.cpp
    GpuCompute/ComputeShader.cpp
)

target_include_directories(Physics PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}
)

target_link_libraries(Physics PUBLIC
    Scene
    Thermal
    Render
)