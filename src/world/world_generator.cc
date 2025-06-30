#include "world_generator.hh"

#include <iostream>

#include <objects/chunk.hh>

namespace minimc {

    WorldGenerator::WorldGenerator(const std::function<BlockType(int, int, int)> &base_generator,
                                   TextureArray *texture_array, std::pair<int, int> player_position,
                                   int render_distance) {
        base_generator_ = base_generator;
        texture_array_ = texture_array;
        player_chunk_position_ = {
                player_position.first / CHUNK_SIZE * CHUNK_SIZE,
                player_position.second / CHUNK_SIZE * CHUNK_SIZE,
        };
        // get a list of chunks to load
        for (int y_pos = MIN_BLOCK_Y_PLACEMENT; y_pos < MAX_BLOCK_Y_PLACEMENT; y_pos++) {
            for (int z_pos = player_chunk_position_.second - render_distance * CHUNK_SIZE;
                 z_pos < player_chunk_position_.second + render_distance * CHUNK_SIZE; z_pos++) {
                for (int x_pos = player_chunk_position_.first - render_distance * CHUNK_SIZE;
                     x_pos < player_chunk_position_.first + render_distance * CHUNK_SIZE; x_pos++) {
                    BlockType generated_block_type = base_generator_(x_pos, y_pos, z_pos);
                    if (generated_block_type == BlockType::NO_BLOCK) {
                        continue;
                    }
                    chunks_[{x_pos / CHUNK_SIZE * CHUNK_SIZE, y_pos / CHUNK_SIZE * CHUNK_SIZE}].add_cube(
                            x_pos % CHUNK_SIZE, y_pos, z_pos % CHUNK_SIZE, generated_block_type);
                }
            }
        }
    }

    const std::map<std::pair<int, int>, Chunk> &WorldGenerator::generate_chunks() const { return chunks_; }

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

    const std::vector<Vertex> WorldGenerator::generate_vertices() const {

        const Chunk::cube_points_positions_map_type cube_points_positions_map = Chunk::get_cube_points_positions();
        std::vector<Vertex> vertices;
        for (const auto &[position, chunk]: chunks_) {
            for (const auto &[cube_position, cube_info]: chunk.get_cubes()) {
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
        for (const auto &vertex: vertices) {
            std::cout << vertex << "\n";
        }

        return vertices;
    }

} // namespace minimc
