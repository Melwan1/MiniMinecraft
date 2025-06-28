#pragma once

#include <GL/glew.h>
#include <map>
#include <memory>
#include <optional>
#include <vector>
#include "block_name_enum.hh"
#include "face_type_enum.hh"
#include "hotbar.hh"
#include "screen_vertex.hh"

#include "math/vector.hh"
#include "textures/texture.hh"
#include "vertex.hh"

namespace minimc {
    class Screen {
    public:
        Screen(Hotbar *hotbar);
        static std::unique_ptr<Screen> make_unique(Hotbar *hotbar);

        const std::vector<ScreenVertex> &get_vector() const;

        void add_point(float x, float y, float z, float u, float v, TextureType texture_type, int item_texture_index);
        void add_face(math::Vector3 point1, math::Vector3 point2, math::Vector3 point3, math::Vector3 point4,
                      TextureType texture_type, int item_texture_index);
        void add_rectangle(float left_percent_bound, float width_percent, float down_percent_bound,
                           float height_percent, int layer, TextureType texture_type, int item_texture_index,
                           bool reverse = false);

        // SCREEN
        void add_screen();

        // HOTBAR
        void add_hotbar(float aspect_ratio);
        void add_hotbar_selection_slot(float aspect_ratio, unsigned int slot);

        void update_position(float x, float y, float z, int index, int item_texture_index);
        void update_face(math::Vector3 point1, math::Vector3 point2, math::Vector3 point3, math::Vector3 point4,
                         int index, int item_texture_index);
        void update_rectangle(float left_percent_bound, float width_percent, float down_percent_bound,
                              float height_percent, int layer, int index, int item_texture_index, bool reverse = false);
        void update_hotbar_selection_slot(float aspect_ratio, unsigned int slot);

        // CROSSHAIR
        void add_crosshair(int window_width, int window_height, float last_x, float last_y);
        void update_crosshair(int window_width, int window_height, float last_x, float last_y);

        // HOTBAR ITEM FLAT
        void add_hotbar_item_flat_slot(float aspect_ratio, unsigned int slot);
        void update_hotbar_item_flat_slot(float aspect_ratio, unsigned int slot);

        void reset();

    private:
        std::vector<ScreenVertex> vector_ = std::vector<ScreenVertex>();
        int size_ = 0;
        int hotbar_id_;
        int crosshair_id_;

        Hotbar *hotbar_;
    };

} // namespace minimc
