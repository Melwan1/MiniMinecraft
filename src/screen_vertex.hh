#pragma once

#include "objects/texture_type_enum.hh"

namespace minimc {

    struct ScreenVertex {
        float x, y, z;
        float u, v;
        TextureType texture_type;

        ScreenVertex() = default;
        ScreenVertex(float x, float y, float z, float u, float v, TextureType texture_type);
    };

} // namespace minimc
