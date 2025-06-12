#version 410 core

layout (location = 0) out vec4 output_color;
layout (location = 1) out int output_id;

uniform sampler2DArray block_texture;

in vec2 uv;
flat in int texture_index;
flat in int object_id;

void main() {
     output_color = texture(block_texture, vec3(uv, texture_index));
     output_id = object_id;
}
