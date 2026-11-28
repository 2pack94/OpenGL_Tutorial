#version 330 core
out vec4 FragColor;

struct Material {
    sampler2D diffuse;
    sampler2D specular;
    float shininess;
};

struct DirectionalLight {
    vec3 direction;

    vec3 ambient;
    vec3 diffuse;
    vec3 specular;
};

struct PointLight {
    vec3 position;
    // Terms for the attenuation formula
    float constant;
    float linear;
    float quadratic;

    vec3 ambient;
    vec3 diffuse;
    vec3 specular;
};

struct SpotLight {
    vec3 position;
    vec3 direction;
    // cos(angle) for inner cone
    float cutOff;
    // cos(angle) for outer cone
    float outerCutOff;
    // Terms for the attenuation formula
    float constant;
    float linear;
    float quadratic;

    vec3 ambient;
    vec3 diffuse;
    vec3 specular;
};

#define NUM_POINT_LIGHTS 4

in vec3 FragPos;
in vec3 NormalVec;
in vec2 TexCoord;

uniform Material material;
uniform DirectionalLight dirLight;
uniform PointLight pointLights[NUM_POINT_LIGHTS];
uniform SpotLight spotLight;

// Calculate the fragment color when using a directional light.
vec3 CalcDirectionalLight(DirectionalLight light, vec3 viewVec, vec3 normalVec,
                          vec3 fragDiffuse, vec3 fragSpecular, float shininess)
{
    vec3 lightVec = normalize(-light.direction);
    // ambient
    vec3 ambient = light.ambient * fragDiffuse;
    // diffuse
    float diff = max(dot(normalVec, lightVec), 0.0);
    vec3 diffuse = light.diffuse * diff * fragDiffuse;
    // specular
    vec3 reflectVec = reflect(-lightVec, normalVec);
    float spec = pow(max(dot(viewVec, reflectVec), 0.0), shininess);
    vec3 specular = light.specular * spec * fragSpecular;

    return ambient + diffuse + specular;
}

// Calculate the fragment color when using a point light.
vec3 CalcPointLight(PointLight light, vec3 fragPos, vec3 viewVec, vec3 normalVec,
                    vec3 fragDiffuse, vec3 fragSpecular, float shininess)
{
    vec3 fragToLight = light.position - fragPos;
    vec3 lightVec = normalize(fragToLight);
    // attenuation
    float dist = length(fragToLight);
    float attenuation = 1.0 / (light.constant + light.linear * dist + light.quadratic * (dist * dist));
    // ambient
    vec3 ambient = light.ambient * fragDiffuse * attenuation;
    // diffuse
    float diff = max(dot(normalVec, lightVec), 0.0);
    vec3 diffuse = light.diffuse * diff * fragDiffuse * attenuation;
    // specular
    vec3 reflectVec = reflect(-lightVec, normalVec);
    float spec = pow(max(dot(viewVec, reflectVec), 0.0), shininess);
    vec3 specular = light.specular * spec * fragSpecular * attenuation;

    return ambient + diffuse + specular;
}

// Calculate the fragment color when using a spot light.
vec3 CalcSpotLight(SpotLight light, vec3 fragPos, vec3 viewVec, vec3 normalVec,
                   vec3 fragDiffuse, vec3 fragSpecular, float shininess)
{
    vec3 fragToLight = light.position - fragPos;
    vec3 lightVec = normalize(fragToLight);
    // attenuation
    float dist = length(fragToLight);
    float attenuation = 1.0 / (light.constant + light.linear * dist + light.quadratic * (dist * dist));
    // spotlight intensity
    // The intensity value will be higher than 1 inside the inner cone and negative outside the outer cone,
    // so clamp the value between 0 and 1.
    float theta = dot(lightVec, normalize(-light.direction));
    float intensity = clamp((theta - light.outerCutOff) / (light.cutOff - light.outerCutOff), 0.0, 1.0);
    // ambient
    vec3 ambient = light.ambient * fragDiffuse * attenuation * intensity;
    // diffuse
    float diff = max(dot(normalVec, lightVec), 0.0);
    vec3 diffuse = light.diffuse * diff * fragDiffuse * attenuation * intensity;
    // specular
    vec3 reflectVec = reflect(-lightVec, normalVec);
    float spec = pow(max(dot(viewVec, reflectVec), 0.0), shininess);
    vec3 specular = light.specular * spec * fragSpecular * attenuation * intensity;

    return ambient + diffuse + specular;
}

void main()
{
    vec3 fragDiffuse = texture(material.diffuse, TexCoord).rgb;
    vec3 fragSpecular = texture(material.specular, TexCoord).rgb;
    vec3 viewVec = normalize(-FragPos);

    // Add the influence of every light source to get the resulting fragment color
    vec3 result = CalcDirectionalLight(dirLight, viewVec, NormalVec, fragDiffuse, fragSpecular, material.shininess);
    for (int i = 0; i < NUM_POINT_LIGHTS; i++)
        result += CalcPointLight(pointLights[i], FragPos, viewVec, NormalVec, fragDiffuse, fragSpecular, material.shininess);
    result += CalcSpotLight(spotLight, FragPos, viewVec, NormalVec, fragDiffuse, fragSpecular, material.shininess);

    FragColor = vec4(result, 1.0);
}
