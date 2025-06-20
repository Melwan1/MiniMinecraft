#pragma once

namespace minimc {

    struct Vertex {
        float x, y, z;
        float cube_x, cube_y, cube_z;
        float u, v;
        int texture_index;
        int face_type;

        Vertex() = default;
        Vertex(const Vertex &other) = default;
        Vertex(float x, float y, float z, float cube_x, float cube_y, float cube_z, float u, float v, int texture_index,
               int face_type);
    };

} // namespace minimc
