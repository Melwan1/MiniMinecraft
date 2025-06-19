#pragma once

#include <filesystem>
#include <map>

namespace fs = std::filesystem;

namespace minimc {

    class TextureManager {

    public:
        TextureManager(const fs::path &texture_folder_path);
        static std::unique_ptr<TextureManager> make_unique(const fs::path &texture_folder_path);

        unsigned int get_texture_id(const std::string &texture_name);
        unsigned int load_texture(const std::string &texture_name);

    private:
        std::map<const std::string, unsigned int> texture_map_;
        const fs::path texture_folder_path_;
    };

} // namespace minimc
