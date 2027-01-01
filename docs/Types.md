This file contains information about the types defined by the DGL.

# Table Of Contents

- [DGL_BlendMode](#dgl_blendmode)
- [DGL_Color](#dgl_color)
- [DGL_ConstantBuffer](#dgl_constantbuffer)
- [DGL_DrawMode](#dgl_drawmode)
- [DGL_GamepadAxis](#dgl_gamepadaxis)
- [DGL_GamepadButton](#dgl_gamepadbutton)
- [DGL_KeyCode](#dgl_keycode)
- [DGL_Mat4](#dgl_mat4)
- [DGL_Mesh](#dgl_mesh)
- [DGL_PixelShader](#dgl_pixelshader)
- [DGL_PixelShaderMode](#dgl_pixelshadermode)
- [DGL_SysInitInfo](#dgl_sysinitinfo)
- [DGL_Texture](#dgl_texture)
- [DGL_TextureAddressMode](#dgl_textureaddressmode)
- [DGL_TextureSampleMode](#dgl_texturesamplemode)
- [DGL_Vec2](#dgl_vec2)
- [DGL_VertexShader](#dgl_vertexshader)
- [DGL_VertexShaderMode](#dgl_vertexshadermode)

--------------------------

# DGL_BlendMode

These values are used to specify the type of blending used when drawing overlapping meshes.

## Enum Values

- DGL_BM_NONE - No blending.
- DGL_BM_BLEND - Color values will be blended using alpha values (normal transparency).
- DGL_BM_ADD - Color values will be added together, using the alpha value as the strength.
- DGL_BM_MULTIPLY - Color values will be multiplied together. This is meant for opaque colors: lower alpha values make the result brighter instead of fading it out.

## Related

- [DGL_Graphics_SetBlendMode](Graphics#dgl_graphics_setblendmode)

--------------------------

# DGL_Color

This struct is used to pass RGBA color data to functions. Color values should be between 0.0 and 1.0. All values are 0 by default, including alpha, so remember to set alpha to 1.0 for an opaque color.

## Struct Members

- r (float) - The value to use for the red channel.
- g (float) - The value to use for the green channel.
- b (float) - The value to use for the blue channel.
- a (float) - The value to use for the alpha channel (transparency). 0.0 is completely transparent and 1.0 is opaque.

## Related

- [DGL_Graphics_SetBackgroundColor](Graphics#dgl_graphics_setbackgroundcolor)
- [DGL_Graphics_SetCB_TintColor](Graphics#dgl_graphics_setcb_tintcolor)
- [DGL_Graphics_AddVertex](Graphics#dgl_graphics_addvertex)
- [DGL_Graphics_ClearRenderTexture](Graphics#dgl_graphics_clearrendertexture)

--------------------------

# DGL_ConstantBuffer

This struct defines the data that is sent to the shaders for every mesh that is drawn. You usually don't need to use it directly, because the `DGL_Graphics_SetCB` functions set each part of the data for you.

The struct must match the data in the vertex shader, so don't modify it unless you are sure you know what you're doing.

## Struct Members

- worldMatrix ([DGL_Mat4](#dgl_mat4)) - The world view matrix, taking into account the window size and the camera position, rotation, and zoom. The default is the identity matrix, which makes the window go from -1 to 1 in both directions.
- transformMatrix ([DGL_Mat4](#dgl_mat4)) - The transformation matrix, with the position, rotation, and scale of the object being drawn. The default is all zeros, so nothing will be visible until this is set.
- tintColor ([DGL_Color](#dgl_color)) - The color that will be multiplied with the object's vertex and texture color. The default is white.
- texOffset ([DGL_Vec2](#dgl_vec2)) - The texture offset coordinates to use when getting texture data for the object.
- alpha (float) - The alpha value to multiply with the alpha of the color. The default is 1.0.
- shaderFloat (float) - Extra data which can be used by custom shaders.
- shaderVec4 ([DGL_Color](#dgl_color)) - Extra data which can be used by custom shaders.

## Related

- [DGL_Graphics_SetConstantBuffer](Graphics#dgl_graphics_setconstantbuffer)
- [DGL_Graphics_LoadVertexShader](Graphics#dgl_graphics_loadvertexshader)

--------------------------

# DGL_DrawMode

These values are used to specify the draw mode to use when interpreting a mesh's vertices.

## Enum Values

- DGL_DM_TRIANGLELIST - Vertex data is a list of triangles (three vertices per triangle).
- DGL_DM_TRIANGLESTRIP - Vertex data is a triangle strip (three vertices for first triangle, one vertex for each additional triangle).
- DGL_DM_LINELIST - Vertex data is a list of line segments (two vertices per line).
- DGL_DM_LINESTRIP - Vertex data is a series of contiguous lines (starting vertex plus one vertex per line segment).

## Related

- [DGL_Graphics_DrawMesh](Graphics#dgl_graphics_drawmesh)
- [DGL_Graphics_DrawMeshToTexture](Graphics#dgl_graphics_drawmeshtotexture)

--------------------------

# DGL_GamepadAxis

These values are used with [DGL_Input_GetGamepadAxis](Input#dgl_input_getgamepadaxis) to specify which stick direction or trigger to check.

## Enum Values

- DGL_GAMEPAD_LEFT_STICK_X - The left stick, from -1.0 (left) to 1.0 (right).
- DGL_GAMEPAD_LEFT_STICK_Y - The left stick, from -1.0 (down) to 1.0 (up).
- DGL_GAMEPAD_RIGHT_STICK_X - The right stick, from -1.0 (left) to 1.0 (right).
- DGL_GAMEPAD_RIGHT_STICK_Y - The right stick, from -1.0 (down) to 1.0 (up).
- DGL_GAMEPAD_LEFT_TRIGGER - The left trigger, from 0.0 (not pressed) to 1.0 (fully pressed).
- DGL_GAMEPAD_RIGHT_TRIGGER - The right trigger, from 0.0 (not pressed) to 1.0 (fully pressed).

## Related

- [DGL_Input_GetGamepadAxis](Input#dgl_input_getgamepadaxis)

--------------------------

# DGL_GamepadButton

These values are used with the DGL_Input gamepad functions to specify which button to check. The names match an Xbox controller. Other controllers use the buttons in the same positions.

## Enum Values

- DGL_GAMEPAD_A
- DGL_GAMEPAD_B
- DGL_GAMEPAD_X
- DGL_GAMEPAD_Y
- DGL_GAMEPAD_LEFT_BUMPER
- DGL_GAMEPAD_RIGHT_BUMPER
- DGL_GAMEPAD_BACK
- DGL_GAMEPAD_START
- DGL_GAMEPAD_GUIDE
- DGL_GAMEPAD_LEFT_STICK - Pressing down on the left stick.
- DGL_GAMEPAD_RIGHT_STICK - Pressing down on the right stick.
- DGL_GAMEPAD_DPAD_UP
- DGL_GAMEPAD_DPAD_RIGHT
- DGL_GAMEPAD_DPAD_DOWN
- DGL_GAMEPAD_DPAD_LEFT

## Related

- [DGL_Input_GamepadButtonDown](Input#dgl_input_gamepadbuttondown)
- [DGL_Input_GamepadButtonReleased](Input#dgl_input_gamepadbuttonreleased)
- [DGL_Input_GamepadButtonTriggered](Input#dgl_input_gamepadbuttontriggered)

--------------------------

# DGL_KeyCode

These values are used with the DGL_Input key functions to specify which key or mouse button to check. Letter and number keys can also be specified with their uppercase character, such as `'A'` or `'1'`.

Letters, numbers, and punctuation are named after the keys on a US keyboard, and refer to the position of the key. On other keyboard layouts the key in that position can have a different label. For example, `DGL_KEY_Q` is the key labeled A on a French (AZERTY) keyboard. This keeps controls like WASD in the same place on every keyboard.

## Enum Values

Mouse buttons
- DGL_MOUSE_LEFT
- DGL_MOUSE_RIGHT
- DGL_MOUSE_MIDDLE
- DGL_MOUSE_BUTTON_4
- DGL_MOUSE_BUTTON_5

Letters and numbers
- DGL_KEY_A to DGL_KEY_Z
- DGL_KEY_0 to DGL_KEY_9 - The number keys above the letters.

Arrow keys
- DGL_KEY_LEFT
- DGL_KEY_UP
- DGL_KEY_RIGHT
- DGL_KEY_DOWN

Modifier keys
- DGL_KEY_SHIFT - Either shift key.
- DGL_KEY_LEFT_SHIFT
- DGL_KEY_RIGHT_SHIFT
- DGL_KEY_CONTROL - Either control key.
- DGL_KEY_LEFT_CONTROL
- DGL_KEY_RIGHT_CONTROL
- DGL_KEY_ALT - Either alt key (Option on a Mac).
- DGL_KEY_LEFT_ALT - The left alt key (Option on a Mac).
- DGL_KEY_RIGHT_ALT - The right alt key (Option on a Mac).
- DGL_KEY_LEFT_SUPER - The left Windows key (Command on a Mac).
- DGL_KEY_RIGHT_SUPER - The right Windows key (Command on a Mac).

Other keys
- DGL_KEY_SPACE
- DGL_KEY_ENTER - Either enter key, including the one on the number pad.
- DGL_KEY_ESCAPE
- DGL_KEY_BACKSPACE
- DGL_KEY_TAB
- DGL_KEY_INSERT
- DGL_KEY_DELETE
- DGL_KEY_HOME
- DGL_KEY_END
- DGL_KEY_PAGE_UP
- DGL_KEY_PAGE_DOWN
- DGL_KEY_PAUSE
- DGL_KEY_PRINT_SCREEN
- DGL_KEY_MENU
- DGL_KEY_CAPS_LOCK
- DGL_KEY_NUM_LOCK
- DGL_KEY_SCROLL_LOCK
- DGL_KEY_F1 to DGL_KEY_F24

Punctuation
- DGL_KEY_SEMICOLON
- DGL_KEY_EQUAL
- DGL_KEY_COMMA
- DGL_KEY_MINUS
- DGL_KEY_PERIOD
- DGL_KEY_SLASH - The / key.
- DGL_KEY_GRAVE_ACCENT - The ` key.
- DGL_KEY_LEFT_BRACKET
- DGL_KEY_BACKSLASH - The \\ key.
- DGL_KEY_RIGHT_BRACKET
- DGL_KEY_APOSTROPHE - The ' key.

Number pad
- DGL_KEY_NUMPAD_0 to DGL_KEY_NUMPAD_9
- DGL_KEY_NUMPAD_MULTIPLY
- DGL_KEY_NUMPAD_ADD
- DGL_KEY_NUMPAD_SUBTRACT
- DGL_KEY_NUMPAD_DECIMAL
- DGL_KEY_NUMPAD_DIVIDE

## Related

- [DGL_Input_KeyDown](Input#dgl_input_keydown)
- [DGL_Input_KeyReleased](Input#dgl_input_keyreleased)
- [DGL_Input_KeyTriggered](Input#dgl_input_keytriggered)
- [DGL_Input_LastKeyTriggered](Input#dgl_input_lastkeytriggered)

--------------------------

# DGL_Mat4

A 4x4 matrix used to pass data to functions. The first index is the row and the second is the column. For a transformation matrix, the X and Y position are in the last column (`m[0][3]` and `m[1][3]`).

## Struct Members

- m[4][4] (float)

## Related

- [DGL_Graphics_SetCB_TransformMatrix](Graphics#dgl_graphics_setcb_transformmatrix)
- [DGL_ConstantBuffer](#dgl_constantbuffer)

--------------------------

# DGL_Mesh

This is the type used for mesh data. You will only be working with pointers to this type.

## Related

- [DGL_Graphics_EndMesh](Graphics#dgl_graphics_endmesh)
- [DGL_Graphics_FreeMesh](Graphics#dgl_graphics_freemesh)
- [DGL_Graphics_DrawMesh](Graphics#dgl_graphics_drawmesh)

--------------------------

# DGL_PixelShader

This is the type used for custom pixel shaders. You will only be working with pointers to this type.

## Related

- [DGL_Graphics_LoadPixelShader](Graphics#dgl_graphics_loadpixelshader)
- [DGL_Graphics_FreePixelShader](Graphics#dgl_graphics_freepixelshader)
- [DGL_Graphics_SetCustomPixelShader](Graphics#dgl_graphics_setcustompixelshader)

--------------------------

# DGL_PixelShaderMode

These values are used to specify which pixel shader to use when drawing.

## Enum Values

- DGL_PSM_DEFAULT - Draw using the default pixel shader, which combines the texture with the color of the mesh. Pixels with a final alpha value below 0.01 are not drawn, even if the blend mode is `DGL_BM_NONE`.
- DGL_PSM_CUSTOM - Draw using the last custom pixel shader that was set with [DGL_Graphics_SetCustomPixelShader](Graphics#dgl_graphics_setcustompixelshader).

## Related

- [DGL_Graphics_SetShaderMode](Graphics#dgl_graphics_setshadermode)

--------------------------

# DGL_SysInitInfo

The initialization data DGL needs to create the window. It is passed as a parameter to the [DGL_System_Init](System#dgl_system_init) function. Every variable has a default value, so you only need to set the ones you want to change. You can see the default values in the DGL.h header file.

File paths are relative to the working directory. This is the project folder when running from Visual Studio, and usually the folder that contains the executable when running it directly.

## Struct Members

- windowSize ([DGL_Vec2](#dgl_vec2)) 
    - The width (X) and height (Y) of the window. This is the size of the drawable area, not including the title bar and borders. The window will have more pixels than this if the display scale is above 100% (see [DGL_Window_GetSize](Window#dgl_window_getsize)). When `fullscreen` is true the size of the monitor is used instead, and this is the size the window will have if it is changed to a normal window. 
    - The default is 1024 by 768. 
    - This setting can be changed later with [DGL_Window_SetSize](Window#dgl_window_setsize) or [DGL_Window_SetSizeAndPosition](Window#dgl_window_setsizeandposition).
- maxFrameRate (unsigned int) 
    - The maximum number of frames per second that the framerate controller should allow. When `vsync` is true, the framerate also can't be higher than the monitor's refresh rate.
    - The default is 0, which means there is no maximum. 
- windowTitle (const char*) 
    - The text to be shown in the title bar of the window. 
    - The default is `"DGL"`.
- createConsole (bool) 
    - Use true to create a console window along with the game window. The console will display output from `stdout` and `stderr`, including `printf` output. This only has an effect on Windows. 
    - The default is false.
- fullscreen (bool) 
    - Use true to create a fullscreen window on the primary monitor, or false for a normal window. 
    - The default is false. 
    - This setting can be changed later with [DGL_Window_SetFullscreen](Window#dgl_window_setfullscreen).
- resizable (bool) 
    - Use true to allow the user to resize the window, or false to keep it at a fixed size. 
    - The default is true. 
    - This setting can be changed later with [DGL_Window_SetResizable](Window#dgl_window_setresizable).
- decorated (bool) 
    - Use true to show the title bar and borders, or false for a borderless window. 
    - The default is true. 
    - This setting can be changed later with [DGL_Window_SetDecorated](Window#dgl_window_setdecorated).
- windowIconFile (const char*) 
    - The path to an image file (such as a .png) to use for the window title bar icon. Window icons are not supported on macOS or on Linux systems that use Wayland.
    - The default is NULL, which uses the default icon. 
- defaultPixelShader (const char*) 
    - The name of the default pixel shader file. It must be in the folder specified in `defaultShaderPath`. 
    - The default is `"PixelShader.frag"`.
- defaultVertexShader (const char*) 
    - The name of the default vertex shader file. It must be in the folder specified in `defaultShaderPath`.
    - The default is `"VertexShader.vert"`.
- defaultShaderPath (const char*) 
    - The path to the folder that contains the default shader files. 
    - The default is `"shaders/"`.
- vsync (bool) 
    - Use true for frames to wait for the monitor to be ready (vertical sync), or false to show frames as soon as they are finished, which can cause tearing. 
    - The default is false. 
    - This setting can be changed later with [DGL_Graphics_SetVsync](Graphics#dgl_graphics_setvsync).

## Related

- [DGL_System_Init](System#dgl_system_init)

--------------------------

# DGL_Texture

This is the type used for texture data. You will only be working with pointers to this type.

## Related

- [DGL_Graphics_LoadTexture](Graphics#dgl_graphics_loadtexture)
- [DGL_Graphics_LoadTextureFromMemory](Graphics#dgl_graphics_loadtexturefrommemory)
- [DGL_Graphics_CreateRenderTexture](Graphics#dgl_graphics_createrendertexture)
- [DGL_Graphics_FreeTexture](Graphics#dgl_graphics_freetexture)
- [DGL_Graphics_SetTexture](Graphics#dgl_graphics_settexture)

--------------------------

# DGL_TextureAddressMode

These values are used to specify the behavior when a texture is sampled outside its boundaries.

## Enum Values

- DGL_AM_WRAP - Wrap to the opposite edge of the texture and continue sampling (repeats the texture).
- DGL_AM_MIRROR - Sample backwards across the texture to the opposite edge.
- DGL_AM_CLAMP - Use the pixel color at the edge of the texture.
- DGL_AM_MIRROR_ONCE - Mirror once and then clamp.

## Related

- [DGL_Graphics_SetTextureSamplerData](Graphics#dgl_graphics_settexturesamplerdata)

--------------------------

# DGL_TextureSampleMode

These values are used to specify the type of sampling to use when drawing textures.

## Enum Values

- DGL_TSM_LINEAR - Use linear interpolation between nearest pixels.
- DGL_TSM_POINT - Use exact pixel, no interpolation.

## Related

- [DGL_Graphics_SetTextureSamplerData](Graphics#dgl_graphics_settexturesamplerdata)

--------------------------

# DGL_Vec2

A 2D vector used to pass sets of floats to functions and to return data from functions.

## Struct Members

- x (float)
- y (float)

## Related

- None

--------------------------

# DGL_VertexShader

This is the type used for custom vertex shaders. You will only be working with pointers to this type.

## Related

- [DGL_Graphics_LoadVertexShader](Graphics#dgl_graphics_loadvertexshader)
- [DGL_Graphics_FreeVertexShader](Graphics#dgl_graphics_freevertexshader)
- [DGL_Graphics_SetCustomVertexShader](Graphics#dgl_graphics_setcustomvertexshader)

--------------------------

# DGL_VertexShaderMode

These values are used to specify which vertex shader to use when drawing.

## Enum Values

- DGL_VSM_DEFAULT - Draw using the default vertex shader.
- DGL_VSM_CUSTOM - Draw using the last custom vertex shader that was set with [DGL_Graphics_SetCustomVertexShader](Graphics#dgl_graphics_setcustomvertexshader).

## Related

- [DGL_Graphics_SetShaderMode](Graphics#dgl_graphics_setshadermode)
