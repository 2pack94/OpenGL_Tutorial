#version 330 core
out vec4 FragColor;

struct Material {
    sampler2D diffuse;
    sampler2D specular;
    float shininess;
};

struct Light {
    vec3 position;
    vec3 ambient;
    vec3 diffuse;
    vec3 specular;
};

in vec3 FragPos;
in vec3 NormalVec;
in vec2 TexCoord;

uniform Material material;
uniform Light light;
uniform bool blinn;

void main()
{
    vec4 fragDiffuse = texture(material.diffuse, TexCoord);
    vec4 fragSpecular = texture(material.specular, TexCoord);

    // ambient ///
    vec3 ambient = light.ambient * fragDiffuse.rgb;

    // diffuse ///
    vec3 lightVec = normalize(light.position - FragPos);
    float diff = max(dot(NormalVec, lightVec), 0.0);
    vec3 diffuse = light.diffuse * diff * fragDiffuse.rgb;

    // specular ///
    vec3 viewVec = normalize(-FragPos);
    float spec = 0.0;
    // Use Blinn-Phong lighting model
    if (blinn)
    {
        vec3 halfwayVec = normalize(lightVec + viewVec);
        spec = pow(max(dot(NormalVec, halfwayVec), 0.0), material.shininess * 4);
    }
    // Use Phong lighting model
    else
    {
        vec3 reflectVec = reflect(-lightVec, NormalVec);
        spec = pow(max(dot(viewVec, reflectVec), 0.0), material.shininess);
    }
    vec3 specular = light.specular * spec * fragSpecular.rgb;

    vec3 result = ambient + diffuse + specular;
    FragColor = vec4(result, fragDiffuse.a);
}
