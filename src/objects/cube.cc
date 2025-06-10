#include "cube.hh"

#include <vector>

Cube::Cube(const minimc::math::Vector3 position /*, const float edge_size */) : position_{position} /*, edge_size_{edge_size} */ {}

std::vector<float> Cube::get_vector() const { return vector_; }

void Cube::add_point(const float x, const float y, const float z, const float u, const float v) {
    vector_.emplace_back(x);
    vector_.emplace_back(y);
    vector_.emplace_back(z);
    vector_.emplace_back(u);
    vector_.emplace_back(v);
}

void Cube::add_face(minimc::math::Vector3 point1, minimc::math::Vector3 point2, minimc::math::Vector3 point3,
                    minimc::math::Vector3 point4) {
    // Upper-left triangle |/
    add_point(point1[0], point1[1], point1[2], 0.0f, 1.0f);
    add_point(point2[0], point2[1], point2[2], 0.0f, 0.0f);
    add_point(point3[0], point3[1], point3[2], 1.0f, 0.0f);

    // Lower-right triangle /|
    add_point(point1[0], point1[1], point1[2], 0.0f, 1.0f);
    add_point(point3[0], point3[1], point3[2], 1.0f, 0.0f);
    add_point(point4[0], point4[1], point4[2], 1.0f, 1.0f);
}

Cube Cube::add_cube_at(const minimc::math::Vector3 &position, const float edge_size) {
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
             minimc::math::Vector3{x + l, y, z});

    // Back face (facing -Z)
    add_face(minimc::math::Vector3{x + l, y, z + l}, minimc::math::Vector3{x + l, y + l, z + l},
             minimc::math::Vector3{x, y + l, z + l}, minimc::math::Vector3{x, y, z + l});

    // Left face (facing -X)
    add_face(minimc::math::Vector3{x, y, z + l}, minimc::math::Vector3{x, y + l, z + l},
             minimc::math::Vector3{x, y + l, z}, minimc::math::Vector3{x, y, z});

    // Right face (facing +X)
    add_face(minimc::math::Vector3{x + l, y, z}, minimc::math::Vector3{x + l, y + l, z},
             minimc::math::Vector3{x + l, y + l, z + l}, minimc::math::Vector3{x + l, y, z + l});

    // Top face (facing +Y)
    add_face(minimc::math::Vector3{x, y + l, z}, minimc::math::Vector3{x, y + l, z + l},
             minimc::math::Vector3{x + l, y + l, z + l}, minimc::math::Vector3{x + l, y + l, z});

    // Bottom face (facing -Y)
    add_face(minimc::math::Vector3{x, y, z + l}, minimc::math::Vector3{x, y, z}, minimc::math::Vector3{x + l, y, z},
             minimc::math::Vector3{x + l, y, z + l});

    return *this;
}

Cube Cube::make_cube_at(const minimc::math::Vector3 &position, const float edge_size) {
    Cube cube(position /*, edge_size */);

    cube.add_cube_at(position, edge_size);

    return cube;
}
