#pragma once

#include "WindowManager.hpp"
#include <glad/gl.h>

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
    void UpdateFramebuffer();
    void Update(double deltaTime);
    void Render();
};
