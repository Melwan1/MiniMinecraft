#version 410 core

layout (location = 0) in vec2 position;
layout (location = 2) in vec2 tex_coord_vert;

uniform mat4 projection;
uniform float scale;

out vec2 tex_coord_frag;

void main() {

    gl_Position = projection * vec4(position, 0.0, 1.0);
    tex_coord_frag = tex_coord_vert;
}
