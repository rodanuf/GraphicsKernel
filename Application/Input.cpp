#include "Input.hpp"

bool Input::IsKeyDown(int key) const noexcept
{
    return _keys[key].down;
}

bool Input::IsKeyPressed(int key) const noexcept
{
    return _keys[key].pressed;
}

bool Input::IsKeyReleased(int key) const noexcept
{
    return _keys[key].released;
}

bool Input::IsMouseButtonDown(int key) const noexcept
{
    return _mouseButtons[key].down;
}

bool Input::IsMouseButtonPressed(int key) const noexcept
{
    return _mouseButtons[key].pressed;
}

MousePosition Input::GetCursorPosition() const noexcept
{
    return _cursorPosition;
}

MousePosition Input::GetCursorDelta() const noexcept
{
    return _cursorDelta;
}

double Input::GetScrollDelta() const noexcept
{
    return _scrollDelta;
}

void Input::OnKey(int key, int action) noexcept
{
    if (key < 0 || key > GLFW_KEY_LAST)
    {
        return;
    }

    auto& state = _keys[key];

    if (action == GLFW_PRESS)
    {
        state.down = true;
        state.pressed = true;
    }
    else if (action == GLFW_RELEASE)
    {
        state.down = false;
        state.released = true;
    }
}

void Input::OnMouseButton(int button, int action) noexcept
{
    if (button < 0 || button > GLFW_MOUSE_BUTTON_LAST)
    {
        return;
    }

    auto& state = _mouseButtons[button];

    if (action == GLFW_PRESS)
    {
        state.down = true;
        state.pressed = true;

        _cursorDelta = {};
    }
    else if (action == GLFW_RELEASE)
    {
        state.down = false;
        state.pressed = true;
    }
}

void Input::OnCursorPosition(double x, double y) noexcept
{
    if (!_cursorInitialized)
    {
        _cursorPosition = {x, y};
        _cursorInitialized = true;


        return;
    }

    _cursorDelta.x += x - _cursorPosition.x;
    _cursorDelta.y += y - _cursorPosition.y;

    _cursorPosition = {x, y};
}

void Input::OnScroll(double yOffset) noexcept
{
    _scrollDelta += yOffset;
}

void Input::OnFocusChanged(bool focused) noexcept
{
    if (focused == false)
    {
        for (int i = 0; i < _keys.get_length(); i++)
        {
            _keys[i].down = false;
            _keys[i].pressed = false;
            _keys[i].released = false;
        }

        for (int i = 0; i < _mouseButtons.get_length(); i++)
        {
            _mouseButtons[i].down = false;
            _mouseButtons[i].pressed = false;
            _mouseButtons[i].released = false;
        }

        _cursorDelta.x = 0;
        _cursorDelta.y = 0;

        _scrollDelta = 0.0;

        _cursorInitialized = false;
    }
}

void Input::ResetFrame() noexcept
{
    for (int i = 0; i < _keys.get_length(); i++)
    {
        _keys[i].pressed = false;
        _keys[i].released = false;
    }

    for (int i = 0; i < _mouseButtons.get_length(); i++)
    {
        _mouseButtons[i].pressed = false;
        _mouseButtons[i].released = false;
    }

    _cursorDelta.x = 0;
    _cursorDelta.y = 0;

    _scrollDelta = 0.0;
}