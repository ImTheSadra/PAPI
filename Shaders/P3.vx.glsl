#version 330 core 
layout (location = 0) in vec3 aPos;

layout(std140) uniform Camera{
    mat4 projection;
    mat4 view;
};

void main() {
    vec4 worldPos = vec4(aPos, 1.0);
    worldPos = view * worldPos;
    worldPos = projection * worldPos;
    gl_Position = worldPos;
}