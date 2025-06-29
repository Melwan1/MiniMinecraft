#version 410 core

uniform mat4 screen_projection_matrix;
uniform mat4 screen_model_projection_matrix;

layout (location = 0) in vec3 position;
layout (location = 1) in vec2 texture_coord;
layout (location = 2) in int texture_type;
layout (location = 3) in int item_texture_index;

out vec2 uv;
flat out int texture_enum;
flat out int texture_index;

void main() {
    gl_Position = screen_projection_matrix * screen_model_projection_matrix * vec4(position, 1.0);
    uv = texture_coord;
    texture_enum = texture_type;
    texture_index = item_texture_index;
}