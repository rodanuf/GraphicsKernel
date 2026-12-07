#pragma once

#include "Window.hpp"
#include <string>
#include <uniq_ptr.hpp>
#include <cstdio>

class WindowManager
{
private:
    uniq_ptr<Window> _window;

public:
    WindowManager();
    WindowManager(const WindowManager&) = delete;
    WindowManager(WindowManager&&) = delete;
    ~WindowManager();

    void Initialize();
    void Terminate();
    void PollEvents() const;

    bool IsWindowOpen() const;
    bool ShouldClose() const;


    double GetTime() const;

    Window& GetWindow();
    const Window& GetWindow() const;
};