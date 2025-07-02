#pragma once

#include <set>

#include <objects/block_type_enum.hh>
#include <objects/face_type_enum.hh>

namespace minimc {

    struct CubeInfo {
        int x;
        int y;
        int z;
        BlockType block_name;
        std::set<FaceType> faces;
        int face_indexes[6] = {-1, -1, -1, -1, -1, -1};

        CubeInfo(int x, int y, int z, BlockType block_name);
        void add_face(FaceType face_type);
        void remove_face(FaceType face_type);
    };

} // namespace minimc
