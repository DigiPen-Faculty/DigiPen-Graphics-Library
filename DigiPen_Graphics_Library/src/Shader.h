//-------------------------------------------------------------------------------------------------
// file:    Shader.h
// author:  Kenny Mecham, Andy Ellinger
// brief:   Header for additional shader functionality
//
// Copyright © 2026 DigiPen, All rights reserved.
//-------------------------------------------------------------------------------------------------

#pragma once

#include "DGL.h"
#include "InternalTypes.h"
#include "CommonIncludes.h"
#include <cstdint>

namespace DGL
{

// Compiles GLSL to SPIR-V with glslang (defined in Shader.cpp, since it uses the glslang headers)
class ShaderCompiler;

// The types of shaders that can be loaded
enum class ShaderStage
{
    Vertex,
    Pixel,
};

//----------------------------------------------------------------------------------- ShaderManager

// Loads GLSL shader files, compiling them to SPIR-V with glslang.
// Files ending in ".spv" are loaded as already-compiled SPIR-V.
class ShaderManager
{
public:
    ShaderManager();
    ~ShaderManager();

    // Loads the default shaders. Returns false if there was an error.
    bool Initialize(const DGL_SysInitInfo& sysInitInfo);

    // Releases the default shaders and the compiler
    void ShutDown();

    // Loads a shader from the file. Returns null if there was an error (and sets the error message).
    unique_ptr<DGL_PixelShader> LoadPixelShader(string_view filename);
    unique_ptr<DGL_VertexShader> LoadVertexShader(string_view filename);

    // Sets the shaders to use with the custom shader modes
    void SetCustomPixelShader(const DGL_PixelShader* shader);
    void SetCustomVertexShader(const DGL_VertexShader* shader);

    // Stops using the shader as the custom shader (if it is), since it is about to be deleted
    void StopUsing(const DGL_PixelShader* shader);
    void StopUsing(const DGL_VertexShader* shader);

    // Returns the shaders to use with the current shader modes (null if there is no custom shader set)
    const DGL_PixelShader* GetCurrentPixelShader() const;
    const DGL_VertexShader* GetCurrentVertexShader() const;

    // The current shader modes (checked when they are set)
    DGL_PixelShaderMode mCurrentPixelShaderMode{ DGL_PSM_DEFAULT };
    DGL_VertexShaderMode mCurrentVertexShaderMode{ DGL_VSM_DEFAULT };

private:
    // Loads a shader file and creates the Vulkan shader module for it. Returns null if there was an
    // error (and sets the error message).
    VkShaderModule LoadModule(const string& filename, ShaderStage stage);

    // The default shaders
    unique_ptr<DGL_PixelShader> mPixelShader;
    unique_ptr<DGL_VertexShader> mVertexShader;
    // The current custom shaders that a user gives us
    const DGL_PixelShader* mPixelCustomShader{ nullptr };
    const DGL_VertexShader* mVertexCustomShader{ nullptr };
    // Created the first time a GLSL file is compiled, since programs that only use .spv files
    // don't need it
    unique_ptr<ShaderCompiler> mCompiler;
};

}
