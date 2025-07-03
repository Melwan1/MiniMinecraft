#pragma once

#include <map>

#include <objects/block_type_enum.hh>
#include <objects/face_type_enum.hh>

namespace minimc {

    struct CubeInfo {
        int x;
        int y;
        int z;
        BlockType block_name;
        std::map<FaceType, int> faces = {};

        CubeInfo(int x, int y, int z, BlockType block_name);
        void add_face(FaceType face_type, int index);
        void remove_face(FaceType face_type);
    };

} // namespace minimc
