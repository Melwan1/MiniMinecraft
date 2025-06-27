#pragma once

#include <filesystem>
#include <map>

#include "texture.hh"

namespace fs = std::filesystem;

namespace minimc {

    class TextureManager {

    public:
        TextureManager(const fs::path &texture_folder_path);
        static std::unique_ptr<TextureManager> make_unique(const fs::path &texture_folder_path);

        Texture *get_texture(const std::string &texture_name);
        unsigned int get_texture_id(const std::string &texture_name);
        unsigned int load_texture(const std::string &texture_name);

    private:
        std::map<const std::string, unsigned int> texture_id_map_;
        std::map<const std::string, std::unique_ptr<Texture>> texture_map_;
        const fs::path texture_folder_path_;
    };

} // namespace minimc
