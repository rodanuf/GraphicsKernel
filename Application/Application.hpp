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

class Application
{
private:
    WindowManager _windowManager;
    // Camera _camera;
    // Scene _scene;
    // Renderer _renderer;

    double _deltaTime = 0.0;
    double _lastFrameTime = 0.0;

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
