#include "texture.hh"

#include <exception>
#include <fstream>
#include <iostream>
#include <string>

namespace minimc {

    Texture::Texture(const fs::path &texture_ppm_path) {
        std::string element;
        std::ifstream ifs(texture_ppm_path);
        if (!ifs.is_open()) {
            throw std::runtime_error("the ppm file " + texture_ppm_path.string() + " could not be opened.");
        }
        ifs >> element;
        ifs >> width_;
        ifs >> height_;
        ifs >> color_max_bytes_;
        pixels_.resize(width_ * height_ * 3);

        // Skip the single whitespace character after the header
        ifs.ignore(1);

        // For P6 format, read binary data
        for (int index = 0; index < width_ * height_ * 3; index++) {
            unsigned char pixel_byte;
            ifs.read(reinterpret_cast<char *>(&pixel_byte), 1);
            pixels_[index] = static_cast<float>(pixel_byte) / color_max_bytes_;
        }
    }

    int Texture::get_width() { return width_; }

    int Texture::get_height() { return height_; }

    std::vector<float> &Texture::get_pixels() { return pixels_; }

    std::array<float, 3> Texture::get_pixel_at_index(int x, int y) const {
        int start_index = 3 * (y * width_ + x);
        return {pixels_[start_index], pixels_[start_index + 1], pixels_[start_index + 2]};
    }

    std::unique_ptr<Texture> Texture::make_texture(const fs::path &texture_ppm_path) {
        return std::make_unique<Texture>(texture_ppm_path);
    }

} // namespace minimc
