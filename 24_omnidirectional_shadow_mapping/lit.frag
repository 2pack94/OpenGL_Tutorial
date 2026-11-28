#version 330 core
out vec4 FragColor;

struct Material {
    sampler2D diffuse;
    sampler2D specular;
    float shininess;
};

struct Light {
    vec3 position;
    vec3 positionWorld;
    float farPlane;

    float constant;
    float linear;
    float quadratic;

    vec3 ambient;
    vec3 diffuse;
    vec3 specular;
};

in vec3 FragPos;
in vec3 FragPosWorld;
in vec3 NormalVec;
in vec2 TexCoord;

uniform samplerCube shadowMap;
uniform Material material;
uniform Light light;
uniform bool debug;

// Array of 20 offset directions for grid sampling PCF
const vec3 gridSamplingOffsets[] = vec3[]
(
   vec3(1, 1,  1), vec3( 1, -1,  1), vec3(-1, -1,  1), vec3(-1, 1,  1),
   vec3(1, 1, -1), vec3( 1, -1, -1), vec3(-1, -1, -1), vec3(-1, 1, -1),
   vec3(1, 1,  0), vec3( 1, -1,  0), vec3(-1, -1,  0), vec3(-1, 1,  0),
   vec3(1, 0,  1), vec3(-1,  0,  1), vec3( 1,  0, -1), vec3(-1, 0, -1),
   vec3(0, 1,  1), vec3( 0, -1,  1), vec3( 0, -1, -1), vec3( 0, 1, -1)
);

// Calculate a shadow value for the fragment
float CalcShadow(samplerCube shadowMap, vec3 lightVec, vec3 normalVec, vec3 lightPosWorld, vec3 fragPosWorld, float farPlane)
{
    // Create the world space vector between light position and fragment position (like in the shadow map fragment shader).
    // This vector is used to sample from the depth cubemap and it's length is used for the depth comparison.
    vec3 lightToFrag = fragPosWorld - lightPosWorld;
    float currentDepth = length(lightToFrag);

    // Return a shadow of 0.0 when beyond the far plane of the light's frustum.
    if (currentDepth > farPlane)
        return 0.0;

    // Perform grid sampling PCF
    int numSamples = gridSamplingOffsets.length();
    // Value to scale the sampling offsets. This value gets larger for greater distances between light and fragment.
    float offsetRadius = (1.0 + (currentDepth / farPlane)) / 25.0;
    // Scale the shadow bias value with the light's far plane value,
    // because the shadow comparison is done in [near_plane, far_plane] range.
    float bias = max(0.02 * (1.0 - dot(normalVec, lightVec)), 0.002) * farPlane;
    float shadow = 0.0;
    for (int i = 0; i < numSamples; i++)
    {
        float closestDepth = texture(shadowMap, lightToFrag + gridSamplingOffsets[i] * offsetRadius).r;
        // Transform the [0,1] range depth value back to world space.
        closestDepth *= farPlane;
        if (currentDepth - bias > closestDepth)
            shadow += 1.0;
    }
    shadow /= numSamples;

    return shadow;
}

vec3 CalcLight(Light light, Material material, samplerCube shadowMap, vec3 fragPos, vec3 fragPosWorld,
               vec3 viewVec, vec3 normalVec, vec3 fragDiffuse, vec3 fragSpecular)
{
    vec3 fragToLight = light.position - fragPos;
    vec3 lightVec = normalize(fragToLight);
    // shadow
    float shadow = CalcShadow(shadowMap, lightVec, normalVec, light.positionWorld, fragPosWorld, light.farPlane);
    // attenuation
    float dist = length(fragToLight);
    float attenuation = 1.0 / (light.constant + light.linear * dist + light.quadratic * (dist * dist));
    // ambient
    vec3 ambient = light.ambient * fragDiffuse * attenuation;
    // diffuse
    float diff = max(dot(normalVec, lightVec), 0.0);
    vec3 diffuse = light.diffuse * diff * fragDiffuse * attenuation * (1.0 - shadow);
    // specular
    vec3 halfwayVec = normalize(lightVec + viewVec);
    float spec = pow(max(dot(normalVec, halfwayVec), 0.0), material.shininess);
    vec3 specular = light.specular * spec * fragSpecular * attenuation * (1.0 - shadow);

    return ambient + diffuse + specular;
}

// Display the fragment's closest depth value from light's perspective as a grayscale
void debugClosestDepth()
{
    vec3 lightToFrag = FragPosWorld - light.positionWorld;
    float closestDepth = texture(shadowMap, lightToFrag).r;
    FragColor = vec4(vec3(closestDepth), 1.0);
}

void main()
{
    if (debug)
    {
        debugClosestDepth();
        return;
    }
    vec4 fragDiffuse = texture(material.diffuse, TexCoord);
    vec4 fragSpecular = texture(material.specular, TexCoord);
    vec3 viewVec = normalize(-FragPos);
    vec3 result = CalcLight(light, material, shadowMap, FragPos, FragPosWorld, viewVec, NormalVec,
        fragDiffuse.rgb, fragSpecular.rgb);
    FragColor = vec4(result, fragDiffuse.a);
}
