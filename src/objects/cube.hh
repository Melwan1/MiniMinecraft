#pragma once

#include <GL/glew.h>
#include <map>
#include <vector>
#include "block_name_enum.hh"
#include "face_type_enum.hh"

#include "math/vector.hh"
#include "vertex.hh"

static std::map<std::string, std::map<BlockName, std::vector<FaceType>>> look_up_texture_paths = {
        // {"grass_block_top", {{"grass", {"top"}}}},
        {"grass_block_top_plains", {{GRASS, {TOP}}, {MOSS, {ALL}}}},
        {"grass_block_side", {{GRASS, {SIDE}}}},
        {"dirt", {{GRASS, {BOTTOM}}, {DIRT, {ALL}}}}};

class Cube {
public:
    using texture_id_map = std::map<BlockName, std::map<FaceType, int>>;

    std::vector<Vertex> get_vector() const;

    Cube(const texture_id_map &map);

    void add_point(float x, float y, float z, float u, float v, int texture_index, FaceType face_type);
    void add_face(minimc::math::Vector3 point1, minimc::math::Vector3 point2, minimc::math::Vector3 point3,
                  minimc::math::Vector3 point4, BlockName cube_type, FaceType face_type);
    void add_cube_at(const minimc::math::Vector3 &position, float edge_size, BlockName cube_type);

private:
    texture_id_map look_up_texture_ids_ = {};
    minimc::math::Vector3 position_;
    std::vector<Vertex> vector_ = {};
    int id_ = 1;
};
