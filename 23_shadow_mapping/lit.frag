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

in vec3 FragPos;
in vec3 NormalVec;
in vec2 TexCoord;
in vec4 FragPosLightSpace;

uniform sampler2D shadowMap;
uniform Material material;
uniform DirectionalLight light;
uniform bool debug;

// Calculate a shadow value for the fragment
float CalcShadow(vec3 lightVec, sampler2D shadowMap, vec4 fragPosLightSpace, vec3 normalVec)
{
    // Perform perspective divide to transform from clip space to NDC.
    vec3 fragPosProj = fragPosLightSpace.xyz / fragPosLightSpace.w;
    // Map NDC to [0,1] range
    fragPosProj = fragPosProj * 0.5 + 0.5;
    // Return a shadow of 0.0 when beyond the far plane of the light's frustum.
    if (fragPosProj.z > 1.0)
        return 0.0;
    // Get depth of current fragment from light's perspective
    float currentDepth = fragPosProj.z;
    // Calculate shadow bias (based on depth map resolution and slope)
    float bias = max(0.05 * (1.0 - dot(normalVec, lightVec)), 0.005);
    // Use PCF to calculate shadow value for the fragment
    float shadow = 0.0;
    vec2 texelSize = 1.0 / textureSize(shadowMap, 0);
    int numSamples = 0;
    for (int x = -1; x <= 1; x++)
    {
        for (int y = -1; y <= 1; y++)
        {
            // Get closest depth value from light's perspective
            float closestDepth = texture(shadowMap, fragPosProj.xy + vec2(x, y) * texelSize).r;
            shadow += currentDepth - bias > closestDepth ? 1.0 : 0.0;
            numSamples++;
        }
    }
    shadow /= numSamples;

    return shadow;
}

vec3 CalcLight(DirectionalLight light, Material material, sampler2D shadowMap, vec4 fragPosLightSpace,
               vec3 viewVec, vec3 normalVec, vec3 fragDiffuse, vec3 fragSpecular)
{
    // shadow
    vec3 lightVec = normalize(-light.direction);
    float shadow = CalcShadow(lightVec, shadowMap, fragPosLightSpace, normalVec);
    // ambient
    vec3 ambient = light.ambient * fragDiffuse;
    // diffuse
    float diff = max(dot(normalVec, lightVec), 0.0);
    vec3 diffuse = light.diffuse * diff * fragDiffuse * (1.0 - shadow);
    // specular
    vec3 halfwayVec = normalize(lightVec + viewVec);
    float spec = pow(max(dot(normalVec, halfwayVec), 0.0), material.shininess);
    vec3 specular = light.specular * spec * fragSpecular * (1.0 - shadow);

    return ambient + diffuse + specular;
}

// Display the fragment's closest depth value from light's perspective as a grayscale
void debugClosestDepth()
{
    vec3 fragPosProj = FragPosLightSpace.xyz / FragPosLightSpace.w;
    fragPosProj = fragPosProj * 0.5 + 0.5;
    float closestDepth = texture(shadowMap, fragPosProj.xy).r;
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
    vec3 result = CalcLight(light, material, shadowMap, FragPosLightSpace, viewVec, NormalVec,
        fragDiffuse.rgb, fragSpecular.rgb);
    FragColor = vec4(result, fragDiffuse.a);
}
