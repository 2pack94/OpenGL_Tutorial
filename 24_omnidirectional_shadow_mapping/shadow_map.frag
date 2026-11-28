#version 330 core
in vec4 FragPos;

uniform vec3 lightPos;
uniform float farPlane;

void main()
{
    // FragPos and lightPos are in world space
    float lightDistance = distance(FragPos.xyz, lightPos);
    // Map the distance to a [0,1] range by dividing by the light's far plane and write this as the depth value
    gl_FragDepth = lightDistance / farPlane;
}
