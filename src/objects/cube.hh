#pragma once

#include <vector>

#include "GL/gl.h"
#include "math/vector.hh"

class Cube {
public:
    static std::vector<float> make_cube_at(const minimc::math::Vector3 &start_point);
};
