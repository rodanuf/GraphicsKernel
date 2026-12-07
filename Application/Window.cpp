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