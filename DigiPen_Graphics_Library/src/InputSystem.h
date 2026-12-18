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

    // Updates the input system, saving the previous key data and getting the mouse data
    void Update();
    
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

    // Process the data from the GLFW key callback
    void HandleKeyData(int key, int action);

    // Process the data from the GLFW mouse button callback
    void HandleMouseData(int button, int action);

    // Set the callbacks for GLFW
    void SetCallbacks();

private:
    // Sets the state of the specified key
    void SetKeyState(unsigned char key, bool state);
    // Converts a GLFW key value to the matching DGL_KeyCode value. Returns 0 if there is no match.
    static unsigned char TranslateKey(int key);
    // Sets the state of a key such as DGL_KEY_SHIFT, which is down if either the left or right key is down
    void UpdateCombinedKey(unsigned char combinedKey, unsigned char leftKey, unsigned char rightKey);

    // Number of keys in the array. See the DGL_KeyCode enum for all possible values.
    static constexpr int cInputKeyCount{ 256 };
    // Stores the current state of all keys. 
    array<bool, cInputKeyCount> mKeyState{ false };
    // Stores the state of all keys on the previous frame. 
    array<bool, cInputKeyCount> mPrevKeyState{ false };
    // Stores the position of the mouse pointer on this frame. 
    DGL_Vec2 mMousePos{ 0, 0 };
    // Stores the change in the mouse position from last frame to this frame. 
    DGL_Vec2 mMouseDelta{ 0, 0 };
    // Stores the change in the mouse wheel position. 
    int mMouseWheelDelta{ 0 };
    // Stores partial scroll amounts (from high-resolution wheels and touchpads) until they add up
    // to a whole step.
    double mMouseWheelRemainder{ 0.0 };
    // Stores the key associated with the last key down message, if it was previously up. 
    // Cleared every update.
    unsigned char mLastKeyTriggered{ 0 };
};

// Global pointer for accessing the input system
extern InputSystem* gInput;

}
