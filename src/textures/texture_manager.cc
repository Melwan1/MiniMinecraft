#include "texture_manager.hh"

#include <iostream>

#include <GL/glew.h>

#include "textures/texture.hh"

TextureManager::TextureManager(const fs::path& texture_folder_path)
    : texture_folder_path_(texture_folder_path)
{
    for (const auto& entry : fs::directory_iterator(texture_folder_path)) {
        if (entry.path().extension() == ".ppm") {
            std::cout << entry.path() << std::endl;
            load_texture(entry.path().stem());
        }
    }
}

unsigned int TextureManager::get_texture_id(const std::string& texture_name) {
    if (!texture_map_.contains(texture_name)) {
        return load_texture(texture_name);
    }
    return texture_map_[texture_name];
}

unsigned int TextureManager::load_texture(const std::string& texture_name) {
    unsigned int texture_id;
    glGenTextures(1, &texture_id);
    glBindTexture(GL_TEXTURE_2D, texture_id);

    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
    Texture block_texture(texture_folder_path_ / (texture_name + ".ppm"));

    std::cout << texture_name << std::endl;
    std::cout << block_texture.get_width() << block_texture.get_height() << std::endl;


    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, block_texture.get_width(), block_texture.get_height(), 0, GL_RGB, GL_FLOAT,
                 block_texture.get_pixels().data());

    texture_map_[texture_name] = texture_id;

    return texture_id;
}