#version 330 core
out vec4 FragColor;

struct Material {
    vec3 ambient;
    vec3 diffuse;
    vec3 specular;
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

uniform Material material;
uniform Light light;

void main()
{
    // ambient ///
    vec3 ambient = light.ambient * material.ambient;

    // diffuse ///
    vec3 lightVec = normalize(light.position - FragPos);
    float diff = max(dot(NormalVec, lightVec), 0.0);
    vec3 diffuse = light.diffuse * diff * material.diffuse;

    // specular ///
    vec3 viewVec = normalize(-FragPos);
    vec3 reflectVec = reflect(-lightVec, NormalVec);
    float spec = pow(max(dot(viewVec, reflectVec), 0.0), material.shininess);
    vec3 specular = light.specular * spec * material.specular;

    vec3 result = ambient + diffuse + specular;
    FragColor = vec4(result, 1.0);
}
