#include "cube_info.hh"

namespace minimc {

    CubeInfo::CubeInfo(int x, int y, int z, BlockType block_name) : x(x), y(y), z(z), block_name(block_name) {
        faces.emplace(FaceType::TOP);
        faces.emplace(FaceType::BOTTOM);
        faces.emplace(FaceType::FRONT);
        faces.emplace(FaceType::LEFT);
        faces.emplace(FaceType::RIGHT);
        faces.emplace(FaceType::BACK);
    }

    void CubeInfo::add_face(FaceType face_type) { faces.emplace(face_type); }

    void CubeInfo::remove_face(FaceType face_type) { faces.erase(face_type); }

} // namespace minimc
