#pragma once

#include <world/world_generator.hh>

namespace minimc {

    class SuperFlatWorldGenerator : public WorldGenerator {

    public:
        SuperFlatWorldGenerator(TextureArray *texture_array, std::pair<int, int> player_position, int render_distance);
    };

} // namespace minimc
