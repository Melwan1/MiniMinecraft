#pragma once

namespace minimc {

    struct Character {

        float x, y;
        float width, height;
        int pixel_width, pixel_height;

        Character() = default;
        Character(float x, float y, float width, float height, int pixel_width, int pixel_height);
    };

} // namespace minimc
