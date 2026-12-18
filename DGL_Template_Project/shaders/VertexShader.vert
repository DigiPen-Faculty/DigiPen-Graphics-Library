#version 450

// The data for each vertex, which is passed from the application to the vertex shader
// The locations must match the vertex data used by DGL
layout(location = 0) in vec2 inPosition;    // The local position of the vertex, which will be transformed to clip space
layout(location = 1) in vec4 inColor;       // The color of the vertex, which will be used for tinting the texture in the pixel shader
layout(location = 2) in vec2 inTexCoord;    // The texture coordinates for sampling the texture in the pixel shader

// The data that will be passed from the vertex shader to the pixel shader
// The locations and types must match the inputs in the pixel shader, but do not need to be changed in the application code
layout(location = 0) out vec4 outColor;     // The color that will be used to modify the texture color in the pixel shader
                                            // In this shader it's a combination of the vertex color and the tint color
layout(location = 1) out vec2 outTexCoord;  // The texture coordinates for sampling the texture
layout(location = 2) out float outAlpha;    // The alpha value that will be used for alpha testing and blending

// The constant buffer that will be used to pass transformation matrices and other data from the application to the shaders
// It must match the DGL_ConstantBuffer struct defined in the application code
layout(binding = 0, std140, row_major) uniform ConstantBuffer
{
    mat4 worldViewProjection;   // This is calculated by DGL using the Camera properties
    mat4 transform;             // The transformation matrix that will be applied to the vertex positions
                                // This is from either the TransformData property or the TransformMatrix
    vec4 tintColor;             // The color set in the TintColor DGL property
    vec2 texOffset;             // This will be added to the texture coordinates, from the TextureOffset DGL property
    float alpha;                // The alpha value for fading and transparency effects, from the Alpha DGL property
    float shaderFloat;          // This is the ShaderFloat property
    vec4 shaderVec4;            // This is the ShaderVec4 property
};

// The main function of the vertex shader
void main()
{
    // Transform the local position of the vertex to clip space using the transformation matrix and the world-view-projection matrix
    gl_Position = worldViewProjection * (transform * vec4(inPosition, 0.0, 1.0));

    // Multiply the vertex color with the tint color to create the final color that will be passed to the pixel shader
    outColor = inColor * tintColor;

    // Add the texture offset to the input texture coordinates to create the final texture coordinates for the pixel shader
    outTexCoord = inTexCoord + texOffset;

    // Multiply the alpha value from the constant buffer with the alpha of the vertex color and tint color
    outAlpha = alpha * outColor.a;
}
