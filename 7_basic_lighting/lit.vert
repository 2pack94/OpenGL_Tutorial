#version 330 core
layout(location = 0) in vec3 aPos;
layout(location = 1) in vec3 aNormalVec;

out vec3 FragPos;
out vec3 NormalVec;

uniform mat4 model;
uniform mat4 view;
uniform mat4 projection;
uniform mat3 normal;

void main()
{
    // Pass the fragment position to the fragment shader.
    // This is done by transforming the vertex position from local to view space.
    // Through the fragment interpolation this will result in the fragment position in the fragment shader.
    FragPos = vec3(view * model * vec4(aPos, 1.0));

    // Transform the normal vector to view space
    NormalVec = normalize(normal * aNormalVec);
    // Instead of calculating the normal matrix on the CPU it would also be possible to do it in the shader
    // (but this would be more expensive, because it would have to be done for every vertex):
    // NormalVec = normalize(mat3(transpose(inverse(view * model))) * aNormalVec);

    gl_Position = projection * vec4(FragPos, 1.0);
}
