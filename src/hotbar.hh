#pragma once
#include <memory>


#include "objects/block_name_enum.hh"
#include "textures/texture.hh"

namespace minimc {

    struct HotbarSlot {
        int number = 0;
        BlockName block = NO_BLOCK;
        int texture_indexes[3] = {-1, -1, -1};
        int screen_indexes[3] = {-1, -1, -1};
    };

    struct Hotbar {
        HotbarSlot slots[9];
        Texture* texture;

        Hotbar(Texture *texture);
        static std::unique_ptr<Hotbar> make_unique(Texture* texture);
    };

} // namespace minimc
