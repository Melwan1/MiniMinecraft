#pragma once

#include <functional>

#include <objects/chunk.hh>
#include <textures/texture_array.hh>
#include <vertex.hh>

#define CHUNK_SIZE 16
#define MIN_BLOCK_Y_PLACEMENT 0
#define MAX_BLOCK_Y_PLACEMENT 128

namespace minimc {

    class WorldGenerator {

    public:
        WorldGenerator(const std::function<BlockType(int, int, int)> &base_generator, TextureArray *texture_array);

        bool load_chunks_around_player(const std::pair<float, float> &player_position, int render_distance);
        void generate_chunks(const std::vector<std::pair<int, int>> &chunks);

        const std::map<std::pair<int, int>, Chunk> &get_generated_chunks() const;
        std::vector<Vertex> generate_vertices();
        static const std::vector<FaceType> get_face_alternatives(FaceType face_type);
        static int get_value_at_tuple_index(std::tuple<int, int, int> tuple, int index);

    private:
        std::pair<int, int> player_chunk_position_ = {-1, -1};
        std::vector<std::pair<int, int>> loaded_chunks_;
        std::map<std::pair<int, int>, Chunk> generated_chunks_;
        std::function<BlockType(int, int, int)> base_generator_;
        TextureArray *texture_array_;
        std::vector<Vertex> vertices_;
    };

} // namespace minimc
