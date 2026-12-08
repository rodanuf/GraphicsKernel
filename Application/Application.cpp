#include <glad/gl.h>
#include "Application.hpp"
#include <iostream>

Application::Application()
    : _windowManager()
{
    _windowManager.Initialize();

    InitializeOpenGL();
}

void Application::Run()
{
    auto& window = _windowManager.GetWindow();

    const float vertices[] = {
        -0.5f, -0.5f, 0.0f,
        0.5f, -0.5f, 0.0f,
        0.0f, 0.5f, 0.0f
    };

    ShaderProgram shader(
        "Render/Shaders/Basic.vert",
        "Render/Shaders/Basic.frag"
    );

    VertexBuffer vbo(vertices, sizeof(vertices));

    VertexArray vao;

    vao.AddAttribute(
        vbo,
        0,
        3,
        GL_FLOAT,
        GL_FALSE,
        3 * sizeof(float),
        0
    );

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

        const bool resized = UpdateFramebuffer();
        Update(_deltaTime);

        const auto [width, height] = window.GetFramebufferSize();
        if (width <= 0 || height <= 0)
        {
            glfwWaitEventsTimeout(0.1);

            _lastFrameTime = _windowManager.GetTime();

            continue;
        }

        Render(shader, vao);
// TODO: Investigate framebuffer presentation issues on Windows.
// Temporary workaround for rendering freezes after window resizing.
        if (resized)
        {
            glFinish();
        }
        window.SwapBuffers();
    }
}

void Application::InitializeOpenGL()
{
    const int version = gladLoadGL(glfwGetProcAddress);
    glfwSwapInterval(1);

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

bool Application::UpdateFramebuffer()
{
    auto& window = _windowManager.GetWindow();
    if (!window.IsFramebufferResized())
    {
        return false;
    }

    const auto [width, height] = window.GetFramebufferSize();

    if (width <= 0 || height <= 0)
    {
        return false;
    }

    glViewport(0, 0, width, height);
    window.ResetFramebufferResized();
    return true;
}

void Application::Update(double deltaTime)
{
    // Update your application state here
}

void Application::Render(const ShaderProgram& shader, const VertexArray& vao)
{
    glClearColor(0.1f, 0.15f, 0.2f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT);

    shader.Bind();
    vao.Bind();

    glDrawArrays(GL_TRIANGLES, 0, 3);
}