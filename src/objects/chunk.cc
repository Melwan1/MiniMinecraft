#include "chunk.hh"

#include <vector>

namespace minimc {

    void Chunk::add_cube(int x, int y, int z, BlockName block_name) {
        cubes_.insert_or_assign({x, y, z}, CubeInfo(x, y, z, block_name));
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

} // namespace minimc
