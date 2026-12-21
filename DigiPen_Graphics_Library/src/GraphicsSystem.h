//-------------------------------------------------------------------------------------------------
// file:    GraphicsSystem.h
// author:  Andy Ellinger
// brief:   Graphics system
//
// Copyright © 2026 DigiPen, All rights reserved.
//-------------------------------------------------------------------------------------------------

#pragma once

#include "DGL.h"
#include "CommonIncludes.h"
#include "VulkanRenderer.h"
#include "Camera.h"
#include "Shader.h"
#include "Mesh.h"

namespace DGL
{

//---------------------------------------------------------------------------------- GraphicsSystem

class GraphicsSystem
{
public:
    // Sets the global pointer
    GraphicsSystem();

    // Initializes the graphics system
    bool Initialize(const DGL_SysInitInfo& sysInitInfo);

    // Shuts down the graphics system
    void ShutDown();

    // Loads a pixel shader from the provided file
    DGL_PixelShader* LoadPixelShader(const char* fileName);

    // Releases the pixel shader and deletes the struct
    void ReleasePixelShader(const DGL_PixelShader* shader);

    // Loads a vertex shader from the provided file
    DGL_VertexShader* LoadVertexShader(const char* filename);

    // Releases the vertex shader and deletes the struct
    void ReleaseVertexShader(const DGL_VertexShader* shader);

    // Loads a texture from the provided file
    DGL_Texture* LoadTexture(const char* fileName, bool generateMipmaps);

    // Loads a texture from the provided pixel data
    DGL_Texture* LoadTextureFromMemory(const unsigned char* data, int width, int height);

    // Creates a texture for rendering
    DGL_Texture* CreateRenderTexture(int width, int height);

    // Releases the texture and deletes the struct
    void ReleaseTexture(DGL_Texture* texture);

    // Returns the size of the texture, or 0 if it isn't valid
    DGL_Vec2 GetTextureSize(const DGL_Texture* texture);

    // Sets the texture to use when drawing a mesh
    void SetCurrentTexture(const DGL_Texture* texture);

    // Clears a render texture with the specified color
    void ClearRenderTexture(const DGL_Texture* renderTexture, const DGL_Color& color);

    // Starts creating a new mesh by clearing the list of vertices
    void StartMesh();

    // Creates a mesh from the existing list of vertices
    DGL_Mesh* EndMesh();

    // Creates an indexed mesh from the existing list of vertices, with the provided indices
    DGL_Mesh* EndMeshIndexed(unsigned* indices, unsigned indexCount);

    // Adds a new vertex to the list for creating a new mesh
    void AddVertex(const DGL_Vec2& position, const DGL_Color& color, const DGL_Vec2& texCoord);

    // Releases the mesh and deletes the struct
    void ReleaseMesh(DGL_Mesh* mesh);

    // Draws the mesh with the specified mode
    void DrawMesh(const DGL_Mesh* mesh, DGL_DrawMode mode);

    // Draws the mesh to the specified texture, with the specified mode
    // The texture must have been created as a render texture
    void DrawMeshToTexture(const DGL_Mesh* mesh, DGL_DrawMode mode, const DGL_Texture* renderTexture);

    // Sets the transform data to be used when drawing the next mesh
    void SetTransformData(const DGL_Vec2& position, const DGL_Vec2& scale, float rotation);

    // Sets the transform matrix directly 
    void SetTransformMatrix(const DGL_Mat4& transformationMatrix);

    // Sets all of the constant buffer data, including the transform matrix
    void SetConstantBuffer(const DGL_ConstantBuffer& data);

    VulkanRenderer Renderer;
    CameraObject Camera;
    ShaderManager mShaderManager;

private:
    void CreateTransformMatrix();

    // Return true if the pointer is to something that is loaded. A pointer to something that was freed (or
    // that was loaded before DGL_System_Exit) is not, so it must not be used.
    bool IsLoaded(const DGL_Texture* texture) const;
    bool IsLoaded(const DGL_Mesh* mesh) const;
    bool IsLoaded(const DGL_PixelShader* shader) const;
    bool IsLoaded(const DGL_VertexShader* shader) const;

    // Checks the draw call and draws the mesh (to the render texture, if it isn't null).
    // functionName is the API function, for error messages.
    void Draw(const DGL_Mesh* mesh, DGL_DrawMode mode, const DGL_Texture* renderTexture, const char* functionName);

    unordered_map<const DGL_Texture*, unique_ptr<DGL_Texture>> mTextures;
    unordered_map<const DGL_Mesh*, unique_ptr<DGL_Mesh>> mMeshes;
    unordered_map<const DGL_PixelShader*, unique_ptr<DGL_PixelShader>> mPixelShaders;
    unordered_map<const DGL_VertexShader*, unique_ptr<DGL_VertexShader>> mVertexShaders;

    // The texture to use when drawing the next mesh
    const DGL_Texture* mCurrentTexture{ nullptr };
    // Tracks whether or not the graphics system has been initialized
    bool mInitialized{ false };
    // Tracks whether we need to recreate the transform matrix
    bool mCreateMatrix{ true };

    DGL_Vec2 mDrawPosition{ 0, 0 };
    DGL_Vec2 mDrawScale{ 1, 1 };
    float mDrawRotation{ 0 };

    // Collects the vertices for the mesh being created
    MeshBuilder mMeshBuilder;
};

// Global pointer for accessing the graphics system
extern GraphicsSystem* gGraphics;

} // namepspace DGL
