#version 410 core

in vec2 TexCoord;

uniform sampler2D font_texture;
uniform vec3 text_color;

out vec4 FragColor;

void main() {

    float alpha = texture(fontTexture, tex_coord).r // red canal is used for alpha
    if (alpha < 0.1) {
        discard;
    }
    FragColor = vec4(text_color, alpha);
}