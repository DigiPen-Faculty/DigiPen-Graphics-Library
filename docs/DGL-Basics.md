# How to Use the DigiPen Graphics Library

This page covers the basic things you need to do in order to display a colored mesh or a texture.

The DGL header uses C++ features, so your code must be compiled as C++. To run your program, a computer needs a graphics driver that supports Vulkan 1.3.

## Contents
- [Setting Up a Project](#setting-up-a-project)
- [Default Shaders](#default-shaders)
- [Initializing DGL](#initializing-dgl)
- [Game Loop](#game-loop)
- [Settings](#settings)
- [Loading a Texture](#loading-a-texture)
- [Creating a Mesh](#creating-a-mesh)
- [Drawing a Mesh](#drawing-a-mesh)
- [Shutting Down](#shutting-down)
- [Complete Program](#complete-program)

---

## Setting Up a Project

- **Windows:** follow the instructions for [creating a new Visual Studio project](Visual-Studio-Projects).
- **macOS:** see [Using the macOS release](https://github.com/DigiPen-Faculty/DigiPen-Graphics-Library#using-the-macos-release). This needs the Vulkan SDK, which includes the graphics driver.
- **Linux:** there is no release for Linux, so you need to [build DGL with CMake](https://github.com/DigiPen-Faculty/DigiPen-Graphics-Library#building-with-cmake-windows-linux-and-macos). Then add `DGL.h` to your project and link to the library.

Every file that uses DGL needs to include its header. The examples on this page also use `printf`, which needs `stdio.h`.

```C++
#include "DGL.h"
#include <stdio.h>
```

---

## Default Shaders

DGL loads its default shaders from files when your program starts, so your program needs to be able to find them. Copy the `shaders` folder from the DGL folder into your project folder (where the `.vcxproj` file is, if you are using Visual Studio). It contains two files, `PixelShader.frag` and `VertexShader.vert`.

The path to the shaders is relative to the working directory. This is the project folder when running from Visual Studio, but when running the executable directly it is usually the folder the executable is in, so the `shaders` folder also needs to be copied there. The [Visual Studio project instructions](Visual-Studio-Projects) show how to do this automatically.

---

## Initializing DGL

The first thing we need to do is set up the `DGL_SysInitInfo` struct used to pass data to DGL when it's initialized. Every setting has a default value, so you only need to change the ones you want to be different. You can use the following values as a starting point. See the [DGL_SysInitInfo](Types#dgl_sysinitinfo) documentation for all of the settings.

```C++
DGL_SysInitInfo initInfo;
initInfo.windowTitle = "Game Window";           // Change to your window title
initInfo.windowSize = { 1024, 768 };            // Change to your window width and height
initInfo.maxFrameRate = 60;
initInfo.createConsole = true;                  // Change to false if you don't want a console window
```

Now that we have the struct set up we can initialize the DGL systems by calling [DGL_System_Init](System#dgl_system_init). If the function returns false, something has gone wrong, and you should exit the program. You can check what the error was by calling [DGL_System_GetLastError](System#dgl_system_getlasterror).

```C++
if (!DGL_System_Init(initInfo))
{
    printf("%s\n", DGL_System_GetLastError());
    return 1;
}
```

> On Windows, the window won't be visible until the first frame has been drawn. If your game takes a long time to load, draw a loading screen first.

---

## Game Loop

Now that the setup is finished, you can start your game loop. This can be done in different ways, but you will need to keep the following things in mind:

- The very first thing you do on each update should be calling [DGL_System_FrameControl](System#dgl_system_framecontrol) and [DGL_System_Update](System#dgl_system_update). This will keep your program running at the specified max frame rate and run the necessary DGL system updates.

- Before drawing any objects you must call [DGL_Graphics_StartDrawing](Graphics#dgl_graphics_startdrawing), and you must call [DGL_Graphics_FinishDrawing](Graphics#dgl_graphics_finishdrawing) when you are done drawing on this frame.

- You should always call [DGL_System_DoesWindowExist](System#dgl_system_doeswindowexist) to check if you should break out of the game loop, in addition to checking for any other ways you want the user to exit the program. This will let you stop the program if the user has closed the window manually.

A very simple version of the game update could look like this:

```C++
bool running = true;
while (running)
{
    DGL_System_FrameControl();
    DGL_System_Update();

    DGL_Graphics_StartDrawing();

    // Draw some objects

    DGL_Graphics_FinishDrawing();

    if (!DGL_System_DoesWindowExist())
        running = false;
}
```

You will of course have additional code to update your game engine's systems.

---

## Settings

If you want to display textures with transparency, you will need to set the [blend mode](Types#dgl_blendmode) to `DGL_BM_BLEND`. Usually you would only need to do this once, unless you want to use different modes for different objects.

```C++
DGL_Graphics_SetBlendMode(DGL_BM_BLEND);
```

You may also want to set the background color using [DGL_Graphics_SetBackgroundColor](Graphics#dgl_graphics_setbackgroundcolor) if you want it to be a color other than black. Again, this is usually done once when initializing the program.

```C++
DGL_Graphics_SetBackgroundColor({ 0.05f, 0.1f, 0.08f, 1.0f });
```

---

## Loading a Texture

To load a texture, you call [DGL_Graphics_LoadTexture](Graphics#dgl_graphics_loadtexture) and pass in the path to the file you want to load.

> For every texture that you load, make sure that you call [DGL_Graphics_FreeTexture](Graphics#dgl_graphics_freetexture) at some point before your program closes.

```C++
DGL_Texture* ballTexture = DGL_Graphics_LoadTexture("./Assets/ball.png");
```

---

## Creating a Mesh

To draw a texture, we first need to create a mesh. Remember that a single mesh can be used for multiple textures. Usually you will want to create one mesh that is one unit high and wide, then scale the mesh to the size of the object when it is drawn.

To create a mesh, you first call [DGL_Graphics_StartMesh](Graphics#dgl_graphics_startmesh) to tell DGL you are creating a new mesh, then call [DGL_Graphics_AddVertex](Graphics#dgl_graphics_addvertex) for every vertex you want to add to the mesh. When you are done, call [DGL_Graphics_EndMesh](Graphics#dgl_graphics_endmesh), which returns a pointer to the new mesh object.

> For every mesh that you create, make sure that you call [DGL_Graphics_FreeMesh](Graphics#dgl_graphics_freemesh) at some point before your program closes.

The following code shows how to create a square mesh (made up of two triangles) at a specified width and height.

```C++
float width = 1.0f;
float height = 1.0f;

// Save the half width and height values
float halfWidth = width / 2.0f;
float halfHeight = height / 2.0f;

// Tell DGL that we are starting a new mesh
DGL_Graphics_StartMesh();

// All vertices will use this color
// White will show a texture with its normal colors, because the vertex color is multiplied with the texture
// You could change it between adding vertices to interpolate colors across the mesh
DGL_Color color = { 1.0f, 1.0f, 1.0f, 1.0f };

// First triangle

// Add a vertex at the bottom-left corner
DGL_Vec2 pos = { -halfWidth, -halfHeight };
DGL_Vec2 uv = { 0.0f, 1.0f };
DGL_Graphics_AddVertex(pos, color, uv);

// Add a vertex at the top-left corner
pos = { -halfWidth, halfHeight };
uv = { 0.0f, 0.0f };
DGL_Graphics_AddVertex(pos, color, uv);

// Add a vertex at the top-right corner
pos = { halfWidth, halfHeight };
uv = { 1.0f, 0.0f };
DGL_Graphics_AddVertex(pos, color, uv);

// Second triangle

// Add a vertex at the bottom-left corner
pos = { -halfWidth, -halfHeight };
uv = { 0.0f, 1.0f };
DGL_Graphics_AddVertex(pos, color, uv);

// Add a vertex at the top-right corner
pos = { halfWidth, halfHeight };
uv = { 1.0f, 0.0f };
DGL_Graphics_AddVertex(pos, color, uv);

// Add a vertex at the bottom-right corner
pos = { halfWidth, -halfHeight };
uv = { 1.0f, 1.0f };
DGL_Graphics_AddVertex(pos, color, uv);

// Tell DGL we are done adding vertices and save the mesh object
DGL_Mesh* mesh = DGL_Graphics_EndMesh();
```

If you don't want to add the same vertex more than once, you can use [DGL_Graphics_EndMeshIndexed](Graphics#dgl_graphics_endmeshindexed) instead.

---

## Drawing a Mesh

Tell DGL which texture to use when drawing the mesh by calling [DGL_Graphics_SetTexture](Graphics#dgl_graphics_settexture) and passing in the pointer to the loaded texture.

```C++
DGL_Graphics_SetTexture(ballTexture);
```

You also need to set the transform data (the object's position, scale, and rotation). You can do this by calling [DGL_Graphics_SetCB_TransformData](Graphics#dgl_graphics_setcb_transformdata) and passing in variables containing the data.

> If you want to create the transformation matrix yourself, you can use [DGL_Graphics_SetCB_TransformMatrix](Graphics#dgl_graphics_setcb_transformmatrix).

```C++
// Display the mesh at the world coordinates (0, 0)
DGL_Vec2 position = { 0.0f, 0.0f };
// Scale the mesh to be 50px by 20px (assuming a 1x1 mesh)
DGL_Vec2 scale = { 50.0f, 20.0f };

// Set the transform data with the position and scale variables and no rotation
DGL_Graphics_SetCB_TransformData(position, scale, 0.0f);
```

Once you've set the texture and the transform data, you can call [DGL_Graphics_DrawMesh](Graphics#dgl_graphics_drawmesh). This must be between the calls to [DGL_Graphics_StartDrawing](Graphics#dgl_graphics_startdrawing) and [DGL_Graphics_FinishDrawing](Graphics#dgl_graphics_finishdrawing).

```C++
DGL_Graphics_DrawMesh(mesh, DGL_DM_TRIANGLELIST);
```

> To change the color of the whole mesh when it is drawn, use [DGL_Graphics_SetCB_TintColor](Graphics#dgl_graphics_setcb_tintcolor).

### Drawing Without a Texture

A texture must always be set, or nothing will be drawn. To draw a mesh with only its own colors, use a texture that is plain white. You can create one with a single pixel by calling [DGL_Graphics_LoadTextureFromMemory](Graphics#dgl_graphics_loadtexturefrommemory). This only needs to be done once, and it can be used for every mesh that doesn't need its own texture.

```C++
const unsigned char white[4] = { 255, 255, 255, 255 };
DGL_Texture* whiteTexture = DGL_Graphics_LoadTextureFromMemory(white, 1, 1);
```

> Like any other texture, this must be released with [DGL_Graphics_FreeTexture](Graphics#dgl_graphics_freetexture) before your program closes.

Then use it in place of the other texture when drawing the mesh.

```C++
DGL_Graphics_SetTexture(whiteTexture);
DGL_Graphics_SetCB_TransformData(position, scale, 0.0f);
DGL_Graphics_DrawMesh(mesh, DGL_DM_TRIANGLELIST);
```

---

## Shutting Down

Once the game has finished you need to shut down the DGL systems. In addition, you must make sure that you release any meshes, textures, and shaders that you have created. This should happen before calling [DGL_System_Exit](System#dgl_system_exit).

```C++
DGL_Graphics_FreeMesh(&mesh);
DGL_Graphics_FreeTexture(&ballTexture);
DGL_Graphics_FreeTexture(&whiteTexture);

DGL_System_Exit();

return 0;
```

---
