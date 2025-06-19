#pragma once


#include <array>
#include <filesystem>
#include <memory>
#include <vector>

namespace fs = std::filesystem;

namespace minimc {

    class Texture {

    public:
        Texture(const fs::path &texture_ppm_path);
        int get_width();
        int get_height();
        std::vector<float> &get_pixels();
        std::array<float, 3> get_pixel_at_index(int x, int y) const;

        static std::unique_ptr<Texture> make_texture(const fs::path &texture_ppm_path);

    private:
        int width_;
        int height_;
        int color_max_bytes_;
        std::vector<float> pixels_;
    };

} // namespace minimc
