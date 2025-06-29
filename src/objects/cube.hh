#pragma once

#include <GL/glew.h>
#include <map>
#include <memory>
#include <optional>
#include <vector>
#include "block_type_enum.hh"
#include "face_type_enum.hh"

#include "math/vector.hh"
#include "vertex.hh"

namespace minimc {
    static std::map<std::string, std::map<BlockType, std::vector<FaceType>>> look_up_texture_paths = {
            // {"grass_block_top", {{"grass", {"top"}}}},
            {"grass_block_top_plains", {{GRASS, {TOP}}, {MOSS, {ALL}}}},
            {"grass_block_side", {{GRASS, {SIDE}}}},
            {"dirt", {{GRASS, {BOTTOM}}, {DIRT, {ALL}}}},
            {"stone", {{STONE, {ALL}}}}};

    struct CubeInfo {
        float edge_size;
        BlockType cube_type;
        bool faces[6] = {false, false, false, false, false, false};
        int face_indexes[6] = {0, 0, 0, 0, 0, 0};

        CubeInfo(float edge_size, BlockType cube_type) : edge_size(edge_size), cube_type(cube_type) {}
    };

    class Cube {
    public:
        using position_cube_info_map = std::map<float, std::map<float, std::map<float, CubeInfo>>>;
        using texture_id_map = std::map<BlockType, std::map<FaceType, int>>;

        Cube(const texture_id_map &map);
        static std::unique_ptr<Cube> make_unique(const texture_id_map &map);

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

        bool update_cube_info(math::Vector3 cube_position, CubeInfo cube_info);
        bool insert_cube_info(math::Vector3 cube_position, CubeInfo cube_info);
        std::optional<CubeInfo> get_cube_info(math::Vector3 cube_position) const;

    private:
        position_cube_info_map position_cube_info_map_ = position_cube_info_map();
        texture_id_map look_up_texture_ids_ = texture_id_map();
        math::Vector3 position_;
        std::vector<Vertex> vector_ = std::vector<Vertex>();
        int face_size_ = 0;
    };

} // namespace minimc
