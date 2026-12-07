#pragma once

#include <GLFW/glfw3.h>
#include <stdexcept>

struct FramebufferSize
{
    int width = 0;
    int height = 0;
};

class Window
{
private:
    GLFWwindow* _window;
    bool _framebufferResized = true;
    FramebufferSize _framebufferSize{};

public:
    Window();
    Window(const Window&) = delete;
    Window(Window&&) = delete;
    Window(int width, int height, const char* title = "App");
    ~Window();

    bool ShouldClose() const;
    bool IsFramebufferResized() const;

    void ResetFramebufferResized();
    void Close();
    void SwapBuffers();

    int GetWidth() const;
    int GetHeight() const;
    FramebufferSize GetFramebufferSize() const;

    GLFWwindow* GetGLFWwindow() const;

private:
    static void FramebufferSizeCallback(GLFWwindow* window, int width, int height) noexcept;
};