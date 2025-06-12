#version 410 core

layout (location = 0) in vec3 position;
layout (location = 1) in vec2 texture_coord;
layout (location = 2) in int texture_ind;
layout (location = 3) in int id;

out vec2 uv;
flat out int texture_index;
flat out int object_id;

void main() {
    gl_Position = vec4(position, 1.0);
    uv = texture_coord;
    texture_index = texture_ind;
    object_id = id;
}