#pragma once

#include "WindowManager.hpp"
#include <Shader.hpp>
#include <VertexArray.hpp>
#include <IndexBuffer.hpp>
#include <VertexBuffer.hpp>
#include <Mesh.hpp>
#include <Render.hpp>
#include <glad/gl.h>
#include <Camera.hpp>
#include "Window.hpp"
#include <CylinderGenerator.hpp>
#include <PhysicalEngine.hpp>

class Application
{
private:
    WindowManager _windowManager;
    Camera _camera{3.0f, 0.0f, 0.0f};
    // Scene _scene;
    Renderer _renderer;
    PhysicalEngine _engine;

    double _deltaTime = 0.0;
    double _lastFrameTime = 0.0;

    bool _wireframe = false;

    float _mouseSensitivity = 0.25f;
    float _zoomSensitivity = 0.15f;

    float _fovY = 45.0f;

public:
    Application();
    ~Application() = default;

    void Run();

private:
    void InitializeOpenGL();
    void ProcessInput();
    bool UpdateFramebuffer();
    void Update(double deltaTime);
    void Render(const ShaderProgram& shader, const VertexArray& vao, const IndexBuffer& ebo);
};
