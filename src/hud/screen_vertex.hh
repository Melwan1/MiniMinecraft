#pragma once

#include "texture_type_enum.hh"

namespace minimc {

    struct ScreenVertex {
        float x, y, z;
        float u, v;
        TextureType texture_type;
        int item_texture_index;
        float center_x, center_y, center_z;

        ScreenVertex() = default;
        ScreenVertex(float x, float y, float z, float u, float v, TextureType texture_type, int item_texture_index,
                     float center_x, float center_y, float center_z);
    };

} // namespace minimc
