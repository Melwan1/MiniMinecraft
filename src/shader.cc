#include "shader.hh"

#include <fstream>
#include <iostream>
#include <sstream>

namespace minimc {

    Shader::Shader(const GLenum shader_type, const fs::path &source_path) {
        shader_type_ = shader_type;

        std::ostringstream shader_code;
        std::ifstream ifs(source_path.string());
        std::string line;
        while (std::getline(ifs, line)) {
            shader_code << line << "\n";
        }

        std::string shader_code_cpp_str = shader_code.str();
        const char *shader_code_str = shader_code_cpp_str.c_str();

        // std::cout << shader_code_str << std::endl;

        id_ = glCreateShader(shader_type);
        glShaderSource(id_, 1, &shader_code_str, NULL);
        glCompileShader(id_);

        glGetShaderiv(id_, GL_COMPILE_STATUS, &compile_status_);
        glGetShaderInfoLog(id_, 512, NULL, logs_);
        print_logs(std::cout);
    }

    bool Shader::get_compile_status() const { return compile_status_; }

    unsigned int Shader::get_id() const { return id_; }

    void Shader::print_logs(std::ostream &ostr) const {
        ostr << (shader_type_ == GL_FRAGMENT_SHADER ? "fragment" : "vertex") << " shader logs:\n" << logs_ << "\n";
    }

    std::unique_ptr<Shader> Shader::make_shader(GLenum shader_type, const fs::path &source_path) {
        return std::make_unique<Shader>(shader_type, source_path);
    }

} // namespace minimc
