#include "world_generator.hh"

#include <algorithm>
#include <cmath>
#include <iostream>
#include <optional>
#include <set>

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

    void WorldGenerator::unload_chunks(const std::set<std::pair<int, int>> &chunks_to_unload) {
        std::vector<int> indexes_to_remove;

        // Unloads the chunks
        for (auto &chunk_position: chunks_to_unload) {
            for (auto &[cube_position, cube_info]: generated_chunks_[chunk_position].get_cubes()) {
                // Add the cube
                for (auto face_type: cube_info.faces)
                    indexes_to_remove.emplace_back(face_type.second);
            }
        }

        // Remove the indexes
        remove_indexes(indexes_to_remove);
    }

    void WorldGenerator::load_chunks(const std::vector<std::pair<int, int>> &chunks_to_load) {
        // Generate the chunks if they are not already
        generate_chunks(chunks_to_load);

        for (auto &chunk_position: chunks_to_load) {
            for (auto &[cube_position, cube_info]: generated_chunks_[chunk_position].get_cubes()) {
                // Add the cube
                add_cube(cube_info);
            }
        }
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

        // Unloaded chunks to load
        std::vector<std::pair<int, int>> new_chunks_to_load;
        // All the chunks that will be loaded
        std::set<std::pair<int, int>> will_be_loaded_chunks;


        for (int z_chunk_pos = player_chunk_position_.second - render_distance * CHUNK_SIZE;
             z_chunk_pos <= player_chunk_position_.second + render_distance * CHUNK_SIZE; z_chunk_pos += CHUNK_SIZE) {
            for (int x_chunk_pos = player_chunk_position_.first - render_distance * CHUNK_SIZE;
                 x_chunk_pos <= player_chunk_position_.first + render_distance * CHUNK_SIZE;
                 x_chunk_pos += CHUNK_SIZE) {

                std::pair<int, int> chunk_position{x_chunk_pos, z_chunk_pos};

                if (loaded_chunks_.empty()) {
                    new_chunks_to_load.emplace_back(chunk_position);
                } else {
                    if (loaded_chunks_.contains(chunk_position)) {
                        // This is not a new chunk to load because it is found in loaded_chunks_
                        loaded_chunks_.erase(chunk_position);
                    } else {
                        // this is a new chunk to load
                        new_chunks_to_load.emplace_back(chunk_position);
                    }
                }

                will_be_loaded_chunks.insert(chunk_position);
            }
        }

        const std::set<std::pair<int, int>> chunks_to_unload = loaded_chunks_;

        unload_chunks(chunks_to_unload);

        loaded_chunks_ = will_be_loaded_chunks;

        load_chunks(new_chunks_to_load);

        return true;
    }


    bool WorldGenerator::add_cube_next_to(math::Vector3 cube_position, BlockType block_type, FaceType face_type) {
        const int x = static_cast<int>(cube_position[0]);
        const int y = static_cast<int>(cube_position[1]);
        const int z = static_cast<int>(cube_position[2]);

        static std::map<FaceType, std::tuple<int, int, int>> map = {
                {FaceType::FRONT, {0, 0, -1}}, {FaceType::BACK, {0, 0, 1}},    {FaceType::LEFT, {-1, 0, 0}},
                {FaceType::RIGHT, {1, 0, 0}},  {FaceType::BOTTOM, {0, -1, 0}}, {FaceType::TOP, {0, 1, 0}}};

        return add_cube_at({static_cast<float>(x + std::get<0>(map[face_type])),
                            static_cast<float>(y + std::get<1>(map[face_type])),
                            static_cast<float>(z + std::get<2>(map[face_type]))},
                           block_type);
    }

    bool WorldGenerator::remove_cube_at(math::Vector3 cube_position) { return add_cube_at(cube_position, NO_BLOCK); }

    bool WorldGenerator::add_cube_at(math::Vector3 cube_position, BlockType block_type) {
        const int x = static_cast<int>(cube_position[0]);
        const int y = static_cast<int>(cube_position[1]);
        const int z = static_cast<int>(cube_position[2]);

        const std::pair<int, int> block_chunk_position = chunk_position_of_block(x, z);

        pending_modifications_.emplace_back(block_chunk_position, x, y, z, block_type);

        return true;

        // return generated_chunks_[block_chunk_position].add_cube_at(x, y, z, block_type, this);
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

                            const BlockType generated_block_type = base_generator_(x_chunk_pos + x, y, z_chunk_pos + z);

                            if (generated_block_type == BlockType::NO_BLOCK) {
                                continue;
                            }

                            // No need to update the vertices when generating the chunks
                            generated_chunks_[chunk_position].add_cube_at(x_chunk_pos + x, y, z_chunk_pos + z,
                                                                          generated_block_type, nullptr);
                        }
                    }
                }
            }
        }
    }

    void WorldGenerator::init_structures() {
        std::pair<int, int> structure_chunk = {0, 0};
        generate_chunks({structure_chunk});

        for (int height = 5; height <= 8; height++) {
            generated_chunks_[structure_chunk].add_cube_at(1, height, 1, BlockType::OAK_LOG, nullptr);
            generated_chunks_[structure_chunk].add_cube_at(2, height, 1, BlockType::OAK_PLANK, nullptr);
            generated_chunks_[structure_chunk].add_cube_at(3, height, 1, BlockType::OAK_PLANK, nullptr);
            generated_chunks_[structure_chunk].add_cube_at(4, height, 1, BlockType::OAK_PLANK, nullptr);
            generated_chunks_[structure_chunk].add_cube_at(5, height, 1, BlockType::OAK_PLANK, nullptr);
            generated_chunks_[structure_chunk].add_cube_at(6, height, 1, BlockType::OAK_PLANK, nullptr);
            generated_chunks_[structure_chunk].add_cube_at(7, height, 1, BlockType::OAK_LOG, nullptr);
            generated_chunks_[structure_chunk].add_cube_at(7, height, 2, BlockType::COBBLESTONE, nullptr);
            generated_chunks_[structure_chunk].add_cube_at(7, height, 3, BlockType::COBBLESTONE, nullptr);
            if (height >= 7) {
                generated_chunks_[structure_chunk].add_cube_at(7, height, 4, BlockType::COBBLESTONE, nullptr);
            }
            generated_chunks_[structure_chunk].add_cube_at(7, height, 5, BlockType::COBBLESTONE, nullptr);
            generated_chunks_[structure_chunk].add_cube_at(7, height, 6, BlockType::COBBLESTONE, nullptr);
            generated_chunks_[structure_chunk].add_cube_at(7, height, 7, BlockType::OAK_LOG, nullptr);
            generated_chunks_[structure_chunk].add_cube_at(6, height, 7, BlockType::OAK_PLANK, nullptr);
            generated_chunks_[structure_chunk].add_cube_at(5, height, 7, BlockType::OAK_PLANK, nullptr);
            generated_chunks_[structure_chunk].add_cube_at(4, height, 7, BlockType::OAK_PLANK, nullptr);
            generated_chunks_[structure_chunk].add_cube_at(3, height, 7, BlockType::OAK_PLANK, nullptr);
            generated_chunks_[structure_chunk].add_cube_at(2, height, 7, BlockType::OAK_PLANK, nullptr);
            generated_chunks_[structure_chunk].add_cube_at(1, height, 7, BlockType::OAK_LOG, nullptr);
            generated_chunks_[structure_chunk].add_cube_at(1, height, 6, BlockType::OAK_PLANK, nullptr);
            generated_chunks_[structure_chunk].add_cube_at(1, height, 5, BlockType::OAK_PLANK, nullptr);
            generated_chunks_[structure_chunk].add_cube_at(1, height, 4, BlockType::OAK_PLANK, nullptr);
            generated_chunks_[structure_chunk].add_cube_at(1, height, 3, BlockType::OAK_PLANK, nullptr);
            generated_chunks_[structure_chunk].add_cube_at(1, height, 2, BlockType::OAK_PLANK, nullptr);
        }
        for (int x = 1; x <= 7; x++) {
            for (int z = 1; z <= 7; z++) {
                if ((x == 1 || x == 7) && (z == 1 || z == 7)) {
                    generated_chunks_[structure_chunk].add_cube_at(x, 9, z, BlockType::RED_MUSHROOM, nullptr);
                } else {
                    generated_chunks_[structure_chunk].add_cube_at(x, 9, z, BlockType::BLUE_WOOL, nullptr);
                }
            }
        }

        // generate POGL

        // P

        generated_chunks_[structure_chunk].add_cube_at(4, 11, -9, BlockType::DEBUG_WOOL, nullptr);
        generated_chunks_[structure_chunk].add_cube_at(4, 12, -9, BlockType::DEBUG_WOOL, nullptr);
        generated_chunks_[structure_chunk].add_cube_at(4, 13, -9, BlockType::DEBUG_WOOL, nullptr);
        generated_chunks_[structure_chunk].add_cube_at(4, 14, -9, BlockType::DEBUG_WOOL, nullptr);
        generated_chunks_[structure_chunk].add_cube_at(4, 15, -9, BlockType::DEBUG_WOOL, nullptr);
        generated_chunks_[structure_chunk].add_cube_at(4, 16, -9, BlockType::DEBUG_WOOL, nullptr);
        generated_chunks_[structure_chunk].add_cube_at(4, 17, -9, BlockType::DEBUG_WOOL, nullptr);
        generated_chunks_[structure_chunk].add_cube_at(4, 14, -8, BlockType::DEBUG_WOOL, nullptr);
        generated_chunks_[structure_chunk].add_cube_at(4, 14, -7, BlockType::DEBUG_WOOL, nullptr);
        generated_chunks_[structure_chunk].add_cube_at(4, 14, -6, BlockType::DEBUG_WOOL, nullptr);
        generated_chunks_[structure_chunk].add_cube_at(4, 14, -5, BlockType::DEBUG_WOOL, nullptr);
        generated_chunks_[structure_chunk].add_cube_at(4, 17, -8, BlockType::DEBUG_WOOL, nullptr);
        generated_chunks_[structure_chunk].add_cube_at(4, 17, -7, BlockType::DEBUG_WOOL, nullptr);
        generated_chunks_[structure_chunk].add_cube_at(4, 17, -6, BlockType::DEBUG_WOOL, nullptr);
        generated_chunks_[structure_chunk].add_cube_at(4, 17, -5, BlockType::DEBUG_WOOL, nullptr);
        generated_chunks_[structure_chunk].add_cube_at(4, 15, -5, BlockType::DEBUG_WOOL, nullptr);
        generated_chunks_[structure_chunk].add_cube_at(4, 16, -5, BlockType::DEBUG_WOOL, nullptr);

        // O

        generated_chunks_[structure_chunk].add_cube_at(4, 11, -2, BlockType::DEBUG_WOOL, nullptr);
        generated_chunks_[structure_chunk].add_cube_at(4, 11, -1, BlockType::DEBUG_WOOL, nullptr);
        generated_chunks_[structure_chunk].add_cube_at(4, 11, 0, BlockType::DEBUG_WOOL, nullptr);
        generated_chunks_[structure_chunk].add_cube_at(4, 11, 1, BlockType::DEBUG_WOOL, nullptr);
        generated_chunks_[structure_chunk].add_cube_at(4, 11, 2, BlockType::DEBUG_WOOL, nullptr);
        generated_chunks_[structure_chunk].add_cube_at(4, 12, 2, BlockType::DEBUG_WOOL, nullptr);
        generated_chunks_[structure_chunk].add_cube_at(4, 13, 2, BlockType::DEBUG_WOOL, nullptr);
        generated_chunks_[structure_chunk].add_cube_at(4, 14, 2, BlockType::DEBUG_WOOL, nullptr);
        generated_chunks_[structure_chunk].add_cube_at(4, 15, 2, BlockType::DEBUG_WOOL, nullptr);
        generated_chunks_[structure_chunk].add_cube_at(4, 15, 1, BlockType::DEBUG_WOOL, nullptr);
        generated_chunks_[structure_chunk].add_cube_at(4, 15, 0, BlockType::DEBUG_WOOL, nullptr);
        generated_chunks_[structure_chunk].add_cube_at(4, 15, -1, BlockType::DEBUG_WOOL, nullptr);
        generated_chunks_[structure_chunk].add_cube_at(4, 15, -2, BlockType::DEBUG_WOOL, nullptr);
        generated_chunks_[structure_chunk].add_cube_at(4, 14, -2, BlockType::DEBUG_WOOL, nullptr);
        generated_chunks_[structure_chunk].add_cube_at(4, 13, -2, BlockType::DEBUG_WOOL, nullptr);
        generated_chunks_[structure_chunk].add_cube_at(4, 12, -2, BlockType::DEBUG_WOOL, nullptr);

        // G

        generated_chunks_[structure_chunk].add_cube_at(4, 11, 5, BlockType::DEBUG_WOOL, nullptr);
        generated_chunks_[structure_chunk].add_cube_at(4, 11, 6, BlockType::DEBUG_WOOL, nullptr);
        generated_chunks_[structure_chunk].add_cube_at(4, 11, 7, BlockType::DEBUG_WOOL, nullptr);
        generated_chunks_[structure_chunk].add_cube_at(4, 11, 8, BlockType::DEBUG_WOOL, nullptr);
        generated_chunks_[structure_chunk].add_cube_at(4, 11, 9, BlockType::DEBUG_WOOL, nullptr);
        generated_chunks_[structure_chunk].add_cube_at(4, 12, 5, BlockType::DEBUG_WOOL, nullptr);
        generated_chunks_[structure_chunk].add_cube_at(4, 13, 5, BlockType::DEBUG_WOOL, nullptr);
        generated_chunks_[structure_chunk].add_cube_at(4, 14, 5, BlockType::DEBUG_WOOL, nullptr);
        generated_chunks_[structure_chunk].add_cube_at(4, 15, 5, BlockType::DEBUG_WOOL, nullptr);
        generated_chunks_[structure_chunk].add_cube_at(4, 15, 6, BlockType::DEBUG_WOOL, nullptr);
        generated_chunks_[structure_chunk].add_cube_at(4, 15, 7, BlockType::DEBUG_WOOL, nullptr);
        generated_chunks_[structure_chunk].add_cube_at(4, 15, 8, BlockType::DEBUG_WOOL, nullptr);
        generated_chunks_[structure_chunk].add_cube_at(4, 12, 9, BlockType::DEBUG_WOOL, nullptr);
        generated_chunks_[structure_chunk].add_cube_at(4, 13, 9, BlockType::DEBUG_WOOL, nullptr);
        generated_chunks_[structure_chunk].add_cube_at(4, 13, 8, BlockType::DEBUG_WOOL, nullptr);

        // L

        generated_chunks_[structure_chunk].add_cube_at(4, 11, 12, BlockType::DEBUG_WOOL, nullptr);
        generated_chunks_[structure_chunk].add_cube_at(4, 12, 12, BlockType::DEBUG_WOOL, nullptr);
        generated_chunks_[structure_chunk].add_cube_at(4, 13, 12, BlockType::DEBUG_WOOL, nullptr);
        generated_chunks_[structure_chunk].add_cube_at(4, 14, 12, BlockType::DEBUG_WOOL, nullptr);
        generated_chunks_[structure_chunk].add_cube_at(4, 15, 12, BlockType::DEBUG_WOOL, nullptr);
        generated_chunks_[structure_chunk].add_cube_at(4, 11, 13, BlockType::DEBUG_WOOL, nullptr);
        generated_chunks_[structure_chunk].add_cube_at(4, 11, 14, BlockType::DEBUG_WOOL, nullptr);
        generated_chunks_[structure_chunk].add_cube_at(4, 11, 15, BlockType::DEBUG_WOOL, nullptr);
        generated_chunks_[structure_chunk].add_cube_at(4, 11, 16, BlockType::DEBUG_WOOL, nullptr);

        for (int i = 0; i < static_cast<int>(BlockType::ALWAYS_AT_END_ENUM_SIZE); i++) {
            generated_chunks_[structure_chunk].add_cube_at(i + 8, 5, 12, static_cast<BlockType>(i), nullptr);
            generated_chunks_[structure_chunk].add_cube_at(i + 8, 5, -4, static_cast<BlockType>(i), nullptr);
        }
    }

    std::map<std::pair<int, int>, Chunk> *WorldGenerator::get_generated_chunks() { return &generated_chunks_; }

    const std::vector<FaceType> WorldGenerator::get_face_alternatives(const FaceType face_type) {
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

    std::vector<Vertex> WorldGenerator::get_vertices() { return vertices_; }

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

    void WorldGenerator::remove_indexes(const std::vector<int> &indexes_to_remove) {
        if (indexes_to_remove.empty()) {
            return;
        }

        const int vertices_face_size = static_cast<int>(vertices_.size()) / VERTICES_PER_FACE;

        // Track which faces need to be moved
        std::set<int> indexes_to_remove_set(indexes_to_remove.begin(), indexes_to_remove.end());

        // Find the last faces of the vector that can be swapped with the ones the remove
        std::vector<int> replacement_faces;
        for (int i = vertices_face_size - 1; i >= 0 && replacement_faces.size() < indexes_to_remove.size(); --i) {
            if (!indexes_to_remove_set.contains(i)) {
                replacement_faces.push_back(i);
            }
        }

        // Move faces from end to fill gaps
        int replacement_index = 0;
        for (int index_to_remove: indexes_to_remove) {
            // If this index is already at the end, we don't need to move anything
            if (index_to_remove >= vertices_face_size - static_cast<int>(indexes_to_remove.size())) {
                continue;
            }

            // Find a replacement face that's not being removed
            while (replacement_index < static_cast<int>(replacement_faces.size()) &&
                   replacement_faces[replacement_index] <= index_to_remove) {
                replacement_index++;
            }

            if (replacement_index < static_cast<int>(replacement_faces.size())) {
                override_first_index_face_with_second(index_to_remove, replacement_faces[replacement_index]);
                replacement_index++;
            }
        }

        // Shrink the vertices vector
        vertices_.resize(vertices_.size() - indexes_to_remove.size() * VERTICES_PER_FACE);
    }

    void WorldGenerator::override_first_index_face_with_second(int index_to_remove, int index_to_move) {
        const int vertex_index_to_remove = index_to_remove * VERTICES_PER_FACE;
        const int vertex_index_to_move = index_to_move * VERTICES_PER_FACE;

        const std::tuple<int, int, int> cube_coords = {vertices_[vertex_index_to_move].cube_x,
                                                       vertices_[vertex_index_to_move].cube_y,
                                                       vertices_[vertex_index_to_move].cube_z};

        const FaceType face_type = static_cast<FaceType>(vertices_[vertex_index_to_move].face_type);

        // Move the vertices
        for (int i = 0; i < VERTICES_PER_FACE; ++i) {
            vertices_[vertex_index_to_remove + i] = vertices_[vertex_index_to_move + i];
        }

        // Update the face index in the Chunk
        if (const auto chunk_position = chunk_position_of_block(std::get<0>(cube_coords), std::get<2>(cube_coords));
            generated_chunks_.contains(chunk_position)) {
            generated_chunks_[chunk_position].update_index_of_face(cube_coords, face_type, index_to_remove);
        }
    }

    void WorldGenerator::add_cube(CubeInfo &cube_info) {
        for (const std::pair<const FaceType, int> &face: cube_info.faces) {
            add_face(cube_info, face.first);
        }
    }

    void WorldGenerator::add_face(CubeInfo &cube_info, FaceType face_type) {
        const Chunk::cube_points_positions_map_type cube_points_positions_map = Chunk::get_cube_points_positions();

        int texture_index = texture_array_->get_block_texture_id_map().at(cube_info.block_name).at(face_type);

        std::vector<int> face_index_vector = {0, 3, 2, 2, 1, 0};
        // std::vector<int> u_vector = {1, 1, 0, 0, 0, 1};
        // std::vector<int> v_vector = {0, 1, 1, 1, 0, 0};

        cube_info.faces[face_type] = static_cast<int>(vertices_.size()) / VERTICES_PER_FACE;

        std::vector<int> u_vector = {0, 0, 1, 1, 1, 0};
        std::vector<int> v_vector = {1, 0, 0, 0, 1, 1};
        for (int i = 0; i < VERTICES_PER_FACE; i++) {
            vertices_.emplace_back(
                    std::get<0>(cube_points_positions_map.at(face_type).at(face_index_vector[i])) + cube_info.x,
                    std::get<1>(cube_points_positions_map.at(face_type).at(face_index_vector[i])) + cube_info.y,
                    std::get<2>(cube_points_positions_map.at(face_type).at(face_index_vector[i])) + cube_info.z,
                    cube_info.x, cube_info.y, cube_info.z, u_vector[i], v_vector[i], texture_index, face_type);
        }
    }

    void WorldGenerator::do_pending_modifications() {
        for (auto [chunk_position, x, y, z, block_type]: pending_modifications_) {
            generated_chunks_[chunk_position].add_cube_at(x, y, z, block_type, this);
        }

        pending_modifications_.clear();
    }

} // namespace minimc
