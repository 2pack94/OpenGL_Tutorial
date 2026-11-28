#version 330 core
layout(location = 0) in vec3 aPos;
layout(location = 1) in vec3 aNormalVec;
layout(location = 2) in vec2 aTexCoord;
layout(location = 3) in vec3 aTangent;
layout(location = 4) in vec3 aBitangent;

out vec3 FragPos;
out vec2 TexCoord;
out mat3 Tbn;
out vec3 NormalVecVert;

uniform mat4 model;
uniform mat4 view;
uniform mat4 projection;
uniform mat3 normal;
uniform bool enableNormalMap;

void main()
{
    FragPos = vec3(view * model * vec4(aPos, 1.0));
    TexCoord = aTexCoord;

    if (enableNormalMap)
    {
        vec3 tangent = normalize(normal * aTangent);
        vec3 nm = normalize(normal * aNormalVec);
        // Use the Gram-Schmidt process to re-orthogonalize the tangent onto the normal
        tangent = normalize(tangent - dot(tangent, nm) * nm);
        // Instead of using aBitangent, calculate the bitangent vector with the cross product.
        vec3 bitangent = cross(nm, tangent);
        // Create the TBN matrix
        Tbn = mat3(tangent, bitangent, nm);
    }
    else
    {
        NormalVecVert = normalize(normal * aNormalVec);
    }

    gl_Position = projection * vec4(FragPos, 1.0);
}
