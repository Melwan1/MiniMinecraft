#include "chunk.hh"

#include <vector>

namespace minimc {

    void Chunk::add_cube(int x, int y, int z, BlockType block_type) {
        if (block_type == NO_BLOCK) {
            return remove_cube(x, y, z);
        }

        cubes_.insert_or_assign({x, y, z}, CubeInfo(x, y, z, block_type));
        // check if neighbors have faces and remove them
        static std::vector<std::tuple<int, int, int, FaceType, FaceType>> directions = {
                {1, 0, 0, FaceType::RIGHT, FaceType::LEFT},  {0, 1, 0, FaceType::TOP, FaceType::BOTTOM},
                {0, 0, 1, FaceType::BACK, FaceType::FRONT},  {-1, 0, 0, FaceType::LEFT, FaceType::RIGHT},
                {0, -1, 0, FaceType::BOTTOM, FaceType::TOP}, {0, 0, -1, FaceType::FRONT, FaceType::BACK}};
        for (const auto &direction: directions) {
            if (cubes_.contains({x + std::get<0>(direction), y + std::get<1>(direction), z + std::get<2>(direction)})) {
                // remove faces
                cubes_.at({x, y, z}).remove_face(std::get<3>(direction));
                cubes_.at({x + std::get<0>(direction), y + std::get<1>(direction), z + std::get<2>(direction)})
                        .remove_face(std::get<4>(direction));
            }
        }
    }

    void Chunk::add_cube_next_to(int x, int y, int z, BlockType block_type, FaceType face_type) {
        static std::map<FaceType, std::tuple<int, int, int>> map = {
                {FaceType::FRONT, {0, 0, -1}}, {FaceType::BACK, {0, 0, 1}},    {FaceType::LEFT, {-1, 0, 0}},
                {FaceType::RIGHT, {1, 0, 0}},  {FaceType::BOTTOM, {0, -1, 0}}, {FaceType::TOP, {0, 1, 0}}};
        add_cube(x + std::get<0>(map[face_type]), y + std::get<1>(map[face_type]), z + std::get<2>(map[face_type]),
                 block_type);
    }

    void Chunk::remove_cube(int x, int y, int z) {
        cubes_.erase({x, y, z});
        // check if neighbors have removed faces and add them
        static std::vector<std::tuple<int, int, int, FaceType>> directions = {
                {1, 0, 0, FaceType::LEFT},   {0, 1, 0, FaceType::BOTTOM}, {0, 0, 1, FaceType::FRONT},
                {-1, 0, 0, FaceType::RIGHT}, {0, -1, 0, FaceType::TOP},   {0, 0, -1, FaceType::BACK}};
        for (const auto &direction: directions) {
            if (cubes_.contains({x + std::get<0>(direction), y + std::get<1>(direction), z + std::get<2>(direction)})) {
                cubes_.at({x + std::get<0>(direction), y + std::get<1>(direction), z + std::get<2>(direction)})
                        .add_face(std::get<3>(direction));
            }
        }
    }

    const Chunk::map_type &Chunk::get_cubes() const { return cubes_; }

    int Chunk::get_u_column(FaceType face_type) {
        switch (face_type) {
            case FaceType::FRONT:
            case FaceType::LEFT:
            case FaceType::RIGHT:
            case FaceType::BACK:
                return 1;
            case FaceType::TOP:
            case FaceType::BOTTOM:
                return 2;
            default:
                return 0;
        }
    }

    int Chunk::get_v_column(FaceType face_type) {
        switch (face_type) {
            case FaceType::FRONT:
            case FaceType::BACK:
            case FaceType::TOP:
            case FaceType::BOTTOM:
                return 0;
            case FaceType::LEFT:
            case FaceType::RIGHT:
                return 1;
            default:
                return 2;
        }
    }

    const Chunk::cube_points_positions_map_type &Chunk::get_cube_points_positions() {
        static cube_points_positions_map_type map;
        map[FaceType::FRONT] = {{0, 0, 0}, {1, 0, 0}, {1, 1, 0}, {0, 1, 0}};
        map[FaceType::RIGHT] = {{1, 0, 0}, {1, 0, 1}, {1, 1, 1}, {1, 1, 0}};
        map[FaceType::BACK] = {{1, 0, 1}, {0, 0, 1}, {0, 1, 1}, {1, 1, 1}};
        map[FaceType::LEFT] = {{0, 0, 1}, {0, 0, 0}, {0, 1, 0}, {0, 1, 1}};
        map[FaceType::TOP] = {{0, 1, 0}, {1, 1, 0}, {1, 1, 1}, {0, 1, 1}};
        map[FaceType::BOTTOM] = {{0, 0, 1}, {1, 0, 1}, {1, 0, 0}, {0, 0, 0}};
        return map;
    }

} // namespace minimc
