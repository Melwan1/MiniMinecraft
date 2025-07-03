#include "screen_vertex.hh"

namespace minimc {

    ScreenVertex::ScreenVertex(float x, float y, float z, float u, float v, TextureType texture_type,
                               int item_texture_index, float center_x, float center_y, float center_z) :
        x(x), y(y), z(z), u(u), v(v), texture_type(texture_type), item_texture_index(item_texture_index),
        center_x(center_x), center_y(center_y), center_z(center_z) {}

} // namespace minimc
