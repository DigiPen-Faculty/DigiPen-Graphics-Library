//-------------------------------------------------------------------------------------------------
// file:    DGL.cpp
// author:  Andy Ellinger
// brief:   Base DGL functionality
//
// Copyright © 2026 DigiPen, All rights reserved.
//-------------------------------------------------------------------------------------------------

#include "DGL.h"
#include <chrono>

#include "Error.h"
#include "FrameRateController.h"
#include "InputSystem.h"
#include "GraphicsSystem.h"
#include "WindowSystem.h"

// The error handler is first so that it is created before the other systems and destroyed after them
DGL::ErrorHandler error;
DGL::GraphicsSystem graphics;
DGL::FrameRateController frameController;
DGL::WindowSystem winSys;
DGL::InputSystem input;

// Set between successful calls to DGL_System_Init and DGL_System_Exit
static bool initialized = false;

//*************************************************************************************************
bool DGL_System_Init(const DGL_SysInitInfo& sysInitInfo)
{
    if (initialized)
    {
        error.SetError("Called DGL_System_Init again without calling DGL_System_Exit.");
        return false;
    }

    // Initialize the window and check for an error
    if (!winSys.Initialize(sysInitInfo))
    {
        winSys.ShutDown();
        return false;
    }

    // Initialize graphics and check for an error
    if (!graphics.Initialize(sysInitInfo))
    {
        winSys.ShutDown();
        return false;
    }

    // Initialize the frame rate controller with the provided max frame rate
    frameController.Initialize(sysInitInfo.maxFrameRate);

    initialized = true;
    return true;
}

//*************************************************************************************************
void DGL_System_Reset(void)
{
    // Reset the frame rate controller
    frameController.Reset();
}

//*************************************************************************************************
void DGL_System_FrameControl(void)
{
    // Delay to match the desired frame rate (if necessary)
    frameController.StartFrame();
}

//*************************************************************************************************
void DGL_System_Update(void)
{
    // Update the input system
    // This should always happen before updating the window
    // (previous input data needs to be saved before handling Windows messages)
    input.Update();

    // Update the window system
    winSys.Update();

    // Get the mouse position after the window system has processed the latest mouse movement
    input.UpdateMouse();

    // Get the gamepad state after the window system has found gamepads that were connected or disconnected
    input.UpdateGamepads();
}

//*************************************************************************************************
void DGL_System_Exit(void)
{
    // Shut down graphics
    graphics.ShutDown();
    // Shut down the window
    winSys.ShutDown();
    // Clear the input data, so it doesn't carry over if DGL is initialized again
    input.Reset();

    initialized = false;
}

//*************************************************************************************************
bool DGL_System_DoesWindowExist(void)
{
    return winSys.GetWindowExists();
}

//*************************************************************************************************
void DGL_System_CloseWindow(void)
{
    winSys.Close();
}

//*************************************************************************************************
void* DGL_System_GetNativeWindowHandle(void)
{
    return winSys.GetNativeHandle();
}

//*************************************************************************************************
double DGL_System_GetDeltaTime(void)
{
    return frameController.GetDeltaTime();
}

//*************************************************************************************************
unsigned DGL_System_GetFrameCount(void)
{
    return frameController.GetFrameCount();
}

//*************************************************************************************************
double DGL_System_GetTime(void)
{
    // Use a steady (monotonic) high-resolution clock, converted to seconds
    auto now = std::chrono::steady_clock::now().time_since_epoch();
    return std::chrono::duration<double>(now).count();
}
