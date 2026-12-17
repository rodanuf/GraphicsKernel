add_library(Thermal STATIC
    ThermalMode.cpp
    ThermalBasis.cpp
    ThermalState.cpp
    TimeSolver.cpp
    TemperatureField.cpp
    Bessel.cpp
)

target_include_directories(Thermal PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}
)

target_link_libraries(Thermal PUBLIC
    Mathlib
)