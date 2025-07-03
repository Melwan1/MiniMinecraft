#version 410 core

uniform mat4 projection_matrix;
uniform mat4 model_projection_matrix;

layout (location = 0) in vec3 position;
layout (location = 1) in vec3 cube_position;
layout (location = 2) in vec2 texture_coord;
layout (location = 3) in int texture_ind;
layout (location = 4) in int face_type;

out vec2 uv;
flat out vec3 cube_pos;
flat out int texture_index;
flat out int object_face_type;

void main() {
    gl_Position = projection_matrix * model_projection_matrix * vec4(position, 1.0);
    uv = texture_coord;
    cube_pos = cube_position;
    texture_index = texture_ind;
    object_face_type = face_type;
}
