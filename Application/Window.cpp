#include "Window.hpp"

Window::Window() : Window(800, 600, "App") {}

Window::Window(int width, int height, const char* title)
{
    _window = glfwCreateWindow(width, height, title, nullptr, nullptr);
    if (!_window)
    {
        throw std::runtime_error("Failed to create GLFW window");
    }

    glfwMakeContextCurrent(_window);

    glfwSetWindowUserPointer(_window, this);

    glfwGetFramebufferSize(
        _window, 
        &_framebufferSize.width,
        &_framebufferSize.height
    );

    glfwSetFramebufferSizeCallback(_window, &Window::FramebufferSizeCallback);
    glfwSetKeyCallback(_window, &Window::KeyCallback);

    glfwSetMouseButtonCallback(_window, &Window::MouseButtonCallback);

    glfwSetCursorPosCallback(_window, &Window::CursorPositionCallback);

    glfwSetScrollCallback(_window, &Window::ScrollCallback);

    glfwSetWindowFocusCallback(_window, &Window::FocusCallback);
}

Window::~Window()
{
    if (_window)
    {
        glfwSetWindowCloseCallback(_window, nullptr);
        glfwDestroyWindow(_window);
        _window = nullptr;
    }
}

bool Window::ShouldClose() const
{
    return glfwWindowShouldClose(_window);
}

bool Window::IsFramebufferResized() const
{
    return _framebufferResized;
}

void Window::ResetFramebufferResized()
{
    _framebufferResized = false;
}

void Window::Close()
{
    glfwSetWindowShouldClose(_window, GLFW_TRUE);
}

void Window::SwapBuffers()
{
    glfwSwapBuffers(_window);
}

int Window::GetWidth() const
{
    int width, height;
    glfwGetWindowSize(_window, &width, &height);
    return width;
}

int Window::GetHeight() const
{
    int width, height;
    glfwGetWindowSize(_window, &width, &height);
    return height;
}

FramebufferSize Window::GetFramebufferSize() const
{
    return _framebufferSize;
}

GLFWwindow* Window::GetGLFWwindow() const
{
    return _window;
}

Input& Window::GetInput() noexcept
{
    return _input;
}

const Input& Window::GetInput() const noexcept
{
    return _input;
} 

void Window::FramebufferSizeCallback(GLFWwindow* window, int width, int height) noexcept
{
    Window* win = static_cast<Window*>(glfwGetWindowUserPointer(window));
    if (win)
    {
        win->_framebufferResized = true;
        win->_framebufferSize.width = width;
        win->_framebufferSize.height = height;
    }
}

void Window::KeyCallback(
    GLFWwindow *window,
    int key,
    int scancode,
    int action,
    int mods) noexcept
{
    auto *win = static_cast<Window *>(
        glfwGetWindowUserPointer(window));

    if (win)
    {
        win->GetInput().OnKey(key, action);
    }
}

void Window::MouseButtonCallback(
    GLFWwindow *window,
    int button,
    int action,
    int mods) noexcept
{
    auto *win = static_cast<Window *>(
        glfwGetWindowUserPointer(window));
    
    if (win)
    {
        win->GetInput().OnMouseButton(button, action);
    }
}

void Window::CursorPositionCallback(
    GLFWwindow *window,
    double x,
    double y) noexcept
{
    auto *win = static_cast<Window *>(
        glfwGetWindowUserPointer(window));

    if (win)
    {
        win->GetInput().OnCursorPosition(x, y);
    }
}

void Window::ScrollCallback(
    GLFWwindow *window,
    double xOffset,
    double yOffset) noexcept
{
    auto *win = static_cast<Window *>(
        glfwGetWindowUserPointer(window));
    if (win)
    {
        win->GetInput().OnScroll(yOffset);
    }
}

void Window::FocusCallback(
    GLFWwindow *window,
    int focused) noexcept
{
    auto *win = static_cast<Window *>(
        glfwGetWindowUserPointer(window));

    if (win)
    {
        win->GetInput().OnFocusChanged(focused);
    }
}