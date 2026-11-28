#version 330 core
layout(location = 0) out vec3 gBufferPosition;
layout(location = 1) out vec3 gBufferNormal;
layout(location = 2) out vec4 gBufferAlbedoAndSpec;

in vec3 FragPos;
in vec2 TexCoord;
in mat3 Tbn;
in vec3 NormalVecVert;

uniform sampler2D textureDiffuse1;
uniform sampler2D textureNormal1;
uniform sampler2D textureSpecular1;
uniform bool enableNormalMap;

void main()
{
    // Create G-buffer textures
    // Store albedo and specular component in G-buffer in the same texture
    gBufferAlbedoAndSpec.rgb = texture(textureDiffuse1, TexCoord).rgb;
    gBufferAlbedoAndSpec.a = texture(textureSpecular1, TexCoord).r;
    // Store position and normal vector in view space in G-buffer
    gBufferPosition = FragPos;
    if (enableNormalMap)
    {
        gBufferNormal = texture(textureNormal1, TexCoord).rgb;
        gBufferNormal = gBufferNormal * 2.0 - 1.0;
        gBufferNormal.y = -gBufferNormal.y;
        gBufferNormal = normalize(Tbn * gBufferNormal);
    }
    else
    {
        gBufferNormal = NormalVecVert;
    }
}
