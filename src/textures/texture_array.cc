#include "texture_array.hh"

#include <GL/glew.h>
#include <exception>
#include <fstream>
#include <iostream>
#include <sstream>
#include <string>

#include "lookup_texture_map.hh"
#include "objects/cube.hh"

namespace minimc {


    int TextureArray::add_texture(const fs::path &texture_ppm_path) {
        std::string element;
        std::ifstream ifs(texture_ppm_path);
        if (!ifs.is_open()) {
            throw std::runtime_error("the ppm file " + texture_ppm_path.string() + " could not be opened.");
        }
        ifs >> element;
        int width;
        ifs >> width;
        if (width != width_) {
            std::stringstream error;
            error << "The width of the ppm file " << texture_ppm_path
                  << " is not the same as the TextureArray: " << width << " != " << width_;
            std::cerr << error.str() << std::endl;
        }

        int height;
        ifs >> height;
        if (width != height_) {
            std::stringstream error;
            error << "The height of the ppm file " << texture_ppm_path
                  << " is not the same as the TextureArray: " << height << " != " << height_;
            std::cerr << error.str() << std::endl;
        }

        int color_max_bytes;
        ifs >> color_max_bytes;

        // Skip the single whitespace character after the header
        ifs.ignore(1);

        // For P6 format, read binary data
        for (int index = 0; index < width_ * height_ * 3; index++) {
            unsigned char pixel_byte;
            ifs.read(reinterpret_cast<char *>(&pixel_byte), 1);
            pixels_.emplace_back(static_cast<float>(pixel_byte) / color_max_bytes);
        }

        texture_map_[texture_ppm_path.stem()] = texture_number_;

        return texture_number_++;
    }

    int TextureArray::load() {
        std::cout << "Loading TextureArray " << texture_array_id_ << std::endl;

        unsigned int texture_array_id;
        glGenTextures(1, &texture_array_id);
        glBindTexture(GL_TEXTURE_2D_ARRAY, texture_array_id);
        glTexStorage3D(GL_TEXTURE_2D_ARRAY, 1, GL_RGB32F, width_, height_, texture_number_);

        glTexParameteri(GL_TEXTURE_2D_ARRAY, GL_TEXTURE_WRAP_S, GL_REPEAT);
        glTexParameteri(GL_TEXTURE_2D_ARRAY, GL_TEXTURE_WRAP_T, GL_REPEAT);
        glTexParameteri(GL_TEXTURE_2D_ARRAY, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
        glTexParameteri(GL_TEXTURE_2D_ARRAY, GL_TEXTURE_MAG_FILTER, GL_NEAREST);

        glTexSubImage3D(GL_TEXTURE_2D_ARRAY, 0, 0, 0, 0, width_, height_, texture_number_, GL_RGB, GL_FLOAT,
                        pixels_.data());

        texture_array_id_ = texture_array_id;

        return texture_array_id_;
    }

    int TextureArray::load_directory(const std::string &texture_folder_path) {
        for (const auto &entry: fs::directory_iterator(texture_folder_path)) {
            if (entry.path().extension() == ".ppm") {
                std::cout << "Adding texture to array: " << entry.path() << std::endl;
                const int texture_index = add_texture(entry.path());

                std::string texture_name = entry.path().stem().string();

                // std::cout << texture_name << std::endl;

                if (look_up_block_texture_paths.contains(texture_name)) {
                    for (const auto &[cube_type, face_types]: look_up_block_texture_paths[texture_name]) {
                        for (const auto &face_type: face_types) {

                            if (!block_texture_id_map_.contains(cube_type)) {
                                block_texture_id_map_[cube_type] = {};
                            }
                            if (!block_texture_id_map_[cube_type].contains(face_type)) {
                                block_texture_id_map_[cube_type][face_type] = {};
                            }
                            block_texture_id_map_[cube_type][face_type] = texture_index;

                            const std::map<FaceType, std::vector<FaceType>> &alternative_face_types = {
                                    {ALL, {FRONT, BACK, LEFT, RIGHT, TOP, BOTTOM}},
                                    {SIDE, {FRONT, BACK, LEFT, RIGHT}},
                                    {SWITCH, {TOP, BOTTOM}}};
                            if (alternative_face_types.contains(face_type)) {
                                for (auto basic_face_type: alternative_face_types.at(face_type)) {
                                    block_texture_id_map_[cube_type][basic_face_type] = texture_index;
                                }
                            }
                        }
                    }
                } else if (look_up_item_texture_paths.contains(texture_name)) {
                    item_texture_id_map_[look_up_item_texture_paths[texture_name]] = texture_index;
                }
            }
        }
        return load();
    }

    TextureArray::TextureArray(const int width, const int height) : width_(width), height_(height) {}

    std::unique_ptr<TextureArray> TextureArray::make_unique(int width, int height) {
        return std::make_unique<TextureArray>(width, height);
    }

    block_texture_id_map TextureArray::get_block_texture_id_map() const { return block_texture_id_map_; }
    item_texture_id_map TextureArray::get_item_texture_id_map() const { return item_texture_id_map_; }

    int TextureArray::get_width() const { return width_; }

    int TextureArray::get_height() const { return height_; }
    int TextureArray::get_texture_array_id() const { return texture_array_id_; }

    int TextureArray::get_texture_number() const { return texture_number_; }

    int TextureArray::get_texture_id(const std::string &texture_name) {
        if (!texture_map_.contains(texture_name)) {
            return add_texture(texture_name);
        }
        return texture_map_[texture_name];
    }

    std::vector<float> &TextureArray::get_pixels() { return pixels_; }
} // namespace minimc
