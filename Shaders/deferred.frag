#version 450

layout(location = 0) out vec4 albedoOutput;
layout(location = 1) out vec4 positionOutput;
layout(location = 2) out vec4 normalOutput;

layout(location = 0) in vec2 uv;
layout(location = 1) in vec3 normal;
layout(location = 2) in vec3 fragPos;

layout(set = 1, binding = 1) uniform sampler2D tex0;

void main()
{
    albedoOutput = texture(tex0, uv);
    normalOutput = vec4(normal, 1.0);
    positionOutput = vec4(fragPos, 1);
}