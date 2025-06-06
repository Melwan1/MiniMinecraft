#include "program.hh"

Program::Program(const std::vector<std::unique_ptr<Shader>>& shaders) {
    id_ = glCreateProgram();
    for (const auto& shader : shaders) {
        glAttachShader(id_, shader->get_id());
    }
    glGetProgramiv(id_, GL_LINK_STATUS, &link_status_);
    glGetProgramInfoLog(id_, 512, NULL, logs_);

    for (const auto& shader : shaders) {
        glDeleteShader(shader->get_id());
    }
}

bool Program::get_link_status() const {
    return link_status_;
}

unsigned int Program::get_id() const {
    return id_;
}
