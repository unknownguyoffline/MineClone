#version 450

layout(location = 0) out vec4 outputColor;
layout(location = 0) in vec2 uv;

void main()
{
    float dist = distance(uv, vec2(0));
    if(dist < 0.02)
        outputColor = vec4(0.8,0.8,0.8,1);
    else if(dist > 0.02 && dist < 0.025)
        outputColor = vec4(0,0,0,1);
    else
        discard;
}