#version 410 core

in vec2 TexCoord;

uniform sampler2D fontTexture;
uniform vec3 textColor;

out vec4 FragColor;

void main() {

    float alpha = texture(fontTexture, TexCoord).r // red canal is used for alpha
    if (alpha < 0.1) {
        discard;
    }
    FragColor = vec4(textColor, alpha);
}