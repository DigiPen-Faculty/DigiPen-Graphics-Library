This file includes all the functions in the Input section.

# Table Of Contents

Keyboard and mouse
- [DGL_Input_GetMousePosition](#dgl_input_getmouseposition)
- [DGL_Input_GetMousePositionDelta](#dgl_input_getmousepositiondelta)
- [DGL_Input_GetMouseScrollDelta](#dgl_input_getmousescrolldelta)
- [DGL_Input_KeyDown](#dgl_input_keydown)
- [DGL_Input_KeyReleased](#dgl_input_keyreleased)
- [DGL_Input_KeyTriggered](#dgl_input_keytriggered)
- [DGL_Input_LastKeyTriggered](#dgl_input_lastkeytriggered)
- [DGL_Input_ShowCursor](#dgl_input_showcursor)

Gamepads
- [DGL_Input_GamepadButtonDown](#dgl_input_gamepadbuttondown)
- [DGL_Input_GamepadButtonReleased](#dgl_input_gamepadbuttonreleased)
- [DGL_Input_GamepadButtonTriggered](#dgl_input_gamepadbuttontriggered)
- [DGL_Input_GamepadConnected](#dgl_input_gamepadconnected)
- [DGL_Input_GetGamepadAxis](#dgl_input_getgamepadaxis)

--------------------------

# DGL_Input_GetMousePosition

Returns the current X and Y position of the mouse, in screen coordinates. The value (0, 0) will be returned when the mouse is in the top left corner of the window, and (window_width, window_height) will be returned when the mouse is in the bottom right corner. Values are not capped at the edge of the window. 

The function [DGL_Camera_ScreenCoordToWorld](Camera/#dgl_camera_screencoordtoworld) can be used to translate this screen position into world coordinates.

## Function

```C++
DGL_Vec2 DGL_Input_GetMousePosition(void)
```

### Parameters

- This function has no parameters.

### Return

- [DGL_Vec2](Types/#dgl_vec2) - This will contain the current X and Y position of the mouse cursor.

## Example

```C++
DGL_Vec2 mouseScreen = DGL_Input_GetMousePosition();
DGL_Vec2 mouseWorld = DGL_Camera_ScreenCoordToWorld(mouseScreen);
```

## Related

- [DGL_Camera_ScreenCoordToWorld](Camera/#dgl_camera_screencoordtoworld)

--------------------------

# DGL_Input_GetMousePositionDelta

Returns the change in mouse position from last frame to this frame. This is (0, 0) on the first frame.

## Function

```C++
DGL_Vec2 DGL_Input_GetMousePositionDelta(void)
```

### Parameters

- This function has no parameters.

### Return

- [DGL_Vec2](Types/#dgl_vec2) - This will contain the difference between the mouse's position last frame and its current position.

## Example

```C++
DGL_Vec2 delta = DGL_Input_GetMousePositionDelta();
```

## Related

- None

--------------------------

# DGL_Input_GetMouseScrollDelta

Returns the change in the mouse scroll wheel from last frame to this frame. Positive values indicate scrolling up, negative values indicate scrolling down. A single "tick" on the mouse wheel will be 1 or -1.

## Function

```C++
int DGL_Input_GetMouseScrollDelta(void)
```

### Parameters

- This function has no parameters.

### Return

- int - The change in the mouse scroll wheel from last frame to this frame.

## Example

```C++
int delta = DGL_Input_GetMouseScrollDelta();
```

## Related

- None

--------------------------

# DGL_Input_KeyDown

Returns true if the specified key or mouse button is currently down, and false if it is not. All keys are treated as not down while the window doesn't have focus.

## Function

```C++
bool DGL_Input_KeyDown(unsigned char key)
```

### Parameters

- key (unsigned char) - The key to be checked. This can be a [DGL_KeyCode](Types/#dgl_keycode) value, such as `DGL_KEY_SPACE` or `DGL_MOUSE_LEFT`, or an uppercase character, such as `'A'`.

### Return

- bool - Will be true if the key is down and false if it is not.

## Example

```C++
if (DGL_Input_KeyDown('W'))
    MoveUp();

if (DGL_Input_KeyDown(DGL_MOUSE_LEFT))
    ButtonIsPressed();
```

## Related

- [DGL_Input_KeyTriggered](#dgl_input_keytriggered)
- [DGL_Input_KeyReleased](#dgl_input_keyreleased)
- [DGL_KeyCode](Types/#dgl_keycode)

--------------------------

# DGL_Input_KeyReleased

Returns true if the specified key or mouse button is currently not down but was down last frame, and false if not. Keys that are down when the window loses focus also count as released.

## Function

```C++
bool DGL_Input_KeyReleased(unsigned char key)
```

### Parameters

- key (unsigned char) - The key to be checked. This can be a [DGL_KeyCode](Types/#dgl_keycode) value, such as `DGL_KEY_SPACE` or `DGL_MOUSE_LEFT`, or an uppercase character, such as `'A'`.

### Return

- bool - Will be true if the key was released and false if it was not.

## Example

```C++
if (DGL_Input_KeyReleased(DGL_MOUSE_LEFT))
    ButtonActivated();
```

## Related

- [DGL_Input_KeyTriggered](#dgl_input_keytriggered)
- [DGL_Input_KeyDown](#dgl_input_keydown)
- [DGL_KeyCode](Types/#dgl_keycode)

--------------------------

# DGL_Input_KeyTriggered

Returns true if the specified key or mouse button is currently down but was not down last frame, and false if not.

If a key is pressed and released within one frame, it is triggered on that frame and released on the next.

## Function

```C++
bool DGL_Input_KeyTriggered(unsigned char key)
```

### Parameters

- key (unsigned char) - The key to be checked. This can be a [DGL_KeyCode](Types/#dgl_keycode) value, such as `DGL_KEY_SPACE` or `DGL_MOUSE_LEFT`, or an uppercase character, such as `'A'`.

### Return

- bool - Will be true if the key was triggered and false if it was not.

## Example

```C++
if (DGL_Input_KeyTriggered(DGL_KEY_SPACE))
    Jump();
```

## Related

- [DGL_Input_KeyReleased](#dgl_input_keyreleased)
- [DGL_Input_KeyDown](#dgl_input_keydown)
- [DGL_KeyCode](Types/#dgl_keycode)

--------------------------

# DGL_Input_LastKeyTriggered

Returns the last key or mouse button that was triggered on this frame (down this frame and not down last frame). If nothing was triggered this frame, it will return 0. This can be used to let the player choose their own controls.

For keys that are on both sides of the keyboard, this returns the combined value, such as `DGL_KEY_SHIFT` instead of `DGL_KEY_LEFT_SHIFT`, unless the key on the other side was already down.

## Function

```C++
unsigned char DGL_Input_LastKeyTriggered(void)
```

### Parameters

- This function has no parameters.

### Return

- unsigned char - The [DGL_KeyCode](Types/#dgl_keycode) value of the last key that was triggered, or 0 if there wasn't one.

## Example

```C++
unsigned char key = DGL_Input_LastKeyTriggered();
if (key != 0)
    jumpKey = key;
```

## Related

- [DGL_Input_KeyTriggered](#dgl_input_keytriggered)
- [DGL_KeyCode](Types/#dgl_keycode)

--------------------------

# DGL_Input_ShowCursor

Hides or shows the mouse cursor while it is over the window.

## Function

```C++
void DGL_Input_ShowCursor(bool show)
```

### Parameters

- show (bool) - Pass in false to hide the mouse cursor and true to display it.

### Return

- This function does not return anything.

## Example

```C++
DGL_Input_ShowCursor(false);
```

## Related

- None

--------------------------

# DGL_Input_GamepadButtonDown

Returns true if the specified gamepad button is currently down, and false if it is not. Also returns false if the gamepad isn't connected or the window doesn't have focus.

## Function

```C++
bool DGL_Input_GamepadButtonDown(int gamepad, DGL_GamepadButton button)
```

### Parameters

- gamepad (int) - The number of the gamepad to check, from 0 to 3.
- button ([DGL_GamepadButton](Types/#dgl_gamepadbutton)) - The button to check.

### Return

- bool - Will be true if the button is down and false if it is not.

## Example

```C++
if (DGL_Input_GamepadButtonDown(0, DGL_GAMEPAD_DPAD_UP))
    MoveUp();
```

## Related

- [DGL_Input_GamepadButtonTriggered](#dgl_input_gamepadbuttontriggered)
- [DGL_Input_GamepadButtonReleased](#dgl_input_gamepadbuttonreleased)
- [DGL_GamepadButton](Types/#dgl_gamepadbutton)

--------------------------

# DGL_Input_GamepadButtonReleased

Returns true if the specified gamepad button is currently not down but was down last frame, and false if not. If a button is down when the gamepad is disconnected or the window loses focus, it counts as released.

## Function

```C++
bool DGL_Input_GamepadButtonReleased(int gamepad, DGL_GamepadButton button)
```

### Parameters

- gamepad (int) - The number of the gamepad to check, from 0 to 3.
- button ([DGL_GamepadButton](Types/#dgl_gamepadbutton)) - The button to check.

### Return

- bool - Will be true if the button was released and false if it was not.

## Example

```C++
if (DGL_Input_GamepadButtonReleased(0, DGL_GAMEPAD_X))
    FireChargedShot();
```

## Related

- [DGL_Input_GamepadButtonTriggered](#dgl_input_gamepadbuttontriggered)
- [DGL_Input_GamepadButtonDown](#dgl_input_gamepadbuttondown)
- [DGL_GamepadButton](Types/#dgl_gamepadbutton)

--------------------------

# DGL_Input_GamepadButtonTriggered

Returns true if the specified gamepad button is currently down but was not down last frame, and false if not. Also returns false if the gamepad isn't connected or the window doesn't have focus.

## Function

```C++
bool DGL_Input_GamepadButtonTriggered(int gamepad, DGL_GamepadButton button)
```

### Parameters

- gamepad (int) - The number of the gamepad to check, from 0 to 3.
- button ([DGL_GamepadButton](Types/#dgl_gamepadbutton)) - The button to check.

### Return

- bool - Will be true if the button was triggered and false if it was not.

## Example

```C++
if (DGL_Input_GamepadButtonTriggered(0, DGL_GAMEPAD_A))
    Jump();
```

## Related

- [DGL_Input_GamepadButtonReleased](#dgl_input_gamepadbuttonreleased)
- [DGL_Input_GamepadButtonDown](#dgl_input_gamepadbuttondown)
- [DGL_GamepadButton](Types/#dgl_gamepadbutton)

--------------------------

# DGL_Input_GamepadConnected

Returns true if the specified gamepad is connected.

Up to four gamepads can be used, numbered 0 to 3. A gamepad keeps its number until it is disconnected, and a new gamepad gets the first number that isn't being used.

The first call to any gamepad function looks for gamepads, which can take a fraction of a second. If that is noticeable, call this function once while the game is loading.

## Function

```C++
bool DGL_Input_GamepadConnected(int gamepad)
```

### Parameters

- gamepad (int) - The number of the gamepad to check, from 0 to 3.

### Return

- bool - Will be true if the gamepad is connected and false if it is not.

## Example

```C++
if (!DGL_Input_GamepadConnected(0))
    ShowKeyboardControls();
```

## Related

- [DGL_Input_GamepadButtonDown](#dgl_input_gamepadbuttondown)
- [DGL_Input_GetGamepadAxis](#dgl_input_getgamepadaxis)

--------------------------

# DGL_Input_GetGamepadAxis

Returns the position of the specified gamepad stick or trigger. Each stick has two values, one for each direction.

- Stick values go from -1.0 (left or down) to 1.0 (right or up).
- Trigger values go from 0.0 (not pressed) to 1.0 (fully pressed).

The value will be 0 when a stick is close to its center or a trigger is barely pressed, because they don't always return to exactly the same position. You don't need to add your own dead zone.

## Function

```C++
float DGL_Input_GetGamepadAxis(int gamepad, DGL_GamepadAxis axis)
```

### Parameters

- gamepad (int) - The number of the gamepad to check, from 0 to 3.
- axis ([DGL_GamepadAxis](Types/#dgl_gamepadaxis)) - The stick direction or trigger to check.

### Return

- float - The position of the stick or trigger. This will be 0 if the gamepad isn't connected or the window doesn't have focus.

## Example

```C++
DGL_Vec2 velocity;
velocity.x = DGL_Input_GetGamepadAxis(0, DGL_GAMEPAD_LEFT_STICK_X) * playerSpeed;
velocity.y = DGL_Input_GetGamepadAxis(0, DGL_GAMEPAD_LEFT_STICK_Y) * playerSpeed;
```

## Related

- [DGL_Input_GamepadConnected](#dgl_input_gamepadconnected)
- [DGL_GamepadAxis](Types/#dgl_gamepadaxis)
