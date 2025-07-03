#include "super_flat_world_generator.hh"

namespace minimc {

    SuperFlatWorldGenerator::SuperFlatWorldGenerator(TextureArray *texture_array) :
        WorldGenerator(
                [](int x, int y, int z) {
                    if (y == 0) {
                        return BlockType::BEDROCK;
                    }
                    if (y == 1) {
                        return BlockType::STONE;
                    }
                    if (y <= 3) {
                        return BlockType::DIRT;
                    }
                    if (y == 4) {
                        return BlockType::GRASS;
                    }
                    if (x == 80) {
                        return static_cast<BlockType>(((y + z) % static_cast<int>(BlockType::ALWAYS_AT_END_ENUM_SIZE) +
                                                       static_cast<int>(BlockType::ALWAYS_AT_END_ENUM_SIZE)) %
                                                      static_cast<int>(BlockType::ALWAYS_AT_END_ENUM_SIZE));
                    }
                    return BlockType::NO_BLOCK;
                },
                texture_array) {}

    std::unique_ptr<minimc::WorldGenerator> SuperFlatWorldGenerator::make_unique(TextureArray *texture_array) {
        return std::make_unique<SuperFlatWorldGenerator>(texture_array);
    };

} // namespace minimc
