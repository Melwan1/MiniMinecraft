#pragma once

#include <GL/glew.h>
#include <map>
#include <memory>
#include <optional>
#include <vector>
#include "block_name_enum.hh"
#include "face_type_enum.hh"
#include "screen_vertex.hh"

#include "math/vector.hh"
#include "textures/texture.hh"
#include "vertex.hh"

namespace minimc {
    class Screen {
    public:
        Screen() = default;
        static std::unique_ptr<Screen> make_unique();

        const std::vector<ScreenVertex> &get_vector() const;

        void add_point(float x, float y, float z, float u, float v, TextureType texture_type);
        void add_face(math::Vector3 point1, math::Vector3 point2, math::Vector3 point3, math::Vector3 point4,
                      TextureType texture_type);
        void add_rectangle(float left_percent_bound, float width_percent, float down_percent_bound, float height_percent,
                           int layer, TextureType texture_type);

        void add_screen();
        void add_hotbar(float aspect_ratio, Texture *hotbar_texture);

        void reset();

    private:
        std::vector<ScreenVertex> vector_ = std::vector<ScreenVertex>();
        int size_ = 0;
    };

} // namespace minimc
