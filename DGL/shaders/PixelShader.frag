#version 450

// The data that is passed from the vertex shader to the pixel shader
// The locations and types must match the outputs in the vertex shader
layout(location = 0) in vec4 inColor;       // The tint color that will be applied to the texture color
layout(location = 1) in vec2 inTexCoord;    // The texture coordinates for sampling the texture
layout(location = 2) in float inAlpha;      // The alpha value that will be used for alpha testing and blending

// The final color of the pixel
layout(location = 0) out vec4 outColor;

// The texture and the sampler (which has the sample mode and address mode) that will be used for sampling the texture
layout(binding = 1) uniform texture2D objTexture;
layout(binding = 2) uniform sampler objSampler;

// The main function of the pixel shader
void main()
{
    // Sample the texture using the texture coordinates from the vertex shader
    vec4 color = texture(sampler2D(objTexture, objSampler), inTexCoord);

    // Perform alpha testing by discarding pixels that are below a certain alpha threshold
    if (color.a * inAlpha < 0.01)
        discard;

    // Multiply the sampled color with the tint color from the vertex shader
    color.rgb *= inColor.rgb;

    // Multiply the alpha of the sampled color with the alpha from the vertex shader
    // This applies the alpha setting for fading and transparency effects
    color.a *= inAlpha;

    // Return the final color that will be output to the render target
    outColor = color;
}
