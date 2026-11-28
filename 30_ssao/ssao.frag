#version 330 core
out float FragColor;

in vec2 TexCoord;

uniform sampler2D gBufferPosition;
uniform sampler2D gBufferNormal;
uniform sampler2D textureNoise;
uniform mat4 projection;
uniform vec2 noiseTexScale;
uniform float kernelRadius;
uniform float bias;
uniform vec3 ssaoKernel[64];

// This shader creates the SSAO buffer from depth information around the fragment.

void main()
{
    int kernelSize = ssaoKernel.length();
    // Sample input textures to get different view space vectors.
    vec3 fragPos = texture(gBufferPosition, TexCoord).xyz;
    vec3 normalVec = normalize(texture(gBufferNormal, TexCoord).rgb);
    // Get random tangent vector for TBN matrix from noise texture.
    // noiseTexScale is used to tile textureNoise (4x4 texture) over the screen.
    vec3 randomVec = normalize(texture(textureNoise, TexCoord * noiseTexScale).xyz);
    // Create TBN matrix
    // Use the Gram-Schmidt process to re-orthogonalize randomVec onto normalVec.
    vec3 tangent = normalize(randomVec - dot(randomVec, normalVec) * normalVec);
    vec3 bitangent = cross(normalVec, tangent);
    mat3 tbn = mat3(tangent, bitangent, normalVec);
    // Calculate occlusion factor
    float occlusion = 0.0;
    for (int i = 0; i < kernelSize; i++)
    {
        // Transform the SSAO kernel sample vector from tangent space to view space.
        vec3 samplePos = tbn * ssaoKernel[i];
        // samplePos is a point in front of the surface inside the kernel hemisphere around the fragment in view space.
        samplePos = fragPos + samplePos * kernelRadius;

        // Transform samplePos to NDC and map to a range of [0,1],
        // to get a sample position for the G-buffer position vector texture.
        vec4 offset = vec4(samplePos, 1.0);
        // Transform from view space to clip space
        offset = projection * offset;
        // Perform perspective divide
        offset.xyz /= offset.w;
        // Map to range [0,1]
        offset.xyz = offset.xyz * 0.5 + 0.5;

        // Get the view space depth by sampling the G-buffer position texture at the projected kernel sample vector.
        float sampleDepth = texture(gBufferPosition, offset.xy).z;

        // If the depth difference between the current fragment and the sampled depth becomes greater than the kernel radius,
        // decrease the contribution to the occlusion factor.
        float rangeFactor = smoothstep(0.0, 1.0, kernelRadius / abs(fragPos.z - sampleDepth));
        // If samplePos is behind the sampled fragment, increase the occlusion factor.
        // Note that the camera looks along the negative z-axis in view space,
        // so a higher depth value means it's closer to the camera.
        occlusion += (sampleDepth >= samplePos.z + bias ? 1.0 : 0.0) * rangeFactor;
    }
    occlusion /= kernelSize;
    // The higher the occlusion, the darker the texture becomes at that fragment.
    FragColor = 1.0 - occlusion;
}
