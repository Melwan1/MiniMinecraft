#version 410 core

uniform mat4 screen_projection_matrix;
uniform mat4 screen_model_projection_matrix;
uniform mat4 animation_rotation_matrix;

uniform int window_width;
uniform int window_height;

layout (location = 0) in vec3 position;
layout (location = 1) in vec2 texture_coord;
layout (location = 2) in int texture_type;
layout (location = 3) in int item_texture_index;
layout (location = 4) in vec3 center_position;

out vec2 uv;
flat out int texture_enum;
flat out int texture_index;

void main() {
    // HOTBAR_CUBE_ITEM
    if (texture_type == 4)
    {
        mat4 translation = mat4(vec4(1, 0, 0, 0), vec4(0, 1, 0, 0), vec4(0, 0, 1, 0), vec4(center_position.x, center_position.y, center_position.z, 1));
        mat4 inverse_translation = mat4(vec4(1, 0, 0, 0), vec4(0, 1, 0, 0), vec4(0, 0, 1, 0), vec4(-center_position.x, -center_position.y, -center_position.z, 1));

        gl_Position = screen_projection_matrix * screen_model_projection_matrix * translation * animation_rotation_matrix * inverse_translation * vec4(position, 1.0);
    }
    else {
        gl_Position = screen_projection_matrix * screen_model_projection_matrix * vec4(position, 1.0);
    }
    uv = texture_coord;
    texture_enum = texture_type;
    texture_index = item_texture_index;
}