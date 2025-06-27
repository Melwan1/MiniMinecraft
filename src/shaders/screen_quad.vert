#version 410 core

layout (location = 0) in vec3 position;
layout (location = 1) in vec2 texture_coord;
layout (location = 2) in int texture_type;

out vec2 uv;
flat out int texture_enum;

void main() {
    gl_Position = vec4(position, 1.0);
    uv = texture_coord;
    texture_enum = texture_type;
}