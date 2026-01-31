#version 450

layout(location = 0) out vec4 outputColor;
layout(location = 0) in vec2 uv;

layout(binding = 0) uniform sampler2D albedoSampler;
layout(binding = 1) uniform sampler2D positionSampler;
layout(binding = 2) uniform sampler2D normalSampler;
layout(binding = 3) uniform sampler2D depthSampler;

float linearDepth(float d, float zNear, float zFar) { return zNear * zFar / (zFar + d * (zNear - zFar)); }

// clang-format off

float offsetx = 1.0 / 1920.0;
float offsety = 1.0 / 1080.0;

vec2 offsets[9] = {
    vec2(-offsetx, -offsety), vec2(0, -offsety), vec2(offsetx, -offsety),
    vec2(-offsetx,        0), vec2(0,        0), vec2(offsetx,        0),
    vec2(-offsetx,  offsety), vec2(0,  offsety), vec2(offsetx,  offsety),
};

float kernel[9] = {
     0, -1,  0,
    -1,  5, -1,
     0, -1,  0  
};

float aspectRatio = 1920.0 / 1080.0;

// clang-format on

vec3 lightPosition = vec3(0.0, 1.0, 0.0);

void main()
{

    vec3 position = texture(positionSampler, uv).rgb;
    vec3 normal = texture(normalSampler, uv).rgb;
    vec4 depth = texture(depthSampler, uv);

    vec3 lightDirection = vec3(1, 1, 1);

    float diffuse = max(dot(lightDirection, normal), 0.f);

    vec3 color = vec3(0);

    for (int i = 0; i < 9; i++)
    {
        vec4 albedo = texture(albedoSampler, uv + offsets[i]) * kernel[i];
        color += vec3(albedo);
    }

    outputColor = vec4(color, 1.0) * diffuse;

    if (distance(vec2(uv.x * aspectRatio, uv.y), vec2(0.5 * aspectRatio, 0.5)) < 0.003)
        outputColor = vec4(1);
}
