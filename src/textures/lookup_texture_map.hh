#pragma once

#include <map>

#include "objects/block_type_enum.hh"
#include "objects/face_type_enum.hh"
#include "objects/item_type_enum.hh"

namespace minimc {
    using block_texture_id_map = std::map<BlockType, std::map<FaceType, int>>;
    using item_texture_id_map = std::map<ItemType, int>;

    static std::map<std::string, std::map<BlockType, std::vector<FaceType>>> look_up_block_texture_paths = {
            // {"grass_block_top", {{"grass", {"top"}}}},
            {"grass_block_top_plains", {{GRASS, {TOP}}, {MOSS, {ALL}}}},
            {"grass_block_side", {{GRASS, {SIDE}}}},
            {"dirt", {{GRASS, {BOTTOM}}, {DIRT, {ALL}}}},
            {"stone", {{STONE, {ALL}}}}};

    static std::map<std::string, ItemType> look_up_item_texture_paths = {
            {{"apple", {APPLE}}, {"golden_apple", {GOLDEN_APPLE}}}};

} // namespace minimc
