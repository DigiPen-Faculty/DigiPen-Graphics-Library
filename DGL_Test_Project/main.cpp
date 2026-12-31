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
#include <vector>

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

#if defined(_WIN32)
//*************************************************************************************************
// Returns the number of pixels in each DGL unit for the monitor the window is on (1.5 for a display
// scale of 150%)
float GetDisplayScale()
{
    return GetDpiForWindow((HWND)DGL_System_GetNativeWindowHandle()) / 96.0f;
}

//*************************************************************************************************
// Returns true if the top left corner of the drawable area is at the position, which is in DGL units
// (these use the scale of the primary monitor)
bool PositionIs(HWND window, int left, int top)
{
    float scale = GetDpiForSystem() / 96.0f;
    POINT origin{ 0, 0 };
    ClientToScreen(window, &origin);
    return origin.x == lroundf(left * scale) && origin.y == lroundf(top * scale);
}

//*************************************************************************************************
// Returns true if the drawable area has the right number of pixels for the size, which is in DGL units
bool PixelSizeIs(HWND window, int width, int height)
{
    float scale = GetDisplayScale();
    RECT clientRect;
    GetClientRect(window, &clientRect);
    return clientRect.right == lroundf(width * scale) && clientRect.bottom == lroundf(height * scale);
}
#endif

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

    RECT clientRect;
    GetClientRect(window, &clientRect);
    float scale = GetDisplayScale();
    int pixelX = (int)((position.x + cWindowWidth / 2.0f) * scale);
    int pixelY = (int)((cWindowHeight / 2.0f - position.y) * scale);

    HDC windowDC = GetDC(window);
    HDC memoryDC = CreateCompatibleDC(windowDC);
    HBITMAP bitmap = CreateCompatibleBitmap(windowDC, clientRect.right, clientRect.bottom);
    HGDIOBJ oldBitmap = SelectObject(memoryDC, bitmap);

    // Windows can take a moment to show the latest frame, so try again for a while if it doesn't match
    COLORREF color = 0;
    bool matches = false;
    for (int i = 0; i < 50 && !matches; ++i)
    {
        if (i > 0)
            Sleep(20);
        PrintWindow(window, memoryDC, cClientWithGpuContent);
        color = GetPixel(memoryDC, pixelX, pixelY);
        matches = Near(GetRValue(color), expected.r * 255.0f, 3.0f) &&
            Near(GetGValue(color), expected.g * 255.0f, 3.0f) && Near(GetBValue(color), expected.b * 255.0f, 3.0f);
    }

    SelectObject(memoryDC, oldBitmap);
    DeleteObject(bitmap);
    DeleteDC(memoryDC);
    ReleaseDC(window, windowDC);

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
// Creates a triangle that is 100 units wide and tall without being scaled
DGL_Mesh* CreateBigTriangle(const DGL_Color& color)
{
    DGL_Graphics_StartMesh();
    DGL_Graphics_AddVertex({ -50.0f, -50.0f }, color, { 0, 0 });
    DGL_Graphics_AddVertex({ 50.0f, -50.0f }, color, { 0, 0 });
    DGL_Graphics_AddVertex({ 0.0f, 50.0f }, color, { 0, 0 });
    return DGL_Graphics_EndMesh();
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
    DGL_Mesh* bigTriangle = CreateBigTriangle(white);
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
// Checks that the window is shown once the first frame has been drawn. Must be called before any other
// frames are run.
void CheckFirstFrame(const char* description)
{
#if defined(_WIN32)
    HWND window = (HWND)DGL_System_GetNativeWindowHandle();
#endif

    DGL_System_FrameControl();
    DGL_System_Update();
    DGL_Vec2 delta = DGL_Input_GetMousePositionDelta();
    Check(delta.x == 0.0f && delta.y == 0.0f, "The mouse has no movement on the first frame");
#if defined(_WIN32)
    bool hidden = !IsWindowVisible(window);
#endif
    DGL_Graphics_StartDrawing();
    DGL_Graphics_FinishDrawing();
#if defined(_WIN32)
    Check(hidden && IsWindowVisible(window), description);
#else
    printf("       Skipping: %s (only checked on Windows)\n", description);
#endif
}

//*************************************************************************************************
// Creates a square texture filled with one color
DGL_Texture* CreateColorTexture(int size, unsigned char red, unsigned char green, unsigned char blue)
{
    std::vector<unsigned char> pixels((size_t)size * size * 4, 255);
    for (size_t i = 0; i < pixels.size(); i += 4)
    {
        pixels[i] = red;
        pixels[i + 1] = green;
        pixels[i + 2] = blue;
    }
    return DGL_Graphics_LoadTextureFromMemory(pixels.data(), size, size);
}

//*************************************************************************************************
// Checks that textures can be created, cleared, and freed at any time
void CheckLoading()
{
    const DGL_Color white{ 1.0f, 1.0f, 1.0f, 1.0f };
    const DGL_Color red{ 1.0f, 0.0f, 0.0f, 1.0f };
    const DGL_Color green{ 0.0f, 1.0f, 0.0f, 1.0f };
    const DGL_Color blue{ 0.0f, 0.0f, 1.0f, 1.0f };
    auto drawTexture = [&](const DGL_Texture* texture, float x)
        {
            DGL_Graphics_SetTexture(texture);
            DrawSquare(gScene.whiteSquare, { x, 0.0f }, 80.0f, white);
        };

    // Between frames, including one that is freed before any frame is drawn
    DGL_Texture* unused = CreateColorTexture(64, 255, 255, 255);
    DGL_Texture* first = CreateColorTexture(64, 255, 0, 0);
    DGL_Graphics_FreeTexture(&unused);
    DGL_Texture* target = DGL_Graphics_CreateRenderTexture(64, 64);
    DGL_Graphics_ClearRenderTexture(target, red);
    DGL_Graphics_ClearRenderTexture(target, green);
    ShowFrames([&]() { drawTexture(first, -100.0f); drawTexture(target, 100.0f); });
    CheckPixel({ -100.0f, 0.0f }, red, "A texture created between frames is drawn");
    CheckPixel({ 100.0f, 0.0f }, green, "A render texture cleared between frames keeps the last color");

    // While drawing, freeing each texture right after it is used
    ShowFrames([&]()
        {
            drawTexture(first, -100.0f);
            DGL_Texture* temporary = CreateColorTexture(64, 0, 0, 255);
            drawTexture(temporary, 100.0f);
            DGL_Graphics_FreeTexture(&temporary);
        });
    CheckPixel({ 100.0f, 0.0f }, blue, "A texture can be created, drawn, and freed in one frame");

    // Enough at once that they can't all wait for the next frame (16 MB each), between frames and
    // while drawing
    std::vector<DGL_Texture*> textures;
    auto createMany = [&]()
        {
            for (int i = 0; i < 6; ++i)
                textures.push_back(CreateColorTexture(2048, i == 0 ? 255 : 0, i == 5 ? 255 : 0, 0));
        };
    auto freeMany = [&]()
        {
            for (DGL_Texture*& texture : textures)
                DGL_Graphics_FreeTexture(&texture);
            textures.clear();
        };
    createMany();
    ShowFrames([&]() { drawTexture(textures[0], -100.0f); drawTexture(textures[5], 100.0f); });
    CheckPixel({ -100.0f, 0.0f }, red, "The first of many large textures is drawn");
    CheckPixel({ 100.0f, 0.0f }, green, "The last of many large textures is drawn");
    freeMany();
    ShowFrames([&]()
        {
            drawTexture(target, 0.0f);
            freeMany();
            createMany();
            drawTexture(textures[0], -100.0f);
            drawTexture(textures[5], 100.0f);
        });
    CheckPixel({ -100.0f, 0.0f }, red, "The first of many large textures created while drawing is drawn");
    CheckPixel({ 100.0f, 0.0f }, green, "The last of many large textures created while drawing is drawn");
    freeMany();

#if defined(_WIN32)
    // While the window is minimized
    HWND window = (HWND)DGL_System_GetNativeWindowHandle();
    ShowWindow(window, SW_MINIMIZE);
    RunFrame();
    DGL_Texture* minimized = CreateColorTexture(64, 0, 0, 255);
    DGL_Graphics_ClearRenderTexture(target, red);
    for (int i = 0; i < 5; ++i)
    {
        DGL_Texture* temporary = CreateColorTexture(64, 255, 255, 255);
        RunFrame();
        DGL_Graphics_FreeTexture(&temporary);
    }
    ShowWindow(window, SW_RESTORE);
    WaitForSize(cWindowWidth, cWindowHeight);
    ShowFrames([&]() { drawTexture(minimized, -100.0f); drawTexture(target, 100.0f); });
    CheckPixel({ -100.0f, 0.0f }, blue, "A texture created while minimized is drawn after restoring");
    CheckPixel({ 100.0f, 0.0f }, red, "A render texture cleared while minimized has the right color");
    DGL_Graphics_FreeTexture(&minimized);
#endif

    DGL_Graphics_FreeTexture(&first);
    DGL_Graphics_FreeTexture(&target);

    // A different width and height, turned a quarter of the way around
    ShowFrames([&]()
        {
            DGL_Graphics_SetTexture(gScene.whiteTexture);
            DrawSquare(gScene.whiteSquare, { 0.0f, 0.0f }, 600.0f, blue);
            DGL_Graphics_SetCB_TintColor(red);
            DGL_Graphics_SetCB_TransformData({ 100.0f, 50.0f }, { 200.0f, 40.0f }, 1.57079633f);
            DGL_Graphics_DrawMesh(gScene.whiteSquare, DGL_DM_TRIANGLELIST);
        });
    CheckPixel({ 100.0f, 130.0f }, red, "A rotated mesh is stretched before it is rotated");
    CheckPixel({ 180.0f, 50.0f }, blue, "A rotated mesh only covers the rotated area");
}

//*************************************************************************************************
// Checks that mipmaps are only used when they are asked for
void CheckMipmaps()
{
    const DGL_Color white{ 1.0f, 1.0f, 1.0f, 1.0f };
    const char* fileName = "dgl_test_mipmaps.ppm";

    // Red and green stripes, 8 pixels wide. When drawn at 1/16 size without mipmaps, only pixels from
    // the middle of the red stripes are used.
    const int size = 256;
    char header[32];
    int headerSize = snprintf(header, sizeof(header), "P6 %d %d 255\n", size, size);
    std::vector<unsigned char> image(header, header + headerSize);
    for (int i = 0; i < size * size; ++i)
    {
        bool isRed = i % 16 >= 4 && i % 16 < 12;
        image.push_back(isRed ? 255 : 0);
        image.push_back(isRed ? 0 : 255);
        image.push_back(0);
    }

    FILE* file = nullptr;
#if defined(_WIN32)
    fopen_s(&file, fileName, "wb");
#else
    file = fopen(fileName, "wb");
#endif
    if (!file)
    {
        Check(false, "The mipmap file for testing was created");
        return;
    }
    fwrite(image.data(), 1, image.size(), file);
    fclose(file);

    DGL_Texture* normal = DGL_Graphics_LoadTexture(fileName);
    DGL_Texture* mipmapped = DGL_Graphics_LoadTexture(fileName, true);
    remove(fileName);
    Check(normal && mipmapped, "A texture loads with and without mipmaps");

    ShowFrames([&]()
        {
            DGL_Graphics_SetTexture(normal);
            DrawSquare(gScene.whiteSquare, { -100.0f, 0.0f }, 16.0f, white);
            DGL_Graphics_SetTexture(mipmapped);
            DrawSquare(gScene.whiteSquare, { 100.0f, 0.0f }, 16.0f, white);
            DrawSquare(gScene.whiteSquare, { 200.0f, 200.0f }, 256.0f, white);
        });
    CheckPixel({ -100.0f, 0.0f }, { 1.0f, 0.0f, 0.0f, 1.0f }, "A small texture without mipmaps skips pixels");
    CheckPixel({ 100.0f, 0.0f }, { 0.5f, 0.5f, 0.0f, 1.0f }, "A small texture with mipmaps averages the pixels");
    // The left edge of the texture is at x = 72, so this is in the middle of the first red stripe
    CheckPixel({ 80.0f, 200.0f }, { 1.0f, 0.0f, 0.0f, 1.0f }, "A full size texture with mipmaps stays sharp");

    DGL_Graphics_FreeTexture(&normal);
    DGL_Graphics_FreeTexture(&mipmapped);
}

//*************************************************************************************************
// Returns the average time to draw a frame without the frame rate controller, in milliseconds
double MeasureFrames()
{
    double start = 0.0;
    const int warmUp = 10, count = 60;
    for (int i = 0; i < warmUp + count; ++i)
    {
        if (i == warmUp)
            start = DGL_System_GetTime();
        DGL_System_Update();
        DGL_Graphics_StartDrawing();
        DGL_Graphics_FinishDrawing();
    }
    return (DGL_System_GetTime() - start) * 1000.0 / count;
}

//*************************************************************************************************
// Checks that frames don't wait for the monitor when vsync is off
void CheckVsync()
{
    // Vsync is off by default
    DGL_Graphics_SetVsync(true);
    double on = MeasureFrames();
    // This can also be changed in the middle of a frame
    DGL_System_Update();
    DGL_Graphics_StartDrawing();
    DGL_Graphics_SetVsync(false);
    DGL_Graphics_FinishDrawing();
    double off = MeasureFrames();
    DGL_Graphics_SetVsync(true);
    double onAgain = MeasureFrames();
    printf("       Frame time with vsync on, off, and on again: %.2f, %.2f, %.2f ms\n", on, off, onAgain);
#if defined(_WIN32)
    Check(off < on * 0.7 && off < onAgain * 0.7, "Frames are faster with vsync off");
#endif
}

//*************************************************************************************************
// Checks world to screen conversion with a camera that is moved, zoomed, and rotated
void CheckWorldToScreen()
{
    DGL_Vec2 center = DGL_Camera_WorldToScreenCoord({ 0.0f, 0.0f });
    DGL_Vec2 upRight = DGL_Camera_WorldToScreenCoord({ 100.0f, 50.0f });
    Check(Near(center.x, cWindowWidth / 2.0f) && Near(center.y, cWindowHeight / 2.0f) &&
        Near(upRight.x, cWindowWidth / 2.0f + 100.0f) && Near(upRight.y, cWindowHeight / 2.0f - 50.0f),
        "World-to-screen uses the window size, with up as a smaller Y");

    DGL_Camera_SetPosition({ 70.0f, -40.0f });
    DGL_Camera_SetZoom(1.5f);
    DGL_Camera_SetRotation(0.6f);
    const DGL_Vec2 world{ 200.0f, 90.0f };
    DGL_Vec2 screen = DGL_Camera_WorldToScreenCoord(world);
    DGL_Vec2 back = DGL_Camera_ScreenCoordToWorld(screen);
    Check(Near(back.x, world.x, 0.05f) && Near(back.y, world.y, 0.05f), "World-to-screen is the opposite of screen-to-world");

    // It must also match where things are really drawn
    const DGL_Color green{ 0.0f, 1.0f, 0.0f, 1.0f };
    ShowFrames([&]()
        {
            DGL_Graphics_SetTexture(gScene.whiteTexture);
            DrawSquare(gScene.whiteSquare, world, 12.0f, green);
        });
    CheckPixel({ screen.x - cWindowWidth / 2.0f, cWindowHeight / 2.0f - screen.y }, green,
        "World-to-screen matches where a mesh is drawn");

    DGL_Camera_SetPosition({ 0.0f, 0.0f });
    DGL_Camera_SetZoom(1.0f);
    DGL_Camera_SetRotation(0.0f);
}

//*************************************************************************************************
// Checks the gamepad functions, which must be safe to use with any number and no gamepad
void CheckGamepad()
{
    double start = DGL_System_GetTime();
    bool connected = DGL_Input_GamepadConnected(0);
    printf("       Looking for gamepads took %.1f ms. Gamepad 0 is %sconnected.\n",
        (DGL_System_GetTime() - start) * 1000.0, connected ? "" : "not ");
    RunFrame();

    bool anyData = false;
    for (int gamepad : { -1, 0, 1, 2, 3, 4 })
    {
        if (DGL_Input_GamepadConnected(gamepad))
            continue;
        for (int button = DGL_GAMEPAD_A; button <= DGL_GAMEPAD_DPAD_LEFT; ++button)
        {
            anyData = anyData || DGL_Input_GamepadButtonDown(gamepad, (DGL_GamepadButton)button) ||
                DGL_Input_GamepadButtonTriggered(gamepad, (DGL_GamepadButton)button) ||
                DGL_Input_GamepadButtonReleased(gamepad, (DGL_GamepadButton)button);
        }
        for (int axis = DGL_GAMEPAD_LEFT_STICK_X; axis <= DGL_GAMEPAD_RIGHT_TRIGGER; ++axis)
            anyData = anyData || DGL_Input_GetGamepadAxis(gamepad, (DGL_GamepadAxis)axis) != 0.0f;
    }
    Check(!DGL_Input_GamepadConnected(-1) && !DGL_Input_GamepadConnected(4) && !anyData,
        "Gamepads that aren't connected have no input");
}

//*************************************************************************************************
// Checks that a texture file name can have characters other than English letters
void CheckTextureFileName()
{
    // A red pixel, in the PPM format
    const unsigned char image[] = { 'P', '6', ' ', '1', ' ', '1', ' ', '2', '5', '5', '\n', 255, 0, 0 };
    const char* fileName = "dgl_test_\xC3\xA9\xE2\x82\xAC.ppm";

    FILE* file = nullptr;
#if defined(_WIN32)
    const wchar_t* wideFileName = L"dgl_test_\u00E9\u20AC.ppm";
    _wfopen_s(&file, wideFileName, L"wb");
#else
    file = fopen(fileName, "wb");
#endif
    if (!file)
    {
        Check(false, "The texture file for testing was created");
        return;
    }
    fwrite(image, 1, sizeof(image), file);
    fclose(file);

    DGL_Texture* texture = DGL_Graphics_LoadTexture(fileName);
    Check(texture != nullptr, "A texture with a UTF-8 file name loads");
    DGL_Graphics_FreeTexture(&texture);

#if defined(_WIN32)
    _wremove(wideFileName);
#else
    remove(fileName);
#endif
}

#if defined(_WIN32)
//*************************************************************************************************
// Checks keys and mouse buttons that change more than once in one frame
void CheckQuickInput(HWND window)
{
    PostKey(window, 'T', true);
    PostKey(window, 'T', false);
    RunFrame();
    bool triggered = DGL_Input_KeyDown('T') && DGL_Input_KeyTriggered('T') && DGL_Input_LastKeyTriggered() == 'T';
    RunFrame();
    bool released = !DGL_Input_KeyDown('T') && DGL_Input_KeyReleased('T');
    RunFrame();
    bool finished = !DGL_Input_KeyDown('T') && !DGL_Input_KeyReleased('T') && !DGL_Input_KeyTriggered('T');
    Check(triggered && released && finished, "A key tapped within one frame is triggered, then released");

    PostMessageA(window, WM_LBUTTONDOWN, 0, MAKELPARAM(10, 10));
    PostMessageA(window, WM_LBUTTONUP, 0, MAKELPARAM(10, 10));
    RunFrame();
    triggered = DGL_Input_KeyTriggered(DGL_MOUSE_LEFT);
    RunFrame();
    released = DGL_Input_KeyReleased(DGL_MOUSE_LEFT);
    Check(triggered && released, "A mouse button clicked within one frame is triggered, then released");

    PostKey(window, VK_CONTROL, true);
    PostKey(window, VK_CONTROL, false);
    RunFrame();
    triggered = DGL_Input_KeyTriggered(DGL_KEY_LEFT_CONTROL) && DGL_Input_KeyTriggered(DGL_KEY_CONTROL);
    RunFrame();
    released = DGL_Input_KeyReleased(DGL_KEY_LEFT_CONTROL) && DGL_Input_KeyReleased(DGL_KEY_CONTROL);
    Check(triggered && released, "The combined control key matches a quick tap of left control");

    PostKey(window, 'T', true);
    RunFrame();
    PostKey(window, 'T', false);
    PostKey(window, 'T', true);
    RunFrame();
    released = DGL_Input_KeyReleased('T');
    RunFrame();
    triggered = DGL_Input_KeyTriggered('T');
    RunFrame();
    Check(released && triggered && DGL_Input_KeyDown('T') && !DGL_Input_KeyTriggered('T'),
        "A key released and pressed again within one frame is released, triggered, then stays down");
    PostKey(window, 'T', false);
    RunFrame();

    // Switching from one control key to the other within one frame must not release the combined key
    PostKey(window, VK_CONTROL, true);
    RunFrame();
    PostKey(window, VK_CONTROL, false);
    PostKey(window, VK_CONTROL, true, true);
    RunFrame();
    bool stayedDown = DGL_Input_KeyDown(DGL_KEY_CONTROL) && !DGL_Input_KeyTriggered(DGL_KEY_CONTROL);
    PostKey(window, VK_CONTROL, false, true);
    RunFrame();
    Check(stayedDown && DGL_Input_KeyReleased(DGL_KEY_CONTROL), "The combined control key stays down when switching sides");
}
#endif

//*************************************************************************************************
// Shuts down and starts again, checking that nothing carries over. Uses NULL and incomplete values in
// the init info, which must also work.
void CheckRestart()
{
    DGL_Camera_SetPosition({ 100.0f, 200.0f });
    DGL_Camera_SetZoom(2.0f);
    DGL_Camera_SetRotation(1.0f);
    DGL_Graphics_SetShaderMode(DGL_PSM_CUSTOM, DGL_VSM_CUSTOM);
#if defined(_WIN32)
    // Leave a key down
    PostKey((HWND)DGL_System_GetNativeWindowHandle(), 'K', true);
    RunFrame();
#endif
    TestScene_Free(gScene);
    DGL_System_Exit();
    Check(!DGL_System_DoesWindowExist() && !DGL_Input_KeyDown('K'), "Exit closes the window and clears the keys");

    DGL_SysInitInfo info;
    // No maximum, to check the frame rate while minimized
    info.maxFrameRate = 0;
    info.windowSize = { (float)cWindowWidth, (float)cWindowHeight };
    info.windowTitle = nullptr;
    info.defaultPixelShader = nullptr;
    info.defaultVertexShader = nullptr;
    info.defaultShaderPath = "shaders";
    info.vsync = false;
    bool started = DGL_System_Init(info);
    Check(started, "Init works again after Exit, with NULL names and no slash after the shader folder");
    if (!started || !TestScene_Create(gScene))
        return;

    CheckFirstFrame("The window is shown after the first frame when starting again");
    DGL_Vec2 position = DGL_Camera_GetPosition();
    Check(position.x == 0.0f && position.y == 0.0f && DGL_Camera_GetZoom() == 1.0f &&
        DGL_Camera_GetRotation() == 0.0f, "The camera goes back to its defaults after Exit");

    // Use the default shader mode and transform
    const DGL_Color white{ 1.0f, 1.0f, 1.0f, 1.0f };
    DGL_Mesh* bigTriangle = CreateBigTriangle(white);
    DGL_Graphics_SetTexture(gScene.whiteTexture);
    ShowFrames([&]() { DGL_Graphics_DrawMesh(bigTriangle, DGL_DM_TRIANGLELIST); });
    CheckPixel({ 0.0f, 0.0f }, white, "Drawing settings go back to their defaults after Exit");

    double vsyncOff = MeasureFrames();
    DGL_Graphics_SetVsync(true);
    double vsyncOn = MeasureFrames();
    printf("       Frame time with vsync off in the init info, then on: %.2f, %.2f ms\n", vsyncOff, vsyncOn);
#if defined(_WIN32)
    Check(vsyncOff < vsyncOn * 0.7, "Vsync can be turned off in the init info");

    // Nothing waits for the monitor while minimized, so the frame rate controller must wait instead
    HWND window = (HWND)DGL_System_GetNativeWindowHandle();
    ShowWindow(window, SW_MINIMIZE);
    for (int i = 0; i < 5; ++i)
        RunFrame();
    const int count = 30;
    double start = DGL_System_GetTime();
    for (int i = 0; i < count; ++i)
        RunFrame();
    double minimized = (DGL_System_GetTime() - start) * 1000.0 / count;
    ShowWindow(window, SW_RESTORE);
    printf("       Frame time while minimized with no maximum frame rate: %.2f ms\n", minimized);
    Check(minimized > 2.0, "The frame rate is limited while minimized");
    Check(WaitForSize(cWindowWidth, cWindowHeight), "Restoring after the minimized frame rate check");
#endif
    DGL_Graphics_FreeMesh(&bigTriangle);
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
    DGL_Graphics_AddVertex({ 0, 0 }, white, { 0, 0 });
    DGL_Graphics_AddVertex({ 1, 0 }, white, { 0, 0 });
    DGL_Graphics_AddVertex({ 0, 1 }, white, { 0, 0 });
    unsigned indices[] = { 0, 1, 3 };
    DGL_Mesh* mesh = DGL_Graphics_EndMeshIndexed(indices, 3);
    Check(!mesh && strstr(DGL_System_GetLastError(), "index 3 is out of range"), "An index that is too large is an error");
    DGL_Graphics_FreeMesh(&mesh);

    DGL_Texture* texture = DGL_Graphics_CreateRenderTexture(1000000, 1);
    Check(!texture && strstr(DGL_System_GetLastError(), "largest size"), "A texture that is too large is an error");
    DGL_Graphics_FreeTexture(&texture);

    // Copies of pointers to things that were freed are reported instead of being used. Everything is
    // created before anything is freed, so nothing new can be given the address of something freed.
    DGL_Texture* freedTexture = CreateColorTexture(4, 255, 0, 0);
    DGL_Texture* freedTarget = DGL_Graphics_CreateRenderTexture(4, 4);
    DGL_Mesh* freedMesh = CreateBigTriangle(white);
    DGL_PixelShader* freedShader = DGL_Graphics_LoadPixelShader("shaders/PixelShader.frag");
    DGL_Texture* textureCopy = freedTexture;
    DGL_Texture* targetCopy = freedTarget;
    DGL_Mesh* meshCopy = freedMesh;
    DGL_PixelShader* shaderCopy = freedShader;
    DGL_Graphics_FreeTexture(&freedTexture);
    DGL_Graphics_FreeTexture(&freedTarget);
    DGL_Graphics_FreeMesh(&freedMesh);
    DGL_Graphics_FreePixelShader(&freedShader);

    DGL_Vec2 size = DGL_Graphics_GetTextureSize(textureCopy);
    Check(size.x == 0.0f && size.y == 0.0f && strstr(DGL_System_GetLastError(), "freed"),
        "Getting the size of a freed texture is an error");
    DGL_Graphics_ClearRenderTexture(targetCopy, white);
    Check(strstr(DGL_System_GetLastError(), "freed") != nullptr, "Clearing a freed render texture is an error");

    DGL_System_Update();
    DGL_Graphics_StartDrawing();
    DGL_Graphics_SetTexture(gScene.whiteTexture);
    DGL_Graphics_DrawMesh(meshCopy, DGL_DM_TRIANGLELIST);
    Check(strstr(DGL_System_GetLastError(), "mesh that was freed") != nullptr, "Drawing a freed mesh is an error");
    DGL_Graphics_DrawMeshToTexture(gScene.whiteSquare, DGL_DM_TRIANGLELIST, targetCopy);
    Check(strstr(DGL_System_GetLastError(), "texture that was freed") != nullptr,
        "Drawing to a freed render texture is an error");
    DGL_Graphics_SetTexture(textureCopy);
    DGL_Graphics_DrawMesh(gScene.whiteSquare, DGL_DM_TRIANGLELIST);
    Check(strstr(DGL_System_GetLastError(), "texture that was freed") != nullptr,
        "Drawing with a freed texture is an error");
    DGL_Graphics_SetTexture(gScene.whiteTexture);
    DGL_Graphics_SetCustomPixelShader(shaderCopy);
    DGL_Graphics_SetShaderMode(DGL_PSM_CUSTOM, DGL_VSM_DEFAULT);
    DGL_Graphics_DrawMesh(gScene.whiteSquare, DGL_DM_TRIANGLELIST);
    Check(strstr(DGL_System_GetLastError(), "shader that was freed") != nullptr,
        "Drawing with a freed custom shader is an error");
    DGL_Graphics_SetShaderMode(DGL_PSM_DEFAULT, DGL_VSM_DEFAULT);
    DGL_Graphics_FinishDrawing();

    void* window = DGL_System_GetNativeWindowHandle();
    Check(!DGL_System_Init(DGL_SysInitInfo{}) && strstr(DGL_System_GetLastError(), "without calling DGL_System_Exit"),
        "Calling Init twice is an error");
    Check(DGL_System_DoesWindowExist() && DGL_System_GetNativeWindowHandle() == window,
        "Calling Init twice keeps the original window");
#endif
}

//*************************************************************************************************
void RunSelfTest()
{
    CheckFirstFrame("The window is shown after the first frame is drawn");
    CheckDrawing();
    CheckLoading();
    CheckMipmaps();
    CheckTextureFileName();
    CheckWorldToScreen();
    CheckVsync();
    CheckGamepad();

#if defined(_WIN32)
    HWND window = (HWND)DGL_System_GetNativeWindowHandle();
    Check(window != nullptr && IsWindow(window), "Native window handle is a valid window");
#endif
    Check(DGL_System_DoesWindowExist(), "Window exists after init");
    Check(SizeIs(DGL_Window_GetSize(), cWindowWidth, cWindowHeight), "Window drawable size matches the requested size");

#if defined(_WIN32)
    printf("       Display scale: %.0f%%\n", GetDisplayScale() * 100.0f);
    Check(PixelSizeIs(window, cWindowWidth, cWindowHeight),
        "Win32 client rect matches the requested size and display scale");
#endif

    DGL_Vec2 monitor = DGL_Window_GetMonitorSize();
    Check(monitor.x > 0 && monitor.y > 0, "Monitor size is reported");
#if defined(_WIN32)
    MONITORINFO monitorInfo{ sizeof(monitorInfo) };
    GetMonitorInfoA(MonitorFromWindow(window, MONITOR_DEFAULTTONEAREST), &monitorInfo);
    const RECT& monitorRect = monitorInfo.rcMonitor;
    Check(Near(monitor.x * GetDisplayScale(), (float)(monitorRect.right - monitorRect.left), 1.0f) &&
        Near(monitor.y * GetDisplayScale(), (float)(monitorRect.bottom - monitorRect.top), 1.0f),
        "Monitor size matches its resolution and display scale");
#endif

    // Camera: screen (0,0) is the top left corner of the world
    DGL_Vec2 topLeft = DGL_Camera_ScreenCoordToWorld({ 0.0f, 0.0f });
    Check(Near(topLeft.x, -cWindowWidth / 2.0f) && Near(topLeft.y, cWindowHeight / 2.0f),
        "Camera screen-to-world uses the window size");

    // Frame timing
    for (int i = 0; i < 5; ++i)
        RunFrame();
    double start = DGL_System_GetTime();
    unsigned frameCount = 0;
    for (int i = 0; i < 30; ++i)
    {
        RunFrame();
        ++frameCount;
    }
    double averageFrame = (DGL_System_GetTime() - start) / frameCount;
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

    CheckQuickInput(window);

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
    float scale = GetDisplayScale();
    Check(Near(mousePos.x, cursor.x / scale, 1.0f) && Near(mousePos.y, cursor.y / scale, 1.0f),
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
#if defined(_WIN32)
    Check(PixelSizeIs(window, 800, 600), "SetSize uses the display scale");

    // Sizes that aren't a whole number of pixels must still be reported as the size that was set
    bool sizesMatch = true;
    for (int i = 1; i <= 8; ++i)
    {
        DGL_Window_SetSize(800 + i, 600 + i);
        sizesMatch = sizesMatch && WaitForSize(800 + i, 600 + i) && PixelSizeIs(window, 800 + i, 600 + i);
    }
    Check(sizesMatch, "Odd sizes are reported as the size that was set");
    DGL_Window_SetSize(800, 600);
    WaitForSize(800, 600);
#endif
    DGL_Vec2 center = DGL_Camera_ScreenCoordToWorld({ 400.0f, 300.0f });
    topLeft = DGL_Camera_ScreenCoordToWorld({ 0.0f, 0.0f });
    Check(Near(center.x, 0.0f) && Near(center.y, 0.0f) && Near(topLeft.x, -400.0f) && Near(topLeft.y, 300.0f),
        "Camera updates for the new window size");

    DGL_Window_SetSizeAndPosition(640, 480, 120, 140);
    Check(WaitForSize(640, 480), "SetSizeAndPosition changes the drawable size");
#if defined(_WIN32)
    Check(PositionIs(window, 120, 140), "SetSizeAndPosition moves the drawable area to the position");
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
    Check(PixelSizeIs(window, 640, 480), "Returning from fullscreen restores the exact number of pixels");
    Check(PositionIs(window, 120, 140), "Returning from fullscreen restores the previous position");

    // Minimize and restore (drawing while minimized must not cause errors)
    ShowWindow(window, SW_MINIMIZE);
    for (int i = 0; i < 10; ++i)
        RunFrame();
    ShowWindow(window, SW_RESTORE);
    Check(WaitForSize(640, 480), "Restoring from minimized restores the size");

    // Change the size and go fullscreen while minimized
    ShowWindow(window, SW_MINIMIZE);
    RunFrame();
    DGL_Window_SetSize(700, 500);
    Check(WaitForSize(700, 500), "SetSize works while the window is minimized");
    Check(PositionIs(window, 120, 140), "SetSize keeps the position of a minimized window");
    ShowWindow(window, SW_MINIMIZE);
    RunFrame();
    DGL_Window_SetFullscreen(true);
    for (int i = 0; i < 10; ++i)
        RunFrame();
    DGL_Window_SetFullscreen(false);
    Check(WaitForSize(700, 500), "Going fullscreen while minimized keeps the size to go back to");
#endif

    // Back to the original size for the end of the test
    DGL_Window_SetSize(cWindowWidth, cWindowHeight);
    Check(WaitForSize(cWindowWidth, cWindowHeight), "Window returns to the original size");
    for (int i = 0; i < 10; ++i)
        RunFrame();

    // Closing
    DGL_System_CloseWindow();
    Check(!DGL_System_DoesWindowExist(), "CloseWindow makes DoesWindowExist return false");

    CheckRestart();

    Check(NoErrors(), "No DGL errors were reported");
    CheckErrors();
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
        "  Gamepad             left stick moves the yellow square, buttons and triggers are printed\n"
        "  R                   toggle resizable\n"
        "  B                   toggle window borders\n"
        "  1 / 2               set window size to 800x600 / 1024x768\n"
        "  Escape              quit\n");

    DGL_Vec2 playerPos{ 0.0f, 80.0f };
    bool cursorVisible = true, resizable = true, decorated = true;
    bool gamepadConnected[4] = {};
    float lastTriggers[4][2] = {};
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

        for (int i = 0; i < 4; ++i)
        {
            if (DGL_Input_GamepadConnected(i) != gamepadConnected[i])
            {
                gamepadConnected[i] = !gamepadConnected[i];
                printf("Gamepad %d %s\n", i, gamepadConnected[i] ? "connected" : "disconnected");
            }
            playerPos.x += speed * DGL_Input_GetGamepadAxis(i, DGL_GAMEPAD_LEFT_STICK_X);
            playerPos.y += speed * DGL_Input_GetGamepadAxis(i, DGL_GAMEPAD_LEFT_STICK_Y);
            for (int button = DGL_GAMEPAD_A; button <= DGL_GAMEPAD_DPAD_LEFT; ++button)
            {
                if (DGL_Input_GamepadButtonTriggered(i, (DGL_GamepadButton)button))
                    printf("Gamepad %d button %d triggered\n", i, button);
            }
            for (int t = 0; t < 2; ++t)
            {
                float value = DGL_Input_GetGamepadAxis(i, (DGL_GamepadAxis)(DGL_GAMEPAD_LEFT_TRIGGER + t));
                if (!Near(value, lastTriggers[i][t], 0.1f))
                    printf("Gamepad %d %s trigger: %.2f\n", i, t ? "right" : "left", lastTriggers[i][t] = value);
            }
        }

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
