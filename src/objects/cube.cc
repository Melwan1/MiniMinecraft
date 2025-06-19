#include "cube.hh"

#include <vector>

std::vector<Vertex> Cube::get_vector() const { return vector_; }

Cube::Cube(const texture_id_map &map) : look_up_texture_ids_(map) {}

void Cube::add_point(const float x, const float y, const float z, const float u, const float v, const int texture_index,
                     const FaceType face_type) {
    vector_.emplace_back(x, y, z, position_[0], position_[1], position_[2], u, v, texture_index, face_type);
}
void Cube::add_face(minimc::math::Vector3 point1, minimc::math::Vector3 point2, minimc::math::Vector3 point3,
                    minimc::math::Vector3 point4, const BlockName cube_type, const FaceType initial_face_type) {

    FaceType face_type = initial_face_type;
    int texture_index;
    if (cube_type == NO_BLOCK && face_type == NO_FACE) {
        texture_index = 0;
    } else {
        if (!look_up_texture_ids_[cube_type].contains(face_type)) {
            if (face_type == FRONT || face_type == BACK || face_type == LEFT || face_type == RIGHT) {
                if (look_up_texture_ids_[cube_type].contains(SIDE)) {
                    face_type = SIDE;
                } else {
                    face_type = ALL;
                }
            } else {
                face_type = ALL;
            }
        }
        texture_index = look_up_texture_ids_[cube_type][face_type];
    }

    // Upper-left triangle |/
    add_point(point1[0], point1[1], point1[2], 0.0f, 1.0f, texture_index, initial_face_type);
    add_point(point2[0], point2[1], point2[2], 0.0f, 0.0f, texture_index, initial_face_type);
    add_point(point3[0], point3[1], point3[2], 1.0f, 0.0f, texture_index, initial_face_type);

    // Lower-right triangle /|
    add_point(point1[0], point1[1], point1[2], 0.0f, 1.0f, texture_index, initial_face_type);
    add_point(point3[0], point3[1], point3[2], 1.0f, 0.0f, texture_index, initial_face_type);
    add_point(point4[0], point4[1], point4[2], 1.0f, 1.0f, texture_index, initial_face_type);
}

void Cube::add_cube_at(const minimc::math::Vector3 &position, const float edge_size, const BlockName cube_type) {
    position_ = position;

    const float l = edge_size;
    // +x is right
    const float x = position[0];
    // +y is up
    const float y = position[1];
    // -z is front
    const float z = position[2];

    // Clock-wise order for triangle vertices for backface-culling

    // Front face (facing +Z)
    add_face(minimc::math::Vector3{x, y, z}, minimc::math::Vector3{x, y + l, z}, minimc::math::Vector3{x + l, y + l, z},
             minimc::math::Vector3{x + l, y, z}, cube_type, FRONT);

    // Back face (facing -Z)
    add_face(minimc::math::Vector3{x + l, y, z + l}, minimc::math::Vector3{x + l, y + l, z + l},
             minimc::math::Vector3{x, y + l, z + l}, minimc::math::Vector3{x, y, z + l}, cube_type, BACK);

    // Left face (facing -X)
    add_face(minimc::math::Vector3{x, y, z + l}, minimc::math::Vector3{x, y + l, z + l},
             minimc::math::Vector3{x, y + l, z}, minimc::math::Vector3{x, y, z}, cube_type, LEFT);

    // Right face (facing +X)
    add_face(minimc::math::Vector3{x + l, y, z}, minimc::math::Vector3{x + l, y + l, z},
             minimc::math::Vector3{x + l, y + l, z + l}, minimc::math::Vector3{x + l, y, z + l}, cube_type, RIGHT);

    // Top face (facing +Y)
    add_face(minimc::math::Vector3{x, y + l, z}, minimc::math::Vector3{x, y + l, z + l},
             minimc::math::Vector3{x + l, y + l, z + l}, minimc::math::Vector3{x + l, y + l, z}, cube_type, TOP);

    // Bottom face (facing -Y)
    add_face(minimc::math::Vector3{x, y, z + l}, minimc::math::Vector3{x, y, z}, minimc::math::Vector3{x + l, y, z},
             minimc::math::Vector3{x + l, y, z + l}, cube_type, BOTTOM);

    id_++;
}
