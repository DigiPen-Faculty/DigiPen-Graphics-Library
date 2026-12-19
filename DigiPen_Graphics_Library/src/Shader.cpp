//-------------------------------------------------------------------------------------------------
// file:    Shader.cpp
// author:  Kenny Mecham, Andy Ellinger
// brief:   Shader functionality
//
// Copyright © 2026 DigiPen, All rights reserved.
//-------------------------------------------------------------------------------------------------

#include "Shader.h"

#if defined(_MSC_VER)
#pragma warning(push, 0)
#endif
#include <glslang/Public/ResourceLimits.h>
#include <glslang/Public/ShaderLang.h>
#include <glslang/SPIRV/GlslangToSpv.h>
#if defined(_MSC_VER)
#pragma warning(pop)
#endif

#include <cctype>
#include <cstdio>
#include <cstring>
#include <filesystem>
#include <fstream>
#include <system_error>

#include "Error.h"
#include "GraphicsSystem.h"

namespace DGL
{

namespace
{

// The first value in every SPIR-V file
constexpr uint32_t cSpirvMagicNumber = 0x07230203;

//*************************************************************************************************
// Reads a whole file. The name is UTF-8 on every platform. Returns false if it couldn't be read.
bool ReadFile(const string& filename, string& contents)
{
    std::filesystem::path path;
    try
    {
        path = std::filesystem::path(std::u8string(filename.begin(), filename.end()));
    }
    catch (const std::system_error&)
    {
        // The name isn't valid UTF-8, so let the system decide what it means
        path = filename;
    }

    std::ifstream file(path, std::ios::binary | std::ios::ate);
    if (!file)
        return false;

    // Opening a folder can succeed on some platforms, but it has no valid size
    std::streamoff size = file.tellg();
    if (size < 0)
        return false;

    contents.resize((size_t)size);
    file.seekg(0);
    file.read(contents.data(), size);
    return file.good();
}

//*************************************************************************************************
// Reads a file of GLSL code
bool ReadGlslFile(const string& filename, string& code)
{
    if (!ReadFile(filename, code))
        return false;

    // Some text editors add a UTF-8 byte order mark, which isn't part of the code
    if (code.starts_with("\xEF\xBB\xBF"))
        code.erase(0, 3);
    return true;
}

//*************************************************************************************************
// Returns true if the file name ends with the extension (which must be lowercase)
bool HasExtension(string_view filename, string_view extension)
{
    if (filename.size() <= extension.size())
        return false;

    string end(filename.substr(filename.size() - extension.size()));
    for (char& c : end)
        c = (char)tolower((unsigned char)c);
    return end == extension;
}

//*************************************************************************************************
// Loads a file of compiled SPIR-V code
bool LoadSpirvFile(const string& filename, vector<uint32_t>& code)
{
    string contents;
    if (!ReadFile(filename, contents))
    {
        gError->SetError("Failed to open shader file \"" + filename + "\".");
        return false;
    }

    code.resize(contents.size() / sizeof(uint32_t));
    memcpy(code.data(), contents.data(), code.size() * sizeof(uint32_t));

    if (contents.size() % sizeof(uint32_t) != 0 || code.empty() || code[0] != cSpirvMagicNumber)
    {
        gError->SetError("The shader file \"" + filename + "\" does not contain SPIR-V code.");
        return false;
    }
    return true;
}

//-------------------------------------------------------------------------------------- ShaderIncluder

// Finds the files a shader uses with #include, relative to the folder of the file that includes them
class ShaderIncluder : public glslang::TShader::Includer
{
public:
    IncludeResult* includeLocal(const char* headerName, const char* includerName, size_t depth) override
    {
        // Stop files that include each other
        if (depth > cMaxDepth)
            return nullptr;

        string path(includerName);
        size_t slash = path.find_last_of("/\\");
        path = (slash == string::npos ? string() : path.substr(0, slash + 1)) + headerName;

        auto code = std::make_unique<string>();
        if (!ReadGlslFile(path, *code))
            return nullptr;

        // The result keeps a pointer to the code, which is deleted in releaseInclude
        string* text = code.release();
        return new IncludeResult(path, text->data(), text->size(), text);
    }

    // Treat #include <file> the same as #include "file"
    IncludeResult* includeSystem(const char* headerName, const char* includerName, size_t depth) override
    {
        return includeLocal(headerName, includerName, depth);
    }

    void releaseInclude(IncludeResult* result) override
    {
        if (result)
            delete (string*)result->userData;
        delete result;
    }

private:
    static constexpr size_t cMaxDepth{ 32 };
};

} // namespace

//---------------------------------------------------------------------------------- ShaderCompiler

// Compiles GLSL to SPIR-V using the glslang library, which is part of the DGL library
class ShaderCompiler
{
public:
    ShaderCompiler() { glslang::InitializeProcess(); }
    ~ShaderCompiler() { glslang::FinalizeProcess(); }
    ShaderCompiler(const ShaderCompiler&) = delete;
    ShaderCompiler& operator=(const ShaderCompiler&) = delete;

    // Compiles a GLSL file to SPIR-V. Returns false if there was an error (and sets the error message).
    bool Compile(const string& filename, ShaderStage stage, vector<uint32_t>& code);
};

//*************************************************************************************************
bool ShaderCompiler::Compile(const string& filename, ShaderStage stage, vector<uint32_t>& code)
{
    string source;
    if (!ReadGlslFile(filename, source))
    {
        gError->SetError("Failed to open shader file \"" + filename + "\".");
        return false;
    }

    EShLanguage language = stage == ShaderStage::Vertex ? EShLangVertex : EShLangFragment;
    // The GLSL version to use if the file doesn't have a #version line
    constexpr int cDefaultVersion = 450;
    constexpr EShMessages cMessages = (EShMessages)(EShMsgSpvRules | EShMsgVulkanRules);

    glslang::TShader shader(language);
    const char* text = source.data();
    int length = (int)source.size();
    const char* name = filename.c_str();
    shader.setStringsWithLengthsAndNames(&text, &length, &name, 1);
    // Allow #include without the shader needing to turn it on
    shader.setPreamble("#extension GL_GOOGLE_include_directive : enable\n");
    shader.setEnvInput(glslang::EShSourceGlsl, language, glslang::EShClientVulkan, 100);
    shader.setEnvClient(glslang::EShClientVulkan, glslang::EShTargetVulkan_1_3);
    shader.setEnvTarget(glslang::EShTargetSpv, glslang::EShTargetSpv_1_6);

    ShaderIncluder includer;
    if (!shader.parse(GetDefaultResources(), cDefaultVersion, false, cMessages, includer))
    {
        gError->SetError("Failed to compile shader file \"" + filename + "\".\n" + shader.getInfoLog());
        return false;
    }

    glslang::TProgram program;
    program.addShader(&shader);
    if (!program.link(cMessages))
    {
        gError->SetError("Failed to compile shader file \"" + filename + "\".\n" + program.getInfoLog());
        return false;
    }

    // Compiling can succeed but still have warnings
    if (shader.getInfoLog()[0] != '\0')
        fprintf(stderr, "Warnings from compiling shader file \"%s\":\n%s\n", filename.c_str(), shader.getInfoLog());

    glslang::SpvOptions options;
    options.disableOptimizer = true; // The graphics driver optimizes shaders
    code.clear();
    glslang::GlslangToSpv(*program.getIntermediate(language), code, &options);
    if (code.empty())
    {
        gError->SetError("Failed to compile shader file \"" + filename + "\".");
        return false;
    }

    return true;
}

} // namespace DGL

using namespace DGL;

//*************************************************************************************************
ShaderBase::~ShaderBase()
{
    // The renderer destroys the module (and any pipelines using it) once the GPU is no longer using them
    if (module)
        gGraphics->Renderer.DestroyShaderModule(module);
}

namespace DGL
{

//----------------------------------------------------------------------------------- ShaderManager

// These are here because ShaderCompiler is only defined in this file
ShaderManager::ShaderManager() = default;
ShaderManager::~ShaderManager() = default;

//*************************************************************************************************
bool ShaderManager::Initialize(const DGL_SysInitInfo& sysInitInfo)
{
    // Use the normal values for anything that was set to NULL
    const DGL_SysInitInfo defaults;
    string path = sysInitInfo.defaultShaderPath ? sysInitInfo.defaultShaderPath : defaults.defaultShaderPath;
    const char* vertexName = sysInitInfo.defaultVertexShader ? sysInitInfo.defaultVertexShader :
        defaults.defaultVertexShader;
    const char* pixelName = sysInitInfo.defaultPixelShader ? sysInitInfo.defaultPixelShader :
        defaults.defaultPixelShader;

    // Add the slash between the folder and the file name if there isn't one
    if (!path.empty() && path.back() != '/' && path.back() != '\\')
        path += '/';

    mVertexShader = LoadVertexShader(path + vertexName);
    mPixelShader = LoadPixelShader(path + pixelName);

    return mVertexShader && mPixelShader;
}

//*************************************************************************************************
void ShaderManager::ShutDown()
{
    mVertexShader.reset();
    mPixelShader.reset();
    mPixelCustomShader = nullptr;
    mVertexCustomShader = nullptr;
    mCurrentPixelShaderMode = DGL_PSM_DEFAULT;
    mCurrentVertexShaderMode = DGL_VSM_DEFAULT;
    mCompiler.reset();
}

//*************************************************************************************************
VkShaderModule ShaderManager::LoadModule(const string& filename, ShaderStage stage)
{
    vector<uint32_t> code;
    if (HasExtension(filename, ".spv"))
    {
        if (!LoadSpirvFile(filename, code))
            return VK_NULL_HANDLE;
    }
    else if (HasExtension(filename, ".hlsl"))
    {
        gError->SetError("Can't load shader file \"" + filename + "\". DGL uses GLSL shaders, not HLSL. "
            "Rewrite the shader in GLSL, or compile it to a SPIR-V (.spv) file.");
        return VK_NULL_HANDLE;
    }
    else
    {
        if (!mCompiler)
            mCompiler = std::make_unique<ShaderCompiler>();
        if (!mCompiler->Compile(filename, stage, code))
            return VK_NULL_HANDLE;
    }

    return gGraphics->Renderer.CreateShaderModule(code);
}

//*************************************************************************************************
std::unique_ptr<DGL_PixelShader> ShaderManager::LoadPixelShader(std::string_view filename)
{
    auto shader = std::make_unique<DGL_PixelShader>(filename);
    shader->module = LoadModule(shader->filename, ShaderStage::Pixel);
    if (!shader->module)
        return nullptr;

    return shader;
}

//*************************************************************************************************
std::unique_ptr<DGL_VertexShader> ShaderManager::LoadVertexShader(std::string_view filename)
{
    auto shader = std::make_unique<DGL_VertexShader>(filename);
    shader->module = LoadModule(shader->filename, ShaderStage::Vertex);
    if (!shader->module)
        return nullptr;

    return shader;
}

//*************************************************************************************************
void ShaderManager::SetCustomPixelShader(const DGL_PixelShader* shader)
{
    mPixelCustomShader = shader;
}

//*************************************************************************************************
void ShaderManager::SetCustomVertexShader(const DGL_VertexShader* shader)
{
    mVertexCustomShader = shader;
}

//*************************************************************************************************
void ShaderManager::StopUsing(const DGL_PixelShader* shader)
{
    if (mPixelCustomShader == shader)
        mPixelCustomShader = nullptr;
}

//*************************************************************************************************
void ShaderManager::StopUsing(const DGL_VertexShader* shader)
{
    if (mVertexCustomShader == shader)
        mVertexCustomShader = nullptr;
}

//*************************************************************************************************
const DGL_PixelShader* ShaderManager::GetCurrentPixelShader() const
{
    return mCurrentPixelShaderMode == DGL_PSM_CUSTOM ? mPixelCustomShader : mPixelShader.get();
}

//*************************************************************************************************
const DGL_VertexShader* ShaderManager::GetCurrentVertexShader() const
{
    return mCurrentVertexShaderMode == DGL_VSM_CUSTOM ? mVertexCustomShader : mVertexShader.get();
}

} // namespace DGL
