#pragma once

#include <functional>

#include <objects/chunk.hh>
#include <objects/cube_info.hh>
#include <textures/texture_array.hh>
#include <vertex.hh>

#define CHUNK_SIZE 16
#define MIN_BLOCK_Y_PLACEMENT 0
#define MAX_BLOCK_Y_PLACEMENT 128

namespace minimc {

    class WorldGenerator {

    public:
        WorldGenerator(const std::function<BlockType(int, int, int)> &base_generator, TextureArray *texture_array,
                       std::pair<int, int> player_position, int render_distance);
        const std::map<std::pair<int, int>, Chunk> &generate_chunks() const;
        const std::vector<Vertex> generate_vertices() const;
        static const std::vector<FaceType> get_face_alternatives(FaceType face_type);
        static int get_value_at_tuple_index(const std::tuple<int, int, int> tuple, int index);

    private:
        std::map<std::pair<int, int>, Chunk> chunks_;
        std::pair<int, int> player_chunk_position_;
        std::function<BlockType(int, int, int)> base_generator_;
        TextureArray *texture_array_;
    };

} // namespace minimc
