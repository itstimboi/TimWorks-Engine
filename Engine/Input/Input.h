
#ifndef TWE_INPUT_H
#define TWE_INPUT_H

#include "../Export.h"

namespace TWE
{
namespace Input
{

// ============================================================
// Keyboard
// ============================================================

enum class Key
{
    Unknown = 0,

    Space,

    Num0, Num1, Num2, Num3, Num4,
    Num5, Num6, Num7, Num8, Num9,

    A, B, C, D, E, F, G, H, I, J,
    K, L, M, N, O, P, Q, R, S, T,
    U, V, W, X, Y, Z,

    Escape,
    Enter,
    Tab,
    Backspace,

    Right,
    Left,
    Down,
    Up,

    Shift,
    Control,
    Alt,

    F1, F2, F3, F4, F5, F6,
    F7, F8, F9, F10, F11, F12
};


// ============================================================
// Mouse
// ============================================================

enum class MouseButton
{
    Left = 0,
    Right,
    Middle
};


// ============================================================
// Gamepad
// ============================================================

enum class GamepadButton
{
    A = 0,
    B,
    X,
    Y,

    LeftBumper,
    RightBumper,

    Back,
    Start,
    Guide,

    LeftThumb,
    RightThumb,

    DPadUp,
    DPadRight,
    DPadDown,
    DPadLeft,

    Cross = A,
    Circle = B,
    Square = X,
    Triangle = Y
};

enum class GamepadAxis
{
    LeftX = 0,
    LeftY,
    RightX,
    RightY,
    LeftTrigger,
    RightTrigger
};


// ============================================================
// Initialization
// ============================================================

// Accepts the engine's internal window handle.
// The actual window type is hidden from users.
TWE_API bool Init(void* window);

TWE_API void Shutdown();

TWE_API void Update();


// ============================================================
// Keyboard
// ============================================================

TWE_API bool IsKeyDown(Key key);
TWE_API bool IsKeyPressed(Key key);
TWE_API bool IsKeyReleased(Key key);


// ============================================================
// Mouse
// ============================================================

TWE_API bool IsMouseButtonDown(MouseButton button);
TWE_API bool IsMouseButtonPressed(MouseButton button);
TWE_API bool IsMouseButtonReleased(MouseButton button);

TWE_API double GetMouseX();
TWE_API double GetMouseY();

TWE_API void GetMousePosition(double& x, double& y);


// ============================================================
// Gamepad
// ============================================================

TWE_API bool IsGamepadConnected(int gamepad = 0);

TWE_API bool IsGamepadDown(
    GamepadButton button,
    int gamepad = 0
);

TWE_API bool IsGamepadPressed(
    GamepadButton button,
    int gamepad = 0
);

TWE_API bool IsGamepadReleased(
    GamepadButton button,
    int gamepad = 0
);

TWE_API float GetGamepadAxis(
    GamepadAxis axis,
    int gamepad = 0
);

TWE_API const char* GetGamepadName(int gamepad = 0);

} // namespace Input
} // namespace TWE

#endif
