#version 410 core

uniform sampler2DArray block_texture;
uniform sampler2D selected_block_texture;
uniform int selected_block_id;

in vec2 uv;
flat in int texture_index;
flat in int object_id;

layout (location = 0) out vec4 output_color;
layout (location = 1) out int output_id;

void main() {
    vec4 block_color = texture(block_texture, vec3(uv, texture_index));

    if (object_id == selected_block_id) {
        vec4 overlay_color = texture(selected_block_texture, uv);
        output_color = overlay_color;

//        if (overlay_color.rgb == vec3(0.0)) {
//            output_color = base_color;
//        } else {
//            output_color = overlay_color;
//        }
    } else {
        output_color = block_color;
    }

    output_id = object_id;
}
