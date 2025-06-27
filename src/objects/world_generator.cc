#include "world_generator.hh"

namespace minimc {

    WorldGenerator::WorldGenerator(const std::function<CubeInfo(int, int, int)> &base_generator,
                                   std::pair<int, int> player_position, int render_distance) {
        base_generator_ = base_generator;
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
                    CubeInfo generated_object = base_generator_(x_pos, y_pos, z_pos);
                    if (generated_object.block_name == BlockName::NO_BLOCK) {
                        continue;
                    }
                    chunks_[{x_pos / CHUNK_SIZE * CHUNK_SIZE, y_pos / CHUNK_SIZE * CHUNK_SIZE}].add_cube(
                            x_pos % CHUNK_SIZE, y_pos, z_pos % CHUNK_SIZE, generated_object.block_name);
                }
            }
        }
    }

    const std::map<std::pair<int, int>, Chunk> &WorldGenerator::generate_chunks() const { return chunks_; }

} // namespace minimc
