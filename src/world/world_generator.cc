#include "world_generator.hh"

#include <cmath>
#include <iostream>
#include <optional>

#include <objects/chunk.hh>

#include "math/vector.hh"

namespace minimc {

    WorldGenerator::WorldGenerator(const std::function<BlockType(int, int, int)> &base_generator,
                                   TextureArray *texture_array) {
        base_generator_ = base_generator;
        texture_array_ = texture_array;
    }

    std::pair<int, int> WorldGenerator::chunk_position_of_block(const float x, const float z) {
        return std::pair{
                static_cast<int>(std::floor(x / CHUNK_SIZE)) * CHUNK_SIZE,
                static_cast<int>(std::floor(z / CHUNK_SIZE)) * CHUNK_SIZE,
        };
    }

    bool WorldGenerator::load_chunks_around_player(const std::pair<float, float> &player_position,
                                                   const int render_distance) {
        const auto player_chunk_position = chunk_position_of_block(player_position.first, player_position.second);

        // Chunks already loaded if the player has not changed chunk
        if (player_chunk_position == player_chunk_position_) {
            return false;
        }
        player_chunk_position_ = player_chunk_position;

        std::cout << "New player position: " << player_position.first << ", " << player_position.second << std::endl;
        std::cout << "New chunk position: " << player_chunk_position.first << ", " << player_chunk_position.second
                  << std::endl;

        std::vector<std::pair<int, int>> loaded_chunks;

        // get a list of chunks to load
        for (int z_chunk_pos = player_chunk_position_.second - render_distance * CHUNK_SIZE;
             z_chunk_pos <= player_chunk_position_.second + render_distance * CHUNK_SIZE; z_chunk_pos += CHUNK_SIZE) {
            for (int x_chunk_pos = player_chunk_position_.first - render_distance * CHUNK_SIZE;
                 x_chunk_pos <= player_chunk_position_.first + render_distance * CHUNK_SIZE;
                 x_chunk_pos += CHUNK_SIZE) {

                loaded_chunks.emplace_back(x_chunk_pos, z_chunk_pos);
            }
        }

        loaded_chunks_ = loaded_chunks;

        generate_chunks(loaded_chunks);

        return true;
    }

    bool WorldGenerator::add_cube_next_to(math::Vector3 cube_position, BlockType block_type, FaceType face) {
        const int x = static_cast<int>(cube_position[0]);
        const int y = static_cast<int>(cube_position[1]);
        const int z = static_cast<int>(cube_position[2]);

        const std::pair<int, int> block_chunk_position = chunk_position_of_block(x, z);
        const std::tuple int_cube_position{x, y, z};

        generated_chunks_[block_chunk_position].add_cube_next_to(x, y, z, block_type, face);

        CubeInfo cube_info = generated_chunks_[block_chunk_position].get_cubes().at(int_cube_position);

        // FIXME

        return true;
    }

    bool WorldGenerator::remove_cube_at(math::Vector3 cube_position) { return add_cube_at(cube_position, NO_BLOCK); }

    bool WorldGenerator::add_cube_at(math::Vector3 cube_position, BlockType block_type) {
        const int x = static_cast<int>(cube_position[0]);
        const int y = static_cast<int>(cube_position[1]);
        const int z = static_cast<int>(cube_position[2]);

        const std::pair<int, int> block_chunk_position = chunk_position_of_block(x, z);

        generated_chunks_[block_chunk_position].add_cube(x, y, z, block_type);
        // const std::tuple int_cube_position{x, y, z};

        // FIXME

        return true;
    }

    void WorldGenerator::generate_chunks(const std::vector<std::pair<int, int>> &chunks) {
        for (auto chunk_position: chunks) {

            // Generated the chunk if it is not already generated
            if (!generated_chunks_.contains(chunk_position)) {
                const int x_chunk_pos = chunk_position.first;
                const int z_chunk_pos = chunk_position.second;

                // Generate all the cubes of the chunk
                for (int x = 0; x < CHUNK_SIZE; ++x) {
                    for (int y = MIN_BLOCK_Y_PLACEMENT; y < MAX_BLOCK_Y_PLACEMENT; ++y) {
                        for (int z = 0; z < CHUNK_SIZE; ++z) {

                            BlockType generated_block_type = base_generator_(x_chunk_pos + x, y, z_chunk_pos + z);

                            if (generated_block_type == BlockType::NO_BLOCK) {
                                continue;
                            }

                            generated_chunks_[chunk_position].add_cube(x_chunk_pos + x, y, z_chunk_pos + z,
                                                                       generated_block_type);
                        }
                    }
                }
            }
        }
    }

    void WorldGenerator::init_structures() {
        std::pair<int, int> structure_chunk = {0, 0};
        for (int height = 5; height <= 8; height++) {
            generated_chunks_[structure_chunk].add_cube(1, height, 1, BlockType::OAK_LOG);
            generated_chunks_[structure_chunk].add_cube(2, height, 1, BlockType::OAK_PLANK);
            generated_chunks_[structure_chunk].add_cube(3, height, 1, BlockType::OAK_PLANK);
            generated_chunks_[structure_chunk].add_cube(4, height, 1, BlockType::OAK_PLANK);
            generated_chunks_[structure_chunk].add_cube(5, height, 1, BlockType::OAK_PLANK);
            generated_chunks_[structure_chunk].add_cube(6, height, 1, BlockType::OAK_PLANK);
            generated_chunks_[structure_chunk].add_cube(7, height, 1, BlockType::OAK_LOG);
            generated_chunks_[structure_chunk].add_cube(7, height, 2, BlockType::COBBLESTONE);
            generated_chunks_[structure_chunk].add_cube(7, height, 3, BlockType::COBBLESTONE);
            if (height >= 7) {
                generated_chunks_[structure_chunk].add_cube(7, height, 4, BlockType::COBBLESTONE);
            }
            generated_chunks_[structure_chunk].add_cube(7, height, 5, BlockType::COBBLESTONE);
            generated_chunks_[structure_chunk].add_cube(7, height, 6, BlockType::COBBLESTONE);
            generated_chunks_[structure_chunk].add_cube(7, height, 7, BlockType::OAK_LOG);
            generated_chunks_[structure_chunk].add_cube(6, height, 7, BlockType::OAK_PLANK);
            generated_chunks_[structure_chunk].add_cube(5, height, 7, BlockType::OAK_PLANK);
            generated_chunks_[structure_chunk].add_cube(4, height, 7, BlockType::OAK_PLANK);
            generated_chunks_[structure_chunk].add_cube(3, height, 7, BlockType::OAK_PLANK);
            generated_chunks_[structure_chunk].add_cube(2, height, 7, BlockType::OAK_PLANK);
            generated_chunks_[structure_chunk].add_cube(1, height, 7, BlockType::OAK_LOG);
            generated_chunks_[structure_chunk].add_cube(1, height, 6, BlockType::OAK_PLANK);
            generated_chunks_[structure_chunk].add_cube(1, height, 5, BlockType::OAK_PLANK);
            generated_chunks_[structure_chunk].add_cube(1, height, 4, BlockType::OAK_PLANK);
            generated_chunks_[structure_chunk].add_cube(1, height, 3, BlockType::OAK_PLANK);
            generated_chunks_[structure_chunk].add_cube(1, height, 2, BlockType::OAK_PLANK);
        }
        for (int x = 1; x <= 7; x++) {
            for (int z = 1; z <= 7; z++) {
                if ((x == 1 || x == 7) && (z == 1 || z == 7)) {
                    generated_chunks_[structure_chunk].add_cube(x, 9, z, BlockType::RED_MUSHROOM);
                } else {
                    generated_chunks_[structure_chunk].add_cube(x, 9, z, BlockType::BLUE_WOOL);
                }
            }
        }
    }

    const std::map<std::pair<int, int>, Chunk> &WorldGenerator::get_generated_chunks() const {
        return generated_chunks_;
    }

    const std::vector<FaceType> WorldGenerator::get_face_alternatives(FaceType face_type) {
        switch (face_type) {
            case FaceType::FRONT:
            case FaceType::BACK:
            case FaceType::LEFT:
            case FaceType::RIGHT:
                return {FaceType::ALL, FaceType::SIDE};
            case FaceType::TOP:
            case FaceType::BOTTOM:
                return {FaceType::ALL, FaceType::SWITCH};
            default:
                return {};
        }
    }

    int WorldGenerator::get_value_at_tuple_index(const std::tuple<int, int, int> tuple, int index) {
        switch (index) {
            case 0:
                return std::get<0>(tuple);
            case 1:
                return std::get<1>(tuple);
            case 2:
                return std::get<2>(tuple);
            default:
                return -1;
        }
    }

    std::vector<Vertex> WorldGenerator::generate_vertices() {

        const Chunk::cube_points_positions_map_type cube_points_positions_map = Chunk::get_cube_points_positions();
        std::vector<Vertex> vertices;
        for (const auto &loaded_chunk_position: loaded_chunks_) {
            for (const auto &[cube_position, cube_info]: generated_chunks_[loaded_chunk_position].get_cubes()) {
                // add every face. For every face, add every point in that face
                for (FaceType face_type: cube_info.faces) {
                    int texture_index = 0;
                    if (texture_array_->get_block_texture_id_map().at(cube_info.block_name).contains(face_type)) {
                        texture_index =
                                texture_array_->get_block_texture_id_map().at(cube_info.block_name).at(face_type);
                    } else {
                        for (const FaceType alternative: get_face_alternatives(face_type)) {
                            if (texture_array_->get_block_texture_id_map()
                                        .at(cube_info.block_name)
                                        .contains(alternative)) {
                                texture_index = texture_array_->get_block_texture_id_map()
                                                        .at(cube_info.block_name)
                                                        .at(alternative);
                            }
                        }
                    }
                    std::vector<int> face_index_vector = {0, 3, 2, 2, 1, 0};
                    // std::vector<int> u_vector = {1, 1, 0, 0, 0, 1};
                    // std::vector<int> v_vector = {0, 1, 1, 1, 0, 0};

                    std::vector<int> u_vector = {0, 0, 1, 1, 1, 0};
                    std::vector<int> v_vector = {1, 0, 0, 0, 1, 1};
                    for (int i = 0; i < 6; i++) {
                        vertices.emplace_back(
                                std::get<0>(cube_points_positions_map.at(face_type).at(face_index_vector[i])) +
                                        cube_info.x,
                                std::get<1>(cube_points_positions_map.at(face_type).at(face_index_vector[i])) +
                                        cube_info.y,
                                std::get<2>(cube_points_positions_map.at(face_type).at(face_index_vector[i])) +
                                        cube_info.z,
                                std::get<0>(cube_position), std::get<1>(cube_position), std::get<2>(cube_position),
                                u_vector[i], v_vector[i], texture_index, face_type);
                    }
                }
            }
        }
        // for (const auto &vertex: vertices) {
        //     std::cout << vertex << "\n";
        // }

        vertices_ = vertices;
        return vertices;
    }

    std::optional<CubeInfo> WorldGenerator::get_cube_info(math::Vector4 cube_position) {
        const int x = static_cast<int>(cube_position[0]);
        const int y = static_cast<int>(cube_position[1]);
        const int z = static_cast<int>(cube_position[2]);

        const std::pair<int, int> block_chunk_position = chunk_position_of_block(x, z);

        if (!generated_chunks_.contains(block_chunk_position)) {
            return std::nullopt;
        }

        const std::tuple int_cube_position{x, y, z};

        if (!generated_chunks_.at(block_chunk_position).get_cubes().contains(int_cube_position)) {
            return std::nullopt;
        }

        return generated_chunks_.at(block_chunk_position).get_cubes().at(int_cube_position);
    }

} // namespace minimc
