#include "WindowManager.hpp"

WindowManager::WindowManager()
    : _window()
{
    glfwSetErrorCallback([](int error, const char* description) {
        std::fprintf(stderr, "GLFW Error (%d): %s\n", error, description);
    });

    if(!glfwInit())
    {
        throw std::runtime_error("Failed to initialize GLFW");
    }

    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 4);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);

    glfwWindowHint(
        GLFW_OPENGL_PROFILE,
        GLFW_OPENGL_CORE_PROFILE
    );

    #ifndef NDEBUG
        glfwWindowHint(
            GLFW_OPENGL_DEBUG_CONTEXT,
            GLFW_TRUE
        );
    #endif
}

WindowManager::~WindowManager()
{
    Terminate();
}

void WindowManager::Initialize()
{
    if (!_window)
    {
        try {
            _window = make_uniq<Window>(800, 600, "Graphics Kernel");
        }
        catch (const std::runtime_error& e)
        {
            std::fprintf(stderr, "Window creation failed: %s\n", e.what());
            throw; // Rethrow the exception after cleanup
        }
    }
}

void WindowManager::Terminate()
{
    if (_window)
    {
        _window->Close();
        _window.clear();
    }
    glfwTerminate();
}

void WindowManager::PollEvents() const
{
    glfwPollEvents();
}

bool WindowManager::IsWindowOpen() const
{
    return _window.get() != nullptr;
}

bool WindowManager::ShouldClose() const
{
    return !_window || _window->ShouldClose();
}

double WindowManager::GetTime() const
{
    return glfwGetTime();
}

Window& WindowManager::GetWindow()
{
    if (_window)
    {
        return *_window;
    }
    else
    {
        throw std::runtime_error("Window is not initialized.");
    }
}

const Window& WindowManager::GetWindow() const
{
    if (_window)
    {
        return *_window;
    }
    else
    {
        throw std::runtime_error("Window is not initialized.");
    }
}