#include "screen.hh"

#include <algorithm>
#include <optional>
#include <vector>

#include "texture_type_enum.hh"
#include "textures/texture.hh"

namespace minimc {

    const std::vector<ScreenVertex> &Screen::get_vector() const { return vector_; }

    std::unique_ptr<Screen> Screen::make_unique() { return std::make_unique<Screen>(); }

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

    void Screen::add_rectangle(float left_percent_bound, float width_percent, float down_percent_bound,
                               float height_percent, int layer, TextureType texture_type) {
        float width_begin = left_percent_bound * 2 - 1;
        float width_end = (left_percent_bound + width_percent) * 2 - 1;
        float height_begin = down_percent_bound * 2 - 1;
        float height_end = (down_percent_bound + height_percent) * 2 - 1;

        const float layer_weight = layer * -0.01f;

        add_face({width_begin, height_end, layer_weight}, {width_begin, height_begin, layer_weight},
                 {width_end, height_begin, layer_weight}, {width_end, height_end, layer_weight}, texture_type);
    }

    void Screen::add_screen() {
        // add_face({-1, 1, 0}, {-1, -1, 0}, {1, -1, 0}, {1, 1, 0}, SCREEN);
        add_rectangle(0, 1, 0, 1, 0, SCREEN);
    }

    void Screen::add_hotbar(float aspect_ratio, Texture *hotbar_texture) {
        // Aspect ratio of the hotbar texture
        const float hotbar_aspect_ratio = hotbar_texture->get_width() / hotbar_texture->get_height();
        // Percent of screen size from the bottom
        const float down_percent_bound = 0.01f;
        // Percent of screen size from the width
        const float width_percent = 0.35f;
        // The rest is calculated to respect the aspect ratio of the hotbar
        const float height_percent = width_percent / hotbar_aspect_ratio * aspect_ratio;

        add_rectangle((1 - width_percent) / 2, width_percent, down_percent_bound, height_percent, 1, HOTBAR);
    }

    void Screen::add_hotbar_selection_slot(float aspect_ratio, Texture *hotbar_texture,
                                           Texture *hotbar_selection_texture, unsigned int slot) {
        // Aspect ratio of the hotbar texture
        const float hotbar_aspect_ratio = hotbar_texture->get_width() / hotbar_texture->get_height();

        // Aspect ratio of the hotbar selection texture
        const float hotbar_selection_aspect_ratio =
                hotbar_selection_texture->get_width() / hotbar_selection_texture->get_height();

        // Percent of screen size from the bottom
        const float down_percent_bound = 0.01f;
        // Percent of screen size from the width
        const float width_percent = 0.35f;
        // The rest is calculated to respect the aspect ratio of the hotbar
        const float height_percent = width_percent / hotbar_aspect_ratio * aspect_ratio / hotbar_selection_aspect_ratio;
        const float width_selected = width_percent * hotbar_selection_aspect_ratio / 9.0f * 1.1f;

        hotbar_id_ = size_;

        add_rectangle((1 - width_percent) / 2.0f + (width_percent / 9.0f * 0.99f) * static_cast<float>(slot),
                      width_selected, down_percent_bound, height_percent / hotbar_selection_aspect_ratio, 2,
                      HOTBAR_SELECTION);
    }

    void Screen::change_position(const float x, const float y, const float z, const int index) {
        ScreenVertex vertex = vector_[index];
        vertex.x = x;
        vertex.y = y;
        vertex.z = z;
        vector_[index] = vertex;
    }

    void Screen::change_face(math::Vector3 point1, math::Vector3 point2, math::Vector3 point3, math::Vector3 point4,
                             int id) {
        // Upper-left triangle |/
        change_position(point3[0], point3[1], point3[2], id);
        change_position(point2[0], point2[1], point2[2], id + 1);
        change_position(point1[0], point1[1], point1[2], id + 2);

        // Lower-right triangle /|
        change_position(point4[0], point4[1], point4[2], id + 3);
        change_position(point3[0], point3[1], point3[2], id + 4);
        change_position(point1[0], point1[1], point1[2], id + 5);
    }

    void Screen::change_rectangle(float left_percent_bound, float width_percent, float down_percent_bound,
                                  float height_percent, int layer, int index) {
        float width_begin = left_percent_bound * 2 - 1;
        float width_end = (left_percent_bound + width_percent) * 2 - 1;
        float height_begin = down_percent_bound * 2 - 1;
        float height_end = (down_percent_bound + height_percent) * 2 - 1;

        const float layer_weight = layer * -0.01f;

        change_face({width_begin, height_end, layer_weight}, {width_begin, height_begin, layer_weight},
                    {width_end, height_begin, layer_weight}, {width_end, height_end, layer_weight}, index);
    }


    void Screen::change_hotbar_selection_slot(float aspect_ratio, Texture *hotbar_texture,
                                              Texture *hotbar_selection_texture, unsigned int slot) {
        // Aspect ratio of the hotbar texture
        const float hotbar_aspect_ratio = hotbar_texture->get_width() / hotbar_texture->get_height();

        // Aspect ratio of the hotbar selection texture
        const float hotbar_selection_aspect_ratio =
                hotbar_selection_texture->get_width() / hotbar_selection_texture->get_height();

        // Percent of screen size from the bottom
        const float down_percent_bound = 0.01f;
        // Percent of screen size from the width
        const float width_percent = 0.35f;
        // The rest is calculated to respect the aspect ratio of the hotbar
        const float height_percent = width_percent / hotbar_aspect_ratio * aspect_ratio / hotbar_selection_aspect_ratio;
        const float width_selected = width_percent * hotbar_selection_aspect_ratio / 9.0f * 1.1f;

        change_rectangle((1 - width_percent) / 2.0f + (width_percent / 9.0f * 0.99f) * static_cast<float>(slot),
                         width_selected, down_percent_bound, height_percent / hotbar_selection_aspect_ratio, 2,
                         hotbar_id_ * 6);
    }

    void Screen::reset() {
        vector_.clear();
        size_ = 0;
    }

} // namespace minimc
