#version 410 core

uniform sampler2DArray block_texture;
uniform sampler2D selected_block_texture;
uniform vec4 selected_block_face;
uniform int block_destroy_stage;

in vec2 uv;
flat in vec3 cube_pos;
flat in int texture_index;
flat in int object_face_type;

layout (location = 0) out vec4 output_color;
layout (location = 1) out vec4 output_cube;

void main() {
    vec4 block_color = texture(block_texture, vec3(uv, texture_index));
    if (block_color == vec4(0, 0, 0, 1))
    {
        block_color.a = 0;
    }

    // Apply textures on top of the selected cube
    if (vec4(cube_pos, object_face_type) == selected_block_face) {

        vec4 overlay_color;
        if (block_destroy_stage != -1)
        {
            overlay_color = texture(selected_block_texture, uv) * texture(block_texture, vec3(uv, block_destroy_stage));
        } else
        {
            overlay_color = texture(selected_block_texture, uv);
        }

        if (distance(overlay_color, vec4(0, 0, 0, 1)) <= 0.1)
        {
            output_color = block_color;
        } else {
            output_color = overlay_color;
        }

    } else {
        output_color = block_color;
    }

    output_cube = vec4(vec3(cube_pos), float(object_face_type));
}
