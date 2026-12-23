#include <glad/gl.h>
#include "Application.hpp"
#include <cmath>
#include <algorithm>
#include <Mechanical/MechanicalSolver.hpp>
#include <string>

Application::Application()
    : _windowManager(), _renderer(), _engine()
{
    _windowManager.Initialize();

    InitializeOpenGL();

    _camera.RotateOmega(35.0f);
    _camera.RotatePhi(25.0f);
}

void Application::Run()
{
    auto& window = _windowManager.GetWindow();

    constexpr unsigned radial = 32;
    constexpr unsigned axial = 24;
    const RodGeometry geometry{0.35, 2.0};
    const Material material({1000, 1000, 12000, 5000, 0.002, 0});
    shared_ptr<const ThermalBasis> basis(new ThermalBasis(
        geometry.radius, geometry.length, {5, 3, 12}));
    const auto id = _engine.AddBody(PhysicalBody(geometry, material, basis, 20.0));
    auto& body = _engine.GetBody(id);
    const auto cylinderData = CylinderGenerator::Generate(
        geometry.radius, geometry.length, radial, axial);
    MechanicalSolver solver(body, cylinderData, radial, axial);

    bool heating = true;
    bool paused = false;
    double phi = 0.0;
    double z = 0.35;
    constexpr double power = 900000;
    body.SetSurfaceHeater(power, phi, z, 0.22);

    Mesh cylinder(cylinderData);

    ShaderProgram shader(
        "Render/Shaders/Thermal.vert",
        "Render/Shaders/Thermal.frag"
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

    _lastFrameTime = _windowManager.GetTime();

    constexpr double physicsDt = 0.01;
    double accumulator = 0.0;

    while (_windowManager.IsWindowOpen() && !_windowManager.ShouldClose())
    {

        if (window.ShouldClose())
        {
            break;
        }

        const double currentTime = _windowManager.GetTime();
        _deltaTime = currentTime - _lastFrameTime;
        _lastFrameTime = currentTime;
        
        window.GetInput().ResetFrame();
        _windowManager.PollEvents();
        ProcessInput();

        const auto& input = window.GetInput();
        if (input.IsKeyPressed(GLFW_KEY_SPACE)) paused = !paused;
        const double frame = std::clamp(_deltaTime, 0.0, 0.1);
        const int turn = input.IsKeyDown(GLFW_KEY_RIGHT) - input.IsKeyDown(GLFW_KEY_LEFT);
        const int slide = input.IsKeyDown(GLFW_KEY_UP) - input.IsKeyDown(GLFW_KEY_DOWN);
        const bool toggle = input.IsKeyPressed(GLFW_KEY_H);
        if (toggle) heating = !heating;
        if (toggle || turn || slide)
        {
            phi += turn * frame * 2.0;
            z = std::clamp(z + slide * frame, -geometry.length / 2, geometry.length / 2);
            if (heating) body.SetSurfaceHeater(power, phi, z, 0.22);
            else body.ClearHeater();
        }

        if (input.IsKeyPressed(GLFW_KEY_R))
        {
            body.GetThermalState().Reset(20.0, _engine.GetSimulationTime());
            solver.Reset(body, cylinderData, radial, axial);
            accumulator = 0.0;
        }
        if (!paused) accumulator += frame;
        while (accumulator >= physicsDt)
        {
            _engine.Step(physicsDt);
            solver.Step(body.GetThermalState(), physicsDt,
                        input.IsKeyDown(GLFW_KEY_B) ? 0.025f : 0.0f);
            accumulator -= physicsDt;
        }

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

        _renderer.Clear(0.1f, 0.15f, 0.2f);

        const int mean = static_cast<int>(body.GetThermalState().GetCoefficient(0));
        const std::string title = "GraphicsKernel | mean " + std::to_string(mean)
            + " C | H: heat " + (heating ? "ON" : "OFF")
            + " | arrows: move | R: reset | B: bend | Space: " + (paused ? "resume" : "pause");
        glfwSetWindowTitle(window.GetGLFWwindow(), title.c_str());
        solver.BindMesh();
        _renderer.Draw(cylinder, shader);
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