#include "program.hh"

#include <iostream>

namespace minimc {

    Program::Program(const std::vector<std::unique_ptr<Shader>> &shaders) {
        id_ = glCreateProgram();
        for (const auto &shader: shaders) {
            glAttachShader(id_, shader->get_id());
        }

        glLinkProgram(id_);
        glGetProgramiv(id_, GL_LINK_STATUS, &link_status_);
        glGetProgramInfoLog(id_, 512, NULL, logs_);

        for (const auto &shader: shaders) {
            glDeleteShader(shader->get_id());
        }
        print_logs(std::cout);
    }

    bool Program::get_link_status() const { return link_status_; }

    int Program::get_id() const { return id_; }

    void Program::print_logs(std::ostream &ostr) const { ostr << "program " << id_ << " logs:\n" << logs_ << "\n"; }

    void Program::use() const {
        GLint current_program;
        glGetIntegerv(GL_CURRENT_PROGRAM, &current_program);

        if (current_program != id_) {
            glUseProgram(id_);
        }
    }

    std::unique_ptr<Program> Program::make_program(const std::vector<std::unique_ptr<Shader>> &shaders) {
        return std::make_unique<Program>(shaders);
    }

} // namespace minimc
