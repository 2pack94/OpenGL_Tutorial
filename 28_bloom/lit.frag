#version 330 core
// With the 2 output locations the output variable names can be used to specify the buffer index that is written to.
layout(location = 0) out vec4 FragColor;
layout(location = 1) out vec4 BrightColor;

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
in vec2 TexCoord;
in vec3 NormalVec;

uniform Material material;
uniform Light lights[4];

// Convert an RGB color value to a luminance scalar value.
float luminance(vec3 color)
{
    return color.r * 0.2126 + color.g * 0.7152 + color.b * 0.0722;
}

vec3 CalcLight(Light light, Material material, vec3 fragPos, vec3 normalVec, vec3 fragDiffuse, vec3 fragSpecular)
{
    vec3 viewVec = normalize(-fragPos);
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

    vec3 result = vec3(0.0);
    for (int i = 0; i < lights.length(); i++)
        result += CalcLight(lights[i], material, FragPos, NormalVec, fragDiffuse.rgb, fragSpecular.rgb);

    // If the resulting luminance is higher than the threshold, output the color to the second color buffer attachment.
    if (luminance(result.rgb) > 2.0)
        BrightColor = vec4(result, 1.0);
    else
        BrightColor = vec4(0.0, 0.0, 0.0, 1.0);

    FragColor = vec4(result, fragDiffuse.a);
}
