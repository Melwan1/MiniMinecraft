#version 410 core

layout (location = 0) in vec2 position;
layout (location = 2) in vec2 texCoord;

uniform mat4 projection;
uniform vec2 player_position;
uniform float scale;

out vec2 TexCoord;

void main() {

    vec2 worldPos = position * scale + player_position;
    gl_Position = projection * vec4(worldPos, 0.0, 1.0);
    TexCoord = texCoord;
}
