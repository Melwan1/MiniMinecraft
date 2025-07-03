#version 410 core

in vec2 tex_coord_frag;

uniform sampler2D font_texture;

out vec4 FragColor;

void main() {

    vec4 texture_sampled = texture(font_texture, tex_coord_frag);
//    texture_sampled.a += 0.9;

//    float alpha = texture_sampled.a;
//    if (alpha < 0.1) {
//        discard;
//    }
    FragColor = vec4(texture_sampled.rgb, alpha);
}