#include "super_flat_world_generator.hh"

namespace minimc {

    SuperFlatWorldGenerator::SuperFlatWorldGenerator(TextureArray *texture_array, std::pair<int, int> player_position,
                                                     int render_distance) :
        WorldGenerator(
                [](int, int y, int) {
                    if (y == 0) {
                        return BlockType::BEDROCK;
                    }
                    if (y <= 3) {
                        return BlockType::DIRT;
                    }
                    if (y == 4) {
                        return BlockType::GRASS;
                    }
                    return BlockType::NO_BLOCK;
                },
                texture_array, player_position, render_distance) {};

} // namespace minimc
