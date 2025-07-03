#include "cube.hh"

#include <optional>
#include <vector>

namespace minimc {

    const std::vector<Vertex> &Cube::get_vector() const { return vector_; }

    Cube::Cube(TextureArray *texture_array) : texture_array_(texture_array) {}

    std::unique_ptr<Cube> Cube::make_unique(TextureArray *texture_array) {
        return std::make_unique<Cube>(texture_array);
    }

    void Cube::add_point(const float x, const float y, const float z, const float u, const float v,
                         const int texture_index, const FaceType face_type) {
        vector_.emplace_back(x, y, z, position_[0], position_[1], position_[2], u, v, texture_index, face_type);
    }

    void Cube::add_face(math::Vector3 point1, math::Vector3 point2, math::Vector3 point3, math::Vector3 point4,
                        const BlockType cube_type, const FaceType initial_face_type) {

        FaceType face_type = initial_face_type;
        if (!texture_array_->get_block_texture_id_map()[cube_type].contains(face_type)) {
            // FRONT, BACK, LEFT, and RIGHT
            if (face_type < 4) {
                if (texture_array_->get_block_texture_id_map()[cube_type].contains(SIDE)) {
                    face_type = SIDE;
                } else {
                    face_type = ALL;
                }
            }
            // TOP and BOTTOM
            else {
                if (texture_array_->get_block_texture_id_map()[cube_type].contains(SWITCH)) {
                    face_type = SWITCH;
                } else {
                    face_type = ALL;
                }
            }
        }
        const int texture_index = texture_array_->get_block_texture_id_map()[cube_type][face_type];

        // Upper-left triangle |/
        add_point(point1[0], point1[1], point1[2], 0.0f, 1.0f, texture_index, initial_face_type);
        add_point(point2[0], point2[1], point2[2], 0.0f, 0.0f, texture_index, initial_face_type);
        add_point(point3[0], point3[1], point3[2], 1.0f, 0.0f, texture_index, initial_face_type);

        // Lower-right triangle /|
        add_point(point1[0], point1[1], point1[2], 0.0f, 1.0f, texture_index, initial_face_type);
        add_point(point3[0], point3[1], point3[2], 1.0f, 0.0f, texture_index, initial_face_type);
        add_point(point4[0], point4[1], point4[2], 1.0f, 1.0f, texture_index, initial_face_type);

        update_cube_info_faces_bool(position_, initial_face_type, true);
        update_cube_info_face_index(position_, initial_face_type, face_size_);

        face_size_++;
    }

    bool Cube::add_cube_at(const math::Vector3 &position, const float edge_size, const BlockType cube_type) {
        position_ = position;

        if (!insert_cube_info(position, CubeInfo2(edge_size, cube_type))) {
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

        std::optional<CubeInfo2> neighbour_cube_info;
        math::Vector3 neighbour_cube_position;

        // Front face (facing -Z)
        neighbour_cube_position = {x, y, z - l};
        neighbour_cube_info = get_cube_info(neighbour_cube_position);

        if (neighbour_cube_info.has_value() && neighbour_cube_info->edge_size == l) {
            remove_face_at(neighbour_cube_position, BACK);
        } else {
            add_face(math::Vector3{x, y, z}, math::Vector3{x, y + l, z}, math::Vector3{x + l, y + l, z},
                     math::Vector3{x + l, y, z}, cube_type, FRONT);
        }

        // Back face (facing +Z)
        neighbour_cube_position = {x, y, z + l};
        neighbour_cube_info = get_cube_info(neighbour_cube_position);

        if (neighbour_cube_info.has_value() && neighbour_cube_info->edge_size == l) {
            remove_face_at(neighbour_cube_position, FRONT);
        } else {
            add_face(math::Vector3{x + l, y, z + l}, math::Vector3{x + l, y + l, z + l}, math::Vector3{x, y + l, z + l},
                     math::Vector3{x, y, z + l}, cube_type, BACK);
        }

        // Left face (facing -X)
        neighbour_cube_position = {x - l, y, z};
        neighbour_cube_info = get_cube_info(neighbour_cube_position);

        if (neighbour_cube_info.has_value() && neighbour_cube_info->edge_size == l) {
            remove_face_at(neighbour_cube_position, RIGHT);
        } else {
            add_face(math::Vector3{x, y, z + l}, math::Vector3{x, y + l, z + l}, math::Vector3{x, y + l, z},
                     math::Vector3{x, y, z}, cube_type, LEFT);
        }

        // Right face (facing +X)
        neighbour_cube_position = {x + l, y, z};
        neighbour_cube_info = get_cube_info(neighbour_cube_position);

        if (neighbour_cube_info.has_value() && neighbour_cube_info->edge_size == l) {
            remove_face_at(neighbour_cube_position, LEFT);
        } else {
            add_face(math::Vector3{x + l, y, z}, math::Vector3{x + l, y + l, z}, math::Vector3{x + l, y + l, z + l},
                     math::Vector3{x + l, y, z + l}, cube_type, RIGHT);
        }

        // Bottom face (facing -Y)
        neighbour_cube_position = {x, y - l, z};
        neighbour_cube_info = get_cube_info(neighbour_cube_position);

        if (neighbour_cube_info.has_value() && neighbour_cube_info->edge_size == l) {
            remove_face_at(neighbour_cube_position, TOP);
        } else {
            add_face(math::Vector3{x, y, z + l}, math::Vector3{x, y, z}, math::Vector3{x + l, y, z},
                     math::Vector3{x + l, y, z + l}, cube_type, BOTTOM);
        }

        // Top face (facing +Y)
        neighbour_cube_position = {x, y + l, z};
        neighbour_cube_info = get_cube_info(neighbour_cube_position);

        if (neighbour_cube_info.has_value() && neighbour_cube_info->edge_size == l) {
            remove_face_at(neighbour_cube_position, BOTTOM);
        } else {
            add_face(math::Vector3{x, y + l, z}, math::Vector3{x, y + l, z + l}, math::Vector3{x + l, y + l, z + l},
                     math::Vector3{x + l, y + l, z}, cube_type, TOP);
        }

        return true;
    }

    bool Cube::remove_cube_at(const math::Vector3 &cube_position) {

        if (vector_.empty()) {
            std::cerr << "No cube to remove" << std::endl;
            return false;
        }

        std::optional<CubeInfo2> cube_info = get_cube_info(cube_position);

        if (!cube_info.has_value()) {
            std::cerr << "Cannot find cube info" << std::endl;
            return false;
        }

        static constexpr int face_number = 6;

        const float l = cube_info.value().edge_size;
        // +x is right
        const float x = cube_position[0];
        // +y is up
        const float y = cube_position[1];
        // -z is front
        const float z = cube_position[2];

        // Clock-wise order for triangle vertices for backface-culling

        std::optional<CubeInfo2> neighbour_cube_info;
        math::Vector3 neighbour_cube_position;
        BlockType neighbour_cube_type;

        // Add all the neighbour blocks missing faces

        // Front face (facing -Z)
        neighbour_cube_position = {x, y, z - l};
        neighbour_cube_info = get_cube_info(neighbour_cube_position);

        if (neighbour_cube_info.has_value() && neighbour_cube_info->edge_size == l) {
            neighbour_cube_type = neighbour_cube_info.value().cube_type;
            position_ = neighbour_cube_position;
            add_face(math::Vector3{x + l, y, z}, math::Vector3{x + l, y + l, z}, math::Vector3{x, y + l, z},
                     math::Vector3{x, y, z}, neighbour_cube_type, BACK);
        }

        // Back face (facing +Z)
        neighbour_cube_position = {x, y, z + l};
        neighbour_cube_info = get_cube_info(neighbour_cube_position);

        if (neighbour_cube_info.has_value() && neighbour_cube_info->edge_size == l) {
            neighbour_cube_type = neighbour_cube_info.value().cube_type;
            position_ = neighbour_cube_position;
            add_face(math::Vector3{x, y, z + l}, math::Vector3{x, y + l, z + l}, math::Vector3{x + l, y + l, z + l},
                     math::Vector3{x + l, y, z + l}, neighbour_cube_type, FRONT);
        }

        // Left face (facing -X)
        neighbour_cube_position = {x - l, y, z};
        neighbour_cube_info = get_cube_info(neighbour_cube_position);

        if (neighbour_cube_info.has_value() && neighbour_cube_info->edge_size == l) {
            neighbour_cube_type = neighbour_cube_info.value().cube_type;
            position_ = neighbour_cube_position;
            add_face(math::Vector3{x, y, z}, math::Vector3{x, y + l, z}, math::Vector3{x, y + l, z + l},
                     math::Vector3{x, y, z + l}, neighbour_cube_type, RIGHT);
        }

        // Right face (facing +X)
        neighbour_cube_position = {x + l, y, z};
        neighbour_cube_info = get_cube_info(neighbour_cube_position);

        if (neighbour_cube_info.has_value() && neighbour_cube_info->edge_size == l) {
            neighbour_cube_type = neighbour_cube_info.value().cube_type;
            position_ = neighbour_cube_position;
            add_face(math::Vector3{x + l, y, z + l}, math::Vector3{x + l, y + l, z + l}, math::Vector3{x + l, y + l, z},
                     math::Vector3{x + l, y, z}, neighbour_cube_type, LEFT);
        }

        // Bottom face (facing -Y)
        neighbour_cube_position = {x, y - l, z};
        neighbour_cube_info = get_cube_info(neighbour_cube_position);

        if (neighbour_cube_info.has_value() && neighbour_cube_info->edge_size == l) {
            neighbour_cube_type = neighbour_cube_info.value().cube_type;
            position_ = neighbour_cube_position;
            add_face(math::Vector3{x, y, z}, math::Vector3{x, y, z + l}, math::Vector3{x + l, y, z + l},
                     math::Vector3{x + l, y, z}, neighbour_cube_type, TOP);
        }

        // Top face (facing +Y)
        neighbour_cube_position = {x, y + l, z};
        neighbour_cube_info = get_cube_info(neighbour_cube_position);

        if (neighbour_cube_info.has_value() && neighbour_cube_info->edge_size == l) {
            neighbour_cube_type = neighbour_cube_info.value().cube_type;
            position_ = neighbour_cube_position;
            add_face(math::Vector3{x, y + l, z + l}, math::Vector3{x, y + l, z}, math::Vector3{x + l, y + l, z},
                     math::Vector3{x + l, y + l, z + l}, neighbour_cube_type, BOTTOM);
        }

        // Remove all cube faces
        for (int i = 0; i < face_number; i++) {
            if (cube_info.value().faces[i]) {
                remove_face_at(cube_position, static_cast<FaceType>(i));
            }
        }

        remove_cube_info(cube_position);
        return true;
    }

    bool Cube::add_cube_next_to(math::Vector4 selected_cube_face, BlockType block) {
        if (block == NO_BLOCK) {
            return false;
        }

        math::Vector3 cube_position = selected_cube_face;
        const FaceType face_type = static_cast<FaceType>(selected_cube_face[3]);

        const std::optional<CubeInfo2> cube_info = get_cube_info(cube_position);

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

        return add_cube_at(cube_position, cube_info->edge_size, block);
    }

    bool Cube::remove_face_at(const math::Vector3 &cube_position, FaceType face) {
        static constexpr int vertices_per_face = 6; // 2 triangles of 3 vertices each for a face

        std::optional<CubeInfo2> cube_info = get_cube_info(cube_position);
        if (!cube_info.has_value()) {
            std::cerr << "Cannot find cube info" << std::endl;
            return false;
        }

        if (!cube_info.value().faces[face]) {
            std::cerr << "Cannot find cube face" << std::endl;
            return false;
        }

        const int face_index = cube_info.value().face_indexes[face];

        const int last_face_index = face_size_ - 1;
        const auto first_vertex_last_face = vector_[last_face_index * vertices_per_face];
        const math::Vector3 last_cube_position = {first_vertex_last_face.cube_x, first_vertex_last_face.cube_y,
                                                  first_vertex_last_face.cube_z};


        std::optional<CubeInfo2> last_cube_info = get_cube_info(last_cube_position);

        if (!last_cube_info.has_value()) {
            std::cerr << "Cannot find last cube info" << std::endl;
            return false;
        }

        if (face_index != last_face_index) {
            // Face to remove is not the last one

            for (int i = 0; i < vertices_per_face; ++i) {
                vector_[face_index * vertices_per_face + i] = vector_[last_face_index * vertices_per_face + i];
            }

            // Update last cube index
            for (int i = 0; i < vertices_per_face; ++i) {
                if (last_cube_info.value().faces[i] && last_cube_info.value().face_indexes[i] == last_face_index) {
                    update_cube_info_face_index(last_cube_position, static_cast<FaceType>(i), face_index);
                    break;
                }
            }
        }

        update_cube_info_faces_bool(cube_position, face, false);
        update_cube_info_face_index(cube_position, face, last_face_index);

        face_size_--;
        vector_.resize(vector_.size() - vertices_per_face);

        return true;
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

    bool Cube::update_cube_info_face_index(const math::Vector3 cube_position, FaceType face, int face_index) {
        position_cube_info_map_.at(cube_position[0]).at(cube_position[1]).at(cube_position[2]).face_indexes[face] =
                face_index;
        return true;
    }

    bool Cube::update_cube_info_faces_bool(const math::Vector3 cube_position, FaceType face, bool face_bool) {
        position_cube_info_map_.at(cube_position[0]).at(cube_position[1]).at(cube_position[2]).faces[face] = face_bool;
        return true;
    }

    bool Cube::update_cube_info(const math::Vector3 cube_position, CubeInfo2 cube_info) {
        position_cube_info_map_.at(cube_position[0]).at(cube_position[1]).insert_or_assign(cube_position[2], cube_info);
        return true;
    }

    bool Cube::insert_cube_info(const math::Vector3 cube_position, CubeInfo2 cube_info) {
        const float x = cube_position[0];
        const float y = cube_position[1];
        const float z = cube_position[2];

        if (!position_cube_info_map_.contains(x)) {
            std::map<float, std::map<float, CubeInfo2>> map_y;
            position_cube_info_map_.insert_or_assign(x, map_y);
        }

        if (!position_cube_info_map_.at(x).contains(y)) {
            std::map<float, CubeInfo2> map_z;
            position_cube_info_map_.at(x).insert_or_assign(y, map_z);
        }

        if (position_cube_info_map_.at(x).at(y).contains(z)) {
            std::cerr << "It shouldn't have a cube here" << std::endl;
            return false;
        }

        position_cube_info_map_.at(x).at(y).insert_or_assign(z, cube_info);
        return true;
    }

    std::optional<CubeInfo2> Cube::get_cube_info(const math::Vector3 cube_position) const {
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
    void Cube::add_test_world() {
        add_cube_at(math::Vector3{-1, 1, 1}, 1.0f, OAK_LOG);

        add_cube_at(math::Vector3{1, 1, 1}, 1.0f, GRASS);
        add_cube_at(math::Vector3{1, 0, 1}, 1.0f, DIRT);
        add_cube_at(math::Vector3{1, -1, 1}, 1.0f, STONE);
        add_cube_at(math::Vector3{1, -2, 1}, 1.0f, COBBLESTONE);
        add_cube_at(math::Vector3{1, -3, 1}, 1.0f, BEDROCK);

        add_cube_at(math::Vector3{-1, -1, 1}, 1.0f, SPAWNER);
        add_cube_at(math::Vector3{-1, -2, 1}, 1.0f, COBBLESTONE);

        // Wool cubes
        add_cube_at(math::Vector3{3, 0, 1}, 1.0f, WHITE_WOOL);
        add_cube_at(math::Vector3{4, 0, 1}, 1.0f, BLACK_WOOL);
        add_cube_at(math::Vector3{5, 0, 1}, 1.0f, RED_WOOL);
        add_cube_at(math::Vector3{6, 0, 1}, 1.0f, YELLOW_WOOL);
        add_cube_at(math::Vector3{7, 0, 1}, 1.0f, GREEN_WOOL);
        add_cube_at(math::Vector3{8, 0, 1}, 1.0f, BLUE_WOOL);

        // Debug textures
        add_cube_at(math::Vector3{5, 2, 1}, 1.0f, DEBUG_WOOL);
        add_cube_at(math::Vector3{6, 2, 1}, 1.0f, DEBUG_BLOCK);


        // Big cube
        add_cube_at(math::Vector3{-4, -4, -4}, 3.0f, DIRT);

        // Little cube
        add_cube_at(math::Vector3{2, -3, -1}, 0.5f, MOSS);
    }

} // namespace minimc
