#version 450

vec3 positions[] = vec3[](
    vec3( 0.5, 0.5, 0),
    vec3( 0.5,-0.5, 0),
    vec3(-0.5,-0.5, 0),
    vec3(-0.5,-0.5, 0),
    vec3(-0.5, 0.5, 0),
    vec3( 0.5, 0.5, 0)
);

layout(push_constant) uniform PushConstants {
    float aspectRatio;
} pushConstants;

layout(location = 0) out vec2 uv;

void main()
{
    uv.x = positions[gl_VertexIndex].x / 0.5f;
    uv.y = positions[gl_VertexIndex].y / 0.5f;
    
    vec3 pos = vec3(positions[gl_VertexIndex].x / pushConstants.aspectRatio, positions[gl_VertexIndex].y, positions[gl_VertexIndex].z);
    gl_Position = vec4(pos, 1.0);
}