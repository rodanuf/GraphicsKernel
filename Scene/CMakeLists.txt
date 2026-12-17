add_library(Scene STATIC
    Material.cpp
    PhysicalBody.cpp
)

target_include_directories(Scene PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}
)

target_link_libraries(Scene PUBLIC
    Thermal
)