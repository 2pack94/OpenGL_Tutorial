#version 330 core
layout(location = 0) in vec3 aPos;
layout(location = 1) in vec3 aNormalVec;

out VS_OUT {
    vec3 normalVec;
} vs_out;

uniform mat4 model;
uniform mat4 view;
uniform mat3 normal;

void main()
{
    vs_out.normalVec = normalize(normal * aNormalVec);
    // Note: Multiplying with the projection matrix cannot be done here yet.
    // This must be done in the geometry shader, because the generated vertex must also be multiplied by it.
    gl_Position = view * model * vec4(aPos, 1.0);
}
