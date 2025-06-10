#pragma once

#include <vector>

#include "math/vector.hh"

class Cube {
private:
    minimc::math::Vector3 position_;
    //float edge_size_;
    std::vector<float> vector_ = {};

public:
    std::vector<float> get_vector() const;

    Cube(minimc::math::Vector3 position /*, float edge_size */);

    void add_point(float x, float y, float z, float u, float v);
    void add_face(minimc::math::Vector3 point1, minimc::math::Vector3 point2, minimc::math::Vector3 point3,
                  minimc::math::Vector3 point4);
    Cube add_cube_at(const minimc::math::Vector3 &position, float edge_size);

    static Cube make_cube_at(const minimc::math::Vector3 &position, float edge_size);
};
