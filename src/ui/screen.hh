#pragma once

#include <map>
#include <memory>
#include <vector>

#include "../objects/face_type_enum.hh"
#include "hotbar.hh"
#include "screen_vertex.hh"

#include "../math/vector.hh"

namespace minimc {
    struct ScreenInfo {
        TextureType texture_type;
        int slot;
        FaceType face_type;

        // Constructor
        ScreenInfo() = default;
        ScreenInfo(TextureType texture_type, int slot, FaceType face_type);
    };

    class Screen {
    public:
        // CONSTRUCTOR
        Screen(Hotbar *hotbar);
        static std::unique_ptr<Screen> make_unique(Hotbar *hotbar);

        // GETTER
        const std::vector<ScreenVertex> &get_vector() const;

        // GEOMETRY ADDING
        void add_point(float x, float y, float z, float u, float v, TextureType texture_type, int item_texture_index,
                       float center_x, float center_y, float center_z);
        void add_face(math::Vector3 point1, math::Vector3 point2, math::Vector3 point3, math::Vector3 point4,
                      math::Vector3 center, TextureType texture_type, int item_texture_index);
        void override_face_with(int index1, int index2);
        void add_rectangle(float left_percent_bound, float width_percent, float down_percent_bound,
                           float height_percent, int layer, TextureType texture_type, int item_texture_index,
                           bool reverse = false);
        void add_cube_item(const math::Vector3 &position, float edge_size, int slot);

        // GEOMETRY UPDATING
        void update_position(float x, float y, float z, int index, int item_texture_index);
        void update_face(math::Vector3 point1, math::Vector3 point2, math::Vector3 point3, math::Vector3 point4,
                         int index, int item_texture_index);
        void update_rectangle(float left_percent_bound, float width_percent, float down_percent_bound,
                              float height_percent, int layer, int index, int item_texture_index, bool reverse = false);

        void reset();

        // INDEX MAP
        void map_change_index_into(int index1, int index2);

        // SCREEN
        void add_screen();

        // HOTBAR
        void add_hotbar();
        void add_hotbar_selection_slot(unsigned int slot);
        void update_hotbar_selection_slot(unsigned int slot);

        // HOTBAR ITEM
        void add_hotbar_item_slots();

        void add_hotbar_item_slot(unsigned int slot);
        void update_hotbar_item_slot(unsigned int slot);
        void delete_hotbar_item_slot(unsigned int hotbar_slot);

        // HOTBAR FLAT ITEM
        void add_hotbar_item_flat_slot(unsigned int slot);
        void update_hotbar_item_flat_slot(unsigned int slot);

        // HOTBAR CUBE ITEM
        void add_hotbar_item_cube_slot(unsigned int slot);
        void update_hotbar_item_cube_slot(unsigned int slot);

        // CROSSHAIR
        void add_crosshair(int window_width, int window_height, float last_x, float last_y);
        void update_crosshair(int window_width, int window_height, float last_x, float last_y);

        void update_ratio(float aspect_ratio);

    private:
        std::vector<ScreenVertex> vector_ = std::vector<ScreenVertex>();
        std::map<int, ScreenInfo> index_map_;
        int size_ = 0;
        int hotbar_id_;
        int crosshair_id_;

        // Const values

        const int screen_layer = 0;
        const int hotbar_layer = 1;
        const int hotbar_selection_layer = 2;
        const int hotbar_item_layer = 3;
        const int crosshair_layer = 5;

        const float item_percent_of_hotbar_slot = 0.80f;
        const float layer_incr_ = -0.085f;

        const float down_percent_bound_of_hotbar = 0.01f;
        const float width_percent_of_hotbar = 0.35f;

        float aspect_ratio_;

        Hotbar *hotbar_;
    };

} // namespace minimc
