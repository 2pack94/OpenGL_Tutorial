#version 330 core
out vec4 FragColor;

// Note: NormalVec is the same for each vertex of the primitive, so fragment interpolation has no effect here.
in vec3 NormalVec;
in vec3 FragPos;

uniform vec3 lightPos;
uniform vec3 lightColor;
uniform vec3 objectColor;

void main()
{
    // Note: The vectors NormalVec, lightVec, reflectVec, viewVec point away from the surface.

    // ambient ///
    float ambientStrength = 0.1;
    vec3 ambient = ambientStrength * lightColor;

    // diffuse ///
    vec3 lightVec = normalize(lightPos - FragPos);
    // The dot product of these vectors returns the cos(angle) between them, because they are unit vectors.
    // For angles greater 90 degrees the dot product becomes negative.
    // Make sure that the diffuse component does not go below 0.
    float diff = max(dot(NormalVec, lightVec), 0.0);
    vec3 diffuse = diff * lightColor;

    // specular ///
    float specularStrength = 0.5;
    vec3 viewVec = normalize(-FragPos);
    vec3 reflectVec = reflect(-lightVec, NormalVec);
    float spec = pow(max(dot(viewVec, reflectVec), 0.0), 32);
    vec3 specular = specularStrength * spec * lightColor;

    vec3 result = (ambient + diffuse + specular) * objectColor;
    FragColor = vec4(result, 1.0);
}
