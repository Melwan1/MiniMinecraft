#pragma once

#include <atomic>
#include <functional>
#include <optional>
#include <set>

#include <objects/chunk.hh>
#include <textures/texture_array.hh>
#include <vertex.hh>

#include "math/vector.hh"

#define CHUNK_SIZE 16
#define MIN_BLOCK_Y_PLACEMENT 0
#define MAX_BLOCK_Y_PLACEMENT 128

namespace minimc {

    class WorldGenerator {

    public:
        WorldGenerator(const std::function<BlockType(int, int, int)> &base_generator, TextureArray *texture_array);

        static std::pair<int, int> chunk_position_of_block(float x, float z);
        void unload_chunks(const std::set<std::pair<int, int>> &chunks_to_unload);
        void load_chunks(const std::vector<std::pair<int, int>> &chunks_to_load);
        bool load_chunks_around_player(const std::pair<float, float> &player_position, int render_distance);
        void generate_chunks(const std::vector<std::pair<int, int>> &chunks);
        void init_structures();
        std::map<std::pair<int, int>, Chunk> *get_generated_chunks();

        bool add_cube_next_to(math::Vector3 cube_position, BlockType block_type, FaceType face_type);
        bool remove_cube_at(math::Vector3 cube_position);
        bool add_cube_at(math::Vector3 cube_position, BlockType block_type);

        std::map<std::pair<int, int>, Chunk> &get_generated_chunks() const;
        std::vector<Vertex> get_vertices();

        std::optional<CubeInfo> get_cube_info(math::Vector4 cube_position);

        void override_first_index_face_with_second(int index_to_remove, int index_to_move);
        void remove_indexes(const std::vector<int> &indexes_to_remove);

        void add_cube(CubeInfo &cube_info);
        void add_face(CubeInfo &cube_info, FaceType face_type);

        void do_pending_modifications();

        static const std::vector<FaceType> get_face_alternatives(FaceType face_type);
        static int get_value_at_tuple_index(std::tuple<int, int, int> tuple, int index);

    private:
        std::pair<int, int> player_chunk_position_ = {-1, -1};
        std::set<std::pair<int, int>> loaded_chunks_;
        std::map<std::pair<int, int>, Chunk> generated_chunks_;
        std::function<BlockType(int, int, int)> base_generator_;
        TextureArray *texture_array_;
        std::vector<Vertex> vertices_;

        struct Modification {
            std::pair<int, int> chunk_position;
            int x, y, z;
            BlockType block_type;

            Modification() = default;
            Modification(const std::pair<int, int> &chunk_position, int x, int y, int z, BlockType block_type) :
                chunk_position(chunk_position), x(x), y(y), z(z), block_type(block_type) {}
        };

        std::vector<Modification> pending_modifications_;
    };

} // namespace minimc
