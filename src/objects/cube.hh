#pragma once

#include <GL/glew.h>
#include <map>
#include <memory>
#include <optional>
#include <vector>
#include "block_type_enum.hh"
#include "face_type_enum.hh"

#include "math/vector.hh"
#include "textures/lookup_texture_map.hh"
#include "textures/texture_array.hh"
#include "vertex.hh"

namespace minimc {

    struct CubeInfo2 {
        float edge_size;
        BlockType cube_type;
        bool faces[6] = {false, false, false, false, false, false};
        int face_indexes[6] = {0, 0, 0, 0, 0, 0};

        CubeInfo2(float edge_size, BlockType cube_type) : edge_size(edge_size), cube_type(cube_type) {}
    };

    class Cube {
    public:
        using position_cube_info_map = std::map<float, std::map<float, std::map<float, CubeInfo2>>>;

        Cube(TextureArray *texture_array);
        static std::unique_ptr<Cube> make_unique(TextureArray *texture_array);

        const std::vector<Vertex> &get_vector() const;

        void add_point(float x, float y, float z, float u, float v, int texture_index, FaceType face_type);
        void add_face(math::Vector3 point1, math::Vector3 point2, math::Vector3 point3, math::Vector3 point4,
                      BlockType cube_type, FaceType face_type);

        bool add_face_at(math::Vector3 &position, FaceType face);
        bool add_cube_at(const math::Vector3 &position, float edge_size, BlockType cube_type);
        bool add_cube_next_to(math::Vector4 selected_cube_face, BlockType block);

        bool remove_face_at(const math::Vector3 &cube_position, FaceType face);
        bool remove_cube_at(const math::Vector3 &cube_position);

        bool remove_cube_info(math::Vector3 cube_position);
        bool update_cube_info_face_index(math::Vector3 cube_position, FaceType face, int face_index);
        bool update_cube_info_faces_bool(math::Vector3 cube_position, FaceType face, bool face_bool);

        bool update_cube_info(math::Vector3 cube_position, CubeInfo2 cube_info);
        bool insert_cube_info(math::Vector3 cube_position, CubeInfo2 cube_info);
        std::optional<CubeInfo2> get_cube_info(math::Vector3 cube_position) const;

        void add_test_world();

    private:
        position_cube_info_map position_cube_info_map_;

        TextureArray *texture_array_;

        math::Vector3 position_;
        std::vector<Vertex> vector_;
        int face_size_ = 0;
    };

} // namespace minimc
