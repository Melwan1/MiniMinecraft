#include "screen.hh"

#include <vector>

#include "face_type_enum.hh"
#include "hotbar.hh"
#include "texture_type_enum.hh"
#include "textures/texture.hh"

namespace minimc {

    // CONSTRUCTOR

    Screen::Screen(Hotbar *hotbar) : hotbar_(hotbar) {}

    std::unique_ptr<Screen> Screen::make_unique(Hotbar *hotbar) { return std::make_unique<Screen>(hotbar); }

    // GETTER

    const std::vector<ScreenVertex> &Screen::get_vector() const { return vector_; }

    // GEOMETRY ADDING

    void Screen::add_point(const float x, const float y, const float z, const float u, const float v,
                           const TextureType texture_type, const int item_texture_index) {
        vector_.emplace_back(x, y, z, u, v, texture_type, item_texture_index);
    }

    void Screen::add_face(math::Vector3 point1, math::Vector3 point2, math::Vector3 point3, math::Vector3 point4,
                          TextureType texture_type, int item_texture_index) {
        // Upper-left triangle |/
        add_point(point3[0], point3[1], point3[2], 1.0f, 0.0f, texture_type, item_texture_index);
        add_point(point2[0], point2[1], point2[2], 0.0f, 0.0f, texture_type, item_texture_index);
        add_point(point1[0], point1[1], point1[2], 0.0f, 1.0f, texture_type, item_texture_index);

        // Lower-right triangle /|
        add_point(point4[0], point4[1], point4[2], 1.0f, 1.0f, texture_type, item_texture_index);
        add_point(point3[0], point3[1], point3[2], 1.0f, 0.0f, texture_type, item_texture_index);
        add_point(point1[0], point1[1], point1[2], 0.0f, 1.0f, texture_type, item_texture_index);

        size_++;
    }

    void Screen::override_face_with(const int index1, const int index2) {
        static int vertices_per_face = 6;
        for (int i = 0; i < vertices_per_face; ++i) {
            vector_[index1 + i] = vector_[index2 + i];
        }
    };

    void Screen::add_rectangle(float left_percent_bound, float width_percent, float down_percent_bound,
                               float height_percent, int layer, TextureType texture_type, int item_texture_index,
                               bool reverse) {
        float width_begin = left_percent_bound * 2 - 1;
        float width_end = (left_percent_bound + width_percent) * 2 - 1;
        float height_begin = down_percent_bound * 2 - 1;
        float height_end = (down_percent_bound + height_percent) * 2 - 1;

        const float layer_weight = layer * -0.01f;

        if (!reverse) {
            add_face({width_begin, height_end, layer_weight}, {width_begin, height_begin, layer_weight},
                     {width_end, height_begin, layer_weight}, {width_end, height_end, layer_weight}, texture_type,
                     item_texture_index);

        } else {
            add_face({width_end, height_begin, layer_weight}, {width_end, height_end, layer_weight},
                     {width_begin, height_end, layer_weight}, {width_begin, height_begin, layer_weight}, texture_type,
                     item_texture_index);
        }
    }

    bool Screen::add_cube_item(const math::Vector3 &position, const float edge_size, int slot) {
        const float l = edge_size;
        // +x is right
        const float x = position[0];
        // +y is up
        const float y = position[1];
        // -z is front
        const float z = position[2];

        // Clock-wise order for triangle vertices for backface-culling

        // Front face (facing -Z)
        hotbar_->slots[slot].screen_indexes[FRONT] = size_;
        add_face(math::Vector3{x, y, z}, math::Vector3{x, y + l, z}, math::Vector3{x + l, y + l, z},
                 math::Vector3{x + l, y, z}, HOTBAR_CUBE_ITEM, hotbar_->slots[slot].texture_indexes[FRONT]);

        // Back face (facing +Z)
        hotbar_->slots[slot].screen_indexes[BACK] = size_;
        add_face(math::Vector3{x + l, y, z + l}, math::Vector3{x + l, y + l, z + l}, math::Vector3{x, y + l, z + l},
                 math::Vector3{x, y, z + l}, HOTBAR_CUBE_ITEM, hotbar_->slots[slot].texture_indexes[BACK]);

        // Left face (facing -X)
        hotbar_->slots[slot].screen_indexes[LEFT] = size_;
        add_face(math::Vector3{x, y, z + l}, math::Vector3{x, y + l, z + l}, math::Vector3{x, y + l, z},
                 math::Vector3{x, y, z}, HOTBAR_CUBE_ITEM, hotbar_->slots[slot].texture_indexes[LEFT]);

        // Right face (facing +X)
        hotbar_->slots[slot].screen_indexes[RIGHT] = size_;
        add_face(math::Vector3{x + l, y, z}, math::Vector3{x + l, y + l, z}, math::Vector3{x + l, y + l, z + l},
                 math::Vector3{x + l, y, z + l}, HOTBAR_CUBE_ITEM, hotbar_->slots[slot].texture_indexes[RIGHT]);

        // Bottom face (facing -Y)
        hotbar_->slots[slot].screen_indexes[BOTTOM] = size_;
        add_face(math::Vector3{x, y, z + l}, math::Vector3{x, y, z}, math::Vector3{x + l, y, z},
                 math::Vector3{x + l, y, z + l}, HOTBAR_CUBE_ITEM, hotbar_->slots[slot].texture_indexes[BOTTOM]);

        // Top face (facing +Y)
        hotbar_->slots[slot].screen_indexes[TOP] = size_;
        add_face(math::Vector3{x, y + l, z}, math::Vector3{x, y + l, z + l}, math::Vector3{x + l, y + l, z + l},
                 math::Vector3{x + l, y + l, z}, HOTBAR_CUBE_ITEM, hotbar_->slots[slot].texture_indexes[TOP]);

        return true;
    }

    // GEOMETRY UPDATING

    void Screen::update_position(const float x, const float y, const float z, const int index,
                                 const int item_texture_index) {
        ScreenVertex vertex = vector_[index];
        vertex.x = x;
        vertex.y = y;
        vertex.z = z;
        vertex.item_texture_index = item_texture_index;
        vector_[index] = vertex;
    }

    void Screen::update_face(math::Vector3 point1, math::Vector3 point2, math::Vector3 point3, math::Vector3 point4,
                             int index, const int item_texture_index) {
        // Upper-left triangle |/
        update_position(point3[0], point3[1], point3[2], index, item_texture_index);
        update_position(point2[0], point2[1], point2[2], index + 1, item_texture_index);
        update_position(point1[0], point1[1], point1[2], index + 2, item_texture_index);

        // Lower-right triangle /|
        update_position(point4[0], point4[1], point4[2], index + 3, item_texture_index);
        update_position(point3[0], point3[1], point3[2], index + 4, item_texture_index);
        update_position(point1[0], point1[1], point1[2], index + 5, item_texture_index);
    }

    void Screen::update_rectangle(float left_percent_bound, float width_percent, float down_percent_bound,
                                  float height_percent, int layer, int index, int item_texture_index, bool reverse) {
        float width_begin = left_percent_bound * 2 - 1;
        float width_end = (left_percent_bound + width_percent) * 2 - 1;
        float height_begin = down_percent_bound * 2 - 1;
        float height_end = (down_percent_bound + height_percent) * 2 - 1;

        const float layer_weight = layer * -0.01f;

        if (!reverse) {
            update_face({width_begin, height_end, layer_weight}, {width_begin, height_begin, layer_weight},
                        {width_end, height_begin, layer_weight}, {width_end, height_end, layer_weight}, index,
                        item_texture_index);
        } else {
            update_face({width_end, height_begin, layer_weight}, {width_end, height_end, layer_weight},
                        {width_begin, height_end, layer_weight}, {width_begin, height_begin, layer_weight}, index,
                        item_texture_index);
        }
    }

    void Screen::reset() {
        vector_.clear();
        size_ = 0;
    }

    // SCREEN

    void Screen::add_screen() {
        // add_face({-1, 1, 0}, {-1, -1, 0}, {1, -1, 0}, {1, 1, 0}, SCREEN);
        add_rectangle(0, 1, 0, 1, 0, SCREEN, -1);
    }

    // HOTBAR

    void Screen::add_hotbar(float aspect_ratio) {
        // Aspect ratio of the hotbar texture
        const float hotbar_aspect_ratio = hotbar_->hotbar_texture->get_width() / hotbar_->hotbar_texture->get_height();
        // Percent of screen size from the bottom
        const float down_percent_bound = 0.01f;
        // Percent of screen size from the width
        const float width_percent = 0.35f;
        // The rest is calculated to respect the aspect ratio of the hotbar
        const float height_percent = width_percent / hotbar_aspect_ratio * aspect_ratio;

        add_rectangle((1 - width_percent) / 2, width_percent, down_percent_bound, height_percent, 1, HOTBAR, -1);
    }

    // HOTBAR SELECTION

    void Screen::add_hotbar_selection_slot(float aspect_ratio, unsigned int slot) {
        hotbar_id_ = size_;

        add_rectangle(0, 0, 0, 0, 2, HOTBAR_SELECTION, 0);
        update_hotbar_selection_slot(aspect_ratio, slot);
    }

    void Screen::update_hotbar_selection_slot(float aspect_ratio, unsigned int slot) {
        // Aspect ratio of the hotbar texture
        const float hotbar_aspect_ratio = hotbar_->hotbar_texture->get_width() / hotbar_->hotbar_texture->get_height();

        // Aspect ratio of the hotbar selection texture
        const float hotbar_selection_aspect_ratio = 1;
        // hotbar_selection_texture->get_width() / hotbar_selection_texture->get_height();

        // Percent of screen size from the bottom
        const float down_percent_bound = 0.01f;
        // Percent of screen size from the width
        const float width_percent = 0.35f;
        // The rest is calculated to respect the aspect ratio of the hotbar
        const float height_percent = width_percent / hotbar_aspect_ratio * aspect_ratio / hotbar_selection_aspect_ratio;
        const float width_selected = width_percent * hotbar_selection_aspect_ratio / 9.0f * 1.1f;

        update_rectangle((1 - width_percent) / 2.0f + (width_percent / 9.0f * 0.99f) * static_cast<float>(slot),
                         width_selected, down_percent_bound, height_percent / hotbar_selection_aspect_ratio, 2,
                         hotbar_id_ * 6, -1);
    }

    // HOTBAR ITEM

    void Screen::add_hotbar_item_slots(float aspect_ratio) {
        for (int i = 0; i < 9; i++) {
            add_hotbar_item_slot(aspect_ratio, i);
        }
    }

    void Screen::add_hotbar_item_slot(float aspect_ratio, unsigned int slot) {
        if (hotbar_->slots[slot].number == 0) {
            return;
        }

        if (hotbar_->slots[slot].is_block) {
            return add_hotbar_item_cube_slot(aspect_ratio, slot);
        }
        return add_hotbar_item_flat_slot(aspect_ratio, slot);
    }

    void Screen::update_hotbar_item_slot(float aspect_ratio, unsigned int slot) {
        if (hotbar_->slots[slot].number == 0) {
            return;
        }

        if (hotbar_->slots[slot].is_block) {
            return update_hotbar_item_cube_slot(aspect_ratio, slot);
        }
        return update_hotbar_item_flat_slot(aspect_ratio, slot);
    }

    void Screen::delete_hotbar_item_slot(unsigned int hotbar_slot) {
        int number_of_faces_to_delete;
        if (hotbar_->slots[hotbar_slot].is_block) {
            number_of_faces_to_delete = 6;
            hotbar_->slots[hotbar_slot].block = NO_BLOCK;
        } else {
            number_of_faces_to_delete = 1;
            hotbar_->slots[hotbar_slot].item = NO_ITEM;
        }

        std::vector<int> last_indexes;
        for (int i = 0; i < number_of_faces_to_delete; i++) {
            last_indexes.push_back(size_ - 1 - i);
        }

        // Swap the lasts objects with the faces of the item (1 for flat item or 6 for cube item)
        for (int &screen_index: hotbar_->slots[hotbar_slot].screen_indexes) {
            for (auto last_index_iterator = last_indexes.begin(); last_index_iterator != last_indexes.end();
                 ++last_index_iterator) {

                if (*last_index_iterator != screen_index) {
                    override_face_with(screen_index, *last_index_iterator);

                    last_indexes.erase(last_index_iterator);
                    break;
                }
            }

            screen_index = -1;
        }
    }

    // HOTBAR FLAT ITEM

    void Screen::add_hotbar_item_flat_slot(float aspect_ratio, unsigned int slot) {
        hotbar_->slots[slot].screen_indexes[0] = size_;

        add_rectangle(0, 0, 0, 0, 3, HOTBAR_FLAT_ITEM, -1, true);
        update_hotbar_item_flat_slot(aspect_ratio, slot);
    }

    void Screen::update_hotbar_item_flat_slot(float aspect_ratio, unsigned int slot) {
        // Aspect ratio of the hotbar texture
        const float hotbar_aspect_ratio = hotbar_->hotbar_texture->get_width() / hotbar_->hotbar_texture->get_height();

        constexpr float length_percent_of_slot = 0.60f;
        constexpr float border_length_percent_of_slot = (1 - length_percent_of_slot) / 2;

        // Percent of screen size from the bottom
        const float down_percent_bound = 0.01f;
        // Percent of screen size from the width
        const float width_percent = 0.35f;
        // The rest is calculated to respect the aspect ratio of the hotbar

        const float height_percent = width_percent / hotbar_aspect_ratio * aspect_ratio;
        const float width_selected = width_percent / 9.0f * 1.1f;
        const float left_percent_bound = (1 - width_percent) / 2.0f +
                                         (width_percent / 9.0f * 0.99f) * static_cast<float>(slot) +
                                         width_selected * border_length_percent_of_slot;

        update_rectangle(left_percent_bound, width_selected * length_percent_of_slot,
                         down_percent_bound + height_percent * border_length_percent_of_slot,
                         height_percent * length_percent_of_slot, 3, hotbar_->slots[slot].screen_indexes[0] * 6,
                         hotbar_->slots[slot].texture_indexes[0], true);
    }

    // HOTBAR CUBE ITEM

    void Screen::add_hotbar_item_cube_slot(float aspect_ratio, unsigned int slot) {
        (void) aspect_ratio;
        (void) slot;

        // Aspect ratio of the hotbar texture
        const float hotbar_aspect_ratio = hotbar_->hotbar_texture->get_width() / hotbar_->hotbar_texture->get_height();

        constexpr float length_percent_of_slot = 0.60f;
        constexpr float border_length_percent_of_slot = (1 - length_percent_of_slot) / 2;

        // Percent of screen size from the bottom
        const float down_percent_bound = 0.01f;
        // Percent of screen size from the width
        const float width_percent = 0.35f;
        // The rest is calculated to respect the aspect ratio of the hotbar

        const float height_percent = width_percent / hotbar_aspect_ratio * aspect_ratio;
        const float width_selected = width_percent / 9.0f * 1.1f;
        const float left_percent_bound = (1 - width_percent) / 2.0f +
                                         (width_percent / 9.0f * 0.99f) * static_cast<float>(slot) +
                                         width_selected * border_length_percent_of_slot;

        add_cube_item(math::Vector3({left_percent_bound,
                                     down_percent_bound + height_percent * border_length_percent_of_slot, 0}),
                      width_selected, slot);
    }

    void Screen::update_hotbar_item_cube_slot(float aspect_ratio, unsigned int slot) {
        (void) aspect_ratio;
        (void) slot;
    }

    // CROSSHAIR

    void Screen::add_crosshair(int window_width, int window_height, float last_x, float last_y) {

        crosshair_id_ = size_;

        add_rectangle(0, 0, 0, 0, 5, CROSSHAIR, 0);
        update_crosshair(window_width, window_height, last_x, last_y);
    }

    void Screen::update_crosshair(int window_width, int window_height, float last_x, float last_y) {
        const auto window_width_float = static_cast<float>(window_width);
        const auto window_height_float = static_cast<float>(window_height);
        const float aspect_ratio = window_width_float / window_height_float;

        const int x = (static_cast<int>(last_x) % window_width);
        const int y = window_height - (static_cast<int>(last_y) % window_height);

        float width = 0.05;
        float height = 0.05;

        if (aspect_ratio < 1.0f) {
            width = width / aspect_ratio;
        } else {
            height = height * aspect_ratio;
        }

        const float x_percent = static_cast<float>(x) / window_width_float - width / 2;
        const float y_percent = static_cast<float>(y) / window_height_float - height / 2;

        update_rectangle(x_percent, width, y_percent, height, 5, crosshair_id_ * 6, -1);
    }

} // namespace minimc
