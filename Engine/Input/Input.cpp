#include "Input.h"
#include "../Graphics/twstuff.h"

#include <TWAPI/TWAPI.h>

#include <iostream>

namespace TWE
{
namespace Input
{

static TWAPI_Window* g_Window = NULL;

bool Init(void* window)
{
    if (!window)
    {
        std::cerr << "[TWE Input] Invalid graphics window!" << std::endl;
        return false;
    }

    g_Window = GetTWAPIWindow(window);

    if (!g_Window)
    {
        std::cerr << "[TWE Input] Failed to retrieve TWAPI window!"
                  << std::endl;
        return false;
    }

    std::cout << "[TWE Input] Input initialized successfully."
              << std::endl;

    return true;
}

void Shutdown()
{
    g_Window = NULL;
}

// ============================================================
// Update
// ============================================================

void Update()
{
    // TWAPI_PollEvents() is called by the window system.
}


// ============================================================
// Keyboard
// ============================================================

static TWAPI_Key ToNativeKey(Key key)
{
    switch (key)
    {
        case Key::Space: return TWAPI_KEY_SPACE;

        case Key::Num0: return TWAPI_KEY_0;
        case Key::Num1: return TWAPI_KEY_1;
        case Key::Num2: return TWAPI_KEY_2;
        case Key::Num3: return TWAPI_KEY_3;
        case Key::Num4: return TWAPI_KEY_4;
        case Key::Num5: return TWAPI_KEY_5;
        case Key::Num6: return TWAPI_KEY_6;
        case Key::Num7: return TWAPI_KEY_7;
        case Key::Num8: return TWAPI_KEY_8;
        case Key::Num9: return TWAPI_KEY_9;

        case Key::A: return TWAPI_KEY_A;
        case Key::B: return TWAPI_KEY_B;
        case Key::C: return TWAPI_KEY_C;
        case Key::D: return TWAPI_KEY_D;
        case Key::E: return TWAPI_KEY_E;
        case Key::F: return TWAPI_KEY_F;
        case Key::G: return TWAPI_KEY_G;
        case Key::H: return TWAPI_KEY_H;
        case Key::I: return TWAPI_KEY_I;
        case Key::J: return TWAPI_KEY_J;
        case Key::K: return TWAPI_KEY_K;
        case Key::L: return TWAPI_KEY_L;
        case Key::M: return TWAPI_KEY_M;
        case Key::N: return TWAPI_KEY_N;
        case Key::O: return TWAPI_KEY_O;
        case Key::P: return TWAPI_KEY_P;
        case Key::Q: return TWAPI_KEY_Q;
        case Key::R: return TWAPI_KEY_R;
        case Key::S: return TWAPI_KEY_S;
        case Key::T: return TWAPI_KEY_T;
        case Key::U: return TWAPI_KEY_U;
        case Key::V: return TWAPI_KEY_V;
        case Key::W: return TWAPI_KEY_W;
        case Key::X: return TWAPI_KEY_X;
        case Key::Y: return TWAPI_KEY_Y;
        case Key::Z: return TWAPI_KEY_Z;

        case Key::Escape: return TWAPI_KEY_ESCAPE;
        case Key::Enter: return TWAPI_KEY_ENTER;
        case Key::Tab: return TWAPI_KEY_TAB;
        case Key::Backspace: return TWAPI_KEY_BACKSPACE;

        case Key::Right: return TWAPI_KEY_RIGHT;
        case Key::Left: return TWAPI_KEY_LEFT;
        case Key::Down: return TWAPI_KEY_DOWN;
        case Key::Up: return TWAPI_KEY_UP;

        case Key::Shift: return TWAPI_KEY_SHIFT;
        case Key::Control: return TWAPI_KEY_CONTROL;
        case Key::Alt: return TWAPI_KEY_ALT;

        case Key::F1: return TWAPI_KEY_F1;
        case Key::F2: return TWAPI_KEY_F2;
        case Key::F3: return TWAPI_KEY_F3;
        case Key::F4: return TWAPI_KEY_F4;
        case Key::F5: return TWAPI_KEY_F5;
        case Key::F6: return TWAPI_KEY_F6;
        case Key::F7: return TWAPI_KEY_F7;
        case Key::F8: return TWAPI_KEY_F8;
        case Key::F9: return TWAPI_KEY_F9;
        case Key::F10: return TWAPI_KEY_F10;
        case Key::F11: return TWAPI_KEY_F11;
        case Key::F12: return TWAPI_KEY_F12;

        default: return TWAPI_KEY_UNKNOWN;
    }
}


bool IsKeyDown(Key key)
{
    if (!g_Window)
        return false;

    TWAPI_Key nativeKey = ToNativeKey(key);

    bool result =
        TWAPI_IsKeyDown(g_Window, nativeKey) != 0;

    // if (key == Key::D)
    // {
    //     std::cout << "Native key: "
    //               << static_cast<int>(nativeKey)
    //               << " | State: "
    //               << result << std::endl;
    // }

    return result;
}


bool IsKeyPressed(Key key)
{
    if (!g_Window)
        return false;

    TWAPI_Key nativeKey = ToNativeKey(key);

    if (nativeKey == TWAPI_KEY_UNKNOWN)
        return false;

    return TWAPI_IsKeyPressed(g_Window, nativeKey) != 0;
}


bool IsKeyReleased(Key key)
{
    return g_Window &&
        TWAPI_IsKeyReleased(g_Window, ToNativeKey(key)) != 0;
}


// ============================================================
// Mouse
// ============================================================

static TWAPI_MouseButton ToNativeMouseButton(MouseButton button)
{
    switch (button)
    {
        case MouseButton::Left: return TWAPI_MOUSE_LEFT;
        case MouseButton::Right: return TWAPI_MOUSE_RIGHT;
        case MouseButton::Middle: return TWAPI_MOUSE_MIDDLE;
        default: return TWAPI_MOUSE_LEFT;
    }
}


bool IsMouseButtonDown(MouseButton button)
{
    return g_Window &&
        TWAPI_IsMouseDown(
            g_Window,
            ToNativeMouseButton(button)
        ) != 0;
}


bool IsMouseButtonPressed(MouseButton button)
{
    return g_Window &&
        TWAPI_IsMousePressed(
            g_Window,
            ToNativeMouseButton(button)
        ) != 0;
}


bool IsMouseButtonReleased(MouseButton button)
{
    return g_Window &&
        TWAPI_IsMouseReleased(
            g_Window,
            ToNativeMouseButton(button)
        ) != 0;
}


double GetMouseX()
{
    return g_Window
        ? static_cast<double>(TWAPI_GetMouseX(g_Window))
        : 0.0;
}


double GetMouseY()
{
    return g_Window
        ? static_cast<double>(TWAPI_GetMouseY(g_Window))
        : 0.0;
}


void GetMousePosition(double& x, double& y)
{
    x = GetMouseX();
    y = GetMouseY();
}


// ============================================================
// Gamepad
// ============================================================

bool IsGamepadConnected(int gamepad)
{
    (void)gamepad;
    return false;
}


bool IsGamepadDown(GamepadButton button, int gamepad)
{
    (void)button;
    (void)gamepad;
    return false;
}


bool IsGamepadPressed(GamepadButton button, int gamepad)
{
    (void)button;
    (void)gamepad;
    return false;
}


bool IsGamepadReleased(GamepadButton button, int gamepad)
{
    (void)button;
    (void)gamepad;
    return false;
}


float GetGamepadAxis(GamepadAxis axis, int gamepad)
{
    (void)axis;
    (void)gamepad;
    return 0.0f;
}


const char* GetGamepadName(int gamepad)
{
    (void)gamepad;
    return NULL;
}

} // namespace Input
} // namespace TWE
