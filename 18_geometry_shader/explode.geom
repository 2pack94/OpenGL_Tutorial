#version 330 core
layout(triangles) in;
layout(triangle_strip, max_vertices = 3) out;

// This shader explodes a model by translating the vertex positions along the face normals.
// Instead of calculating the face normal, the model's vertex normals could be used.
// This would look different however, because the model's vertex normals for a triangle point into different directions.

in VS_OUT {
    vec2 texCoord;
} gs_in[];

out vec2 TexCoord;

uniform float time;

// Translate a position vector along a normal vector.
// Oscillate the translation distance over time.
vec4 Explode(vec4 position, vec3 NormalVec)
{
    const float magnitude = 1.0;
    vec3 direction = NormalVec * (sin(time) + 1.0) * 0.5 * magnitude;
    return position + vec4(direction, 0.0);
}

// Calculate the normal vector of a triangle face.
vec3 GetNormalVec()
{
    vec3 a = vec3(gl_in[0].gl_Position) - vec3(gl_in[1].gl_Position);
    vec3 b = vec3(gl_in[2].gl_Position) - vec3(gl_in[1].gl_Position);
    return normalize(cross(a, b));
}

void main() {
    vec3 NormalVec = GetNormalVec();

    gl_Position = Explode(gl_in[0].gl_Position, NormalVec);
    TexCoord = gs_in[0].texCoord;
    EmitVertex();
    gl_Position = Explode(gl_in[1].gl_Position, NormalVec);
    TexCoord = gs_in[1].texCoord;
    EmitVertex();
    gl_Position = Explode(gl_in[2].gl_Position, NormalVec);
    TexCoord = gs_in[2].texCoord;
    EmitVertex();
    EndPrimitive();
}
