#pragma once

#include <GLFW/glfw3.h>
#include <stdexcept>
#include "Input.hpp"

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
    Input _input;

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

    Input& GetInput() noexcept;
    const Input& GetInput() const noexcept;

private:
    static void FramebufferSizeCallback(GLFWwindow* window, int width, int height) noexcept;
    static void KeyCallback(
        GLFWwindow *window,
        int key,
        int scancode,
        int action,
        int mods) noexcept;

    static void MouseButtonCallback(
        GLFWwindow *window,
        int button,
        int action,
        int mods) noexcept;

    static void CursorPositionCallback(
        GLFWwindow *window,
        double x,
        double y) noexcept;

    static void ScrollCallback(
        GLFWwindow *window,
        double xOffset,
        double yOffset) noexcept;

    static void FocusCallback(
        GLFWwindow *window,
        int focused) noexcept;
};