#include "program.hh"
#include "shader.hh"

int main(const int argc, char **argv) {
    (void) argc;
    (void) argv;

    auto shaders = std::vector<std::unique_ptr<Shader> >();

    shaders.emplace_back(std::move(Shader::make_shader(GL_VERTEX_SHADER, "src/vertex.shd")));
    shaders.emplace_back(std::move(Shader::make_shader(GL_FRAGMENT_SHADER, "src/fragment.shd")));

    auto program = Program::make_program(shaders);
    (void) program;
}
