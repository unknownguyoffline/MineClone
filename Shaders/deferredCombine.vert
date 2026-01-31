#version 450

// clang-format off

vec3 positions[] = vec3[](
    vec3(1.0, 1.0, 0),
    vec3(1.0, -1.0, 0),
    vec3(-1.0, -1.0, 0),
    vec3(-1.0, -1.0, 0),
    vec3(-1.0, 1.0, 0),
    vec3(1.0, 1.0, 0)
);


layout(location = 0) out vec2 uv;

void main()
{
    vec3 pos = vec3(positions[gl_VertexIndex].x, positions[gl_VertexIndex].y, positions[gl_VertexIndex].z);
    uv = (pos.xy + vec2(1,1)) / vec2(2);
    gl_Position = vec4(pos, 1.0);
}

// clang-format on
