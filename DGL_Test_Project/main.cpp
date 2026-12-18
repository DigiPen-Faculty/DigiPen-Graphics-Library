//-------------------------------------------------------------------------------------------------
// file:    main.cpp
// brief:   DGL feature test.
//
//          Run with no arguments for an interactive test (the controls are printed to the console).
//          Run with "--selftest" to run automated checks of the window and input systems. Input is
//          sent directly to the test window, so it does not affect other programs. Returns the
//          number of failed checks.
//          Run with "--capture <seconds>" to show the test scene without changes for that long,
//          so a screenshot can be taken and compared between DGL versions.
//
// Copyright © 2026 DigiPen, All rights reserved.
//-------------------------------------------------------------------------------------------------

#include "DGL.h"
#include "TestScene.h"

#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>

// Windows is only used by the self-test to send input to the window and check window state.
// On other platforms, the self-test skips the input and native window checks.
#if defined(_WIN32)
#define WIN32_LEAN_AND_MEAN
#include <Windows.h>
#endif

namespace
{

const int cWindowWidth = 1024;
const int cWindowHeight = 768;

TestScene gScene;

//*************************************************************************************************
// Runs one frame, drawing the test scene plus an optional extra square
void RunFrame(const DGL_Vec2* extraSquarePos = nullptr, const DGL_Color* extraSquareColor = nullptr)
{
    DGL_System_FrameControl();
    DGL_System_Update();

    DGL_Graphics_StartDrawing();
    TestScene_Draw(gScene);
    if (extraSquarePos && extraSquareColor)
    {
        DGL_Graphics_SetTexture(gScene.whiteTexture);
        DGL_Graphics_SetCB_TintColor(*extraSquareColor);
        DGL_Graphics_SetCB_TransformData(*extraSquarePos, { 30.0f, 30.0f }, 0.0f);
        DGL_Graphics_DrawMesh(gScene.whiteSquare, DGL_DM_TRIANGLELIST);
        DGL_Graphics_SetCB_TintColor({ 1.0f, 1.0f, 1.0f, 1.0f });
    }
    DGL_Graphics_FinishDrawing();
}

//-------------------------------------------------------------------------------------- Self test

int gFailures = 0;

//*************************************************************************************************
void Check(bool condition, const char* description)
{
    printf("[%s] %s\n", condition ? "PASS" : "FAIL", description);
    if (!condition)
        ++gFailures;
}

//*************************************************************************************************
bool Near(float a, float b, float tolerance = 0.5f)
{
    return fabsf(a - b) <= tolerance;
}

//*************************************************************************************************
bool SizeIs(DGL_Vec2 size, int width, int height)
{
    return Near(size.x, (float)width) && Near(size.y, (float)height);
}

//*************************************************************************************************
// Runs frames until the window reaches the expected size (window changes can take a few frames)
bool WaitForSize(int width, int height)
{
    for (int i = 0; i < 60 && !SizeIs(DGL_Window_GetSize(), width, height); ++i)
        RunFrame();
    return SizeIs(DGL_Window_GetSize(), width, height);
}

#if defined(_WIN32)
//*************************************************************************************************
// Sends a key message directly to the window, the same way Windows does for a real key press
void PostKey(HWND window, UINT virtualKey, bool down, bool extended = false)
{
    UINT scanCode = MapVirtualKeyA(virtualKey, MAPVK_VK_TO_VSC);
    LPARAM lParam = 1 | (scanCode << 16) | (extended ? (1 << 24) : 0);
    if (!down)
        lParam |= (1u << 30) | (1u << 31);
    PostMessageA(window, down ? WM_KEYDOWN : WM_KEYUP, virtualKey, lParam);
}

//*************************************************************************************************
// Presses and releases a key, checking that DGL reports the expected key values
void CheckKey(HWND window, UINT virtualKey, unsigned char dglKey, const char* name, bool extended = false,
    unsigned char dglCombinedKey = 0)
{
    char description[128];

    PostKey(window, virtualKey, true, extended);
    RunFrame();
    bool down = DGL_Input_KeyDown(dglKey) && DGL_Input_KeyTriggered(dglKey);
    if (dglCombinedKey)
        down = down && DGL_Input_KeyDown(dglCombinedKey);
    snprintf(description, sizeof(description), "%s press is reported as down and triggered", name);
    Check(down, description);

    PostKey(window, virtualKey, false, extended);
    RunFrame();
    bool released = !DGL_Input_KeyDown(dglKey) && DGL_Input_KeyReleased(dglKey);
    if (dglCombinedKey)
        released = released && !DGL_Input_KeyDown(dglCombinedKey);
    snprintf(description, sizeof(description), "%s release is reported as released", name);
    Check(released, description);
}

//*************************************************************************************************
void CheckMouseButton(HWND window, UINT downMessage, UINT upMessage, unsigned char dglKey, const char* name)
{
    char description[128];

    PostMessageA(window, downMessage, 0, MAKELPARAM(10, 10));
    RunFrame();
    snprintf(description, sizeof(description), "%s mouse button press is reported", name);
    Check(DGL_Input_KeyDown(dglKey) && DGL_Input_KeyTriggered(dglKey), description);

    PostMessageA(window, upMessage, 0, MAKELPARAM(10, 10));
    RunFrame();
    snprintf(description, sizeof(description), "%s mouse button release is reported", name);
    Check(!DGL_Input_KeyDown(dglKey) && DGL_Input_KeyReleased(dglKey), description);
}
#endif

//*************************************************************************************************
bool NoErrors()
{
    const char* error = DGL_System_GetLastError();
    if (error && error[0])
    {
        printf("       Last DGL error: %s\n", error);
        return false;
    }
    return true;
}

//*************************************************************************************************
// Creates a white square with the vertex alpha
DGL_Mesh* CreateAlphaSquare(float alpha)
{
    const DGL_Color color{ 1.0f, 1.0f, 1.0f, alpha };
    return TestScene_CreateSquare(color, color, color, color);
}

//*************************************************************************************************
// Draws a square centered on the world position, using the current texture and blend mode
void DrawSquare(const DGL_Mesh* mesh, const DGL_Vec2& position, float size, const DGL_Color& tint)
{
    DGL_Graphics_SetCB_TintColor(tint);
    DGL_Graphics_SetCB_TransformData(position, { size, size }, 0.0f);
    DGL_Graphics_DrawMesh(mesh, DGL_DM_TRIANGLELIST);
}

//*************************************************************************************************
// Checks the color on the screen at a world position (with the default camera). The window's pixels
// can only be read on Windows, so this only prints that it was skipped on other platforms.
void CheckPixel(const DGL_Vec2& position, const DGL_Color& expected, const char* description)
{
#if defined(_WIN32)
    HWND window = (HWND)DGL_System_GetNativeWindowHandle();
    const UINT cClientWithGpuContent = 3; // PW_CLIENTONLY | PW_RENDERFULLCONTENT

    HDC windowDC = GetDC(window);
    HDC memoryDC = CreateCompatibleDC(windowDC);
    HBITMAP bitmap = CreateCompatibleBitmap(windowDC, cWindowWidth, cWindowHeight);
    HGDIOBJ oldBitmap = SelectObject(memoryDC, bitmap);
    PrintWindow(window, memoryDC, cClientWithGpuContent);
    COLORREF color = GetPixel(memoryDC, (int)(position.x + cWindowWidth / 2.0f), (int)(cWindowHeight / 2.0f - position.y));
    SelectObject(memoryDC, oldBitmap);
    DeleteObject(bitmap);
    DeleteDC(memoryDC);
    ReleaseDC(window, windowDC);

    bool matches = Near(GetRValue(color), expected.r * 255.0f, 3.0f) &&
        Near(GetGValue(color), expected.g * 255.0f, 3.0f) && Near(GetBValue(color), expected.b * 255.0f, 3.0f);
    Check(matches, description);
    if (!matches)
        printf("       Expected %.0f %.0f %.0f, got %d %d %d\n", expected.r * 255.0f, expected.g * 255.0f,
            expected.b * 255.0f, GetRValue(color), GetGValue(color), GetBValue(color));
#else
    (void)position;
    (void)expected;
    printf("       Skipping: %s (pixels can only be read on Windows)\n", description);
#endif
}

//*************************************************************************************************
// Draws the same thing for a few frames, so it's on the screen when the pixels are read
template <typename DrawFunction>
void ShowFrames(DrawFunction draw)
{
    for (int i = 0; i < 5; ++i)
    {
        DGL_System_FrameControl();
        DGL_System_Update();
        DGL_Graphics_StartDrawing();
        draw();
        DGL_Graphics_FinishDrawing();
    }
}

//*************************************************************************************************
// Checks the colors and positions of things drawn with different settings
void CheckDrawing()
{
    const DGL_Color white{ 1.0f, 1.0f, 1.0f, 1.0f };
    const DGL_Color gray{ 0.5f, 0.5f, 0.5f, 1.0f };
    const DGL_Color red{ 1.0f, 0.0f, 0.0f, 1.0f };
    const DGL_Color green{ 0.0f, 1.0f, 0.0f, 1.0f };
    const DGL_Color halfBlue{ 0.0f, 0.0f, 1.0f, 0.5f };

    // Drawing without setting a transform (this must be checked before anything sets one)
    DGL_Graphics_StartMesh();
    DGL_Graphics_AddTriangle({ -50.0f, -50.0f }, white, { 0, 0 }, { 50.0f, -50.0f }, white, { 0, 0 },
        { 0.0f, 50.0f }, white, { 0, 0 });
    DGL_Mesh* bigTriangle = DGL_Graphics_EndMesh();
    DGL_Graphics_SetTexture(gScene.whiteTexture);
    ShowFrames([&]() { DGL_Graphics_DrawMesh(bigTriangle, DGL_DM_TRIANGLELIST); });
    CheckPixel({ 0.0f, 0.0f }, white, "A mesh is drawn at its own size if no transform is set");
    DGL_Graphics_FreeMesh(&bigTriangle);

    // Alpha and blend modes, drawn over a gray bar
    DGL_Mesh* halfSquare = CreateAlphaSquare(0.5f);
    ShowFrames([&]()
        {
            DGL_Graphics_SetBlendMode(DGL_BM_NONE);
            DrawSquare(gScene.whiteSquare, { 0.0f, 0.0f }, 800.0f, gray);
            DGL_Graphics_SetBlendMode(DGL_BM_BLEND);
            DrawSquare(gScene.whiteSquare, { -200.0f, 0.0f }, 80.0f, { 1.0f, 0.0f, 0.0f, 0.5f });
            DrawSquare(halfSquare, { -100.0f, 0.0f }, 80.0f, red);
            DGL_Graphics_SetCB_Alpha(0.5f);
            DrawSquare(halfSquare, { 0.0f, 0.0f }, 80.0f, red);
            DGL_Graphics_SetCB_Alpha(1.0f);
            DGL_Graphics_SetBlendMode(DGL_BM_ADD);
            DrawSquare(gScene.whiteSquare, { 100.0f, 0.0f }, 80.0f, { 0.4f, 0.2f, 0.0f, 0.5f });
            DGL_Graphics_SetBlendMode(DGL_BM_MULTIPLY);
            DrawSquare(gScene.whiteSquare, { 200.0f, 0.0f }, 80.0f, { 1.0f, 0.5f, 0.0f, 1.0f });
        });
    CheckPixel({ -200.0f, 0.0f }, { 0.75f, 0.25f, 0.25f, 1.0f }, "Tint alpha makes a mesh transparent");
    CheckPixel({ -100.0f, 0.0f }, { 0.75f, 0.25f, 0.25f, 1.0f }, "Vertex alpha makes a mesh transparent");
    CheckPixel({ 0.0f, 0.0f }, { 0.625f, 0.375f, 0.375f, 1.0f }, "The alpha setting is multiplied with vertex alpha");
    CheckPixel({ 100.0f, 0.0f }, { 0.7f, 0.6f, 0.5f, 1.0f }, "Additive blending fades with alpha");
    CheckPixel({ 200.0f, 0.0f }, { 0.5f, 0.25f, 0.0f, 1.0f }, "Multiply blending multiplies the colors");
    DGL_Graphics_FreeMesh(&halfSquare);

    // Drawing something transparent on an opaque part of a render texture must leave it opaque
    ShowFrames([&]()
        {
            DGL_Graphics_SetBlendMode(DGL_BM_BLEND);
            DGL_Graphics_ClearRenderTexture(gScene.renderTexture, { 0.0f, 0.0f, 0.0f, 0.0f });
            DGL_Graphics_SetTexture(gScene.whiteTexture);
            DGL_Graphics_SetCB_TransformData({ 0.0f, 0.0f }, { 200.0f, 200.0f }, 0.0f);
            DGL_Graphics_SetCB_TintColor(green);
            DGL_Graphics_DrawMeshToTexture(gScene.whiteSquare, DGL_DM_TRIANGLELIST, gScene.renderTexture);
            DGL_Graphics_SetCB_TintColor(halfBlue);
            DGL_Graphics_DrawMeshToTexture(gScene.whiteSquare, DGL_DM_TRIANGLELIST, gScene.renderTexture);
            DrawSquare(gScene.whiteSquare, { 0.0f, 0.0f }, 400.0f, white);
            DGL_Graphics_SetTexture(gScene.renderTexture);
            DrawSquare(gScene.whiteSquare, { 0.0f, 0.0f }, 256.0f, white);
        });
    CheckPixel({ 0.0f, 0.0f }, { 0.0f, 0.5f, 0.5f, 1.0f }, "Transparent drawing keeps a render texture opaque");

    // Setting the whole constant buffer. The world matrix is left as the identity matrix, so positions
    // and sizes are fractions of the window, and it must still be used after drawing to a render texture.
    ShowFrames([&]()
        {
            DGL_Graphics_SetTexture(gScene.whiteTexture);
            DGL_Graphics_SetCB_TransformData({ 300.0f, 300.0f }, { 10.0f, 10.0f }, 0.0f);
            DGL_ConstantBuffer data;
            data.transformMatrix.m[0][0] = 0.5f;
            data.transformMatrix.m[1][1] = 0.5f;
            data.transformMatrix.m[3][3] = 1.0f;
            data.transformMatrix.m[0][3] = -0.5f;
            data.tintColor = red;
            DGL_Graphics_SetConstantBuffer(data);
            DGL_Graphics_DrawMesh(gScene.whiteSquare, DGL_DM_TRIANGLELIST);
            DGL_Graphics_DrawMeshToTexture(gScene.whiteSquare, DGL_DM_TRIANGLELIST, gScene.renderTexture);
            data.transformMatrix.m[0][3] = 0.5f;
            DGL_Graphics_SetCB_TransformMatrix(data.transformMatrix);
            DGL_Graphics_DrawMesh(gScene.whiteSquare, DGL_DM_TRIANGLELIST);
        });
    CheckPixel({ -256.0f, 0.0f }, red, "SetConstantBuffer uses the transform matrix it was given");
    CheckPixel({ 256.0f, 0.0f }, red, "Drawing to a render texture keeps the world matrix from SetConstantBuffer");
    // Changing the camera goes back to the normal world matrix
    DGL_Camera_SetPosition(DGL_Camera_GetPosition());

    // Freeing a render texture right after drawing to it, then drawing to a new one (which is likely to
    // have the same address)
    DGL_Texture* temporary = nullptr;
    ShowFrames([&]()
        {
            DGL_Graphics_FreeTexture(&temporary);
            temporary = DGL_Graphics_CreateRenderTexture(64, 64);
            DGL_Graphics_SetTexture(gScene.whiteTexture);
            DGL_Graphics_SetCB_TransformData({ 0.0f, 0.0f }, { 64.0f, 64.0f }, 0.0f);
            DGL_Graphics_SetCB_TintColor(red);
            DGL_Graphics_DrawMeshToTexture(gScene.whiteSquare, DGL_DM_TRIANGLELIST, temporary);
            DGL_Graphics_FreeTexture(&temporary);
            temporary = DGL_Graphics_CreateRenderTexture(64, 64);
            DGL_Graphics_SetCB_TintColor(green);
            DGL_Graphics_DrawMeshToTexture(gScene.whiteSquare, DGL_DM_TRIANGLELIST, temporary);
            DGL_Graphics_SetTexture(temporary);
            DrawSquare(gScene.whiteSquare, { 0.0f, 0.0f }, 64.0f, white);
        });
    CheckPixel({ 0.0f, 0.0f }, green, "A render texture can be freed and replaced while drawing");
    DGL_Graphics_FreeTexture(&temporary);
}

//*************************************************************************************************
// Checks that mistakes are reported instead of causing problems
void CheckErrors()
{
#if defined(_DEBUG)
    // The debug library shows a message box for each error, which would stop the test
    printf("       Skipping error checks (run the Release version to include them)\n");
#else
    const DGL_Color white{ 1.0f, 1.0f, 1.0f, 1.0f };
    DGL_Graphics_StartMesh();
    DGL_Graphics_AddTriangle({ 0, 0 }, white, { 0, 0 }, { 1, 0 }, white, { 0, 0 }, { 0, 1 }, white, { 0, 0 });
    unsigned indices[] = { 0, 1, 3 };
    DGL_Mesh* mesh = DGL_Graphics_EndMeshIndexed(indices, 3);
    Check(!mesh && strstr(DGL_System_GetLastError(), "index 3 is out of range"), "An index that is too large is an error");
    DGL_Graphics_FreeMesh(&mesh);
#endif
}

//*************************************************************************************************
void RunSelfTest()
{
    CheckDrawing();

#if defined(_WIN32)
    HWND window = (HWND)DGL_System_GetNativeWindowHandle();
    Check(window != nullptr && IsWindow(window), "Native window handle is a valid window");
#endif
    Check(DGL_System_DoesWindowExist(), "Window exists after init");
    Check(SizeIs(DGL_Window_GetSize(), cWindowWidth, cWindowHeight), "Window drawable size matches the requested size");

#if defined(_WIN32)
    RECT clientRect;
    GetClientRect(window, &clientRect);
    Check(clientRect.right == cWindowWidth && clientRect.bottom == cWindowHeight,
        "Win32 client rect matches the requested size");
#endif

    DGL_Vec2 monitor = DGL_Window_GetMonitorSize();
    Check(monitor.x > 0 && monitor.y > 0, "Monitor size is reported");

    // Camera: screen (0,0) is the top left corner of the world
    DGL_Vec2 topLeft = DGL_Camera_ScreenCoordToWorld({ 0.0f, 0.0f });
    Check(Near(topLeft.x, -cWindowWidth / 2.0f) && Near(topLeft.y, cWindowHeight / 2.0f),
        "Camera screen-to-world uses the window size");

    // Frame timing
    for (int i = 0; i < 5; ++i)
        RunFrame();
    double start = DGL_System_GetTime();
    unsigned startFrame = DGL_System_GetFrameCount();
    for (int i = 0; i < 30; ++i)
        RunFrame();
    double averageFrame = (DGL_System_GetTime() - start) / (DGL_System_GetFrameCount() - startFrame);
    printf("       Average frame time: %.2f ms\n", averageFrame * 1000.0);
    Check(averageFrame > 0.012 && averageFrame < 0.030, "Frame rate controller limits to about 60 FPS");
    Check(DGL_System_GetDeltaTime() > 0.0 && DGL_System_GetDeltaTime() < 0.1, "Delta time is reasonable");

#if defined(_WIN32)
    // Keyboard
    CheckKey(window, 'A', 'A', "Letter A");
    CheckKey(window, '7', DGL_KEY_7, "Number 7");
    CheckKey(window, VK_SPACE, DGL_KEY_SPACE, "Space");
    CheckKey(window, VK_ESCAPE, DGL_KEY_ESCAPE, "Escape");
    CheckKey(window, VK_RETURN, DGL_KEY_ENTER, "Enter");
    CheckKey(window, VK_LEFT, DGL_KEY_LEFT, "Left arrow", true);
    CheckKey(window, VK_UP, DGL_KEY_UP, "Up arrow", true);
    CheckKey(window, VK_DELETE, DGL_KEY_DELETE, "Delete", true);
    CheckKey(window, VK_F5, DGL_KEY_F5, "F5");
    CheckKey(window, VK_NUMPAD3, DGL_KEY_NUMPAD_3, "Numpad 3");
    CheckKey(window, VK_OEM_MINUS, DGL_KEY_MINUS, "Minus");
    // Shift can't be tested this way: GLFW checks the physical key state after processing events and
    // releases any shift key that isn't physically down. (Alt is skipped too, since a posted Alt
    // release opens the window menu.) Shift and Alt use the same code as Control, so test with the
    // interactive mode.
    CheckKey(window, VK_CONTROL, DGL_KEY_LEFT_CONTROL, "Left control", false, DGL_KEY_CONTROL);
    CheckKey(window, VK_CONTROL, DGL_KEY_RIGHT_CONTROL, "Right control", true, DGL_KEY_CONTROL);

    PostKey(window, 'Q', true);
    RunFrame();
    Check(DGL_Input_LastKeyTriggered() == 'Q', "Last key triggered is reported");
    RunFrame();
    Check(DGL_Input_LastKeyTriggered() == 0, "Last key triggered resets on the next frame");
    PostKey(window, 'Q', false);
    RunFrame();

    // Mouse buttons
    CheckMouseButton(window, WM_LBUTTONDOWN, WM_LBUTTONUP, DGL_MOUSE_LEFT, "Left");
    CheckMouseButton(window, WM_RBUTTONDOWN, WM_RBUTTONUP, DGL_MOUSE_RIGHT, "Right");
    CheckMouseButton(window, WM_MBUTTONDOWN, WM_MBUTTONUP, DGL_MOUSE_MIDDLE, "Middle");

    // Mouse wheel
    PostMessageA(window, WM_MOUSEWHEEL, MAKEWPARAM(0, 2 * WHEEL_DELTA), 0);
    RunFrame();
    Check(DGL_Input_GetMouseScrollDelta() == 2, "Scrolling up two steps gives a scroll delta of 2");
    RunFrame();
    Check(DGL_Input_GetMouseScrollDelta() == 0, "Scroll delta resets on the next frame");
    PostMessageA(window, WM_MOUSEWHEEL, MAKEWPARAM(0, (WORD)(short)-WHEEL_DELTA), 0);
    RunFrame();
    Check(DGL_Input_GetMouseScrollDelta() == -1, "Scrolling down one step gives a scroll delta of -1");
    PostMessageA(window, WM_MOUSEWHEEL, MAKEWPARAM(0, WHEEL_DELTA / 2), 0);
    RunFrame();
    bool halfStepIgnored = DGL_Input_GetMouseScrollDelta() == 0;
    PostMessageA(window, WM_MOUSEWHEEL, MAKEWPARAM(0, WHEEL_DELTA / 2), 0);
    RunFrame();
    Check(halfStepIgnored && DGL_Input_GetMouseScrollDelta() == 1, "Two half scroll steps add up to one step");

    // Mouse position (compared with Windows, without moving the cursor)
    RunFrame();
    POINT cursor;
    GetCursorPos(&cursor);
    ScreenToClient(window, &cursor);
    DGL_Vec2 mousePos = DGL_Input_GetMousePosition();
    Check(Near(mousePos.x, (float)cursor.x, 1.0f) && Near(mousePos.y, (float)cursor.y, 1.0f),
        "Mouse position matches the cursor position relative to the window");
#else
    printf("       Skipping keyboard and mouse checks (simulated input is only set up on Windows)\n");
#endif

    // Cursor visibility (can't be checked automatically, but must not cause errors)
    DGL_Input_ShowCursor(false);
    RunFrame();
    DGL_Input_ShowCursor(true);
    RunFrame();

    // Window size and position
    DGL_Window_SetSize(800, 600);
    Check(WaitForSize(800, 600), "SetSize changes the drawable size");
    DGL_Vec2 center = DGL_Camera_ScreenCoordToWorld({ 400.0f, 300.0f });
    topLeft = DGL_Camera_ScreenCoordToWorld({ 0.0f, 0.0f });
    Check(Near(center.x, 0.0f) && Near(center.y, 0.0f) && Near(topLeft.x, -400.0f) && Near(topLeft.y, 300.0f),
        "Camera updates for the new window size");

    DGL_Window_SetSizeAndPosition(640, 480, 120, 140);
    Check(WaitForSize(640, 480), "SetSizeAndPosition changes the drawable size");
#if defined(_WIN32)
    POINT origin{ 0, 0 };
    ClientToScreen(window, &origin);
    Check(origin.x == 120 && origin.y == 140, "SetSizeAndPosition moves the drawable area to the position");
#endif

    // Resizable and decorated
    DGL_Window_SetResizable(false);
    RunFrame();
#if defined(_WIN32)
    Check((GetWindowLongA(window, GWL_STYLE) & WS_THICKFRAME) == 0, "SetResizable(false) removes the resize border");
#endif
    DGL_Window_SetResizable(true);
    RunFrame();
#if defined(_WIN32)
    Check((GetWindowLongA(window, GWL_STYLE) & WS_THICKFRAME) != 0, "SetResizable(true) restores the resize border");
#endif
    DGL_Window_SetDecorated(false);
    RunFrame();
#if defined(_WIN32)
    Check((GetWindowLongA(window, GWL_STYLE) & WS_CAPTION) != WS_CAPTION, "SetDecorated(false) removes the title bar");
#endif
    DGL_Window_SetDecorated(true);
    RunFrame();
#if defined(_WIN32)
    Check((GetWindowLongA(window, GWL_STYLE) & WS_CAPTION) == WS_CAPTION, "SetDecorated(true) restores the title bar");
#endif
    Check(WaitForSize(640, 480), "Drawable size is unchanged after changing decorations");

    // Fullscreen
    Check(!DGL_Window_IsFullscreen(), "Window starts out not fullscreen");
    DGL_Window_SetFullscreen(true);
    monitor = DGL_Window_GetMonitorSize();
    Check(DGL_Window_IsFullscreen(), "SetFullscreen(true) makes the window fullscreen");
    Check(WaitForSize((int)monitor.x, (int)monitor.y), "Fullscreen drawable size matches the monitor size");
    for (int i = 0; i < 10; ++i)
        RunFrame();
    DGL_Window_SetFullscreen(false);
    Check(!DGL_Window_IsFullscreen(), "SetFullscreen(false) returns to a normal window");
    Check(WaitForSize(640, 480), "Returning from fullscreen restores the previous size");
#if defined(_WIN32)
    origin = { 0, 0 };
    ClientToScreen(window, &origin);
    Check(origin.x == 120 && origin.y == 140, "Returning from fullscreen restores the previous position");

    // Minimize and restore (drawing while minimized must not cause errors)
    ShowWindow(window, SW_MINIMIZE);
    for (int i = 0; i < 10; ++i)
        RunFrame();
    ShowWindow(window, SW_RESTORE);
    Check(WaitForSize(640, 480), "Restoring from minimized restores the size");
#endif

    // Back to the original size for the end of the test
    DGL_Window_SetSize(cWindowWidth, cWindowHeight);
    Check(WaitForSize(cWindowWidth, cWindowHeight), "Window returns to the original size");
    for (int i = 0; i < 10; ++i)
        RunFrame();

    Check(NoErrors(), "No DGL errors were reported");
    CheckErrors();

    // Closing
    DGL_System_CloseWindow();
    Check(!DGL_System_DoesWindowExist(), "CloseWindow makes DoesWindowExist return false");
}

//*************************************************************************************************
void RunCapture(double seconds)
{
    double end = DGL_System_GetTime() + seconds;
    while (DGL_System_DoesWindowExist() && DGL_System_GetTime() < end)
        RunFrame();
}

//*************************************************************************************************
void RunInteractive()
{
    printf("Controls:\n"
        "  Arrow keys / WASD   move the yellow square\n"
        "  Mouse               the cyan square follows the mouse (left click turns it red)\n"
        "  Mouse wheel         zoom the camera\n"
        "  Q / E               rotate the camera\n"
        "  F11                 toggle fullscreen\n"
        "  C                   toggle cursor visibility\n"
        "  R                   toggle resizable\n"
        "  B                   toggle window borders\n"
        "  1 / 2               set window size to 800x600 / 1024x768\n"
        "  Escape              quit\n");

    DGL_Vec2 playerPos{ 0.0f, 80.0f };
    bool cursorVisible = true, resizable = true, decorated = true;
    DGL_Vec2 lastSize = DGL_Window_GetSize();

    while (DGL_System_DoesWindowExist())
    {
        DGL_System_FrameControl();
        DGL_System_Update();

        float speed = 300.0f * (float)DGL_System_GetDeltaTime();
        if (DGL_Input_KeyDown(DGL_KEY_LEFT) || DGL_Input_KeyDown('A')) playerPos.x -= speed;
        if (DGL_Input_KeyDown(DGL_KEY_RIGHT) || DGL_Input_KeyDown('D')) playerPos.x += speed;
        if (DGL_Input_KeyDown(DGL_KEY_UP) || DGL_Input_KeyDown('W')) playerPos.y += speed;
        if (DGL_Input_KeyDown(DGL_KEY_DOWN) || DGL_Input_KeyDown('S')) playerPos.y -= speed;

        if (int scroll = DGL_Input_GetMouseScrollDelta())
            DGL_Camera_SetZoom(DGL_Camera_GetZoom() * (scroll > 0 ? 0.9f : 1.1f));
        if (DGL_Input_KeyDown('Q')) DGL_Camera_SetRotation(DGL_Camera_GetRotation() + 0.02f);
        if (DGL_Input_KeyDown('E')) DGL_Camera_SetRotation(DGL_Camera_GetRotation() - 0.02f);

        if (DGL_Input_KeyTriggered(DGL_KEY_F11)) DGL_Window_SetFullscreen(!DGL_Window_IsFullscreen());
        if (DGL_Input_KeyTriggered('C')) DGL_Input_ShowCursor(cursorVisible = !cursorVisible);
        if (DGL_Input_KeyTriggered('R')) DGL_Window_SetResizable(resizable = !resizable);
        if (DGL_Input_KeyTriggered('B')) DGL_Window_SetDecorated(decorated = !decorated);
        if (DGL_Input_KeyTriggered('1')) DGL_Window_SetSize(800, 600);
        if (DGL_Input_KeyTriggered('2')) DGL_Window_SetSize(1024, 768);
        if (DGL_Input_KeyTriggered(DGL_KEY_ESCAPE)) DGL_System_CloseWindow();

        if (unsigned char key = DGL_Input_LastKeyTriggered())
            printf("Key triggered: 0x%02X\n", key);

        DGL_Vec2 size = DGL_Window_GetSize();
        if (!Near(size.x, lastSize.x) || !Near(size.y, lastSize.y))
        {
            printf("Window size: %.0f x %.0f\n", size.x, size.y);
            lastSize = size;
        }

        // Draw the scene with the player square, then the cursor square
        DGL_Color yellow{ 1.0f, 1.0f, 0.0f, 1.0f };
        DGL_Graphics_StartDrawing();
        TestScene_Draw(gScene);
        DGL_Graphics_SetTexture(gScene.whiteTexture);
        DGL_Graphics_SetCB_TintColor(yellow);
        DGL_Graphics_SetCB_TransformData(playerPos, { 40.0f, 40.0f }, 0.0f);
        DGL_Graphics_DrawMesh(gScene.whiteSquare, DGL_DM_TRIANGLELIST);
        DGL_Color cursorColor = DGL_Input_KeyDown(DGL_MOUSE_LEFT) ? DGL_Color{ 1.0f, 0.0f, 0.0f, 1.0f }
            : DGL_Color{ 0.0f, 1.0f, 1.0f, 1.0f };
        DGL_Graphics_SetCB_TintColor(cursorColor);
        DGL_Graphics_SetCB_TransformData(DGL_Camera_ScreenCoordToWorld(DGL_Input_GetMousePosition()),
            { 20.0f, 20.0f }, 0.0f);
        DGL_Graphics_DrawMesh(gScene.whiteSquare, DGL_DM_TRIANGLELIST);
        DGL_Graphics_SetCB_TintColor({ 1.0f, 1.0f, 1.0f, 1.0f });
        DGL_Graphics_FinishDrawing();
    }
}

} // namespace

//*************************************************************************************************
int main(int argc, char** argv)
{
    bool selfTest = argc > 1 && strcmp(argv[1], "--selftest") == 0;
    bool capture = argc > 2 && strcmp(argv[1], "--capture") == 0;

    DGL_SysInitInfo initInfo;
    initInfo.maxFrameRate = 60;
    initInfo.windowTitle = "DGL Test";
    initInfo.windowSize = { (float)cWindowWidth, (float)cWindowHeight };
    initInfo.createConsole = !selfTest && !capture;

    if (!DGL_System_Init(initInfo))
    {
        printf("DGL_System_Init failed: %s\n", DGL_System_GetLastError());
        return 100;
    }

    DGL_Graphics_SetBackgroundColor({ 0.1f, 0.1f, 0.15f, 1.0f });

    if (!TestScene_Create(gScene))
    {
        printf("Failed to create the test scene: %s\n", DGL_System_GetLastError());
        DGL_System_Exit();
        return 101;
    }

    if (selfTest)
        RunSelfTest();
    else if (capture)
        RunCapture(atof(argv[2]));
    else
        RunInteractive();

    TestScene_Free(gScene);

    DGL_System_Exit();
    if (selfTest)
    {
        //Check(exitResult == 0, "DGL_System_Exit reports no unreleased resources");
        printf("%d check(s) failed\n", gFailures);
        return gFailures;
    }

    return 0;
}
