This file contains information about all the functions in the Graphics section.

# Table Of Contents

Settings
- [DGL_Graphics_SetBackgroundColor](#dgl_graphics_setbackgroundcolor)
- [DGL_Graphics_SetBlendMode](#dgl_graphics_setblendmode)
- [DGL_Graphics_SetCustomPixelShader](#dgl_graphics_setcustompixelshader)
- [DGL_Graphics_SetCustomVertexShader](#dgl_graphics_setcustomvertexshader)
- [DGL_Graphics_SetShaderMode](#dgl_graphics_setshadermode)
- [DGL_Graphics_SetTexture](#dgl_graphics_settexture)
- [DGL_Graphics_SetTextureSamplerData](#dgl_graphics_settexturesamplerdata)
- [DGL_Graphics_SetVsync](#dgl_graphics_setvsync)

Shaders
- [DGL_Graphics_FreePixelShader](#dgl_graphics_freepixelshader)
- [DGL_Graphics_FreeVertexShader](#dgl_graphics_freevertexshader)
- [DGL_Graphics_LoadPixelShader](#dgl_graphics_loadpixelshader)
- [DGL_Graphics_LoadVertexShader](#dgl_graphics_loadvertexshader)

Textures
- [DGL_Graphics_ClearRenderTexture](#dgl_graphics_clearrendertexture)
- [DGL_Graphics_CreateRenderTexture](#dgl_graphics_createrendertexture)
- [DGL_Graphics_FreeTexture](#dgl_graphics_freetexture)
- [DGL_Graphics_GetTextureSize](#dgl_graphics_gettexturesize)
- [DGL_Graphics_LoadTexture](#dgl_graphics_loadtexture)
- [DGL_Graphics_LoadTextureFromMemory](#dgl_graphics_loadtexturefrommemory)

Meshes
- [DGL_Graphics_AddVertex](#dgl_graphics_addvertex)
- [DGL_Graphics_EndMesh](#dgl_graphics_endmesh)
- [DGL_Graphics_EndMeshIndexed](#dgl_graphics_endmeshindexed)
- [DGL_Graphics_FreeMesh](#dgl_graphics_freemesh)
- [DGL_Graphics_StartMesh](#dgl_graphics_startmesh)

Drawing
- [DGL_Graphics_DrawMesh](#dgl_graphics_drawmesh)
- [DGL_Graphics_DrawMeshToTexture](#dgl_graphics_drawmeshtotexture)
- [DGL_Graphics_FinishDrawing](#dgl_graphics_finishdrawing)
- [DGL_Graphics_StartDrawing](#dgl_graphics_startdrawing)

Constant buffer
- [DGL_Graphics_SetCB_Alpha](#dgl_graphics_setcb_alpha)
- [DGL_Graphics_SetCB_ShaderFloat](#dgl_graphics_setcb_shaderfloat)
- [DGL_Graphics_SetCB_ShaderVec4](#dgl_graphics_setcb_shadervec4)
- [DGL_Graphics_SetCB_TextureOffset](#dgl_graphics_setcb_textureoffset)
- [DGL_Graphics_SetCB_TintColor](#dgl_graphics_setcb_tintcolor)
- [DGL_Graphics_SetCB_TransformData](#dgl_graphics_setcb_transformdata)
- [DGL_Graphics_SetCB_TransformMatrix](#dgl_graphics_setcb_transformmatrix)
- [DGL_Graphics_SetConstantBuffer](#dgl_graphics_setconstantbuffer)

# Settings

----------------

# DGL_Graphics_SetBackgroundColor

Sets the background color of the window. The alpha value of the color parameter will be ignored. The default is black.

## Function

```C++
void DGL_Graphics_SetBackgroundColor(const DGL_Color& color)
```

### Parameters

- color (const [DGL_Color](Types#dgl_color)&) - A [DGL_Color](Types#dgl_color) containing the color to set the background to.

### Return

- This function does not return anything.

## Example

```C++
DGL_Color color = { 0.05f, 0.1f, 0.08f, 1.0f };
DGL_Graphics_SetBackgroundColor(color);
```

## Related

- [DGL_Color](Types#dgl_color)

--------------------

# DGL_Graphics_SetBlendMode

Sets the blend mode to use for everything drawn after this call. The default setting is `DGL_BM_NONE`.

## Function

```C++
void DGL_Graphics_SetBlendMode(DGL_BlendMode mode)
```

### Parameters

- mode ([DGL_BlendMode](Types#dgl_blendmode)) - The blend mode to use.

### Return

- This function does not return anything.

## Example

```C++
DGL_Graphics_SetBlendMode(DGL_BM_BLEND);
```

## Related

- [DGL_BlendMode](Types#dgl_blendmode)

---------------------

# DGL_Graphics_SetCustomPixelShader

Sets the custom pixel shader to use when using the DGL_PSM_CUSTOM pixel shader mode.

## Function

```C++
void DGL_Graphics_SetCustomPixelShader(const DGL_PixelShader* shader)
```

### Parameters

- shader (const [DGL_PixelShader](Types#dgl_pixelshader)*) - Pointer to a [DGL_PixelShader](Types#dgl_pixelshader) containing the loaded shader to use.

### Return

- This function does not return anything.

## Example

```C++
DGL_PixelShader* shader = DGL_Graphics_LoadPixelShader("./Assets/Shaders/pixelshader.frag");

DGL_Graphics_SetCustomPixelShader(shader);
DGL_Graphics_SetShaderMode(DGL_PSM_CUSTOM, DGL_VSM_DEFAULT);
DGL_Graphics_SetTexture(texture);
DGL_Graphics_SetCB_TransformData(position, scale, rotation);
DGL_Graphics_DrawMesh(square, DGL_DM_TRIANGLELIST);
```

## Related

- [DGL_Graphics_LoadPixelShader](#dgl_graphics_loadpixelshader)
- [DGL_Graphics_FreePixelShader](#dgl_graphics_freepixelshader)
- [DGL_Graphics_SetShaderMode](#dgl_graphics_setshadermode)
- [DGL_PixelShaderMode](Types#dgl_pixelshadermode)

--------------------------

# DGL_Graphics_SetCustomVertexShader

Sets the custom vertex shader to use when using the DGL_VSM_CUSTOM vertex shader mode.

## Function

```C++
void DGL_Graphics_SetCustomVertexShader(const DGL_VertexShader* shader)
```

### Parameters

- shader (const [DGL_VertexShader](Types#dgl_vertexshader)*) - Pointer to a [DGL_VertexShader](Types#dgl_vertexshader) containing the loaded shader to use.

### Return

- This function does not return anything.

## Example

```C++
DGL_VertexShader* shader = DGL_Graphics_LoadVertexShader("./Assets/Shaders/vertexshader.vert");

DGL_Graphics_SetCustomVertexShader(shader);
DGL_Graphics_SetShaderMode(DGL_PSM_DEFAULT, DGL_VSM_CUSTOM);
DGL_Graphics_SetTexture(texture);
DGL_Graphics_SetCB_TransformData(position, scale, rotation);
DGL_Graphics_DrawMesh(square, DGL_DM_TRIANGLELIST);
```

## Related

- [DGL_Graphics_LoadVertexShader](#dgl_graphics_loadvertexshader)
- [DGL_Graphics_FreeVertexShader](#dgl_graphics_freevertexshader)
- [DGL_Graphics_SetShaderMode](#dgl_graphics_setshadermode)
- [DGL_VertexShaderMode](Types#dgl_vertexshadermode)

-----------------------------

# DGL_Graphics_SetShaderMode

Sets which pixel and vertex shaders to use. See [DGL_PixelShaderMode](Types#dgl_pixelshadermode) and [DGL_VertexShaderMode](Types#dgl_vertexshadermode) for the available options.

The default shaders are used unless this is called. The mode stays the same until this is called again, so remember to change back to the default shaders after drawing with custom ones. If a custom mode is used without setting a custom shader, nothing will be drawn and an error will be set.

## Function

```C++
void DGL_Graphics_SetShaderMode(DGL_PixelShaderMode pixelMode, DGL_VertexShaderMode vertexMode)
```

### Parameters

- pixelMode ([DGL_PixelShaderMode](Types#dgl_pixelshadermode)) - The pixel shader mode to use when drawing a mesh.
- vertexMode ([DGL_VertexShaderMode](Types#dgl_vertexshadermode)) - The vertex shader mode to use when drawing a mesh.

### Return

- This function does not return anything.

## Example

```C++
DGL_Graphics_SetTexture(texture);
DGL_Graphics_SetCB_TransformData(position, scale, rotation);

// Draw with a custom pixel shader
DGL_Graphics_SetCustomPixelShader(shader);
DGL_Graphics_SetShaderMode(DGL_PSM_CUSTOM, DGL_VSM_DEFAULT);
DGL_Graphics_DrawMesh(square, DGL_DM_TRIANGLELIST);

// Go back to the default shaders
DGL_Graphics_SetShaderMode(DGL_PSM_DEFAULT, DGL_VSM_DEFAULT);
```

## Related

- [DGL_Graphics_SetCustomPixelShader](#dgl_graphics_setcustompixelshader)
- [DGL_Graphics_SetCustomVertexShader](#dgl_graphics_setcustomvertexshader)
- [DGL_PixelShaderMode](Types#dgl_pixelshadermode)
- [DGL_VertexShaderMode](Types#dgl_vertexshadermode)

---------------------------------

# DGL_Graphics_SetTexture

Sets the texture to use for all meshes drawn after this call.

A texture must be set before drawing any mesh, even with a custom shader that doesn't use it. If there is no texture, nothing will be drawn and an error will be set. To draw a mesh with only its own colors, use a plain white texture, as shown in the second example.

## Function

```C++
void DGL_Graphics_SetTexture(const DGL_Texture* texture)
```

### Parameters

- texture (const [DGL_Texture](Types#dgl_texture)*) - The texture to use when drawing a mesh.

### Return

- This function does not return anything.

## Example

```C++
DGL_Texture* texture = DGL_Graphics_LoadTexture("./Assets/DigiPen_WHITE.png");
DGL_Graphics_SetTexture(texture);
```

```C++
// Create a white texture with a single pixel, for drawing meshes that don't need a texture
const unsigned char white[4] = { 255, 255, 255, 255 };
DGL_Texture* whiteTexture = DGL_Graphics_LoadTextureFromMemory(white, 1, 1);
DGL_Graphics_SetTexture(whiteTexture);
```

## Related

- [DGL_Texture](Types#dgl_texture)
- [DGL_Graphics_LoadTexture](#dgl_graphics_loadtexture)
- [DGL_Graphics_LoadTextureFromMemory](#dgl_graphics_loadtexturefrommemory)

-------------------------------

# DGL_Graphics_SetTextureSamplerData

Sets the texture sampling mode and address mode to use for all textures drawn after this call. The default settings are `DGL_TSM_LINEAR` and `DGL_AM_WRAP`.

## Function

```C++
void DGL_Graphics_SetTextureSamplerData(DGL_TextureSampleMode sampleMode, DGL_TextureAddressMode addressMode)
```

### Parameters

- sampleMode ([DGL_TextureSampleMode](Types#dgl_texturesamplemode)) - The texture sample mode to use.
- addressMode ([DGL_TextureAddressMode](Types#dgl_textureaddressmode)) - The texture address mode to use.

### Return

- This function does not return anything.

## Example

```C++
DGL_Graphics_SetTextureSamplerData(DGL_TSM_LINEAR, DGL_AM_WRAP);
```

## Related

- [DGL_TextureSampleMode](Types#dgl_texturesamplemode)
- [DGL_TextureAddressMode](Types#dgl_textureaddressmode)

--------------------------

# DGL_Graphics_SetVsync

Sets whether to wait for the monitor to be ready before showing each frame (vertical sync). The change starts on the next frame. The starting value is set with the `vsync` variable in [DGL_SysInitInfo](Types#dgl_sysinitinfo).

When vsync is on, the framerate can't be higher than the monitor's refresh rate. When it is off, frames are shown as soon as they are finished, which can cause tearing. Some systems always wait for the monitor, even when vsync is off.

## Function

```C++
void DGL_Graphics_SetVsync(bool enabled)
```

### Parameters

- enabled (bool) - Pass in true to wait for the monitor, or false to show frames as soon as they are finished.

### Return

- This function does not return anything.

## Example

```C++
DGL_Graphics_SetVsync(true);
```

## Related

- [DGL_SysInitInfo](Types#dgl_sysinitinfo)
- [DGL_System_FrameControl](System#dgl_system_framecontrol)

--------------------------

# Shaders

-------------------------

# DGL_Graphics_FreePixelShader

Unloads the provided pixel shader from memory. The pointer passed in will be set to NULL.

## Function

```C++
void DGL_Graphics_FreePixelShader(DGL_PixelShader** shader)
```

### Parameters

- shader ([DGL_PixelShader](Types#dgl_pixelshader)**) - The address of the pixel shader pointer to be freed.

### Return

- This function does not return anything.

## Example

```C++
DGL_PixelShader* shader = DGL_Graphics_LoadPixelShader("./Assets/Shaders/pixelshader.frag");

DGL_Graphics_FreePixelShader(&shader);
```

## Related

- [DGL_Graphics_LoadPixelShader](#dgl_graphics_loadpixelshader)
- [DGL_PixelShader](Types#dgl_pixelshader)

-------------------------

# DGL_Graphics_FreeVertexShader

Unloads the provided vertex shader from memory. The pointer passed in will be set to NULL.

## Function

```C++
void DGL_Graphics_FreeVertexShader(DGL_VertexShader** shader)
```

### Parameters

- shader ([DGL_VertexShader](Types#dgl_vertexshader)**) - The address of the vertex shader pointer to be freed.

### Return

- This function does not return anything.

## Example

```C++
DGL_VertexShader* shader = DGL_Graphics_LoadVertexShader("./Assets/Shaders/vertexshader.vert");

DGL_Graphics_FreeVertexShader(&shader);
```

## Related

- [DGL_Graphics_LoadVertexShader](#dgl_graphics_loadvertexshader)
- [DGL_VertexShader](Types#dgl_vertexshader)

-------------------------

# DGL_Graphics_LoadPixelShader

Loads a pixel shader with the provided name and path into memory.

The file can contain GLSL code, which will be compiled when it is loaded, or compiled SPIR-V code if it has the extension `.spv`. GLSL files can use `#include` to share code, with paths relative to the file that includes them. The starting function of the shader must be called `main`, including in `.spv` files, which must be compiled for Vulkan 1.3 or earlier.

If there is an error in the shader code, this will return NULL, and [DGL_System_GetLastError](System#dgl_system_getlasterror) will return the message from the compiler.

Unless using a custom vertex shader, the pixel shader should use the following input data. The texture and sampler are the ones set with [DGL_Graphics_SetTexture](#dgl_graphics_settexture) and [DGL_Graphics_SetTextureSamplerData](#dgl_graphics_settexturesamplerdata).

```GLSL
#version 450

// The data from the default vertex shader
layout(location = 0) in vec4 inColor;       // The vertex color multiplied by the tint color
layout(location = 1) in vec2 inTexCoord;    // The texture coordinates, with the texture offset added
layout(location = 2) in float inAlpha;      // The alpha setting multiplied by the alpha of inColor

// The final color of the pixel
layout(location = 0) out vec4 outColor;

layout(binding = 1) uniform texture2D objTexture;
layout(binding = 2) uniform sampler objSampler;

void main()
{
    vec4 color = texture(sampler2D(objTexture, objSampler), inTexCoord);
    outColor = vec4(color.rgb * inColor.rgb, color.a * inAlpha);
}
```

The default pixel shader does the same thing, but it also uses `discard` to skip pixels with a final alpha value below 0.01. Without that, transparent parts of a texture will be drawn when the blend mode is `DGL_BM_NONE`.

A pixel shader can also use the constant buffer, including the values set with [DGL_Graphics_SetCB_ShaderFloat](#dgl_graphics_setcb_shaderfloat) and [DGL_Graphics_SetCB_ShaderVec4](#dgl_graphics_setcb_shadervec4). See [DGL_Graphics_LoadVertexShader](#dgl_graphics_loadvertexshader) for the code to add.

## Function

```C++
DGL_PixelShader* DGL_Graphics_LoadPixelShader(const char* filename)
```

### Parameters

- filename (const char*) - The name of the file to load, including the path.

### Return

- [DGL_PixelShader](Types#dgl_pixelshader)* - A pointer to the new pixel shader instance. If unsuccessful, this will be NULL.

## Example

```C++
DGL_PixelShader* shader = DGL_Graphics_LoadPixelShader("./Assets/Shaders/pixelshader.frag");
DGL_Graphics_SetCustomPixelShader(shader);

DGL_Graphics_FreePixelShader(&shader);
```

## Related

- [DGL_Graphics_SetCustomPixelShader](#dgl_graphics_setcustompixelshader)
- [DGL_Graphics_FreePixelShader](#dgl_graphics_freepixelshader)
- [DGL_PixelShader](Types#dgl_pixelshader)

-------------------------

# DGL_Graphics_LoadVertexShader

Loads a vertex shader with the provided name and path into memory.

The file can contain GLSL code, which will be compiled when it is loaded, or compiled SPIR-V code if it has the extension `.spv`. GLSL files can use `#include` to share code, with paths relative to the file that includes them. The starting function of the shader must be called `main`, including in `.spv` files, which must be compiled for Vulkan 1.3 or earlier.

If there is an error in the shader code, this will return NULL, and [DGL_System_GetLastError](System#dgl_system_getlasterror) will return the message from the compiler.

Vertex shaders will receive the following input data from DGL. The constant buffer contains the same data as [DGL_ConstantBuffer](Types#dgl_constantbuffer), and must be declared as `row_major`.

```GLSL
#version 450

// The data for each vertex
layout(location = 0) in vec2 inPosition;
layout(location = 1) in vec4 inColor;
layout(location = 2) in vec2 inTexCoord;

layout(binding = 0, std140, row_major) uniform ConstantBuffer
{
    mat4 worldViewProjection;
    mat4 transform;
    vec4 tintColor;
    vec2 texOffset;
    float alpha;
    float shaderFloat;
    vec4 shaderVec4;
};
```

Unless using a custom pixel shader, the vertex shader should have the following outputs:

```GLSL
layout(location = 0) out vec4 outColor;
layout(location = 1) out vec2 outTexCoord;
layout(location = 2) out float outAlpha;

void main()
{
    gl_Position = worldViewProjection * (transform * vec4(inPosition, 0.0, 1.0));
    outColor = inColor * tintColor;
    outTexCoord = inTexCoord + texOffset;
    outAlpha = alpha * outColor.a;
}
```

## Function

```C++
DGL_VertexShader* DGL_Graphics_LoadVertexShader(const char* filename)
```

### Parameters

- filename (const char*) - The name of the file to load, including the path.

### Return

- [DGL_VertexShader](Types#dgl_vertexshader)* - A pointer to the new vertex shader instance. If unsuccessful, this will be NULL.

## Example

```C++
DGL_VertexShader* shader = DGL_Graphics_LoadVertexShader("./Assets/Shaders/vertexshader.vert");
DGL_Graphics_SetCustomVertexShader(shader);

DGL_Graphics_FreeVertexShader(&shader);
```

## Related

- [DGL_Graphics_SetCustomVertexShader](#dgl_graphics_setcustomvertexshader)
- [DGL_Graphics_FreeVertexShader](#dgl_graphics_freevertexshader)
- [DGL_VertexShader](Types#dgl_vertexshader)

-------------------

# Textures

------------------

# DGL_Graphics_ClearRenderTexture

Clears the specified render texture and fills it with the specified color. Render textures are not cleared automatically, so you will usually want to call this every frame before drawing to the texture.

Note: if the alpha of the color is not zero, drawing transparent textures onto it may not work well.

## Function

```C++
void DGL_Graphics_ClearRenderTexture(const DGL_Texture* renderTexture, const DGL_Color& color)
```

### Parameters

- renderTexture (const [DGL_Texture](Types#dgl_texture)*) - The texture to clear. It must have been created with [DGL_Graphics_CreateRenderTexture](#dgl_graphics_createrendertexture).
- color (const [DGL_Color](Types#dgl_color)&) - A [DGL_Color](Types#dgl_color) containing the color to fill the texture with.

### Return

- This function does not return anything.

## Example

```C++
DGL_Graphics_ClearRenderTexture(renderTexture, { 0.0f, 0.0f, 0.0f, 0.0f });
```

## Related

- [DGL_Graphics_CreateRenderTexture](#dgl_graphics_createrendertexture)
- [DGL_Graphics_DrawMeshToTexture](#dgl_graphics_drawmeshtotexture)
- [DGL_Color](Types#dgl_color)

-----------------------------

# DGL_Graphics_CreateRenderTexture

Creates a texture that can be drawn to with [DGL_Graphics_DrawMeshToTexture](#dgl_graphics_drawmeshtotexture). It can also be drawn to the screen like a normal texture. It starts out completely transparent.

Like other textures, it must be freed with [DGL_Graphics_FreeTexture](#dgl_graphics_freetexture).

## Function

```C++
DGL_Texture* DGL_Graphics_CreateRenderTexture(int width, int height)
```

### Parameters

- width (int) - The width of the texture, in pixels.
- height (int) - The height of the texture, in pixels.

### Return

- [DGL_Texture](Types#dgl_texture)* - A pointer to the new texture. If unsuccessful, this will be NULL.

## Example

```C++
DGL_Texture* renderTexture = DGL_Graphics_CreateRenderTexture(256, 256);
```

## Related

- [DGL_Graphics_ClearRenderTexture](#dgl_graphics_clearrendertexture)
- [DGL_Graphics_DrawMeshToTexture](#dgl_graphics_drawmeshtotexture)
- [DGL_Graphics_FreeTexture](#dgl_graphics_freetexture)
- [DGL_Texture](Types#dgl_texture)

-----------------------------

# DGL_Graphics_FreeTexture

Unloads the provided texture from memory. The pointer passed in will be set to NULL.

## Function

```C++
void DGL_Graphics_FreeTexture(DGL_Texture** texture)
```

### Parameters

- texture ([DGL_Texture](Types#dgl_texture)**) - The address of the texture pointer to be freed.

### Return

- This function does not return anything.

## Example

```C++
DGL_Graphics_FreeTexture(&texture);
```

## Related

- [DGL_Texture](Types#dgl_texture)

-----------------------------

# DGL_Graphics_GetTextureSize

Returns the width and height of the provided texture, in pixels.

## Function

```C++
DGL_Vec2 DGL_Graphics_GetTextureSize(DGL_Texture* texture)
```

### Parameters

- texture ([DGL_Texture](Types#dgl_texture)*) - The texture to get the width and height of.

### Return

- [DGL_Vec2](Types#dgl_vec2) - The x value will contain the width of the texture, in pixels, and the y value will contain the height. Both will be 0 if the texture is not valid.

## Example

```C++
DGL_Texture* texture = DGL_Graphics_LoadTexture("./Assets/tree.png");

DGL_Vec2 textureSize = DGL_Graphics_GetTextureSize(texture);
```

## Related

- [DGL_Texture](Types#dgl_texture)

-------------------------

# DGL_Graphics_LoadTexture

Loads a texture with the provided name and path into memory. Returns a pointer to the new texture instance.

The file can be a PNG, JPEG, BMP, TGA, GIF, PSD, HDR, PIC, or PNM (binary PPM or PGM) image. Only the first frame of an animated GIF is loaded. PNG is a good choice for most textures, because it supports transparency and doesn't lose any quality.

Mipmaps are smaller copies of the texture. Creating them will make textures that are drawn much smaller than their real size look smoother, but also uses a third more memory. This should usually be false for pixel art.

## Function

```C++
DGL_Texture* DGL_Graphics_LoadTexture(const char* fileName, bool generateMipmaps = false)
```

### Parameters

- fileName (const char*) - The name of the file to load, including the path. File names with characters other than English letters must be in UTF-8.
- generateMipmaps (bool) - Pass in true to create mipmaps for the texture. This is optional, and will be false if it is left out.

### Return

- [DGL_Texture](Types#dgl_texture)* - A pointer to the new texture. If unsuccessful, this will be NULL.

## Example

```C++
DGL_Texture* texture = DGL_Graphics_LoadTexture("./Assets/DigiPen_WHITE.png");

// Load a large texture that will be drawn at a small size
DGL_Texture* map = DGL_Graphics_LoadTexture("./Assets/map.png", true);
```

## Related

- [DGL_Texture](Types#dgl_texture)
- [DGL_Graphics_FreeTexture](#dgl_graphics_freetexture)

----------------------------

# DGL_Graphics_LoadTextureFromMemory

Loads a texture from the provided array of colors. Color data should include four char values for every pixel (R G B A) with values from 0 to 255. Returns a pointer to the new texture instance.

## Function

```C++
DGL_Texture* DGL_Graphics_LoadTextureFromMemory(const unsigned char* data, int width, int height)
```

### Parameters

- data (const unsigned char*) - The array of pixel color data. It must contain width * height * 4 values. The data is copied, so the array is not needed after calling this function.
- width (int) - The width of the texture, in pixels. 
- height (int) - The height of the texture, in pixels.

### Return

- [DGL_Texture](Types#dgl_texture)* - A pointer to the new texture. If unsuccessful, this will be NULL.

## Example

```C++
const int textureWidth = 2;
const int textureHeight = 2;
const unsigned char colors[(textureWidth * textureHeight) * 4] = {
    255, 0,   0,   255,     0,   255, 0,   255,
    0,   0,   255, 255,     255, 255, 255, 255
};

DGL_Texture* texture = DGL_Graphics_LoadTextureFromMemory(colors, textureWidth, textureHeight);
```

## Related

- [DGL_Texture](Types#dgl_texture)
- [DGL_Graphics_FreeTexture](#dgl_graphics_freetexture)

-----------------------------

# Meshes

------------------------------

# DGL_Graphics_AddVertex

Adds a new vertex to the list for the current mesh. [DGL_Graphics_StartMesh](#dgl_graphics_startmesh) must be called first.

## Function

```C++
void DGL_Graphics_AddVertex(const DGL_Vec2& position, const DGL_Color& color, const DGL_Vec2& textureOffset)
```

### Parameters

- position (const [DGL_Vec2](Types#dgl_vec2)&) - The position of the vertex.
- color (const [DGL_Color](Types#dgl_color)&) - The color of the vertex.
- textureOffset (const [DGL_Vec2](Types#dgl_vec2)&) - The texture coordinate of the vertex.

### Return

- This function does not return anything.

## Example

```C++
DGL_Graphics_StartMesh();

DGL_Vec2 pos = { 0.0f, 0.5f };
DGL_Color color = { 1.0f, 0.0f, 0.0f, 1.0f };
DGL_Vec2 uv = { 0.0f, 0.0f };
DGL_Graphics_AddVertex(pos, color, uv);

pos = { 0.5f, -0.5f };
color = { 0.0f, 1.0f, 0.0f, 1.0f };
DGL_Graphics_AddVertex(pos, color, uv);

pos = { -0.5f, -0.5f };
color = { 0.0f, 0.0f, 1.0f, 1.0f };
DGL_Graphics_AddVertex(pos, color, uv);

DGL_Mesh* mesh = DGL_Graphics_EndMesh();
```

## Related

- [DGL_Graphics_StartMesh](#dgl_graphics_startmesh)
- [DGL_Graphics_EndMesh](#dgl_graphics_endmesh)
- [DGL_Graphics_EndMeshIndexed](#dgl_graphics_endmeshindexed)
- [DGL_Vec2](Types#dgl_vec2)
- [DGL_Color](Types#dgl_color)

---------------------------

# DGL_Graphics_EndMesh

Tells the system to complete a mesh with the existing list of vertices. Returns a pointer to the new mesh instance.

## Function

```C++
DGL_Mesh* DGL_Graphics_EndMesh(void)
```

### Parameters

- This function has no parameters.

### Return

- [DGL_Mesh](Types#dgl_mesh)* - The pointer to the new mesh. If unsuccessful, the pointer will be NULL.

## Example

```C++
DGL_Mesh* mesh = DGL_Graphics_EndMesh();
```

## Related

- [DGL_Graphics_EndMeshIndexed](#dgl_graphics_endmeshindexed)
- [DGL_Graphics_StartMesh](#dgl_graphics_startmesh)
- [DGL_Graphics_AddVertex](#dgl_graphics_addvertex)
- [DGL_Mesh](Types#dgl_mesh)

-----------------------

# DGL_Graphics_EndMeshIndexed

Tells the system to complete a mesh with the existing list of vertices, and to treat it as an indexed mesh. Requires an array of indices and the size of the array. The indices control which vertices are drawn and in what order, so a vertex that is used by more than one triangle only needs to be added once. Each index must be less than the number of vertices that were added. Returns a pointer to the new mesh instance.

## Function

```C++
DGL_Mesh* DGL_Graphics_EndMeshIndexed(unsigned* indices, unsigned indexCount)
```

### Parameters

- indices (unsigned*) - The address of an array of indices.
- indexCount (unsigned) - The number of elements in the array.

### Return

- [DGL_Mesh](Types#dgl_mesh)* - The pointer to the new mesh. If unsuccessful, the pointer will be NULL.

## Example

```C++
DGL_Graphics_StartMesh();

DGL_Vec2 pos = { -0.5f, -0.5f };
DGL_Color color = { 1.0f, 1.0f, 1.0f, 1.0f };
DGL_Vec2 uv = { 0.0f, 1.0f };
DGL_Graphics_AddVertex(pos, color, uv);

pos = { -0.5f, 0.5f };
uv = { 0.0f, 0.0f };
DGL_Graphics_AddVertex(pos, color, uv);

pos = { 0.5f, 0.5f };
uv = { 1.0f, 0.0f };
DGL_Graphics_AddVertex(pos, color, uv);

pos = { 0.5f, -0.5f };
uv = { 1.0f, 1.0f };
DGL_Graphics_AddVertex(pos, color, uv);

unsigned indices[6] = { 0, 1, 2, 0, 2, 3 };
DGL_Mesh* square = DGL_Graphics_EndMeshIndexed(indices, 6);
```

## Related

- [DGL_Graphics_EndMesh](#dgl_graphics_endmesh)
- [DGL_Graphics_StartMesh](#dgl_graphics_startmesh)
- [DGL_Graphics_AddVertex](#dgl_graphics_addvertex)
- [DGL_Mesh](Types#dgl_mesh)

--------------------------

# DGL_Graphics_FreeMesh

Releases the provided mesh from memory. The pointer passed in will be set to NULL.

## Function

```C++
void DGL_Graphics_FreeMesh(DGL_Mesh** mesh)
```

### Parameters

- mesh ([DGL_Mesh](Types#dgl_mesh)**) - The address of the mesh pointer to be freed.

### Return

- This function does not return anything.

## Example

```C++
DGL_Graphics_FreeMesh(&mesh);
```

## Related

- [DGL_Mesh](Types#dgl_mesh)

--------------------------

# DGL_Graphics_StartMesh

Tells the graphics system to start building a new mesh. This must be called before adding vertices. It can't be called again until the mesh is completed with [DGL_Graphics_EndMesh](#dgl_graphics_endmesh) or [DGL_Graphics_EndMeshIndexed](#dgl_graphics_endmeshindexed).

## Function

```C++
void DGL_Graphics_StartMesh(void)
```

### Parameters

- This function has no parameters.

### Return

- This function does not return anything.

## Example

```C++
DGL_Graphics_StartMesh();
```

## Related

- [DGL_Graphics_EndMesh](#dgl_graphics_endmesh)
- [DGL_Graphics_EndMeshIndexed](#dgl_graphics_endmeshindexed)
- [DGL_Graphics_AddVertex](#dgl_graphics_addvertex)
- [DGL_Graphics_FreeMesh](#dgl_graphics_freemesh)

----------------------------

# Drawing

-----------------------------

# DGL_Graphics_DrawMesh

Draws the provided mesh with the provided mode, using the current settings.

This must be called after [DGL_Graphics_StartDrawing](#dgl_graphics_startdrawing) and before [DGL_Graphics_FinishDrawing](#dgl_graphics_finishdrawing), and a texture must be set with [DGL_Graphics_SetTexture](#dgl_graphics_settexture).

## Function

```C++
void DGL_Graphics_DrawMesh(const DGL_Mesh* mesh, DGL_DrawMode mode)
```

### Parameters

- mesh (const [DGL_Mesh](Types#dgl_mesh)*) - The mesh to use for drawing.
- mode ([DGL_DrawMode](Types#dgl_drawmode)) - The drawing mode to use.

### Return

- This function does not return anything.

## Example

```C++
DGL_Graphics_SetTexture(texture);
DGL_Graphics_SetCB_TransformData(position, scale, rotation);
DGL_Graphics_DrawMesh(square, DGL_DM_TRIANGLELIST);
```

## Related

- [DGL_Graphics_DrawMeshToTexture](#dgl_graphics_drawmeshtotexture)
- [DGL_Mesh](Types#dgl_mesh)
- [DGL_DrawMode](Types#dgl_drawmode)

----------------------------

# DGL_Graphics_DrawMeshToTexture

Draws the provided mesh to the provided render texture, with the provided mode. This uses the same settings as [DGL_Graphics_DrawMesh](#dgl_graphics_drawmesh), and must also be called between [DGL_Graphics_StartDrawing](#dgl_graphics_startdrawing) and [DGL_Graphics_FinishDrawing](#dgl_graphics_finishdrawing).

The camera is not used when drawing to a texture. The position (0, 0) is the center of the texture, and one unit is one pixel.

A render texture can't be drawn onto itself, so the current texture must be a different one.

## Function

```C++
void DGL_Graphics_DrawMeshToTexture(const DGL_Mesh* mesh, DGL_DrawMode mode, const DGL_Texture* renderTexture)
```

### Parameters

- mesh (const [DGL_Mesh](Types#dgl_mesh)*) - The mesh to use for drawing.
- mode ([DGL_DrawMode](Types#dgl_drawmode)) - The drawing mode to use.
- renderTexture (const [DGL_Texture](Types#dgl_texture)*) - The texture to draw to. It must have been created with [DGL_Graphics_CreateRenderTexture](#dgl_graphics_createrendertexture).

### Return

- This function does not return anything.

## Example

```C++
// Created once, when loading
DGL_Texture* renderTexture = DGL_Graphics_CreateRenderTexture(256, 256);

DGL_Graphics_StartDrawing();

// Draw a texture in the center of the render texture
DGL_Graphics_ClearRenderTexture(renderTexture, { 0.0f, 0.0f, 0.0f, 0.0f });
DGL_Graphics_SetTexture(texture);
DGL_Graphics_SetCB_TransformData({ 0.0f, 0.0f }, { 100.0f, 100.0f }, 0.0f);
DGL_Graphics_DrawMeshToTexture(square, DGL_DM_TRIANGLELIST, renderTexture);

// Draw the render texture to the window
DGL_Graphics_SetTexture(renderTexture);
DGL_Graphics_SetCB_TransformData({ 0.0f, 0.0f }, { 256.0f, 256.0f }, 0.0f);
DGL_Graphics_DrawMesh(square, DGL_DM_TRIANGLELIST);

DGL_Graphics_FinishDrawing();
```

## Related

- [DGL_Graphics_CreateRenderTexture](#dgl_graphics_createrendertexture)
- [DGL_Graphics_ClearRenderTexture](#dgl_graphics_clearrendertexture)
- [DGL_Graphics_DrawMesh](#dgl_graphics_drawmesh)
- [DGL_DrawMode](Types#dgl_drawmode)

----------------------------

# DGL_Graphics_FinishDrawing

Ends the current graphics session and sends the data to be displayed. This must be called each frame when drawing is finished.

## Function

```C++
void DGL_Graphics_FinishDrawing(void)
```

### Parameters

- This function has no parameters.

### Return

- This function does not return anything.

## Example

```C++
DGL_Graphics_StartDrawing();

// Draw all sprites

DGL_Graphics_FinishDrawing();
```

## Related

- [DGL_Graphics_StartDrawing](#dgl_graphics_startdrawing)

--------------------------

# DGL_Graphics_StartDrawing

Starts a new set of graphics rendering data. This must be called each frame before any drawing is done.

## Function

```C++
void DGL_Graphics_StartDrawing(void)
```

### Parameters

- This function has no parameters.

### Return

- This function does not return anything.

## Example

```C++
DGL_Graphics_StartDrawing();

// Draw all sprites

DGL_Graphics_FinishDrawing();
```

## Related

- [DGL_Graphics_FinishDrawing](#dgl_graphics_finishdrawing)

-----------------------------

# Constant Buffer

These functions set the data that is sent to the shaders. Each setting is used for everything drawn after it is set, until it is changed again.

---------------------------------

# DGL_Graphics_SetCB_Alpha

Sets the transparency value which will be multiplied with the alpha value of the mesh and texture. The default is 1.0. For this to make a mesh transparent, the [blend mode](#dgl_graphics_setblendmode) must be set to `DGL_BM_BLEND`.

## Function

```C++
void DGL_Graphics_SetCB_Alpha(float alpha)
```

### Parameters

- alpha (float) - The transparency value to use.

### Return

- This function does not return anything.

## Example

```C++
DGL_Graphics_SetCB_Alpha(0.5f);
```

## Related

- [DGL_Graphics_SetBlendMode](#dgl_graphics_setblendmode)

------------------------------

# DGL_Graphics_SetCB_ShaderFloat

Sets the float data which is available for custom shaders. The default shaders don't use this value. The default is 0.

## Function

```C++
void DGL_Graphics_SetCB_ShaderFloat(float data)
```

### Parameters

- data (float) - The value to send to the shaders. It is called `shaderFloat` in the constant buffer.

### Return

- This function does not return anything.

## Example

```C++
DGL_Graphics_SetCB_ShaderFloat(0.25f);
```

## Related

- [DGL_Graphics_SetCB_ShaderVec4](#dgl_graphics_setcb_shadervec4)
- [DGL_Graphics_LoadPixelShader](#dgl_graphics_loadpixelshader)
- [DGL_Graphics_LoadVertexShader](#dgl_graphics_loadvertexshader)

------------------------------

# DGL_Graphics_SetCB_ShaderVec4

Sets the vector of four floats which is available for custom shaders. The default shaders don't use these values. The defaults are all 0.

## Function

```C++
void DGL_Graphics_SetCB_ShaderVec4(const DGL_Color& vector)
```

### Parameters

- vector (const [DGL_Color](Types#dgl_color)&) - A [DGL_Color](Types#dgl_color) containing the four values to send to the shaders. They don't need to be a color. This is called `shaderVec4` in the constant buffer.

### Return

- This function does not return anything.

## Example

```C++
DGL_Graphics_SetCB_ShaderVec4({ 1.0f, 0.5f, 0.0f, 20.0f });
```

## Related

- [DGL_Graphics_SetCB_ShaderFloat](#dgl_graphics_setcb_shaderfloat)
- [DGL_Graphics_LoadPixelShader](#dgl_graphics_loadpixelshader)
- [DGL_Graphics_LoadVertexShader](#dgl_graphics_loadvertexshader)

------------------------------

# DGL_Graphics_SetCB_TextureOffset

Sets the texture offset to use when drawing meshes with textures. This is added to the texture coordinates of each vertex, so 1.0 is the width or height of the whole texture. The default is (0, 0).

## Function

```C++
void DGL_Graphics_SetCB_TextureOffset(const DGL_Vec2& textureOffset)
```

### Parameters

- textureOffset (const [DGL_Vec2](Types#dgl_vec2)&) - A [DGL_Vec2](Types#dgl_vec2) containing the texture offset coordinates to use.

### Return

- This function does not return anything.

## Example

```C++
DGL_Vec2 texOffset = { 0, 0 };
DGL_Graphics_SetCB_TextureOffset(texOffset);
```

## Related

- [DGL_Vec2](Types#dgl_vec2)

---------------------------

# DGL_Graphics_SetCB_TintColor

Sets the tint color to be applied when drawing meshes. This color (including its alpha) will be multiplied with the vertex color and texture color. The default is white, which doesn't change the color.

## Function

```C++
void DGL_Graphics_SetCB_TintColor(const DGL_Color& color)
```

### Parameters

- color (const [DGL_Color](Types#dgl_color)&) - A [DGL_Color](Types#dgl_color) containing the color to set the tint to.

### Return

- This function does not return anything.

## Example

```C++
DGL_Color color = { 0.5f, 0.0f, 0.0f, 0.75f };
DGL_Graphics_SetCB_TintColor(color);
```

## Related

- [DGL_Color](Types#dgl_color)

----------------------------------

# DGL_Graphics_SetCB_TransformData

Sets the position, scale, and rotation (in radians) which will be used for drawing meshes. The default is position 0, scale 1, and rotation 0. Positive rotation values turn the mesh counterclockwise.

This replaces a matrix set with [DGL_Graphics_SetCB_TransformMatrix](#dgl_graphics_setcb_transformmatrix).

## Function

```C++
void DGL_Graphics_SetCB_TransformData(const DGL_Vec2& position, const DGL_Vec2& scale, float rotationRadians)
```

### Parameters

- position (const [DGL_Vec2](Types#dgl_vec2)&) - A [DGL_Vec2](Types#dgl_vec2) containing the world position.
- scale (const [DGL_Vec2](Types#dgl_vec2)&) - A [DGL_Vec2](Types#dgl_vec2) containing the scale in the X and Y directions.
- rotationRadians (float) - The rotation, in radians.

### Return

- This function does not return anything.

## Example

```C++
DGL_Vec2 position = { 0.0f, 0.0f };
DGL_Vec2 scale = { 100.0f, 130.0f };
float rotationDegrees = 15.0f;
DGL_Graphics_SetCB_TransformData(position, scale, rotationDegrees * 3.14159265f / 180.0f);
```

## Related

- [DGL_Vec2](Types#dgl_vec2)

-------------------------------

# DGL_Graphics_SetCB_TransformMatrix

Sets the transformation matrix with position, scale, and rotation to use when drawing meshes. The X and Y position must be in the last column of the matrix (`m[0][3]` and `m[1][3]`).

This replaces the values set with [DGL_Graphics_SetCB_TransformData](#dgl_graphics_setcb_transformdata).

## Function

```C++
void DGL_Graphics_SetCB_TransformMatrix(const DGL_Mat4& transformationMatrix)
```

### Parameters

- transformationMatrix (const [DGL_Mat4](Types#dgl_mat4)&) - A [DGL_Mat4](Types#dgl_mat4) containing the transformation matrix to use.

### Return

- This function does not return anything.

## Example

```C++
// Scale by 50 and move to (100, 200)
DGL_Mat4 matrix = {
    50.0f, 0.0f,  0.0f, 100.0f,
    0.0f,  50.0f, 0.0f, 200.0f,
    0.0f,  0.0f,  1.0f, 0.0f,
    0.0f,  0.0f,  0.0f, 1.0f
};
DGL_Graphics_SetCB_TransformMatrix(matrix);
```

## Related

- [DGL_Mat4](Types#dgl_mat4)

-------------------------------

# DGL_Graphics_SetConstantBuffer

Sets all of the constant buffer data directly. It is your responsibility to make sure all information is filled out correctly, including the world matrix, which is normally set by the camera.

Calling any of the other SetCB functions will overwrite the matching part of this data. The world matrix will be overwritten when the camera or the window size changes.

## Function

```C++
void DGL_Graphics_SetConstantBuffer(const DGL_ConstantBuffer& data)
```

### Parameters

- data (const [DGL_ConstantBuffer](Types#dgl_constantbuffer)&) - A [DGL_ConstantBuffer](Types#dgl_constantbuffer) containing the data to send to the shaders.

### Return

- This function does not return anything.

## Example

```C++
// Fill the left half of the window with a 1x1 mesh. The default world matrix makes 
// the window go from -1 to 1 in both directions.
DGL_ConstantBuffer data;
data.transformMatrix = {
    1.0f, 0.0f, 0.0f, -0.5f,
    0.0f, 2.0f, 0.0f, 0.0f,
    0.0f, 0.0f, 1.0f, 0.0f,
    0.0f, 0.0f, 0.0f, 1.0f
};
DGL_Graphics_SetConstantBuffer(data);
DGL_Graphics_DrawMesh(square, DGL_DM_TRIANGLELIST);

// Setting any camera value goes back to the normal world matrix
DGL_Camera_SetPosition(DGL_Camera_GetPosition());
```

## Related

- [DGL_ConstantBuffer](Types#dgl_constantbuffer)
