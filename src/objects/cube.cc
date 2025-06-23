#include "cube.hh"

#include <algorithm>
#include <optional>
#include <vector>

namespace minimc {

    const std::vector<Vertex>& Cube::get_vector() const { return vector_; }

    Cube::Cube(const texture_id_map &map) : look_up_texture_ids_(map) {}

    std::unique_ptr<Cube> Cube::make_unique(const texture_id_map &map) { return std::make_unique<Cube>(map); }

    void Cube::add_point(const float x, const float y, const float z, const float u, const float v,
                         const int texture_index, const FaceType face_type) {
        vector_.emplace_back(x, y, z, position_[0], position_[1], position_[2], u, v, texture_index, face_type);
    }
    void Cube::add_face(math::Vector3 point1, math::Vector3 point2, math::Vector3 point3, math::Vector3 point4,
                        const BlockName cube_type, const FaceType initial_face_type) {

        FaceType face_type = initial_face_type;
        int texture_index;
        if (cube_type == NO_BLOCK && face_type == NO_FACE) {
            texture_index = 0;
        } else {
            if (!look_up_texture_ids_[cube_type].contains(face_type)) {
                if (face_type == FRONT || face_type == BACK || face_type == LEFT || face_type == RIGHT) {
                    if (look_up_texture_ids_[cube_type].contains(SIDE)) {
                        face_type = SIDE;
                    } else {
                        face_type = ALL;
                    }
                } else {
                    face_type = ALL;
                }
            }
            texture_index = look_up_texture_ids_[cube_type][face_type];
        }

        // Upper-left triangle |/
        add_point(point1[0], point1[1], point1[2], 0.0f, 1.0f, texture_index, initial_face_type);
        add_point(point2[0], point2[1], point2[2], 0.0f, 0.0f, texture_index, initial_face_type);
        add_point(point3[0], point3[1], point3[2], 1.0f, 0.0f, texture_index, initial_face_type);

        // Lower-right triangle /|
        add_point(point1[0], point1[1], point1[2], 0.0f, 1.0f, texture_index, initial_face_type);
        add_point(point3[0], point3[1], point3[2], 1.0f, 0.0f, texture_index, initial_face_type);
        add_point(point4[0], point4[1], point4[2], 1.0f, 1.0f, texture_index, initial_face_type);
    }

    bool Cube::add_cube_at(const math::Vector3 &position, const float edge_size, const BlockName cube_type) {
        position_ = position;

        if (!insert_cube_info(position, CubeInfo(edge_size, cube_type, size_))) {
            return false;
        }

        const float l = edge_size;
        // +x is right
        const float x = position[0];
        // +y is up
        const float y = position[1];
        // -z is front
        const float z = position[2];

        // Clock-wise order for triangle vertices for backface-culling

        // Front face (facing +Z)
        add_face(minimc::math::Vector3{x, y, z}, minimc::math::Vector3{x, y + l, z},
                 minimc::math::Vector3{x + l, y + l, z}, minimc::math::Vector3{x + l, y, z}, cube_type, FRONT);

        // Back face (facing -Z)
        add_face(minimc::math::Vector3{x + l, y, z + l}, minimc::math::Vector3{x + l, y + l, z + l},
                 minimc::math::Vector3{x, y + l, z + l}, minimc::math::Vector3{x, y, z + l}, cube_type, BACK);

        // Left face (facing -X)
        add_face(minimc::math::Vector3{x, y, z + l}, minimc::math::Vector3{x, y + l, z + l},
                 minimc::math::Vector3{x, y + l, z}, minimc::math::Vector3{x, y, z}, cube_type, LEFT);

        // Right face (facing +X)
        add_face(minimc::math::Vector3{x + l, y, z}, minimc::math::Vector3{x + l, y + l, z},
                 minimc::math::Vector3{x + l, y + l, z + l}, minimc::math::Vector3{x + l, y, z + l}, cube_type, RIGHT);

        // Bottom face (facing -Y)
        add_face(minimc::math::Vector3{x, y, z + l}, minimc::math::Vector3{x, y, z}, minimc::math::Vector3{x + l, y, z},
                 minimc::math::Vector3{x + l, y, z + l}, cube_type, BOTTOM);

        // Top face (facing +Y)
        add_face(minimc::math::Vector3{x, y + l, z}, minimc::math::Vector3{x, y + l, z + l},
                 minimc::math::Vector3{x + l, y + l, z + l}, minimc::math::Vector3{x + l, y + l, z}, cube_type, TOP);

        size_++;
        return true;
    }

    // FIXME: NOT OPTIMAL AT ALL
    bool Cube::remove_cube_at(const math::Vector3 &cube_position) {

        if (vector_.empty()) {
            std::cerr << "No cube to remove" << std::endl;
            return false;
        }

        std::optional<CubeInfo> cube_info = get_cube_info(cube_position);

        if (!cube_info.has_value()) {
            std::cerr << "Cannot find cube info" << std::endl;
            return false;
        }

        static constexpr int vertices_per_cube = (3 * 2) * 6; // 2 triangles for 6 faces

        const int cube_index = cube_info->index;

        const auto last_vertex = vector_[vertices_per_cube * size_ - 1];
        const math::Vector3 last_cube_position = {last_vertex.cube_x, last_vertex.cube_y, last_vertex.cube_z};

        std::optional<CubeInfo> last_cube_info = get_cube_info(last_cube_position);

        if (!last_cube_info.has_value()) {
            std::cerr << "Cannot find last cube info" << std::endl;
            return false;
        }

        const int last_cube_index = last_cube_info->index;

        if (cube_index != last_cube_index) {
            // cube to remove is not the last one

            for (int i = vertices_per_cube - 1; i >= 0; --i) {
                vector_[cube_index * vertices_per_cube + i] = vector_[last_cube_index * vertices_per_cube + i];
            }

            // Update last cube index
            last_cube_info->index = cube_index;
            update_cube_info(last_cube_position, last_cube_info.value());
        }

        remove_cube_info(cube_position);

        size_--;
        vector_.resize(vertices_per_cube * size_);
        return true;
    }

    bool Cube::add_cube_next_to(math::Vector4 selected_cube_face) {
        math::Vector3 cube_position = selected_cube_face;
        FaceType face_type = static_cast<FaceType>(selected_cube_face[3]);

        std::optional<CubeInfo> cube_info = get_cube_info(cube_position);

        if (!cube_info.has_value()) {
            return false;
        }

        switch (face_type) {
            case FRONT:
                cube_position[2] = cube_position[2] - cube_info->edge_size;
                break;
            case BACK:
                cube_position[2] = cube_position[2] + cube_info->edge_size;
                break;
            case LEFT:
                cube_position[0] = cube_position[0] - cube_info->edge_size;
                break;
            case RIGHT:
                cube_position[0] = cube_position[0] + cube_info->edge_size;
                break;
            case BOTTOM:
                cube_position[1] = cube_position[1] - cube_info->edge_size;
                break;
            case TOP:
                cube_position[1] = cube_position[1] + cube_info->edge_size;
                break;
            default:
                break;
        }

        return add_cube_at(cube_position, cube_info->edge_size, cube_info->cube_type);
    }

    bool Cube::remove_cube_info(const math::Vector3 cube_position) {
        const float x = cube_position[0];
        const float y = cube_position[1];
        const float z = cube_position[2];

        if (!position_cube_info_map_.contains(x)) {
            std::cerr << "It should have a cube here" << std::endl;
            return false;
        }

        if (!position_cube_info_map_.at(x).contains(y)) {
            std::cerr << "It should have a cube here" << std::endl;
            return false;
        }

        if (!position_cube_info_map_.at(x).at(y).contains(z)) {
            std::cerr << "It should have a cube here" << std::endl;
            return false;
        }

        position_cube_info_map_.at(x).at(y).erase(z);
        return true;
    }

    bool Cube::update_cube_info(const math::Vector3 cube_position, CubeInfo cube_info) {
        position_cube_info_map_.at(cube_position[0]).at(cube_position[1]).insert_or_assign(cube_position[2], cube_info);
        return true;
    }

    bool Cube::insert_cube_info(const math::Vector3 cube_position, CubeInfo cube_info) {
        const float x = cube_position[0];
        const float y = cube_position[1];
        const float z = cube_position[2];

        if (!position_cube_info_map_.contains(x)) {
            std::map<float, std::map<float, CubeInfo>> map_y;
            position_cube_info_map_.insert_or_assign(x, map_y);
        }

        if (!position_cube_info_map_.at(x).contains(y)) {
            std::map<float, CubeInfo> map_z;
            position_cube_info_map_.at(x).insert_or_assign(y, map_z);
        }

        if (position_cube_info_map_.at(x).at(y).contains(z)) {
            std::cerr << "It shouldn't have a cube here" << std::endl;
            return false;
        }

        position_cube_info_map_.at(x).at(y).insert_or_assign(z, cube_info);
        return true;
    }

    std::optional<CubeInfo> Cube::get_cube_info(const math::Vector3 cube_position) const {
        if (!position_cube_info_map_.contains(cube_position[0])) {
            return std::nullopt;
        }

        if (!position_cube_info_map_.at(cube_position[0]).contains(cube_position[1])) {
            return std::nullopt;
        }

        if (!position_cube_info_map_.at(cube_position[0]).at(cube_position[1]).contains(cube_position[2])) {
            return std::nullopt;
        }

        return position_cube_info_map_.at(cube_position[0]).at(cube_position[1]).at(cube_position[2]);
    }

} // namespace minimc
