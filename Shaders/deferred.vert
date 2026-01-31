#version 450

layout(location = 0) in vec3 aPos;
layout(location = 1) in vec2 aUv;
layout(location = 2) in vec3 aNormal;
layout(location = 3) in vec3 aInstancePos;

layout(binding = 0) uniform UniformBufferData { mat4 model, view, projection; }
uniformBufferData;

layout(location = 0) out vec2 uv;
layout(location = 1) out vec3 normal;
layout(location = 2) out vec3 fragPos;

void main()
{
    normal = normalize(aNormal);
    uv = aUv;
    vec3 position = aPos + aInstancePos;
    fragPos = (uniformBufferData.model * vec4(position, 1.f)).xyz;

    gl_Position = uniformBufferData.projection * uniformBufferData.view * uniformBufferData.model * vec4(position, 1.0);
}