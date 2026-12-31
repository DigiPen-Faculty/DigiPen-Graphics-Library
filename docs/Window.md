This file includes all the functions in the Window section.

# Table Of Contents

- [DGL_Window_GetMonitorSize](#dgl_window_getmonitorsize)
- [DGL_Window_GetSize](#dgl_window_getsize)
- [DGL_Window_HasFocus](#dgl_window_hasfocus)
- [DGL_Window_IsFullscreen](#dgl_window_isfullscreen)
- [DGL_Window_SetDecorated](#dgl_window_setdecorated)
- [DGL_Window_SetFullscreen](#dgl_window_setfullscreen)
- [DGL_Window_SetResizable](#dgl_window_setresizable)
- [DGL_Window_SetSize](#dgl_window_setsize)
- [DGL_Window_SetSizeAndPosition](#dgl_window_setsizeandposition)

--------------------------

# DGL_Window_GetMonitorSize

Returns the width and height of the monitor that the window is on. If the window is on more than one monitor, this is the one that contains the largest part of the window.

This uses the same units as [DGL_Window_SetSize](#dgl_window_setsize), so it is smaller than the monitor's resolution when the display scale is above 100%. For example, on Windows a 3840 by 2160 monitor with a scale of 150% will return (2560, 1440).

## Function

```C++
DGL_Vec2 DGL_Window_GetMonitorSize(void)
```

### Parameters

- This function has no parameters.

### Return

- [DGL_Vec2](Types/#dgl_vec2) - This will contain the width of the monitor in the X value and the height in the Y value.

## Example

```C++
DGL_Vec2 monitorSize = DGL_Window_GetMonitorSize();
DGL_Window_SetSizeAndPosition((int)monitorSize.x / 2, (int)monitorSize.y / 2, 100, 100);
```

## Related

- [DGL_Window_GetSize](#dgl_window_getsize)

--------------------------

# DGL_Window_GetSize

Returns the size of the client area of the window (not including title bar or borders). On Windows, this will be (0, 0) while the window is minimized.

This uses the same units as [DGL_Window_SetSize](#dgl_window_setsize). On high resolution displays on Windows (with a display scale above 100%), macOS (Retina), and Linux systems that use Wayland, the window has more pixels than this. For example, on Windows with a scale of 150%, a window with a size of (1024, 768) has 1536 by 1152 pixels. Everything is still drawn using all of the pixels, so it will look sharper, but sizes and positions stay the same as on other displays.

## Function

```C++
DGL_Vec2 DGL_Window_GetSize(void)
```

### Parameters

- This function has no parameters.

### Return

- [DGL_Vec2](Types/#dgl_vec2) - This will contain the width of the window in the X value and the height in the Y value.

## Example

```C++
DGL_Vec2 windowSize = DGL_Window_GetSize();
float center = windowSize.x / 2.0f;
```

## Related

- [DGL_Window_GetMonitorSize](#dgl_window_getmonitorsize)

--------------------------

# DGL_Window_HasFocus

Returns true if the application window currently has focus, and false if it does not.

This can be used to do things such as automatically pause and resume when the application window is minimized or un-selected.

## Function

```C++
bool DGL_Window_HasFocus(void)
```

### Parameters

- This function has no parameters.

### Return

- bool - This will be true if the application window currently has focus and false if it does not.

## Example

```C++
if (!DGL_Window_HasFocus())
    PauseGame();
```

## Related

- None

--------------------------

# DGL_Window_IsFullscreen

Returns true if the window is currently fullscreen, and false if it is not.

## Function

```C++
bool DGL_Window_IsFullscreen(void)
```

### Parameters

- This function has no parameters.

### Return

- bool - This will be true if the window is currently fullscreen and false if it is not.

## Example

```C++
// Switch between fullscreen and windowed
if (DGL_Input_KeyTriggered(DGL_KEY_F11))
    DGL_Window_SetFullscreen(!DGL_Window_IsFullscreen());
```

## Related

- [DGL_Window_SetFullscreen](#dgl_window_setfullscreen)

--------------------------

# DGL_Window_SetDecorated

Shows or hides the title bar and borders of the window. The starting value is set with the `decorated` variable in [DGL_SysInitInfo](Types/#dgl_sysinitinfo).

## Function

```C++
void DGL_Window_SetDecorated(bool decorated)
```

### Parameters

- decorated (bool) - Pass in true to show the title bar and borders, or false for a borderless window.

### Return

- This function does not return anything.

## Example

```C++
DGL_Window_SetDecorated(false);
```

## Related

- [DGL_Window_SetResizable](#dgl_window_setresizable)
- [DGL_SysInitInfo](Types/#dgl_sysinitinfo)

--------------------------

# DGL_Window_SetFullscreen

Makes the window fullscreen on its current monitor, or returns it to a normal window. A fullscreen window uses the current resolution of the monitor. When returning to a normal window, the previous size and position are restored.

The starting value is set with the `fullscreen` variable in [DGL_SysInitInfo](Types/#dgl_sysinitinfo).

## Function

```C++
void DGL_Window_SetFullscreen(bool fullscreen)
```

### Parameters

- fullscreen (bool) - Pass in true to make the window fullscreen, or false to return to a normal window.

### Return

- This function does not return anything.

## Example

```C++
DGL_Window_SetFullscreen(true);
```

## Related

- [DGL_Window_IsFullscreen](#dgl_window_isfullscreen)
- [DGL_SysInitInfo](Types/#dgl_sysinitinfo)

--------------------------

# DGL_Window_SetResizable

Sets whether the user can resize the window. The size can still be changed with [DGL_Window_SetSize](#dgl_window_setsize). The starting value is set with the `resizable` variable in [DGL_SysInitInfo](Types/#dgl_sysinitinfo).

## Function

```C++
void DGL_Window_SetResizable(bool resizable)
```

### Parameters

- resizable (bool) - Pass in true to allow the user to resize the window, or false to prevent it.

### Return

- This function does not return anything.

## Example

```C++
DGL_Window_SetResizable(false);
```

## Related

- [DGL_Window_SetDecorated](#dgl_window_setdecorated)
- [DGL_Window_SetSize](#dgl_window_setsize)
- [DGL_SysInitInfo](Types/#dgl_sysinitinfo)

--------------------------

# DGL_Window_SetSize

Changes the width and height of the application window, leaving it in the same position. The width and height are the size of the drawable area (not including the title bar and borders).

The display scale is applied to this size, so the window can have more pixels than this. See [DGL_Window_GetSize](#dgl_window_getsize). Windows may limit the size of a window that doesn't fit on the desktop, so use [DGL_Window_GetMonitorSize](#dgl_window_getmonitorsize) to check how much space there is.

This has no effect while the window is fullscreen.

## Function

```C++
void DGL_Window_SetSize(int windowWidth, int windowHeight)
```

### Parameters

- windowWidth (int) - The width to use for the new window size.
- windowHeight (int) - The height to use for the new window size.

### Return

- This function does not return anything.

## Example

```C++
DGL_Window_SetSize(1024, 768);
```

## Related

- [DGL_Window_SetSizeAndPosition](#dgl_window_setsizeandposition)

--------------------------

# DGL_Window_SetSizeAndPosition

Changes the width, height, and position of the application window. The width and height are the size of the drawable area (not including the title bar and borders).

The display scale is applied to the size and position. If there are monitors with different scales, the size uses the scale of the monitor the window will be on, and the position always uses the scale of the primary monitor.

This has no effect while the window is fullscreen. To fill the whole monitor, use [DGL_Window_SetFullscreen](#dgl_window_setfullscreen) instead. On Linux systems that use Wayland, programs can't set the window position, so only the size will change.

## Function

```C++
void DGL_Window_SetSizeAndPosition(int windowWidth, int windowHeight, int windowLeftPos, int windowTopPos)
```

### Parameters

- windowWidth (int) - The width to use for the new window size.
- windowHeight (int) - The height to use for the new window size.
- windowLeftPos (int) - The desktop X position to put the top left corner of the drawable area at. 0 is the left side of the primary monitor.
- windowTopPos (int) - The desktop Y position to put the top left corner of the drawable area at. 0 is the top of the primary monitor, so the title bar will not be visible if this is 0.

### Return

- This function does not return anything.

## Example

```C++
DGL_Vec2 monitorSize = DGL_Window_GetMonitorSize();
DGL_Window_SetSizeAndPosition((int)monitorSize.x / 2, (int)monitorSize.y / 2, 100, 100);
```

## Related

- [DGL_Window_SetSize](#dgl_window_setsize)
- [DGL_Window_SetFullscreen](#dgl_window_setfullscreen)
