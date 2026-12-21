//-------------------------------------------------------------------------------------------------
// file:    InputSystem.h
// author:  Andy Ellinger
// brief:   Input system
//
// Copyright © 2022 DigiPen, All rights reserved.
//-------------------------------------------------------------------------------------------------

#pragma once

#include "DGL.h"
#include "CommonIncludes.h"

namespace DGL
{

//------------------------------------------------------------------------------------- InputSystem

class InputSystem
{
public:
    // Sets the global pointer
    InputSystem();

    // Starts a new frame, saving the previous key data. Must be called before processing window events.
    void Update();

    // Gets the mouse position. Must be called after processing window events.
    void UpdateMouse();

    // Gets the state of the gamepads. Must be called after processing window events.
    void UpdateGamepads();

    // Clears all input data
    void Reset();

    // Returns the current scroll delta value
    int GetMouseScrollDelta() const;

    // Returns the current mouse position in screen coordinates
    // These coordinates will go from (0, 0) in the top left corner to 
    // (width, height) in the bottom right corner
    DGL_Vec2 GetMousePosition() const;

    // Returns the current change betweeen the mouse position last frame and this frame
    DGL_Vec2 GetMousePositionDelta() const;

    // Adds to the mouse scroll delta value for this frame
    void AddMouseScrollDelta(double delta);

    // Returns true if the specified key is currently pressed
    bool KeyDown(unsigned char key) const;

    // Returns true if the specified key is down this frame and was up last frame
    bool KeyTriggered(unsigned char key) const;

    // Returns true if the specified key is up this frame and was down last frame
    bool KeyReleased(unsigned char key) const;

    // Returns the last key that was triggered. 
    // Returns 0 if no key was triggered during the last frame.
    unsigned char LastKeyTriggered() const;

    // Returns true if the gamepad is connected
    bool GamepadConnected(int gamepad);

    // Return the state of a gamepad button, with the same meanings as the key functions
    bool GamepadButtonDown(int gamepad, DGL_GamepadButton button);
    bool GamepadButtonTriggered(int gamepad, DGL_GamepadButton button);
    bool GamepadButtonReleased(int gamepad, DGL_GamepadButton button);

    // Returns the position of a gamepad stick or trigger
    float GetGamepadAxis(int gamepad, DGL_GamepadAxis axis);

    // Process the data from the GLFW key callback
    void HandleKeyData(int key, int action);

    // Process the data from the GLFW mouse button callback
    void HandleMouseData(int button, int action);

    // Set the callbacks for GLFW
    void SetCallbacks();

private:
    static constexpr int cGamepadCount{ 4 };
    static constexpr int cGamepadButtonCount{ DGL_GAMEPAD_DPAD_LEFT + 1 };
    static constexpr int cGamepadAxisCount{ DGL_GAMEPAD_RIGHT_TRIGGER + 1 };

    struct Gamepad
    {
        // The GLFW joystick number, or -1 if no gamepad is connected
        int joystick{ -1 };
        array<bool, cGamepadButtonCount> buttons{};
        array<bool, cGamepadButtonCount> prevButtons{};
        array<float, cGamepadAxisCount> axes{};
    };

    // Returns the gamepad, or null if the number isn't valid
    const Gamepad* GetGamepad(int gamepad);
    // Returns the gamepad, or null if the number or the button isn't valid
    const Gamepad* GetGamepad(int gamepad, DGL_GamepadButton button);

    // Called when a key is pressed or released. A key only changes once per frame, so if this is the
    // second change, it waits until the next frame. Otherwise a quick tap would never be seen.
    void SetKeyState(unsigned char key, bool state);
    // Changes the state of a key for this frame
    void ChangeKey(unsigned char key, bool state);
    // Converts a GLFW key value to the matching DGL_KeyCode value. Returns 0 if there is no match.
    static unsigned char TranslateKey(int key);
    // Sets the state of a key such as DGL_KEY_SHIFT, which is down if either the left or right key is down
    void UpdateCombinedKey(unsigned char combinedKey, unsigned char leftKey, unsigned char rightKey);

    // Number of keys in the array. See the DGL_KeyCode enum for all possible values.
    static constexpr int cInputKeyCount{ 256 };
    // Stores the current state of all keys. 
    array<bool, cInputKeyCount> mKeyState{ false };
    // Stores whether each key is really down. This is different from mKeyState when a change is waiting
    // until the next frame.
    array<bool, cInputKeyCount> mActualKeyState{ false };
    // Stores the state of all keys on the previous frame. 
    array<bool, cInputKeyCount> mPrevKeyState{ false };
    // Stores the position of the mouse pointer on this frame. 
    DGL_Vec2 mMousePos{ 0, 0 };
    // Stores the change in the mouse position from last frame to this frame. 
    DGL_Vec2 mMouseDelta{ 0, 0 };
    // Whether mMousePos has been set, so the first frame doesn't have a large change in position
    bool mHasMousePos{ false };
    // Stores the change in the mouse wheel position. 
    int mMouseWheelDelta{ 0 };
    // Stores partial scroll amounts (from high-resolution wheels and touchpads) until they add up
    // to a whole step.
    double mMouseWheelRemainder{ 0.0 };
    // Stores the key associated with the last key down message, if it was previously up. 
    // Cleared every update.
    unsigned char mLastKeyTriggered{ 0 };
    // Stores the state of each gamepad
    array<Gamepad, cGamepadCount> mGamepads;
    // Whether any gamepad function has been called. Looking for gamepads can be slow the first time, so
    // it's only done for programs that use them.
    bool mGamepadsUsed{ false };
};

// Global pointer for accessing the input system
extern InputSystem* gInput;

}
