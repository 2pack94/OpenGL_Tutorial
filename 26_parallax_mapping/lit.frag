#version 330 core
out vec4 FragColor;

struct Material {
    sampler2D diffuse;
    vec3 specular;
    sampler2D normal;
    sampler2D parallax;
    float shininess;
};

struct Light {
    float constant;
    float linear;
    float quadratic;

    vec3 ambient;
    vec3 diffuse;
    vec3 specular;
};

// FragPos, LightPos and ViewPos are in tangent space.
in vec3 FragPos;
in vec3 LightPos;
in vec3 ViewPos;
in vec2 TexCoord;

uniform Material material;
uniform Light light;
uniform bool enableParallaxMap;
uniform float parallaxScale;

vec2 ParallaxMapping(sampler2D parallaxMap, vec2 texCoord, vec3 viewVec, float parallaxScale)
{
    // Number of depth layers
    const float minLayers = 8;
    const float maxLayers = 32;
    // Linearly interpolate between maxLayers and minLayers using |cos(angle)| between z-axis and viewVec as weight.
    // A greater angle results in more layers.
    float numLayers = mix(maxLayers, minLayers, abs(dot(vec3(0.0, 0.0, 1.0), viewVec)));
    // Size of each depth layer
    float layerSize = 1.0 / numLayers;
    // Amount to shift the texture coordinates per layer along vector P
    vec2 pVec = -(viewVec.xy / viewVec.z) * parallaxScale;
    vec2 deltaTexCoord = pVec / numLayers;

    // Get initial values
    float currentLayerDepth = 0.0;
    vec2 currentTexCoord = texCoord;
    // Get parallax map depth value at current texture coordinates
    float currentDepthMapValue = texture(parallaxMap, currentTexCoord).r;
    // Don't perform parallax mapping if the fragment already has maximum height
    if (currentDepthMapValue <= 0.0)
        return texCoord;

    while (currentLayerDepth < currentDepthMapValue)
    {
        currentTexCoord += deltaTexCoord;
        currentLayerDepth += layerSize;
        currentDepthMapValue = texture(parallaxMap, currentTexCoord).r;
    }

    // Get depth difference after and before collision for linear interpolation
    vec2 prevTexCoord = currentTexCoord - deltaTexCoord;
    float prevLayerDepth = currentLayerDepth - layerSize;
    float afterDepthDiff = currentDepthMapValue - currentLayerDepth;
    float beforeDepthDiff = texture(parallaxMap, prevTexCoord).r - prevLayerDepth;

    // Linearly interpolate between texture coordinates
    float weight = afterDepthDiff / (afterDepthDiff - beforeDepthDiff);
    vec2 finalTexCoord = prevTexCoord * weight + currentTexCoord * (1.0 - weight);

    return finalTexCoord;
}

void main()
{
    vec3 viewVec = normalize(ViewPos - FragPos);
    vec2 texCoord = TexCoord;
    if (enableParallaxMap)
    {
        texCoord = ParallaxMapping(material.parallax, TexCoord, viewVec, parallaxScale);
        // Don't sample outside of the textures
        if (texCoord.x > 1.0 || texCoord.y > 1.0 || texCoord.x < 0.0 || texCoord.y < 0.0)
            discard;
    }

    vec3 normalVec = texture(material.normal, texCoord).rgb;
    normalVec = normalize(normalVec * 2.0 - 1.0);
    normalVec.y = -normalVec.y;
    vec4 fragDiffuse = texture(material.diffuse, texCoord);

    vec3 fragToLight = LightPos - FragPos;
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
    vec3 specular = light.specular * spec * material.specular * attenuation;

    vec3 result = ambient + diffuse + specular;
    FragColor = vec4(result, fragDiffuse.a);
}
