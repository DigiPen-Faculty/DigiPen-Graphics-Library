//-------------------------------------------------------------------------------------------------
// file:    InputSystem.cpp
// author:  Andy Ellinger
// brief:   Input system
//
// Copyright © 2022 DigiPen, All rights reserved.
//-------------------------------------------------------------------------------------------------

#include "InputSystem.h"
#include "Error.h"
#include "WindowSystem.h"
#include <algorithm>
#include <cmath>

namespace DGL
{

InputSystem* gInput = nullptr;

namespace
{

//*************************************************************************************************
void KeyCallback(GLFWwindow*, int key, int, int action, int)
{
    gInput->HandleKeyData(key, action);
}

//*************************************************************************************************
void MouseButtonCallback(GLFWwindow*, int button, int action, int)
{
    gInput->HandleMouseData(button, action);
}

//*************************************************************************************************
void ScrollCallback(GLFWwindow*, double, double yOffset)
{
    gInput->AddMouseScrollDelta(yOffset);
}

//*************************************************************************************************
// Converts a distance from 0 to 1 so that it is 0 inside the dead zone, and goes from 0 to 1 outside of it
float ApplyDeadZone(float distance, float deadZone)
{
    return std::clamp((distance - deadZone) / (1.0f - deadZone), 0.0f, 1.0f);
}


}

//------------------------------------------------------------------------------------- InputSystem

//*************************************************************************************************
InputSystem::InputSystem()
{
    gInput = this;
}

//*************************************************************************************************
void InputSystem::Update()
{
    // Copy the current key state to the previous key state array.
    mPrevKeyState = mKeyState;

    // Reset the mouse wheel delta variable. 
    mMouseWheelDelta = 0;

    // Reset the last key triggered variable.
    mLastKeyTriggered = 0;

    // We don't need to reset the current key state array: we want it to save its previous values.
    // A key is considered down until the WM_KEYUP message is received.

    // However, if the window loses focus, we do want to reset, since we don't get messages about
    // any keys that are released while we aren't the current window
    if (!gWinSys->GetWindowHasFocus())
    {
        mKeyState.fill(false);
        mActualKeyState.fill(false);
    }
    else
    {
        // Make the changes that were waiting for this frame. The combined keys (such as DGL_KEY_SHIFT)
        // are updated along with the left and right keys.
        for (int key = 0; key < cInputKeyCount; ++key)
        {
            if (key != DGL_KEY_SHIFT && key != DGL_KEY_CONTROL && key != DGL_KEY_ALT)
                ChangeKey((unsigned char)key, mActualKeyState[key]);
        }
    }
}

//*************************************************************************************************
void InputSystem::UpdateMouse()
{
    // Get the cursor position relative to our window.
    DGL_Vec2 mouseCoord = gWinSys->GetCursorPosition();

    // There is no previous position on the first frame
    if (!mHasMousePos)
        mMousePos = mouseCoord;
    mHasMousePos = true;

    // Save the change in mouse position using our variable which has the value from last frame.
    mMouseDelta.x = mouseCoord.x - mMousePos.x;
    mMouseDelta.y = mouseCoord.y - mMousePos.y;

    // Save the current mouse position into our variable.
    mMousePos = mouseCoord;
}

//*************************************************************************************************
void InputSystem::UpdateGamepads()
{
    if (!mGamepadsUsed)
        return;

    // Remove gamepads that were disconnected
    for (Gamepad& gamepad : mGamepads)
    {
        if (gamepad.joystick >= 0 && !glfwJoystickIsGamepad(gamepad.joystick))
            gamepad.joystick = -1;
    }

    // Give each new gamepad the first free number
    for (int joystick = GLFW_JOYSTICK_1; joystick <= GLFW_JOYSTICK_LAST; ++joystick)
    {
        // If this joystick isn't valid or if we already have it listed, continue
        if (!glfwJoystickIsGamepad(joystick) || std::any_of(mGamepads.begin(), mGamepads.end(), 
            [joystick](const Gamepad& gamepad) { return gamepad.joystick == joystick; }))
            continue;

        // Look for a gamepad that's not being used
        auto freeGamepad = std::find_if(mGamepads.begin(), mGamepads.end(), 
            [](const Gamepad& gamepad) { return gamepad.joystick < 0; });
        // If we found one, set its joystick value
        if (freeGamepad != mGamepads.end())
            freeGamepad->joystick = joystick;
    }

    // The DGL values are in the same order as the GLFW values
    static_assert(cGamepadButtonCount == GLFW_GAMEPAD_BUTTON_LAST + 1);
    static_assert(cGamepadAxisCount == GLFW_GAMEPAD_AXIS_LAST + 1);

    constexpr float cStickDeadZone = 0.2f;
    constexpr float cTriggerDeadZone = 0.1f;

    for (Gamepad& gamepad : mGamepads)
    {
        gamepad.prevButtons = gamepad.buttons;
        gamepad.buttons.fill(false);
        gamepad.axes.fill(0.0f);

        // Like the keyboard, gamepads are ignored if the window doesn't have focus
        GLFWgamepadstate state;
        if (gamepad.joystick < 0 || !gWinSys->GetWindowHasFocus() ||
            !glfwGetGamepadState(gamepad.joystick, &state))
            continue;

        for (int i = 0; i < cGamepadButtonCount; ++i)
            gamepad.buttons[i] = state.buttons[i] == GLFW_PRESS;

        // Use the distance from the center for the dead zone, so a stick moves smoothly in every direction
        for (int x : { DGL_GAMEPAD_LEFT_STICK_X, DGL_GAMEPAD_RIGHT_STICK_X })
        {
            const int y = x + 1;
            const float distance = std::hypot(state.axes[x], state.axes[y]);
            if (distance <= cStickDeadZone)
                continue;
            const float scale = ApplyDeadZone(distance, cStickDeadZone) / distance;
            gamepad.axes[x] = state.axes[x] * scale;
            // GLFW uses positive values for down
            gamepad.axes[y] = -state.axes[y] * scale;
        }

        // GLFW triggers go from -1 to 1
        for (int trigger : { DGL_GAMEPAD_LEFT_TRIGGER, DGL_GAMEPAD_RIGHT_TRIGGER })
            gamepad.axes[trigger] = ApplyDeadZone((state.axes[trigger] + 1.0f) / 2.0f, cTriggerDeadZone);
    }
}

//*************************************************************************************************
void InputSystem::Reset()
{
    mKeyState.fill(false);
    mActualKeyState.fill(false);
    mPrevKeyState.fill(false);
    mMousePos = { 0, 0 };
    mMouseDelta = { 0, 0 };
    mHasMousePos = false;
    mMouseWheelDelta = 0;
    mMouseWheelRemainder = 0.0;
    mLastKeyTriggered = 0;
    mGamepads.fill(Gamepad{});
    mGamepadsUsed = false;
}

//*************************************************************************************************
int InputSystem::GetMouseScrollDelta() const
{
    return mMouseWheelDelta;
}

//*************************************************************************************************
DGL_Vec2 InputSystem::GetMousePosition() const
{
    return mMousePos;
}

//*************************************************************************************************
DGL_Vec2 InputSystem::GetMousePositionDelta() const
{
    return mMouseDelta;
}

//*************************************************************************************************
void InputSystem::AddMouseScrollDelta(double delta)
{
    // Add the whole steps to the delta and save any partial step for later
    mMouseWheelRemainder += delta;
    int steps = (int)mMouseWheelRemainder;
    mMouseWheelDelta += steps;
    mMouseWheelRemainder -= steps;
}

//*************************************************************************************************
bool InputSystem::KeyDown(unsigned char key) const
{
    // If the key state is true, the key is down.
    return mKeyState[key] == true;
}

//*************************************************************************************************
bool InputSystem::KeyTriggered(unsigned char key) const
{
    // If the key state is currently true but it was false previously, then it has been triggered.
    return mKeyState[key] == true && mPrevKeyState[key] == false;
}

//*************************************************************************************************
bool InputSystem::KeyReleased(unsigned char key) const
{
    // If the key state is currently false but it was true previously, then it has been released.
    return mKeyState[key] == false && mPrevKeyState[key] == true;
}

//*************************************************************************************************
unsigned char InputSystem::LastKeyTriggered() const
{
    return mLastKeyTriggered;
}

//*************************************************************************************************
bool InputSystem::GamepadConnected(int gamepad)
{
    const Gamepad* found = GetGamepad(gamepad);
    return found && found->joystick >= 0;
}

//*************************************************************************************************
bool InputSystem::GamepadButtonDown(int gamepad, DGL_GamepadButton button)
{
    const Gamepad* found = GetGamepad(gamepad, button);
    return found && found->buttons[button];
}

//*************************************************************************************************
bool InputSystem::GamepadButtonTriggered(int gamepad, DGL_GamepadButton button)
{
    const Gamepad* found = GetGamepad(gamepad, button);
    return found && found->buttons[button] && !found->prevButtons[button];
}

//*************************************************************************************************
bool InputSystem::GamepadButtonReleased(int gamepad, DGL_GamepadButton button)
{
    const Gamepad* found = GetGamepad(gamepad, button);
    return found && !found->buttons[button] && found->prevButtons[button];
}

//*************************************************************************************************
float InputSystem::GetGamepadAxis(int gamepad, DGL_GamepadAxis axis)
{
    const Gamepad* found = GetGamepad(gamepad);
    return found && axis >= 0 && axis < cGamepadAxisCount ? found->axes[axis] : 0.0f;
}

//*************************************************************************************************
const InputSystem::Gamepad* InputSystem::GetGamepad(int gamepad)
{
    if (gamepad < 0 || gamepad >= cGamepadCount || !gWinSys->GetWindow())
        return nullptr;

    // Start using gamepads the first time one is needed. Buttons that are already down aren't triggered.
    if (!mGamepadsUsed)
    {
        mGamepadsUsed = true;
        UpdateGamepads();
        for (Gamepad& each : mGamepads)
            each.prevButtons = each.buttons;
    }

    return &mGamepads[gamepad];
}

//*************************************************************************************************
const InputSystem::Gamepad* InputSystem::GetGamepad(int gamepad, DGL_GamepadButton button)
{
    if (button < 0 || button >= cGamepadButtonCount)
        return nullptr;

    return GetGamepad(gamepad);
}

//*************************************************************************************************
void InputSystem::HandleKeyData(int key, int action)
{
    // Key repeats don't change the key state
    if (action == GLFW_REPEAT)
        return;

    // Get the matching DGL key
    unsigned char dglKey = TranslateKey(key);
    if (!dglKey)
        return;

    SetKeyState(dglKey, action == GLFW_PRESS);
}

//*************************************************************************************************
void InputSystem::ChangeKey(unsigned char key, bool state)
{
    if (mKeyState[key] == state)
        return;

    mKeyState[key] = state;

    // If setting this key to down and it was previously up, store as last key triggered
    if (state && !mPrevKeyState[key])
        mLastKeyTriggered = key;

    // Keep the combined modifier keys up to date
    switch (key)
    {
    case DGL_KEY_LEFT_SHIFT:
    case DGL_KEY_RIGHT_SHIFT:
        UpdateCombinedKey(DGL_KEY_SHIFT, DGL_KEY_LEFT_SHIFT, DGL_KEY_RIGHT_SHIFT);
        break;
    case DGL_KEY_LEFT_CONTROL:
    case DGL_KEY_RIGHT_CONTROL:
        UpdateCombinedKey(DGL_KEY_CONTROL, DGL_KEY_LEFT_CONTROL, DGL_KEY_RIGHT_CONTROL);
        break;
    case DGL_KEY_LEFT_ALT:
    case DGL_KEY_RIGHT_ALT:
        UpdateCombinedKey(DGL_KEY_ALT, DGL_KEY_LEFT_ALT, DGL_KEY_RIGHT_ALT);
        break;
    default:
        break;
    }
}

//*************************************************************************************************
void InputSystem::HandleMouseData(int button, int action)
{
    unsigned char dglKey = 0;
    switch (button)
    {
    case GLFW_MOUSE_BUTTON_LEFT:     dglKey = DGL_MOUSE_LEFT; break;
    case GLFW_MOUSE_BUTTON_RIGHT:    dglKey = DGL_MOUSE_RIGHT; break;
    case GLFW_MOUSE_BUTTON_MIDDLE:   dglKey = DGL_MOUSE_MIDDLE; break;
    case GLFW_MOUSE_BUTTON_4:        dglKey = DGL_MOUSE_BUTTON_4; break;
    case GLFW_MOUSE_BUTTON_5:        dglKey = DGL_MOUSE_BUTTON_5; break;
    default:                         return;
    }

    SetKeyState(dglKey, action == GLFW_PRESS);
}

//*************************************************************************************************
void InputSystem::SetCallbacks()
{
    GLFWwindow* window = gWinSys->GetWindow();

    glfwSetKeyCallback(window, KeyCallback);
    glfwSetMouseButtonCallback(window, MouseButtonCallback);
    glfwSetScrollCallback(window, ScrollCallback);
}

//*************************************************************************************************
void InputSystem::SetKeyState(unsigned char key, bool state)
{
    mActualKeyState[key] = state;

    // If the key already changed this frame, Update will make this change next frame
    if (mKeyState[key] == mPrevKeyState[key])
        ChangeKey(key, state);
}

//*************************************************************************************************
unsigned char InputSystem::TranslateKey(int key)
{
    // Letters and numbers have the same values in GLFW and DGL
    if ((key >= GLFW_KEY_A && key <= GLFW_KEY_Z) || (key >= GLFW_KEY_0 && key <= GLFW_KEY_9))
        return (unsigned char)key;

    // The function keys and number pad digits are in the same order in GLFW and DGL
    if (key >= GLFW_KEY_F1 && key <= GLFW_KEY_F24)
        return (unsigned char)(DGL_KEY_F1 + (key - GLFW_KEY_F1));
    if (key >= GLFW_KEY_KP_0 && key <= GLFW_KEY_KP_9)
        return (unsigned char)(DGL_KEY_NUMPAD_0 + (key - GLFW_KEY_KP_0));

    switch (key)
    {
    case GLFW_KEY_SPACE:            return DGL_KEY_SPACE;
    case GLFW_KEY_APOSTROPHE:       return DGL_KEY_APOSTROPHE;
    case GLFW_KEY_COMMA:            return DGL_KEY_COMMA;
    case GLFW_KEY_MINUS:            return DGL_KEY_MINUS;
    case GLFW_KEY_PERIOD:           return DGL_KEY_PERIOD;
    case GLFW_KEY_SLASH:            return DGL_KEY_SLASH;
    case GLFW_KEY_SEMICOLON:        return DGL_KEY_SEMICOLON;
    case GLFW_KEY_EQUAL:            return DGL_KEY_EQUAL;
    case GLFW_KEY_LEFT_BRACKET:     return DGL_KEY_LEFT_BRACKET;
    case GLFW_KEY_BACKSLASH:        return DGL_KEY_BACKSLASH;
    case GLFW_KEY_RIGHT_BRACKET:    return DGL_KEY_RIGHT_BRACKET;
    case GLFW_KEY_GRAVE_ACCENT:     return DGL_KEY_GRAVE_ACCENT;
    case GLFW_KEY_ESCAPE:           return DGL_KEY_ESCAPE;
    case GLFW_KEY_ENTER:            return DGL_KEY_ENTER;
    case GLFW_KEY_TAB:              return DGL_KEY_TAB;
    case GLFW_KEY_BACKSPACE:        return DGL_KEY_BACKSPACE;
    case GLFW_KEY_INSERT:           return DGL_KEY_INSERT;
    case GLFW_KEY_DELETE:           return DGL_KEY_DELETE;
    case GLFW_KEY_RIGHT:            return DGL_KEY_RIGHT;
    case GLFW_KEY_LEFT:             return DGL_KEY_LEFT;
    case GLFW_KEY_DOWN:             return DGL_KEY_DOWN;
    case GLFW_KEY_UP:               return DGL_KEY_UP;
    case GLFW_KEY_PAGE_UP:          return DGL_KEY_PAGE_UP;
    case GLFW_KEY_PAGE_DOWN:        return DGL_KEY_PAGE_DOWN;
    case GLFW_KEY_HOME:             return DGL_KEY_HOME;
    case GLFW_KEY_END:              return DGL_KEY_END;
    case GLFW_KEY_CAPS_LOCK:        return DGL_KEY_CAPS_LOCK;
    case GLFW_KEY_SCROLL_LOCK:      return DGL_KEY_SCROLL_LOCK;
    case GLFW_KEY_NUM_LOCK:         return DGL_KEY_NUM_LOCK;
    case GLFW_KEY_PRINT_SCREEN:     return DGL_KEY_PRINT_SCREEN;
    case GLFW_KEY_PAUSE:            return DGL_KEY_PAUSE;
    case GLFW_KEY_KP_DECIMAL:       return DGL_KEY_NUMPAD_DECIMAL;
    case GLFW_KEY_KP_DIVIDE:        return DGL_KEY_NUMPAD_DIVIDE;
    case GLFW_KEY_KP_MULTIPLY:      return DGL_KEY_NUMPAD_MULTIPLY;
    case GLFW_KEY_KP_SUBTRACT:      return DGL_KEY_NUMPAD_SUBTRACT;
    case GLFW_KEY_KP_ADD:           return DGL_KEY_NUMPAD_ADD;
    case GLFW_KEY_KP_ENTER:         return DGL_KEY_ENTER;
    case GLFW_KEY_LEFT_SHIFT:       return DGL_KEY_LEFT_SHIFT;
    case GLFW_KEY_LEFT_CONTROL:     return DGL_KEY_LEFT_CONTROL;
    case GLFW_KEY_LEFT_ALT:         return DGL_KEY_LEFT_ALT;
    case GLFW_KEY_LEFT_SUPER:       return DGL_KEY_LEFT_SUPER;
    case GLFW_KEY_RIGHT_SHIFT:      return DGL_KEY_RIGHT_SHIFT;
    case GLFW_KEY_RIGHT_CONTROL:    return DGL_KEY_RIGHT_CONTROL;
    case GLFW_KEY_RIGHT_ALT:        return DGL_KEY_RIGHT_ALT;
    case GLFW_KEY_RIGHT_SUPER:      return DGL_KEY_RIGHT_SUPER;
    case GLFW_KEY_MENU:             return DGL_KEY_MENU;
    default:                        return 0;
    }
}

//*************************************************************************************************
void InputSystem::UpdateCombinedKey(unsigned char combinedKey, unsigned char leftKey, 
    unsigned char rightKey)
{
    ChangeKey(combinedKey, KeyDown(leftKey) || KeyDown(rightKey));
}

} // namespace DGL

using namespace DGL;

//*************************************************************************************************
int DGL_Input_GetMouseScrollDelta(void)
{
    return gInput->GetMouseScrollDelta();
}

//*************************************************************************************************
DGL_Vec2 DGL_Input_GetMousePosition(void)
{
    return gInput->GetMousePosition();
}

//*************************************************************************************************
DGL_Vec2 DGL_Input_GetMousePositionDelta(void)
{
    return gInput->GetMousePositionDelta();
}

//*************************************************************************************************
bool DGL_Input_KeyDown(unsigned char key)
{
    return gInput->KeyDown(key);
}

//*************************************************************************************************
bool DGL_Input_KeyTriggered(unsigned char key)
{
    return gInput->KeyTriggered(key);
}

//*************************************************************************************************
bool DGL_Input_KeyReleased(unsigned char key)
{
    return gInput->KeyReleased(key);
}

//*************************************************************************************************
unsigned char DGL_Input_LastKeyTriggered(void)
{
    return gInput->LastKeyTriggered();
}

//*************************************************************************************************
void DGL_Input_ShowCursor(bool show)
{
    gWinSys->SetCursorVisible(show);
}

//*************************************************************************************************
bool DGL_Input_GamepadConnected(int gamepad)
{
    return gInput->GamepadConnected(gamepad);
}

//*************************************************************************************************
bool DGL_Input_GamepadButtonDown(int gamepad, DGL_GamepadButton button)
{
    return gInput->GamepadButtonDown(gamepad, button);
}

//*************************************************************************************************
bool DGL_Input_GamepadButtonTriggered(int gamepad, DGL_GamepadButton button)
{
    return gInput->GamepadButtonTriggered(gamepad, button);
}

//*************************************************************************************************
bool DGL_Input_GamepadButtonReleased(int gamepad, DGL_GamepadButton button)
{
    return gInput->GamepadButtonReleased(gamepad, button);
}

//*************************************************************************************************
float DGL_Input_GetGamepadAxis(int gamepad, DGL_GamepadAxis axis)
{
    return gInput->GetGamepadAxis(gamepad, axis);
}



