#pragma once


#include <array>
#include <vector>
#include <memory>
#include <filesystem>

namespace fs = std::filesystem;

class Texture {

    public:

        Texture(const fs::path& texture_ppm_path);
        int get_width();
        int get_height();
        std::vector<float>& get_pixels();
        std::array<float, 3> get_pixel_at_index(int x, int y) const;

        static std::unique_ptr<Texture> make_texture(const fs::path& texture_ppm_path);

    private:

        int width_;
        int height_;
        int color_max_bytes_;
        std::vector<float> pixels_;
};