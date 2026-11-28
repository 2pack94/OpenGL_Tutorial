#version 330 core
out vec4 FragColor;

struct Material {
    sampler2D diffuse;
    sampler2D specular;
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
in vec3 NormalVec;
in vec2 TexCoord;

uniform Material material;
uniform Light lights[4];

vec3 CalcBlinnPhong(Light light, Material material, vec3 fragPos, vec3 viewVec, vec3 normalVec,
                    vec3 fragDiffuse, vec3 fragSpecular)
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
    vec3 halfwayVec = normalize(lightVec + viewVec);
    float spec = pow(max(dot(normalVec, halfwayVec), 0.0), material.shininess);
    vec3 specular = light.specular * spec * fragSpecular * attenuation;

    return ambient + diffuse + specular;
}

void main()
{
    vec4 fragDiffuse = texture(material.diffuse, TexCoord);
    vec4 fragSpecular = texture(material.specular, TexCoord);
    vec3 viewVec = normalize(-FragPos);

    vec3 result = vec3(0.0);
    for (int i = 0; i < lights.length(); i++)
        result += CalcBlinnPhong(lights[i], material, FragPos, viewVec, NormalVec, fragDiffuse.rgb, fragSpecular.rgb);

    FragColor = vec4(result, fragDiffuse.a);
}
