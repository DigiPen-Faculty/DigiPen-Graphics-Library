//-------------------------------------------------------------------------------------------------
// file:    WindowSystem.cpp
// author:  Andy Ellinger
// brief:   Windows system
//
// Copyright © 2022 DigiPen, All rights reserved.
//-------------------------------------------------------------------------------------------------

#include "WindowSystem.h"
#include "CommonIncludes.h"
#include <stdio.h>
#include <algorithm>
#include <math.h>

#define GLFW_INCLUDE_NONE
#include <GLFW/glfw3.h>
#ifdef _WIN32
#define NOMINMAX
#define GLFW_EXPOSE_NATIVE_WIN32
#include <GLFW/glfw3native.h>
#endif

#include <stb_image.h>

#include "Error.h"
#include "InputSystem.h"
#include "GraphicsSystem.h"

namespace DGL
{

WindowSystem* gWinSys = nullptr;

//------------------------------------------------------------------ Callbacks and helper functions

namespace
{

//*************************************************************************************************
// Returns the monitor that the window is fullscreen on, or the monitor that contains most of the window
GLFWmonitor* GetCurrentMonitor(GLFWwindow* window)
{
    // If fullscreen, return the monitor
    if (GLFWmonitor* fullscreenMonitor = glfwGetWindowMonitor(window))
        return fullscreenMonitor;

    // Store the window size and top left position
    int winLeft, winTop, winWidth, winHeight;
    glfwGetWindowPos(window, &winLeft, &winTop);
    glfwGetWindowSize(window, &winWidth, &winHeight);

    // Get what GLFW considers to be the primary monitor
    GLFWmonitor* bestMonitor = glfwGetPrimaryMonitor();
    int bestOverlap = 0;

    // Look at all monitors that this window is on
    int monitorCount;
    GLFWmonitor** monitors = glfwGetMonitors(&monitorCount);
    for (int i = 0; i < monitorCount; ++i)
    {
        const GLFWvidmode* mode = glfwGetVideoMode(monitors[i]);
        if (!mode)
            continue;
        int monLeft, monTop;
        glfwGetMonitorPos(monitors[i], &monLeft, &monTop);

        // Calculate how much of the window is on this monitor
        int overlapWidth = std::min(winLeft + winWidth, monLeft + mode->width) - std::max(winLeft, monLeft);
        int overlapHeight = std::min(winTop + winHeight, monTop + mode->height) - std::max(winTop, monTop);
        if (overlapWidth > 0 && overlapHeight > 0 && overlapWidth * overlapHeight > bestOverlap)
        {
            bestOverlap = overlapWidth * overlapHeight;
            bestMonitor = monitors[i];
        }
    }

    return bestMonitor;
}

//*************************************************************************************************
// Returns the number of pixels in each unit used for window sizes, for a monitor. Windows only works in
// pixels, so this is the display scale (such as 1.5 for 150%). Other systems either do this conversion
// themselves (macOS and Wayland) or aren't scaled (X11), so this is always 1.
float GetMonitorScale([[maybe_unused]] GLFWmonitor* monitor)
{
    float scale = 1.0f;
#ifdef _WIN32
    if (monitor)
        glfwGetMonitorContentScale(monitor, &scale, nullptr);
#endif
    return scale > 0.0f ? scale : 1.0f;
}

//*************************************************************************************************
// Returns the number of pixels in each unit for the monitor the window is on (see GetMonitorScale)
float GetWindowScale([[maybe_unused]] GLFWwindow* window)
{
    float scale = 1.0f;
#ifdef _WIN32
    glfwGetWindowContentScale(window, &scale, nullptr);
#endif
    return scale > 0.0f ? scale : 1.0f;
}

//*************************************************************************************************
// Converts a size or position from units to pixels
int ToPixels(int units, float scale)
{
    return (int)lroundf(units * scale);
}

//*************************************************************************************************
// Converts a size from pixels to units. This is rounded so that a size that was set in units is the
// same when it's converted back.
DGL_Vec2 ToUnits(int width, int height, float scale)
{
    return { roundf(width / scale), roundf(height / scale) };
}

//*************************************************************************************************
void ErrorCallback(int errorCode, const char* description)
{
    // Some window features can't be used on every platform: macOS and Wayland don't support
    // window icons, and Wayland doesn't let programs set or get the window position.
    // These calls are ignored, so they aren't treated as errors.
    if (errorCode == GLFW_FEATURE_UNAVAILABLE)
    {
        fprintf(stderr, "DGL: %s\n", description);
        return;
    }

    string msg = "GLFW error " + std::to_string(errorCode) + ": " + description;
    gError->SetError(msg);
}

//*************************************************************************************************
void FramebufferSizeCallback(GLFWwindow*, int width, int height)
{
    // Nothing to do while the window is minimized
    if (width <= 0 || height <= 0)
        return;

    // Update the camera and graphics for the new size. This is also called if the window moves to a
    // display with a different scale, when the number of pixels changes but the window size doesn't.
    gGraphics->Camera.ResetWindowSize();
}

//*************************************************************************************************
void ContentScaleCallback(GLFWwindow* window, float, float)
{
    // On Windows, the size in units depends on the scale, so it can change even if the number of pixels
    // doesn't (such as when the display scale is changed while the window is fullscreen)
    int width, height;
    glfwGetFramebufferSize(window, &width, &height);
    FramebufferSizeCallback(window, width, height);
}

} // namespace

//------------------------------------------------------------------------------------ WindowSystem

//*************************************************************************************************
WindowSystem::WindowSystem()
{
    gWinSys = this;
}

//*************************************************************************************************
bool WindowSystem::Initialize(const DGL_SysInitInfo& sysInitInfo)
{
    // Check if we should create a console
    if (sysInitInfo.createConsole)
        CreateConsole();

    int width = (int)sysInitInfo.windowSize.x;
    int height = (int)sysInitInfo.windowSize.y;
    if (width <= 0 || height <= 0)
    {
        gError->SetError("Passed invalid window size to DGL_System_Init.");
        return false;
    }
    
    // Set the error callback for GLFW
    glfwSetErrorCallback(ErrorCallback);

    // Initialize GLFW (any errors will be reported through the error callback)
    if (!glfwInit())
        return false;
    mGlfwInitialized = true;

    // The graphics API is set up separately, so GLFW should not create an OpenGL context
    glfwWindowHint(GLFW_CLIENT_API, GLFW_NO_API);
    glfwWindowHint(GLFW_RESIZABLE, sysInitInfo.resizable ? GLFW_TRUE : GLFW_FALSE);
    glfwWindowHint(GLFW_DECORATED, sysInitInfo.decorated ? GLFW_TRUE : GLFW_FALSE);
    // Don't minimize a fullscreen window when it loses focus
    glfwWindowHint(GLFW_AUTO_ICONIFY, GLFW_FALSE);
    // Start hidden, so the window isn't seen empty (white) while graphics are set up. It is shown
    // once the first frame has been drawn. (GLFW ignores this for fullscreen windows.)
    glfwWindowHint(GLFW_VISIBLE, GLFW_FALSE);

#ifdef _WIN32
    // Resize the window to match if it moves to a monitor with a different display scale
    glfwWindowHint(GLFW_SCALE_TO_MONITOR, GLFW_TRUE);
#endif

    GLFWmonitor* monitor = nullptr;
    if (sysInitInfo.fullscreen)
    {
        // Use the primary monitor at its current resolution
        monitor = glfwGetPrimaryMonitor();
        const GLFWvidmode* mode = monitor ? glfwGetVideoMode(monitor) : nullptr;
        if (!mode)
        {
            gError->SetError("Couldn't find a monitor for the fullscreen window.");
            return false;
        }

        // Save the windowed size, which will be used if switching from fullscreen to windowed
        mWindowedScale = GetMonitorScale(monitor);
        mWindowedWidth = ToPixels(width, mWindowedScale);
        mWindowedHeight = ToPixels(height, mWindowedScale);

        // Center the saved windowed position on the monitor
        glfwGetMonitorPos(monitor, &mWindowedLeft, &mWindowedTop);
        mWindowedLeft += (mode->width - mWindowedWidth) / 2;
        mWindowedTop += (mode->height - mWindowedHeight) / 2;

        width = mode->width;
        height = mode->height;
        glfwWindowHint(GLFW_REFRESH_RATE, mode->refreshRate);
    }

    // Create the window
    const char* title = sysInitInfo.windowTitle ? sysInitInfo.windowTitle : "";
    mWindow = glfwCreateWindow(width, height, title, monitor, nullptr);
    if (!mWindow)
        return false;

    if (monitor)
    {
        AllowWindowsInFront();
    }
    else
    {
        // Save the size to go back to if it can't be read when switching to fullscreen
        mWindowedScale = GetWindowScale(mWindow);
        mWindowedWidth = ToPixels(width, mWindowedScale);
        mWindowedHeight = ToPixels(height, mWindowedScale);

        // GLFW rounds the scaled size down, so set the exact size
        if (mWindowedScale != 1.0f)
            glfwSetWindowSize(mWindow, mWindowedWidth, mWindowedHeight);
    }

    // Set the icon if one was provided
    if (sysInitInfo.windowIconFile)
        SetWindowIcon(sysInitInfo.windowIconFile);

    SetCallbacks();

    return true;
}

//*************************************************************************************************
void WindowSystem::Update()
{
    // Process all of the window events (this will call the callback functions)
    glfwPollEvents();

#ifdef _WIN32
    // The window is shown once the first frame has been drawn, so it's never seen empty (white).
    // If the program hasn't drawn anything by the second update, show it anyway.
    if (mUpdated)
        Show();
#else
    // Other systems don't all allow drawing to a hidden window (Wayland doesn't), so show it right away
    Show();
#endif
    mUpdated = true;
}

//*************************************************************************************************
void WindowSystem::FrameShown()
{
    Show();
}

//*************************************************************************************************
void WindowSystem::Show()
{
    if (mShown || !mWindow)
        return;

    mShown = true;
    glfwShowWindow(mWindow);
}

//*************************************************************************************************
void WindowSystem::ShutDown()
{
    if (mWindow)
    {
        glfwDestroyWindow(mWindow);
        mWindow = nullptr;
    }

    if (mGlfwInitialized)
    {
        glfwTerminate();
        mGlfwInitialized = false;
    }

    mShown = false;
    mUpdated = false;
}

//*************************************************************************************************
void WindowSystem::Close()
{
    if (mWindow)
        glfwSetWindowShouldClose(mWindow, GLFW_TRUE);
}

//*************************************************************************************************
GLFWwindow* WindowSystem::GetWindow() const
{
    return mWindow;
}

//*************************************************************************************************
void* WindowSystem::GetNativeHandle() const
{
    if (!mWindow)
        return nullptr;

#ifdef _WIN32
    return glfwGetWin32Window(mWindow);
#else
    return nullptr;
#endif
}

//*************************************************************************************************
bool WindowSystem::GetWindowExists() const
{
    return mWindow != nullptr && !glfwWindowShouldClose(mWindow);
}

//*************************************************************************************************
bool WindowSystem::GetWindowHasFocus() const
{
    return mWindow != nullptr && glfwGetWindowAttrib(mWindow, GLFW_FOCUSED) == GLFW_TRUE;
}

//*************************************************************************************************
bool WindowSystem::GetIsMinimized() const
{
    return mWindow != nullptr && glfwGetWindowAttrib(mWindow, GLFW_ICONIFIED) == GLFW_TRUE;
}

//*************************************************************************************************
int WindowSystem::GetRefreshRate() const
{
    if (!mWindow)
        return 0;

    const GLFWvidmode* mode = glfwGetVideoMode(GetCurrentMonitor(mWindow));
    return mode ? mode->refreshRate : 0;
}

//*************************************************************************************************
DGL_Vec2 WindowSystem::GetMonitorSize() const
{
    if (!mWindow)
        return DGL_Vec2{ 0 };

    GLFWmonitor* monitor = GetCurrentMonitor(mWindow);
    const GLFWvidmode* mode = glfwGetVideoMode(monitor);
    if (!mode)
        return DGL_Vec2{ 0 };

    return ToUnits(mode->width, mode->height, GetMonitorScale(monitor));
}

//*************************************************************************************************
DGL_Vec2 WindowSystem::GetWindowSize() const
{
    if (!mWindow)
        return DGL_Vec2{ 0 };

    // This uses the same units as setting the size. High resolution displays can have more than one pixel
    // for each unit, so this can be smaller than the framebuffer size.
    int width, height;
    glfwGetWindowSize(mWindow, &width, &height);

    return ToUnits(width, height, GetWindowScale(mWindow));
}

//*************************************************************************************************
DGL_Vec2 WindowSystem::GetFramebufferSize() const
{
    if (!mWindow)
        return DGL_Vec2{ 0 };

    int width, height;
    glfwGetFramebufferSize(mWindow, &width, &height);

    return { (float)width, (float)height };
}

//*************************************************************************************************
DGL_Vec2 WindowSystem::GetCursorPosition() const
{
    if (!mWindow)
        return DGL_Vec2{ 0 };

    double x, y;
    glfwGetCursorPos(mWindow, &x, &y);

    float scale = GetWindowScale(mWindow);
    return { (float)x / scale, (float)y / scale };
}

//*************************************************************************************************
void WindowSystem::SetWindowSizeAndPosition(int windowWidth, int windowHeight, int windowLeftPos, 
    int windowTopPos) const
{
    // Monitors can have different scales, so positions always use the scale of the primary monitor.
    // Otherwise, the same position could mean different places depending on where the window is.
    float scale = GetMonitorScale(glfwGetPrimaryMonitor());
    SetSizeAndPixelPosition(windowWidth, windowHeight, ToPixels(windowLeftPos, scale), ToPixels(windowTopPos, scale));
}

//*************************************************************************************************
void WindowSystem::SetSizeAndPixelPosition(int windowWidth, int windowHeight, int pixelLeft, int pixelTop) const
{
    if (!mWindow)
        return;

    if (windowWidth <= 0 || windowHeight <= 0)
    {
        gError->SetError("Passed invalid parameter for window size.");
        return;
    }

    // Size and position don't apply to a fullscreen window
    if (GetIsFullscreen())
        return;

    RestoreIfNeeded();

    // If this moves the window to a monitor with a different scale, the number of pixels and the size of
    // the title bar both change, so do it again using the new scale
    float scale = GetWindowScale(mWindow);
    for (int i = 0; i < 2; ++i)
    {
        glfwSetWindowSize(mWindow, ToPixels(windowWidth, scale), ToPixels(windowHeight, scale));
        glfwSetWindowPos(mWindow, pixelLeft, pixelTop);

        float newScale = GetWindowScale(mWindow);
        if (newScale == scale)
            break;
        scale = newScale;
    }
}

//*************************************************************************************************
void WindowSystem::SetWindowSize(int windowWidth, int windowHeight) const
{
    if (!mWindow || GetIsFullscreen())
        return;

    // Get the current position of the window (a minimized window doesn't have a useful position)
    RestoreIfNeeded();
    int left, top;
    glfwGetWindowPos(mWindow, &left, &top);

    // Set the size and position using the current left and top position
    SetSizeAndPixelPosition(windowWidth, windowHeight, left, top);
}

//*************************************************************************************************
void WindowSystem::RestoreIfNeeded() const
{
    if (glfwGetWindowAttrib(mWindow, GLFW_ICONIFIED) || glfwGetWindowAttrib(mWindow, GLFW_MAXIMIZED))
        glfwRestoreWindow(mWindow);
}

//*************************************************************************************************
void WindowSystem::AllowWindowsInFront() const
{
#ifdef _WIN32
    // This has to be done ahead of time instead of when focus is lost, because a program that is
    // stopped at a breakpoint can't respond to anything
    SetWindowPos(glfwGetWin32Window(mWindow), HWND_NOTOPMOST, 0, 0, 0, 0,
        SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE);
#endif
}

//*************************************************************************************************
void WindowSystem::SetFullscreen(bool fullscreen)
{
    if (!mWindow || fullscreen == GetIsFullscreen())
        return;

    if (fullscreen)
    {
        // A minimized window has no size or position to save
        if (glfwGetWindowAttrib(mWindow, GLFW_ICONIFIED))
            glfwRestoreWindow(mWindow);

        // Find the monitor the window is currently on
        GLFWmonitor* monitor = GetCurrentMonitor(mWindow);
        const GLFWvidmode* mode = monitor ? glfwGetVideoMode(monitor) : nullptr;
        if (!mode)
        {
            gError->SetError("Couldn't find a monitor for the fullscreen window.");
            return;
        }

        // Save the current position and size so they can be restored later. Some systems take a moment to
        // restore a minimized window, so keep the previous values if there is still no size.
        int width, height;
        glfwGetWindowSize(mWindow, &width, &height);
        if (width > 0 && height > 0)
        {
            mWindowedWidth = width;
            mWindowedHeight = height;
            mWindowedScale = GetWindowScale(mWindow);
            glfwGetWindowPos(mWindow, &mWindowedLeft, &mWindowedTop);
        }

        // Make the window fullscreen, at the current resolution
        glfwSetWindowMonitor(mWindow, monitor, 0, 0, mode->width, mode->height, mode->refreshRate);
    }
    else
    {
        // Restore the previous position and size, adjusting the size if the display scale was changed
        float scaleChange = GetWindowScale(mWindow) / mWindowedScale;
        glfwSetWindowMonitor(mWindow, nullptr, mWindowedLeft, mWindowedTop, ToPixels(mWindowedWidth, scaleChange),
            ToPixels(mWindowedHeight, scaleChange), GLFW_DONT_CARE);
    }
}

//*************************************************************************************************
bool WindowSystem::GetIsFullscreen() const
{
    return mWindow != nullptr && glfwGetWindowMonitor(mWindow) != nullptr;
}

//*************************************************************************************************
void WindowSystem::SetResizable(bool resizable) const
{
    int resizeValue;
    if (resizable)
        resizeValue = GLFW_TRUE;
    else
        resizeValue = GLFW_FALSE;

    if (mWindow)
        glfwSetWindowAttrib(mWindow, GLFW_RESIZABLE, resizeValue);
}

//*************************************************************************************************
void WindowSystem::SetDecorated(bool decorated) const
{
    int decoratedValue;
    if (decorated)
        decoratedValue = GLFW_TRUE;
    else
        decoratedValue = GLFW_FALSE;

    if (mWindow)
        glfwSetWindowAttrib(mWindow, GLFW_DECORATED, decoratedValue);
}

//*************************************************************************************************
void WindowSystem::SetCursorVisible(bool visible) const
{
    int visibleValue;
    if (visible)
        visibleValue = GLFW_CURSOR_NORMAL;
    else
        visibleValue = GLFW_CURSOR_HIDDEN;

    if (mWindow)
        glfwSetInputMode(mWindow, GLFW_CURSOR, visibleValue);
}

//*************************************************************************************************
void WindowSystem::CreateConsole() const
{
#ifdef _WIN32
    // Only create a console if the program doesn't already have one
    if (GetConsoleWindow() != nullptr || !AllocConsole())
        return;

    // Set it up to show stdout and stderr
    FILE* dummy;
    freopen_s(&dummy, "CONOUT$", "w", stdout);
    freopen_s(&dummy, "CONOUT$", "w", stderr);
#endif
}

//*************************************************************************************************
void WindowSystem::SetWindowIcon(const char* fileName) const
{
    // Load the image as 8-bit RGBA pixels
    int width, height, channels;
    unsigned char* pixels = stbi_load(fileName, &width, &height, &channels, 4);
    if (!pixels)
    {
        string msg = "Failed to load window icon file \"";
        msg += fileName;
        msg += "\": ";
        msg += stbi_failure_reason();
        gError->SetError(msg);
        return;
    }

    GLFWimage image{ width, height, pixels };
    glfwSetWindowIcon(mWindow, 1, &image);

    stbi_image_free(pixels);
}

//*************************************************************************************************
void WindowSystem::SetCallbacks() const
{
    gInput->SetCallbacks();
    glfwSetFramebufferSizeCallback(mWindow, FramebufferSizeCallback);
    glfwSetWindowContentScaleCallback(mWindow, ContentScaleCallback);
}

} // namepspace DGL

using namespace DGL;

//*************************************************************************************************
bool DGL_Window_HasFocus(void)
{
    return gWinSys->GetWindowHasFocus();
}

//*************************************************************************************************
DGL_Vec2 DGL_Window_GetMonitorSize(void)
{
    return gWinSys->GetMonitorSize();
}

//*************************************************************************************************
DGL_Vec2 DGL_Window_GetSize(void)
{
    return gWinSys->GetWindowSize();
}

//*************************************************************************************************
void DGL_Window_SetSizeAndPosition(int windowWidth, int windowHeight, int windowLeftPos, int windowTopPos)
{
    gWinSys->SetWindowSizeAndPosition(windowWidth, windowHeight, windowLeftPos, windowTopPos);
}

//*************************************************************************************************
void DGL_Window_SetSize(int windowWidth, int windowHeight)
{
    gWinSys->SetWindowSize(windowWidth, windowHeight);
}

//*************************************************************************************************
void DGL_Window_SetFullscreen(bool fullscreen)
{
    gWinSys->SetFullscreen(fullscreen);
}

//*************************************************************************************************
bool DGL_Window_IsFullscreen(void)
{
    return gWinSys->GetIsFullscreen();
}

//*************************************************************************************************
void DGL_Window_SetResizable(bool resizable)
{
    gWinSys->SetResizable(resizable);
}

//*************************************************************************************************
void DGL_Window_SetDecorated(bool decorated)
{
    gWinSys->SetDecorated(decorated);
}
