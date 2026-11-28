#version 330 core
layout(location = 0) in vec3 aPos;
layout(location = 1) in vec3 aNormalVec;
layout(location = 2) in vec2 aTexCoord;
layout(location = 3) in vec3 aTangent;
layout(location = 4) in vec3 aBitangent;

out vec3 FragPos;
out vec3 LightPos;
out vec3 ViewPos;
out vec2 TexCoord;

uniform mat4 model;
uniform mat4 view;
uniform mat4 projection;
uniform mat3 normal;
uniform vec3 lightPos;

void main()
{
    vec3 FragPosView = vec3(view * model * vec4(aPos, 1.0));
    TexCoord = aTexCoord;

    // Note: Don't re-orthogonalize and assume the T, B, N vectors are orthonormal.
    vec3 tangent = normalize(normal * aTangent);
    vec3 bitangent = normalize(normal * aBitangent);
    vec3 nm = normalize(normal * aNormalVec);
    // Note: Transpose can be used instead of invert, because the TBN matrix is a orthogonal matrix.
    mat3 TbnInverted = transpose(mat3(tangent, bitangent, nm));

    // Transform vectors from view space to tangent space
    FragPos = TbnInverted * FragPosView;
    LightPos = TbnInverted * lightPos;
    ViewPos = TbnInverted * vec3(0.0);

    gl_Position = projection * vec4(FragPosView, 1.0);
}
