#include "chunk.hh"

#include <vector>

#include "objects/cube_info.hh"
#include "world/world_generator.hh"

namespace minimc {

    bool Chunk::add_cube_at(int x, int y, int z, BlockType block_type, WorldGenerator *world_generator) {
        // Add NO_BLOCK = remove the block
        if (block_type == NO_BLOCK) {
            return remove_cube(x, y, z, world_generator);
        }

        // The block is already there
        if (cubes_.contains({x, y, z}) && cubes_.at({x, y, z}).block_name == block_type) {
            return false;
        }

        cubes_.insert_or_assign({x, y, z}, CubeInfo(x, y, z, block_type));

        // check if neighbors have faces and remove them
        static std::vector<std::tuple<int, int, int, FaceType, FaceType>> directions = {
                {1, 0, 0, FaceType::RIGHT, FaceType::LEFT},  {0, 1, 0, FaceType::TOP, FaceType::BOTTOM},
                {0, 0, 1, FaceType::BACK, FaceType::FRONT},  {-1, 0, 0, FaceType::LEFT, FaceType::RIGHT},
                {0, -1, 0, FaceType::BOTTOM, FaceType::TOP}, {0, 0, -1, FaceType::FRONT, FaceType::BACK}};

        // Useful only when world_generator is != nullptr
        std::vector<int> indexes_to_remove;

        for (const auto &direction: directions) {
            if (cubes_.contains({x + std::get<0>(direction), y + std::get<1>(direction), z + std::get<2>(direction)})) {
                // Remove a face to the current cube to add
                cubes_.at({x, y, z}).remove_face(std::get<3>(direction));

                // Remove the other face index later
                if (world_generator) {
                    int index_face_to_remove = cubes_.at({x + std::get<0>(direction), y + std::get<1>(direction),
                                                          z + std::get<2>(direction)})
                                                       .faces[std::get<4>(direction)];

                    indexes_to_remove.emplace_back(index_face_to_remove);
                }

                // Remove a face to the cube next to it
                cubes_.at({x + std::get<0>(direction), y + std::get<1>(direction), z + std::get<2>(direction)})
                        .remove_face(std::get<4>(direction));
            }
        }

        // Update vector by adding all the remaining cube faces
        if (world_generator) {
            world_generator->remove_indexes(indexes_to_remove);
            world_generator->add_cube(cubes_.at({x, y, z}));
        }

        return true;
    }

    bool Chunk::remove_cube(int x, int y, int z, WorldGenerator *world_generator) {

        const std::tuple<int, int, int> cube = {x, y, z};

        // No cube to remove
        if (!cubes_.contains(cube)) {
            return false;
        }

        // Memorize the indexes to erase if the world_generator is given
        if (world_generator) {
            std::vector<int> indexes_to_remove;

            for (const auto &[face_type, index]: cubes_.at(cube).faces) {
                indexes_to_remove.push_back(index);
            }

            world_generator->remove_indexes(indexes_to_remove);
        }

        // Erase the cube data from Chunk
        cubes_.erase({x, y, z});

        // check if neighbors have removed faces and add them
        static std::vector<std::tuple<int, int, int, FaceType>> directions = {
                {1, 0, 0, FaceType::LEFT},   {0, 1, 0, FaceType::BOTTOM}, {0, 0, 1, FaceType::FRONT},
                {-1, 0, 0, FaceType::RIGHT}, {0, -1, 0, FaceType::TOP},   {0, 0, -1, FaceType::BACK}};

        int vertices_index = world_generator->get_vertices()->size() / VERTICES_PER_FACE;

        for (const auto &direction: directions) {
            // Check if the neighbour cubes exist
            if (cubes_.contains({x + std::get<0>(direction), y + std::get<1>(direction), z + std::get<2>(direction)})) {

                if (world_generator) {
                    // Give the last index of the vector to put in the CubeInfo
                    cubes_.at({x + std::get<0>(direction), y + std::get<1>(direction), z + std::get<2>(direction)})
                            .add_face(std::get<3>(direction), vertices_index++);

                    // Add data to vector
                    world_generator->add_face(cubes_.at({x + std::get<0>(direction), y + std::get<1>(direction),
                                                         z + std::get<2>(direction)}),
                                              std::get<3>(direction));
                } else {
                    cubes_.at({x + std::get<0>(direction), y + std::get<1>(direction), z + std::get<2>(direction)})
                            .add_face(std::get<3>(direction), -1);
                }
            }
        }

        return true;
    }

    void Chunk::update_index_of_face(const std::tuple<int, int, int> &cube_position, const minimc::FaceType face_type,
                                     const int new_index) {
        cubes_.at(cube_position).faces[face_type] = new_index;
    }

    Chunk::map_type &Chunk::get_cubes() { return cubes_; }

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
        static cube_points_positions_map_type map = {
                {FaceType::FRONT, {{0, 0, 0}, {1, 0, 0}, {1, 1, 0}, {0, 1, 0}}},
                {FaceType::RIGHT, {{1, 0, 0}, {1, 0, 1}, {1, 1, 1}, {1, 1, 0}}},
                {FaceType::BACK, {{1, 0, 1}, {0, 0, 1}, {0, 1, 1}, {1, 1, 1}}},
                {FaceType::LEFT, {{0, 0, 1}, {0, 0, 0}, {0, 1, 0}, {0, 1, 1}}},
                {FaceType::TOP, {{0, 1, 0}, {1, 1, 0}, {1, 1, 1}, {0, 1, 1}}},
                {FaceType::BOTTOM, {{0, 0, 1}, {1, 0, 1}, {1, 0, 0}, {0, 0, 0}}},
        };
        return map;
    };
} // namespace minimc
