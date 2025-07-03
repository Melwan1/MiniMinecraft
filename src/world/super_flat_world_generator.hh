#pragma once

#include <world/world_generator.hh>

namespace minimc {

    class SuperFlatWorldGenerator : public WorldGenerator {

    public:
        SuperFlatWorldGenerator(TextureArray *texture_array);
        static std::unique_ptr<WorldGenerator> make_unique(TextureArray *texture_array);
    };

} // namespace minimc
