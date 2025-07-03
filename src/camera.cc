#include "camera.hh"

namespace minimc {

    Camera::Camera(math::Vector3 origin, math::Vector3 forward, math::Vector3 right, math::Vector3 up) :
        origin(origin), looking_direction(forward), forward(forward), right(right), up(up) {}

    std::unique_ptr<Camera> Camera::make_unique(math::Vector3 origin, math::Vector3 forward, math::Vector3 right,
                                                math::Vector3 up) {
        return std::make_unique<Camera>(origin, forward, right, up);
    }

} // namespace minimc
