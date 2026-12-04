#pragma once

class Window
{
private:
    GLFWwindow* _window;

public:
    Window();
    ~Window();

    bool ShouldClose() const;
    
    void Close();
    void SwapBuffers();
    void PollEvents();

    int GetWidth() const;
    int GetHeight() const;
    int GetFramebufferSize() const;

    GLFWwindow* GetGLFWwindow() const;
};