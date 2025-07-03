#version 410 core

in vec2 tex_coord_frag;

uniform sampler2D text_texture;

out vec4 FragColor;

void main() {

    vec4 texture_sampled = texture(text_texture, tex_coord_frag);
    float alpha = texture_sampled.r;
    if (alpha < 0.1) {
        discard;
    }
    FragColor = vec4(texture_sampled.rgb, alpha);
}