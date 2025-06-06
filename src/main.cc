#include "program.hh"
#include "shader.hh"

int main(const int argc, char** argv) {
    (void)argc;
    (void)argv;

    auto shaders = std::vector<std::unique_ptr<Shader>>();

    shaders.push_back(std::make_unique<Shader>(GL_VERTEX_SHADER, "vertex.shd"));
    shaders.push_back(std::make_unique<Shader>(GL_FRAGMENT_SHADER, "fragment.shd"));

    auto program = Program::make_program(shaders);
}