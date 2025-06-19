#pragma once

#include <GL/glew.h>

#include <filesystem>
#include <iostream>
#include <memory>
#include <string>

namespace fs = std::filesystem;

namespace minimc {

    class Shader {

    public:
        Shader(GLenum shader_type, const fs::path &source_path);
        bool get_compile_status() const;
        unsigned int get_id() const;
        void print_logs(std::ostream &ostr) const;

        static std::unique_ptr<Shader> make_shader(GLenum shader_type, const fs::path &source_path);

    private:
        GLenum shader_type_;
        unsigned int id_;
        int compile_status_;

        char logs_[512];
    };

} // namespace minimc
