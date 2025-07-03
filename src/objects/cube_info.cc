#include "cube_info.hh"

namespace minimc {

    CubeInfo::CubeInfo(int x, int y, int z, BlockType block_name) : x(x), y(y), z(z), block_name(block_name) {
        faces.insert_or_assign(FaceType::TOP, -1);
        faces.insert_or_assign(FaceType::BOTTOM, -1);
        faces.insert_or_assign(FaceType::FRONT, -1);
        faces.insert_or_assign(FaceType::LEFT, -1);
        faces.insert_or_assign(FaceType::RIGHT, -1);
        faces.insert_or_assign(FaceType::BACK, -1);
    }

    void CubeInfo::add_face(FaceType face_type, int index) { faces.insert_or_assign(face_type, index); }

    void CubeInfo::remove_face(FaceType face_type) { faces.erase(face_type); }

} // namespace minimc
