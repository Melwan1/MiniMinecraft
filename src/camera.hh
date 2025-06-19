#pragma once

#include "math/vector.hh"

namespace minimc {

    struct Camera {
        math::Vector3 origin = {0.5f, 0.5f, -0.5f};
        math::Vector3 looking_direction = {0.0f, 0.0f, 1.0f};
        math::Vector3 forward = {0.0f, 0.0f, -1.0f};
        math::Vector3 right = {1.0f, 0.0f, 0.0f};
        math::Vector3 up = {0.0f, 1.0f, 0.0f};

        float yaw = 0.0f; // rotation around Y
        float pitch = 0.0f; // rotation around X
    };

} // namespace minimc
