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

    vec3 ambient;
    vec3 diffuse;
    vec3 specular;
};

in vec2 TexCoord;

uniform Material material;
uniform Light light;
uniform sampler2D gBufferPosition;
uniform sampler2D gBufferNormal;
uniform sampler2D gBufferAlbedoAndSpec;
uniform sampler2D textureSsao;
uniform bool enableSsao;

vec3 CalcLight(Light light, Material material, vec3 fragPos, vec3 normalVec, vec3 fragDiffuse, float fragSpecular, float ssao)
{
    vec3 fragToLight = light.position - fragPos;
    vec3 lightVec = normalize(fragToLight);
    vec3 viewVec = normalize(-fragPos);
    // attenuation
    float dist = length(fragToLight);
    float attenuation = 1.0 / (light.constant + light.linear * dist + light.quadratic * (dist * dist));
    // ambient
    vec3 ambient = light.ambient * fragDiffuse * attenuation * ssao;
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
    if (normalVec == vec3(0.0))
    {
        FragColor = vec4(0.1, 0.1, 0.1, 1.0);
        return;
    }
    vec3 fragDiffuse = texture(gBufferAlbedoAndSpec, TexCoord).rgb;
    float fragSpecular = texture(gBufferAlbedoAndSpec, TexCoord).a;
    vec3 fragPos = texture(gBufferPosition, TexCoord).rgb;
    float ssao = 1.0;
    if (enableSsao)
        ssao = texture(textureSsao, TexCoord).r;

    vec3 result = CalcLight(light, material, fragPos, normalVec, fragDiffuse, fragSpecular, ssao);

    FragColor = vec4(result, 1.0);
}
