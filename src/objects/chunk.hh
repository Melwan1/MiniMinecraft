#pragma once

#include <map>
#include <tuple>

#include <objects/cube_info.hh>
#include <objects/face_type_enum.hh>
#include <vector>
#include <world/world_generator.hh>

namespace minimc {

    class Chunk {

    public:
        using coordinate_type = std::tuple<int, int, int>;
        using map_type = std::map<coordinate_type, CubeInfo>;
        using cube_points_positions_map_type = std::map<FaceType, std::vector<std::tuple<int, int, int>>>;

        const map_type &get_cubes() const;
        void add_cube(int x, int y, int z, BlockType block_type);
        void add_cube_next_to(int x, int y, int z, BlockType block_type, FaceType face_type);
        void remove_cube(int x, int y, int z);

        static int get_u_column(FaceType face_type);
        static int get_v_column(FaceType face_type);
        static const cube_points_positions_map_type &get_cube_points_positions();

    private:
        map_type cubes_;
    };

} // namespace minimc
