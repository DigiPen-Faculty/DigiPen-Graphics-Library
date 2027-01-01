This page contains all the functions in the System section.

# Table Of Contents

- [DGL_System_CloseWindow](#dgl_system_closewindow)
- [DGL_System_DoesWindowExist](#dgl_system_doeswindowexist)
- [DGL_System_Exit](#dgl_system_exit)
- [DGL_System_FrameControl](#dgl_system_framecontrol)
- [DGL_System_GetDeltaTime](#dgl_system_getdeltatime)
- [DGL_System_GetLastError](#dgl_system_getlasterror)
- [DGL_System_GetNativeWindowHandle](#dgl_system_getnativewindowhandle)
- [DGL_System_GetTime](#dgl_system_gettime)
- [DGL_System_Init](#dgl_system_init)
- [DGL_System_Update](#dgl_system_update)

--------------------------

# DGL_System_CloseWindow

Tells the window to close. After this, [DGL_System_DoesWindowExist](#dgl_system_doeswindowexist) will return false, which should end your game loop. You still need to call [DGL_System_Exit](#dgl_system_exit) after the loop.

## Function

```C++
void DGL_System_CloseWindow(void)
```

### Parameters

- This function has no parameters.

### Return

- This function does not return anything.

## Example

```C++
if (DGL_Input_KeyTriggered(DGL_KEY_ESCAPE))
    DGL_System_CloseWindow();
```

## Related

- [DGL_System_DoesWindowExist](#dgl_system_doeswindowexist)
- [DGL_System_Exit](#dgl_system_exit)

--------------------------

# DGL_System_DoesWindowExist

Returns false if there is no window or if it has been told to close, and true if there is a window. The window can be closed by the user or by calling [DGL_System_CloseWindow](#dgl_system_closewindow). This is used to check if you should break out of your game loop and exit.

## Function

```C++
bool DGL_System_DoesWindowExist(void)
```

### Parameters

- This function has no parameters.

### Return

- bool - This will be false if there is no window or if it has been told to close, and true if there is a window.

## Example

```C++
if (!DGL_System_DoesWindowExist())
    gameRunning = false;
```

## Related

- [DGL_System_CloseWindow](#dgl_system_closewindow)

--------------------------

# DGL_System_Exit

Shuts down the graphics system and the window.

You should free all meshes, textures, and shaders before calling this. Anything that was not freed will be released, and an error will be set that lists how many of each there were. You can check for this with [DGL_System_GetLastError](#dgl_system_getlasterror). Do not use pointers to any DGL objects after calling this function.

After this, [DGL_System_Init](#dgl_system_init) can be called again.

## Function

```C++
void DGL_System_Exit(void)
```

### Parameters

- This function has no parameters.

### Return

- This function does not return anything.

## Example

```C++
DGL_Graphics_FreeMesh(&mesh);
DGL_Graphics_FreeTexture(&texture);

DGL_System_Exit();
```

## Related

- [DGL_System_Init](#dgl_system_init)
- [DGL_System_GetLastError](#dgl_system_getlasterror)

--------------------------

# DGL_System_FrameControl

Tells the framerate controller a new frame is beginning, and delays if necessary to match max framerate.

This must be called at the beginning of every update loop.

The max framerate is set with the `maxFrameRate` variable in [DGL_SysInitInfo](Types#dgl_sysinitinfo). While the window is minimized, the framerate is also limited to the monitor's refresh rate.

## Function

```C++
void DGL_System_FrameControl(void)
```

### Parameters

- This function has no parameters.

### Return

- This function does not return anything.

## Example

```C++
bool running = true;
while (running)
{
    DGL_System_FrameControl();
    DGL_System_Update();

    // Update the game

    if (!DGL_System_DoesWindowExist() || DGL_Input_KeyTriggered(DGL_KEY_ESCAPE))
        running = false;
}
```

## Related

- [DGL_System_GetDeltaTime](#dgl_system_getdeltatime)
- [DGL_System_Update](#dgl_system_update)
- [DGL_SysInitInfo](Types#dgl_sysinitinfo)

--------------------------

# DGL_System_GetDeltaTime

Returns the time between when [DGL_System_FrameControl](#dgl_system_framecontrol) was called on the last frame and on this frame, in seconds.

## Function

```C++
double DGL_System_GetDeltaTime(void)
```

### Parameters

- This function has no parameters.

### Return

- double - The time between the beginning of the last frame and the beginning of this frame, in seconds.

## Example

```C++
playerPosition += playerVelocity * (float)DGL_System_GetDeltaTime();
```

## Related

- [DGL_System_FrameControl](#dgl_system_framecontrol)
- [DGL_System_GetTime](#dgl_system_gettime)

--------------------------

# DGL_System_GetLastError

Returns the text of the last error in the DGL systems. The error is not cleared after calling this, so it will stay the same until there is another error.

When using the Debug version of the library, errors are also printed to `stderr`. On Windows they are shown in a message box too (once for each different message). If a debugger is attached, the program will stop at the error.

If the [Vulkan SDK](https://vulkan.lunarg.com) is installed, the Debug version also uses its validation layer, which checks for incorrect use of Vulkan. These errors start with "Vulkan validation error", and are usually caused by a problem in a custom shader or in DGL itself.

## Function

```C++
const char* DGL_System_GetLastError(void)
```

### Parameters

- This function has no parameters.

### Return

- const char* - This will contain text describing the last error that occurred in the DGL. It will be an empty string if there have not been any errors.

## Example

```C++
if (!DGL_System_Init(initInfo))
{
    printf("%s\n", DGL_System_GetLastError());
    return 1;
}
```

## Related

- None

--------------------------

# DGL_System_GetNativeWindowHandle

Returns the native operating system window handle, which is an `HWND` on Windows. This is only needed for advanced uses, such as passing the window to another library.

This is only available on Windows. It will always return NULL on other systems.

## Function

```C++
void* DGL_System_GetNativeWindowHandle(void)
```

### Parameters

- This function has no parameters.

### Return

- void* - The handle of the application window, or NULL if there is no window or if not running on Windows.

## Example

```C++
// This requires including Windows.h
HWND windowHandle = (HWND)DGL_System_GetNativeWindowHandle();
```

## Related

- None

--------------------------

# DGL_System_GetTime

Returns the current system time according to the user's computer, in seconds since January 1, 1970 (UTC).

This will jump forward or backward if the computer's clock is changed while the program is running. To find how much time has passed between frames, use [DGL_System_GetDeltaTime](#dgl_system_getdeltatime).

## Function

```C++
double DGL_System_GetTime(void)
```

### Parameters

- This function has no parameters.

### Return

- double - The current system time, in seconds.

## Example

```C++
double currentTime = DGL_System_GetTime();
if (currentTime - lastSavedTime > 3.0)
{
    lastSavedTime = currentTime;
    // Do some timed logic
}
```

## Related

- [DGL_System_GetDeltaTime](#dgl_system_getdeltatime)

--------------------------

# DGL_System_Init

Initializes the DGL using the specified options. This will create the window and initialize graphics and the framerate controller. Returns true if successful, or false if there was a problem with initialization.

After this succeeds, [DGL_System_Exit](#dgl_system_exit) must be called before it can be called again.

On Windows, the window stays hidden until the first frame has been drawn, so that it isn't empty while the game is loading. If nothing has been drawn by the second call to [DGL_System_Update](#dgl_system_update), it is shown anyway. If loading takes a long time, draw a loading screen first so the player can see that the game is running.

## Function

```C++
bool DGL_System_Init(const DGL_SysInitInfo& sysInitInfo)
```

### Parameters

- sysInitInfo (const [DGL_SysInitInfo](Types#dgl_sysinitinfo)&) - A [DGL_SysInitInfo](Types#dgl_sysinitinfo) struct with the settings to use when initializing the DGL.

### Return

- bool - This will be true if everything was initialized, and false if there was a problem. Use [DGL_System_GetLastError](#dgl_system_getlasterror) to find out what the problem was.

## Example

```C++
DGL_SysInitInfo initInfo;
initInfo.windowTitle = "Awesome Game";

if (!DGL_System_Init(initInfo))
{
    printf("%s\n", DGL_System_GetLastError());
    return 1;
}
```

## Related

- [DGL_SysInitInfo](Types#dgl_sysinitinfo)
- [DGL_System_Exit](#dgl_system_exit)
- [DGL_System_GetLastError](#dgl_system_getlasterror)

--------------------------

# DGL_System_Update

Updates input and window messages. Should be called near the beginning of the update loop.

## Function

```C++
void DGL_System_Update(void)
```

### Parameters

- This function has no parameters.

### Return

- This function does not return anything.

## Example

```C++
bool running = true;
while (running)
{
    DGL_System_FrameControl();
    DGL_System_Update();

    // Update the game

    if (!DGL_System_DoesWindowExist() || DGL_Input_KeyTriggered(DGL_KEY_ESCAPE))
        running = false;
}
```

## Related

- [DGL_System_FrameControl](#dgl_system_framecontrol)
