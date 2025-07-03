#include "vertex.hh"

#include <objects/face_type_enum.hh>

namespace minimc {

    Vertex::Vertex(const float x, const float y, const float z, const float cube_x, const float cube_y,
                   const float cube_z, const float u, const float v, const int texture_index, const int face_type) :
        x(x), y(y), z(z), cube_x(cube_x), cube_y(cube_y), cube_z(cube_z), u(u), v(v), texture_index(texture_index),
        face_type(face_type) {};

    std::ostream &operator<<(std::ostream &ostr, const Vertex &vertex) {
        return ostr << "Vertex position: (" << vertex.x << ", " << vertex.y << ", " << vertex.z << "), cube position: ("
                    << vertex.cube_x << ", " << vertex.cube_y << ", " << vertex.cube_z << "), texture mapping: ("
                    << vertex.u << ", " << vertex.v << "), texture index: " << vertex.texture_index
                    << ", face_type: " << static_cast<FaceType>(vertex.face_type);
    }

} // namespace minimc
