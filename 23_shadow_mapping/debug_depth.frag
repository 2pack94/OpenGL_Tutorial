#version 330 core
out vec4 FragColor;

in vec2 TexCoord;

uniform sampler2D depthMap;
uniform float nearPlane;
uniform float farPlane;

// When using a perspective projection matrix, depth values stored in the depth buffer are nonlinear.
// This function transforms these values back to linear.
// Visualizing the depth buffer: https://learnopengl.com/Advanced-OpenGL/Depth-testing
float LinearizeDepth(float depth)
{
    // Transform depth value back to NDC
    float z = depth * 2.0 - 1.0;
    // Apply inverse perspective projection transformation
    return (2.0 * nearPlane * farPlane) / (farPlane + nearPlane - z * (farPlane - nearPlane));	
}

void main()
{
    bool perspective_projection = false;
    float depth = texture(depthMap, TexCoord).r;
    if (perspective_projection)
        FragColor = vec4(vec3(LinearizeDepth(depth) / farPlane), 1.0);
    else
        FragColor = vec4(vec3(depth), 1.0);
}
