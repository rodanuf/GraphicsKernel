#include <glad/gl.h>
#include "Application.hpp"
#include <cmath>
#include <algorithm>


Application::Application()
    : _windowManager()
{
    _windowManager.Initialize();

    InitializeOpenGL();

    _camera.RotateOmega(35.0f);
    _camera.RotatePhi(25.0f);
}

void Application::Run()
{
    auto& window = _windowManager.GetWindow();

    const Vertex vertices[] = {
        // Задняя грань (z = -0.5)
        {{-0.5f, -0.5f, -0.5f}}, // 0
        {{0.5f, -0.5f, -0.5f}},  // 1
        {{0.5f, 0.5f, -0.5f}},   // 2
        {{-0.5f, 0.5f, -0.5f}},  // 3

        // Передняя грань (z = 0.5)
        {{-0.5f, -0.5f, 0.5f}}, // 4
        {{0.5f, -0.5f, 0.5f}},  // 5
        {{0.5f, 0.5f, 0.5f}},   // 6
        {{-0.5f, 0.5f, 0.5f}}   // 7
    };

    const auto cylinderData =
        CylinderGenerator::Generate(
            0.35f,
            2.0f,
            32,
            12);

    Mesh cylinder(cylinderData);

    const GLuint indices[] = {
        // Задняя грань
        0, 3, 2,
        2, 1, 0,

        // Передняя грань
        4, 5, 6,
        6, 7, 4,

        // Левая грань
        0, 4, 7,
        7, 3, 0,

        // Правая грань
        1, 2, 6,
        6, 5, 1,

        // Нижняя грань
        0, 1, 5,
        5, 4, 0,

        // Верхняя грань
        3, 7, 6,
        6, 2, 3
    };

    ShaderProgram shader(
        "Render/Shaders/Basic.vert",
        "Render/Shaders/Basic.frag"
    );

    using Mat4 = Matrix<float, 4, 4>;

    const Mat4 model = Mat4::GetIdentity();
    Mat4 view = _camera.GetViewMatrix();

    const auto [width, height] =
        window.GetFramebufferSize();

    const float aspect = (width > 0 && height > 0)
                             ? static_cast<float>(width) / height
                             : 1.0f;

    Mat4 projection = Camera::GetPerspective(
        _fovY,
        aspect,
        0.1f,
        100.0f);

    shader.SetMat4("uModel", model);
    shader.SetMat4("uView", view);
    shader.SetMat4("uProjection", projection);

    Mesh cube(vertices, indices);

    cube.Bind();

    Renderer renderer;

    _lastFrameTime = _windowManager.GetTime();

    bool firstFrame = true;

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

        window.GetInput().ResetFrame();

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

        if (resized)
        {
            projection = Camera::GetPerspective(
                _fovY,
                static_cast<float>(width) / height,
                0.1f,
                100.0f);

            shader.SetMat4("uProjection", projection);
        }

        view = _camera.GetViewMatrix();

        shader.SetMat4("uView", view);

        renderer.Clear(0.1f, 0.15f, 0.2f);

        renderer.Draw(cylinder, shader);
        // TODO: Investigate framebuffer presentation issues on Windows.
        // Temporary workaround for rendering freezes after window resizing.
        if (resized)
        {
            glFinish();
        }
        window.SwapBuffers();

        firstFrame = false;
    }
}

void Application::InitializeOpenGL()
{
    const int version = gladLoadGL(glfwGetProcAddress);
    glfwSwapInterval(0);

    if (version == 0)
    {
        throw std::runtime_error("Failed to initialize OpenGL context.");
    }

    if (!GLAD_GL_VERSION_4_3)
    {
        throw std::runtime_error("OpenGL 4.3 is not supported.");
    }

    glEnable(GL_DEBUG_OUTPUT);

    glEnable(GL_DEBUG_OUTPUT_SYNCHRONOUS);

    glEnable(GL_DEPTH_TEST);
    glDepthFunc(GL_LESS);

    glDisable(GL_CULL_FACE);

    glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);
}

void Application::ProcessInput()
{
    auto& window = _windowManager.GetWindow();
    GLFWwindow* glfwWindow = window.GetGLFWwindow();

    auto &input = window.GetInput();

    const auto delta = input.GetCursorDelta();

    if (input.IsKeyPressed(GLFW_KEY_ESCAPE))
    {
        window.Close();
        return;
    }

    if (input.IsMouseButtonDown(GLFW_MOUSE_BUTTON_LEFT))
    {
        _camera.RotateOmega(
            static_cast<float>(-delta.x * _mouseSensitivity));

        _camera.RotatePhi(
            static_cast<float>(-delta.y * _mouseSensitivity));
    }

    const double scroll = input.GetScrollDelta();

    if (scroll != 0.0)
    {
        const float coefficient = std::exp(
            -_zoomSensitivity * static_cast<float>(scroll));

        _camera.Zoom(coefficient);
        _camera.SetRadius(
            std::clamp(_camera.GetRadius(), 1.2f, 50.0f));
    }

    if (input.IsMouseButtonDown(GLFW_MOUSE_BUTTON_RIGHT))
    {
        const int height = window.GetHeight();

        if (height > 0)
        {
            _camera.Pan(
                static_cast<float>(delta.x),
                static_cast<float>(delta.y),
                _fovY,
                height);
        }
    }

    if (input.IsKeyPressed(GLFW_KEY_F))
    {
        _camera.SetRadius(3.0f);

        _camera.SetTarget(
            Vec<float, 3>{0.0f, 0.0f, 0.0f});

        _camera.SetOmega(0.0f);
        _camera.SetPhi(0.0f);

        _camera.RotateOmega(35.0f);
        _camera.RotatePhi(25.0f);
    }

    if (input.IsKeyPressed(GLFW_KEY_TAB))
    {
        _wireframe = !_wireframe;

        glPolygonMode(
            GL_FRONT_AND_BACK,
            _wireframe ? GL_LINE : GL_FILL);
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

void Application::Render(const ShaderProgram& shader, const VertexArray& vao, const IndexBuffer& ebo)
{
    glClearColor(0.1f, 0.15f, 0.2f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT);

    shader.Bind();
    vao.Bind();

    glPolygonMode(GL_FRONT_AND_BACK, GL_LINE);

    glDrawElements(
        GL_TRIANGLES,
        ebo.GetCount(),
        GL_UNSIGNED_INT,
        nullptr
    );

}