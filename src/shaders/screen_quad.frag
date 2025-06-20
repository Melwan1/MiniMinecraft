#version 410 core

layout (location = 0) out vec4 output_color;

uniform sampler2D screen_texture;
uniform int window_width;
uniform int window_height;

in vec2 uv;

void main() {
    vec4 cursor_color;

    int pixel_x = abs(int(uv.x * window_width) - window_width / 2);
    int pixel_y = abs(int(uv.y * window_height) - window_height / 2);

    if (max(pixel_x, pixel_y) <= 8 && (pixel_x <= 1 || pixel_y <= 1))
    {
        cursor_color = vec4(0.5, 0.5, 0.5, 0);
    } else {
        cursor_color = vec4(0, 0, 0, 0);
    }

    output_color = texture(screen_texture, uv) + cursor_color;
}