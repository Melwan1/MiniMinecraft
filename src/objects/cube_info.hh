#pragma once

#include <set>

#include <objects/block_name_enum.hh>
#include <objects/face_type_enum.hh>

namespace minimc {

    struct CubeInfo {
        int x;
        int y;
        int z;
        BlockName block_name;
        std::set<FaceType> faces;

        CubeInfo(int x, int y, int z, BlockName block_name);
        void add_face(FaceType face_type);
        void remove_face(FaceType face_type);
    };

} // namespace minimc
