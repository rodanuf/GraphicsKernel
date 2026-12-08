#pragma once

#include <GLFW/glfw3.h>
#include <fixed_array.hpp>

struct ButtonState
{
    bool down = false;
    bool pressed = false;
    bool released = false;
};

struct MousePosition
{
    double x = 0.0;
    double y = 0.0;
};


class Input
{
private:
    fixed_array<ButtonState, GLFW_KEY_LAST + 1> _keys{};

    fixed_array<ButtonState, GLFW_MOUSE_BUTTON_LAST + 1> _mouseButtons{};

    MousePosition _cursorPosition{};
    MousePosition _cursorDelta{};

    double _scrollDelta = 0.0;

    bool _cursorInitialized = false;

public:
    Input() = default;

    bool IsKeyDown(int key) const noexcept;
    bool IsKeyPressed(int key) const noexcept;
    bool IsKeyReleased(int key) const noexcept;
    bool IsMouseButtonDown(int button) const noexcept;
    bool IsMouseButtonPressed(int button) const noexcept;

    MousePosition GetCursorPosition() const noexcept;
    MousePosition GetCursorDelta() const noexcept;

    double GetScrollDelta() const noexcept;

    void OnKey(int key, int action) noexcept;
    void OnMouseButton(int button, int action) noexcept;
    void OnCursorPosition(double x, double y) noexcept;
    void OnScroll(double yOffset) noexcept;
    void OnFocusChanged(bool focused) noexcept;
    void ResetFrame() noexcept;

};