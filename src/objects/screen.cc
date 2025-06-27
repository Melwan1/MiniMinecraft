#include "screen.hh"

#include <algorithm>
#include <optional>
#include <vector>

#include "texture_type_enum.hh"

namespace minimc {

    const std::vector<ScreenVertex> &Screen::get_vector() const { return vector_; }

    Screen::Screen(Game *game) : game_(game) {}
    std::unique_ptr<Screen> Screen::make_unique(Game *game) { return std::make_unique<Screen>(game); }

    void Screen::add_point(const float x, const float y, const float z, const float u, const float v,
                           const TextureType texture_type) {
        vector_.emplace_back(x, y, z, u, v, texture_type);
    }

    void Screen::add_face(math::Vector3 point1, math::Vector3 point2, math::Vector3 point3, math::Vector3 point4,
                          TextureType texture_type) {
        // Upper-left triangle |/
        add_point(point3[0], point3[1], point3[2], 1.0f, 0.0f, texture_type);
        add_point(point2[0], point2[1], point2[2], 0.0f, 0.0f, texture_type);
        add_point(point1[0], point1[1], point1[2], 0.0f, 1.0f, texture_type);

        // Lower-right triangle /|
        add_point(point4[0], point4[1], point4[2], 1.0f, 1.0f, texture_type);
        add_point(point3[0], point3[1], point3[2], 1.0f, 0.0f, texture_type);
        add_point(point1[0], point1[1], point1[2], 0.0f, 1.0f, texture_type);

        size_++;
    }

    void Screen::add_rectangle(float left_percent_bound, float width_percent, float up_percent_bound,
                               float height_percent, int layer, TextureType texture_type) {
        float width_begin = left_percent_bound * 2 - 1;
        float width_end = (left_percent_bound + width_percent) * 2 - 1;
        float height_begin = up_percent_bound * 2 - 1;
        float height_end = (up_percent_bound + height_percent) * 2 - 1;

        const float layer_weight = layer * -0.1f;

        add_face({width_begin, height_end, layer_weight}, {width_begin, height_begin, layer_weight},
                 {width_end, height_begin, layer_weight}, {width_end, height_end, layer_weight}, texture_type);
    }

    void Screen::add_screen() {
        // add_face({-1, 1, 0}, {-1, -1, 0}, {1, -1, 0}, {1, 1, 0}, SCREEN);
        add_rectangle(0, 1, 0, 1, 0, SCREEN);
    }

    void Screen::add_hotbar() {
        add_rectangle(0.20f, 0.60f, 0.20f, 0.10f, 1, HOTBAR);
    }

} // namespace minimc
