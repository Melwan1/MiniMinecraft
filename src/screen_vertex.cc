#include "screen_vertex.hh"

namespace minimc {

    ScreenVertex::ScreenVertex(float x, float y, float z, float u, float v, TextureType texture_type) :
        x(x), y(y), z(z), u(u), v(v), texture_type(texture_type) {}

} // namespace minimc
