#pragma once

#include <OpenGL/gl3.h>

#include <string>
#include <filesystem>
#include <memory>
#include <iostream>

namespace fs = std::filesystem;

class Shader {

    public:
        Shader(const GLenum shader_type, const fs::path& source_path);
        bool get_compile_status() const;
        unsigned int get_id() const;
        void print_logs(std::ostream& ostr) const;

        static std::unique_ptr<Shader> make_shader(GLenum shader_type, const fs::path& source_path);

    private:
        unsigned int id_;
        int compile_status_;
    
        char logs_[512];
};
