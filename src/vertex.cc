#include "vertex.hh"

namespace minimc {

    Vertex::Vertex(const float x, const float y, const float z, const float cube_x, const float cube_y,
                   const float cube_z, const float u, const float v, const int texture_index, const int face_type) :
        x(x), y(y), z(z), cube_x(cube_x), cube_y(cube_y), cube_z(cube_z), u(u), v(v), texture_index(texture_index),
        face_type(face_type) {};

}
