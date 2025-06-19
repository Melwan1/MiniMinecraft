#version 410 core

layout (location = 0) out vec4 output_color;

uniform sampler2D screen_texture;

in vec2 uv;

void main() {
    output_color = texture(screen_texture, uv);
}