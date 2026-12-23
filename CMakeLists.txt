cmake_minimum_required(VERSION 3.24)
project(GraphicsKernel LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

include(FetchContent)
option(BUILD_TESTING "Build unit tests" OFF)
include(CTest)


set(GLFW_BUILD_DOCS OFF CACHE BOOL "" FORCE)
set(GLFW_BUILD_TESTS OFF CACHE BOOL "" FORCE)
set(GLFW_BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)
set(GLFW_INSTALL OFF CACHE BOOL "" FORCE)

if(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/ThirdParty/glfw/CMakeLists.txt")
    add_subdirectory(ThirdParty/glfw)
    add_library(glad_gl_core_43 STATIC ThirdParty/glad/src/gl.c)
    target_include_directories(glad_gl_core_43 PUBLIC ThirdParty/glad/include)
    target_link_libraries(glad_gl_core_43 PUBLIC ${CMAKE_DL_LIBS})
    set(lab3_2ndsem_SOURCE_DIR "${CMAKE_CURRENT_SOURCE_DIR}/ThirdParty/lab3_2ndsem")
    set(pointers_SOURCE_DIR "${CMAKE_CURRENT_SOURCE_DIR}/ThirdParty/pointers")
else()
FetchContent_Declare(
    glfw
    GIT_REPOSITORY https://github.com/glfw/glfw.git
    GIT_TAG 3.4
)

FetchContent_MakeAvailable(glfw)

FetchContent_Declare(
    glad
    GIT_REPOSITORY https://github.com/Dav1dde/glad.git
    GIT_TAG v2.0.6
    SOURCE_SUBDIR cmake
)

FetchContent_MakeAvailable(glad)

glad_add_library(
    glad_gl_core_43
    STATIC
    REPRODUCIBLE
    API gl:core=4.3
)


FetchContent_Declare(
    lab3_2ndsem
    GIT_REPOSITORY https://github.com/rodanuf/lab3_2ndsem
    GIT_TAG main
    SOURCE_SUBDIR _unused
)

FetchContent_Declare(
    pointers
    GIT_REPOSITORY https://github.com/rodanuf/pointers
    GIT_TAG main
    SOURCE_SUBDIR _unused
)

FetchContent_MakeAvailable(lab3_2ndsem pointers)
endif()

add_library(lab3_2ndsem INTERFACE)

target_include_directories(lab3_2ndsem INTERFACE
    ${lab3_2ndsem_SOURCE_DIR}/headers
)

add_library(pointers INTERFACE)

target_include_directories(pointers INTERFACE
    ${pointers_SOURCE_DIR}
)

add_library(Mathlib STATIC
    Mathlib/CylinderGenerator.cpp
)

target_include_directories(Mathlib PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/Mathlib/hdrs
)

target_compile_features(Mathlib PUBLIC

    cxx_std_20
)

target_link_libraries(Mathlib PUBLIC

    lab3_2ndsem
    pointers
)

add_library(Camera STATIC
    Camera/Camera.cpp
)

target_include_directories(Camera PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/Camera
)

target_link_libraries(Camera PUBLIC
    Mathlib
)

add_library(Render STATIC
    Render/Shader.cpp
    Render/VertexArray.cpp
    Render/VertexBuffer.cpp
    Render/IndexBuffer.cpp
    Render/Mesh.cpp
    Render/Render.cpp
)

target_include_directories(Render PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/Render
)

target_link_libraries(Render PUBLIC
    glad_gl_core_43
    Mathlib
)

target_compile_definitions(Render PUBLIC
    GLFW_INCLUDE_NONE
)

target_compile_features(Render PUBLIC cxx_std_20)

add_subdirectory(Physics/Thermal)
add_subdirectory(Scene)
add_subdirectory(Physics)

add_library(GraphicsKernel INTERFACE)

target_link_libraries(GraphicsKernel INTERFACE
    Mathlib
    Camera
    Render
    Physics
    Scene
)

if (BUILD_TESTING)
    add_subdirectory(Tests)
endif()

add_executable(GraphicsKernelApp
    Application/main.cpp
    Application/Application.cpp
    Application/Window.cpp
    Application/WindowManager.cpp
    Application/Input.cpp
)

target_link_libraries(GraphicsKernelApp PRIVATE
    GraphicsKernel
    glfw
    glad_gl_core_43
)

target_compile_definitions(GraphicsKernelApp PRIVATE
    GLFW_INCLUDE_NONE
)
foreach(directory Render/Shaders Physics/Shaders)
    add_custom_command(TARGET GraphicsKernelApp POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_directory
            "${CMAKE_CURRENT_SOURCE_DIR}/${directory}"
            "$<TARGET_FILE_DIR:GraphicsKernelApp>/${directory}")
endforeach()
