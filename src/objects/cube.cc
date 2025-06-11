#include "cube.hh"

#include <vector>

std::vector<float> Cube::get_vector() const { return vector_; }

Cube::Cube(const texture_id_map &map) : look_up_texture_ids_(map) {}

void Cube::add_point(const float x, const float y, const float z, const float u, const float v,
                     const float texture_index) {
    vector_.emplace_back(x);
    vector_.emplace_back(y);
    vector_.emplace_back(z);

    vector_.emplace_back(u);
    vector_.emplace_back(v);

    vector_.emplace_back(texture_index);
}

void Cube::add_face(minimc::math::Vector3 point1, minimc::math::Vector3 point2, minimc::math::Vector3 point3,
                    minimc::math::Vector3 point4, const std::string &cube_type, std::string face_type) {
    if (face_type == "front" || face_type == "back" || face_type == "left" || face_type == "right") {
        if (!look_up_texture_ids_[cube_type].contains(face_type)) {
            face_type = "side";
        }
    }

    const int texture_index = look_up_texture_ids_[cube_type][face_type];

    std::cout << cube_type << " " << face_type << " " << texture_index << std::endl;

    // Upper-left triangle |/
    add_point(point1[0], point1[1], point1[2], 0.0f, 1.0f, texture_index);
    add_point(point2[0], point2[1], point2[2], 0.0f, 0.0f, texture_index);
    add_point(point3[0], point3[1], point3[2], 1.0f, 0.0f, texture_index);

    // Lower-right triangle /|
    add_point(point1[0], point1[1], point1[2], 0.0f, 1.0f, texture_index);
    add_point(point3[0], point3[1], point3[2], 1.0f, 0.0f, texture_index);
    add_point(point4[0], point4[1], point4[2], 1.0f, 1.0f, texture_index);
}

Cube Cube::add_cube_at(const minimc::math::Vector3 &position, const float edge_size, const std::string cube_type) {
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
             minimc::math::Vector3{x + l, y, z}, cube_type, "front");

    // Back face (facing -Z)
    add_face(minimc::math::Vector3{x + l, y, z + l}, minimc::math::Vector3{x + l, y + l, z + l},
             minimc::math::Vector3{x, y + l, z + l}, minimc::math::Vector3{x, y, z + l}, cube_type, "back");

    // Left face (facing -X)
    add_face(minimc::math::Vector3{x, y, z + l}, minimc::math::Vector3{x, y + l, z + l},
             minimc::math::Vector3{x, y + l, z}, minimc::math::Vector3{x, y, z}, cube_type, "left");

    // Right face (facing +X)
    add_face(minimc::math::Vector3{x + l, y, z}, minimc::math::Vector3{x + l, y + l, z},
             minimc::math::Vector3{x + l, y + l, z + l}, minimc::math::Vector3{x + l, y, z + l}, cube_type, "right");

    // Top face (facing +Y)
    add_face(minimc::math::Vector3{x, y + l, z}, minimc::math::Vector3{x, y + l, z + l},
             minimc::math::Vector3{x + l, y + l, z + l}, minimc::math::Vector3{x + l, y + l, z}, cube_type, "top");

    // Bottom face (facing -Y)
    add_face(minimc::math::Vector3{x, y, z + l}, minimc::math::Vector3{x, y, z}, minimc::math::Vector3{x + l, y, z},
             minimc::math::Vector3{x + l, y, z + l}, cube_type, "bottom");

    return *this;
}