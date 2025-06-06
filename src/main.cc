#include "program.hh"
#include "shader.hh"

void init_glfw() {
    glfwInit();
    GLFWwindow *window = glfwCreateWindow(800, 600, "GLFW Window", NULL, NULL);
    glfwMakeContextCurrent(window);
}

void init_glew() {
    glewInit();
};

int main(const int argc, char **argv) {
    (void) argc;
    (void) argv;

    init_glfw();
    init_glew();

    auto shaders = std::vector<std::unique_ptr<Shader> >();

    shaders.emplace_back(std::move(Shader::make_shader(GL_VERTEX_SHADER, "src/vertex.shd")));
    shaders.emplace_back(std::move(Shader::make_shader(GL_FRAGMENT_SHADER, "src/fragment.shd")));

    auto program = Program::make_program(shaders);
    (void) program;
}
