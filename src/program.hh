#pragma once

#include <GL/glew.h>
#include <GLFW/glfw3.h>
#include <vector>
#include <memory>
#include <iostream>

#include "shader.hh"

class Program {

    public:
        Program(const std::vector<std::unique_ptr<Shader>>& shaders);
        bool get_link_status() const;
        unsigned int get_id() const;
        void print_logs(std::ostream& ostr) const;

        void use() const;

        static std::unique_ptr<Program> make_program(const std::vector<std::unique_ptr<Shader>>& shaders);

    private:
        unsigned int id_;
        int link_status_;
        char logs_[512];
};
