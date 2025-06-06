#pragma once

#include <OpenGL/gl3.h>
#include <vector>

#include "shader.hh"

class Program {

    public:
        Program(const std::vector<std::unique_ptr<Shader>>& shaders);
        bool get_link_status() const;
        unsigned int get_id() const;
        void print_logs() const;

        std::unique_ptr<Program> make_program(const std::vector<std::unique_ptr<Shader>>& shaders);

    private:
        unsigned int id_;
        int link_status_;
        char logs_[512];
};