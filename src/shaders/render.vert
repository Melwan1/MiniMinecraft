#version 410 core

uniform vec4 vColor;
uniform mat4 projection_matrix;
uniform mat4 model_projection_matrix;

layout (location = 0) in vec3 position;
layout (location = 1) in vec2 texture_coord;
layout (location = 2) in int texture_ind;
layout (location = 3) in int id;

out vec2 uv;
flat out int texture_index;
flat out int object_id;

void main() {
    gl_Position = projection_matrix * model_projection_matrix * vec4(position, 1.0);
    uv = texture_coord;
    texture_index = texture_ind;
    object_id = id;
}
