#include "texture_manager.hh"

#include <iostream>

#include <GL/glew.h>

#include "textures/texture.hh"

namespace minimc {

    TextureManager::TextureManager(const fs::path &texture_folder_path) : texture_folder_path_(texture_folder_path) {
        std::cout << "Loading textures of directory: " << texture_folder_path_ << std::endl;
        for (const auto &entry: fs::directory_iterator(texture_folder_path)) {
            if (entry.path().extension() == ".ppm") {
                load_texture(entry.path().stem());
            }
        }
    }

    std::unique_ptr<TextureManager> TextureManager::make_unique(const fs::path &texture_folder_path) {
        return std::make_unique<TextureManager>(texture_folder_path);
    }

    Texture *TextureManager::get_texture(const std::string &texture_name) {
        if (!texture_map_.contains(texture_name)) {
            load_texture(texture_name);
        }
        return texture_map_[texture_name].get();
    }

    unsigned int TextureManager::get_texture_id(const std::string &texture_name) {
        if (!texture_id_map_.contains(texture_name)) {
            return load_texture(texture_name);
        }
        return texture_id_map_[texture_name];
    }

    unsigned int TextureManager::load_texture(const std::string &texture_name) {
        unsigned int texture_id;
        glGenTextures(1, &texture_id);
        glBindTexture(GL_TEXTURE_2D, texture_id);

        std::cout << "Loading texture " << texture_id << ": " << texture_name << std::endl;

        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
        auto texture = Texture::make_texture(texture_folder_path_ / (texture_name + ".ppm"));

        glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, texture->get_width(), texture->get_height(), 0, GL_RGB, GL_FLOAT,
                     texture->get_pixels().data());

        texture_id_map_[texture_name] = texture_id;
        texture_map_[texture_name] = std::move(texture);

        return texture_id;
    }
    GLuint TextureManager::get_selected_block_texture_id() {
        return get_texture_id(selected_block_texture_name_);
    }

} // namespace minimc
