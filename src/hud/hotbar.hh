#pragma once
#include <memory>


#include "../objects/block_type_enum.hh"
#include "../textures/texture.hh"
#include "item_type_enum.hh"

namespace minimc {

    struct HotbarSlot {
        int number = 0;
        bool flat_texture = false;
        BlockType block = NO_BLOCK;
        ItemType item = NO_ITEM;

        int texture_indexes[6] = {-1, -1, -1, -1, -1, -1};
        int screen_indexes[6] = {-1, -1, -1, -1, -1, -1};
    };

    struct Hotbar {
        HotbarSlot slots[9];
        int selected_hotbar_slot = 0;

        Texture *hotbar_texture;

        // Constructor
        Hotbar(Texture *hotbar_texture);
        static std::unique_ptr<Hotbar> make_unique(Texture *texture);
    };

} // namespace minimc
