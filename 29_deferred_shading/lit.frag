#version 330 core
out vec4 FragColor;

struct Material {
    float shininess;
};

struct Light {
    vec3 position;

    float constant;
    float linear;
    float quadratic;
    float radius;

    vec3 ambient;
    vec3 diffuse;
    vec3 specular;
};

in vec2 TexCoord;

uniform Material material;
uniform Light lights[32];
uniform sampler2D gBufferPosition;
uniform sampler2D gBufferNormal;
uniform sampler2D gBufferAlbedoAndSpec;

vec3 CalcLight(Light light, Material material, vec3 fragPos, vec3 normalVec, vec3 fragDiffuse, float fragSpecular)
{
    vec3 fragToLight = light.position - fragPos;
    vec3 lightVec = normalize(fragToLight);
    float dist = length(fragToLight);
    // Don't calculate lighting if the fragment is outside the light radius.
    if (dist > light.radius)
        return vec3(0.0);
    vec3 viewVec = normalize(-fragPos);
    // attenuation
    float attenuation = 1.0 / (light.constant + light.linear * dist + light.quadratic * (dist * dist));
    // ambient
    vec3 ambient = light.ambient * fragDiffuse * attenuation;
    // diffuse
    float diff = max(dot(normalVec, lightVec), 0.0);
    vec3 diffuse = light.diffuse * diff * fragDiffuse * attenuation;
    // specular
    vec3 halfwayVec = normalize(lightVec + viewVec);
    float spec = pow(max(dot(normalVec, halfwayVec), 0.0), material.shininess);
    vec3 specular = light.specular * spec * fragSpecular * attenuation;

    return ambient + diffuse + specular;
}

void main()
{
    // Sample G-buffer textures. The position and normal vectors are in view space.
    vec3 normalVec = texture(gBufferNormal, TexCoord).rgb;
    // Do not calculate lighting for background fragments.
    // If the normal vector is 0, this fragment was not touched in the geometry pass.
    // This means the fragment belongs to the background.
    if (normalVec == vec3(0.0))
    {
        // Return a constant background color.
        // In a later forward rendering stage, a skybox could be used to overwrite the background again.
        FragColor = vec4(0.1, 0.1, 0.1, 1.0);
        return;
    }
    vec3 fragDiffuse = texture(gBufferAlbedoAndSpec, TexCoord).rgb;
    float fragSpecular = texture(gBufferAlbedoAndSpec, TexCoord).a;
    vec3 fragPos = texture(gBufferPosition, TexCoord).rgb;

    vec3 result = vec3(0.0);
    for (int i = 0; i < lights.length(); i++)
        result += CalcLight(lights[i], material, fragPos, normalVec, fragDiffuse, fragSpecular);

    FragColor = vec4(result, 1.0);
}
