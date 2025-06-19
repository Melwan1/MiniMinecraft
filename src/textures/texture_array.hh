#pragma once


#include <array>
#include <filesystem>
#include <map>
#include <memory>
#include <objects/block_name_enum.hh>
#include <objects/face_type_enum.hh>
#include <vector>

namespace fs = std::filesystem;

namespace minimc {

    class TextureArray {

    public:
        using texture_id_map = std::map<BlockName, std::map<FaceType, int>>;

        TextureArray(int width, int height);
        static std::unique_ptr<TextureArray> make_unique(int width, int height);

        int get_width() const;
        int get_height() const;
        int get_texture_array_id() const;
        int get_texture_number() const;
        int get_texture_id(const std::string &texture_name);

        int add_texture(const fs::path &texture_ppm_path);
        int load();
        int load_directory(const std::string &texture_folder_path);
        texture_id_map get_texture_id_map() const;

        std::vector<float> &get_pixels();

    private:
        std::map<const std::string, unsigned int> texture_map_;
        const fs::path texture_folder_path_;

        int width_ = 16;
        int height_ = 16;

        int texture_number_ = 0;
        int texture_array_id_;
        texture_id_map texture_id_map_;

        std::vector<float> pixels_;
    };
} // namespace minimc
