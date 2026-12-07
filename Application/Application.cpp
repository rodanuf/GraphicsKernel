#include <glad/gl.h>
#include "Application.hpp"

Application::Application()
    : _windowManager()
{
    _windowManager.Initialize();

    InitializeOpenGL();
}

void Application::Run()
{
    auto& window = _windowManager.GetWindow();

    _lastFrameTime = _windowManager.GetTime();

    while (_windowManager.IsWindowOpen() && !_windowManager.ShouldClose())
    {
        _windowManager.PollEvents();

        if (window.ShouldClose())
        {
            break;
        }

        const double currentTime = _windowManager.GetTime();
        _deltaTime = currentTime - _lastFrameTime;
        _lastFrameTime = currentTime;

        ProcessInput();

        if (window.ShouldClose())
        {
            break;
        }

        UpdateFramebuffer();
        Update(_deltaTime);

        const auto [width, height] = window.GetFramebufferSize();
        if (width > 0 && height > 0)
        {
            Render();
            window.SwapBuffers();
        }
    }
}

void Application::InitializeOpenGL()
{
    const int version = gladLoadGL(glfwGetProcAddress);

    if (version == 0)
    {
        throw std::runtime_error("Failed to initialize OpenGL context.");
    }

    if (!GLAD_GL_VERSION_4_3)
    {
        throw std::runtime_error("OpenGL 4.3 is not supported.");
    }

}

void Application::ProcessInput()
{
    auto& window = _windowManager.GetWindow();
    GLFWwindow* glfwWindow = window.GetGLFWwindow();

    if (glfwGetKey(glfwWindow, GLFW_KEY_ESCAPE) == GLFW_PRESS)
    {
        window.Close();
    }
}

void Application::UpdateFramebuffer()
{
    auto& window = _windowManager.GetWindow();
    if (!window.IsFramebufferResized())
    {
        return;
    }

    const auto [width, height] = window.GetFramebufferSize();

    if (width == 0 || height == 0)
    {
        return;
    }

    glViewport(0, 0, width, height);
    window.ResetFramebufferResized();
}

void Application::Update(double deltaTime)
{
    // Update your application state here
}

void Application::Render()
{
    glClearColor(0.1f, 0.15f, 0.2f, 1.0f);

    glClear(GL_COLOR_BUFFER_BIT);
}