#pragma once

#include <functional>

#include <objects/chunk.hh>
#include <objects/cube_info.hh>

#define CHUNK_SIZE 16
#define MIN_BLOCK_Y_PLACEMENT 0
#define MAX_BLOCK_Y_PLACEMENT 128

namespace minimc {

    class WorldGenerator {

    public:
        WorldGenerator(const std::function<CubeInfo(int, int, int)> &base_generator,
                       std::pair<int, int> player_position, int render_distance);
        const std::map<std::pair<int, int>, Chunk> &generate_chunks() const;

    private:
        std::map<std::pair<int, int>, Chunk> chunks_;
        std::pair<int, int> player_chunk_position_;
        std::function<CubeInfo(int, int, int)> base_generator_;
    };

} // namespace minimc
