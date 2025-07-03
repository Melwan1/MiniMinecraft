#pragma once

#include <functional>

#include <map>
#include <tuple>
#include <utility>

#include <objects/face_type_enum.hh>
#include <vector>

#include "block_type_enum.hh"
#include "cube_info.hh"

#define VERTICES_PER_FACE 6

namespace minimc {

    class WorldGenerator;
    class Chunk {

    public:
        using coordinate_type = std::tuple<int, int, int>;
        using map_type = std::map<coordinate_type, CubeInfo>;
        using cube_points_positions_map_type = std::map<FaceType, std::vector<std::tuple<int, int, int>>>;

        bool add_cube_at(int x, int y, int z, BlockType block_type, WorldGenerator *world_generator);
        bool remove_cube(int x, int y, int z, WorldGenerator *world_generator);
        void update_index_of_face(const std::tuple<int, int, int> &cube_position, minimc::FaceType face_type,
                                  int new_index);
        map_type &get_cubes();

        static int get_u_column(FaceType face_type);
        static int get_v_column(FaceType face_type);
        static const cube_points_positions_map_type &get_cube_points_positions();

    private:
        map_type cubes_;
    };

} // namespace minimc
