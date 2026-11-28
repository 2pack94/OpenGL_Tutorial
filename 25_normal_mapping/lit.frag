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

in vec3 FragPos;
in vec2 TexCoord;
in mat3 Tbn;
in vec3 NormalVecVert;

uniform Material material;
uniform Light light;
uniform bool enableNormalMap;
uniform bool debugNormals;
// Note: The textures cannot be part of struct Material to be compatible with the uniform naming of the model loading class.
uniform sampler2D textureDiffuse1;
uniform sampler2D textureNormal1;
uniform sampler2D textureSpecular1;

void main()
{
    vec3 normalVec = vec3(0.0);
    if (enableNormalMap)
    {
        normalVec = texture(textureNormal1, TexCoord).rgb;
        // Transform normal vector from range [0,1] to range [-1,1]
        normalVec = normalVec * 2.0 - 1.0;
        // Invert y-component of normal vector
        normalVec.y = -normalVec.y;
        // Transform normal vector from tangent space to view space
        normalVec = normalize(Tbn * normalVec);
    }
    else
    {
        normalVec = NormalVecVert;
    }
    if (debugNormals)
    {
        FragColor = vec4(normalVec * 0.5 + 0.5, 1.0);
        return;
    }
    vec4 fragDiffuse = texture(textureDiffuse1, TexCoord);
    vec3 fragSpecular = texture(textureSpecular1, TexCoord).rgb;

    vec3 viewVec = normalize(-FragPos);
    vec3 fragToLight = light.position - FragPos;
    vec3 lightVec = normalize(fragToLight);
    // attenuation
    float dist = length(fragToLight);
    float attenuation = 1.0 / (light.constant + light.linear * dist + light.quadratic * (dist * dist));
    // ambient
    vec3 ambient = light.ambient * fragDiffuse.rgb * attenuation;
    // diffuse
    float diff = max(dot(normalVec, lightVec), 0.0);
    vec3 diffuse = light.diffuse * diff * fragDiffuse.rgb * attenuation;
    // specular
    vec3 halfwayVec = normalize(lightVec + viewVec);
    float spec = pow(max(dot(normalVec, halfwayVec), 0.0), material.shininess);
    vec3 specular = light.specular * spec * fragSpecular * attenuation;

    vec3 result = ambient + diffuse + specular;
    FragColor = vec4(result, fragDiffuse.a);
}
