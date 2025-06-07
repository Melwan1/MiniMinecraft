#include "cube.hh"

#include <vector>

std::vector<float> Cube::make_cube_at(const minimc::math::Vector3 &start_point) {
    constexpr float half = 0.5f;

    const float cx = start_point[0] + half;
    const float cy = start_point[1] + half;
    const float cz = start_point[2] + half;

    const std::vector<float> cube_vector = {
        // Front face
        cx - half, cy - half, cz + half,
        cx + half, cy - half, cz + half,
        cx + half, cy + half, cz + half,
        cx + half, cy + half, cz + half,
        cx - half, cy + half, cz + half,
        cx - half, cy - half, cz + half,

        // Back face
        cx - half, cy - half, cz - half,
        cx - half, cy + half, cz - half,
        cx + half, cy + half, cz - half,
        cx + half, cy + half, cz - half,
        cx + half, cy - half, cz - half,
        cx - half, cy - half, cz - half,

        // Left face
        cx - half, cy - half, cz - half,
        cx - half, cy - half, cz + half,
        cx - half, cy + half, cz + half,
        cx - half, cy + half, cz + half,
        cx - half, cy + half, cz - half,
        cx - half, cy - half, cz - half,

        // Right face
        cx + half, cy - half, cz - half,
        cx + half, cy + half, cz - half,
        cx + half, cy + half, cz + half,
        cx + half, cy + half, cz + half,
        cx + half, cy - half, cz + half,
        cx + half, cy - half, cz - half,

        // Top face
        cx - half, cy + half, cz - half,
        cx - half, cy + half, cz + half,
        cx + half, cy + half, cz + half,
        cx + half, cy + half, cz + half,
        cx + half, cy + half, cz - half,
        cx - half, cy + half, cz - half,

        // Bottom face
        cx - half, cy - half, cz - half,
        cx + half, cy - half, cz - half,
        cx + half, cy - half, cz + half,
        cx + half, cy - half, cz + half,
        cx - half, cy - half, cz + half,
        cx - half, cy - half, cz - half,
    };

    // auto* cube_ptr = new GLfloat[vector.size()];
    //
    // for (unsigned i = 0; i < vector.size(); i++) {
    //     cube_ptr[i] = vector[i];
    //     std::cout << cube_ptr[i] << " ";
    // }
    // std::cout << std::endl;

    return cube_vector;
}
