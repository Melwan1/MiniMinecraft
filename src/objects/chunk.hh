#pragma once

#include <map>
#include <tuple>

#include <objects/cube_info.hh>

namespace minimc {

    class Chunk {

        using coordinate_type = std::tuple<int, int, int>;
        using map_type = std::map<coordinate_type, CubeInfo>;

    public:
        const map_type &get_cubes() const;
        void add_cube(int x, int y, int z, BlockType block_type);
        void remove_cube(int x, int y, int z);

    private:
        map_type cubes_;
    };

} // namespace minimc
