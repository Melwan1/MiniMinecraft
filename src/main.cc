#include "program.hh"
#include "shader.hh"
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>


GLFWwindow *init_glfw() {
    glfwInit();
    GLFWwindow *window = glfwCreateWindow(800, 600, "GLFW Window", nullptr, nullptr);
    glfwMakeContextCurrent(window);

    return window;
}

bool init_glew() {
    return (glewInit() == GLEW_OK);
};

void init_POV() {

}

constexpr GLfloat triangle[] = {
    // Positions (x, y, z)
    0.0f, 0.5f, -1.0f,
    -0.5f, -0.5f, -1.0f,
    0.5f, -0.5f, -1.0f,
};

GLuint vao, vbo;

void setup_geometry(const GLint program_id) {
    glGenVertexArrays(1, &vao);
    glBindVertexArray(vao);

    glGenBuffers(1, &vbo);
    glBindBuffer(GL_ARRAY_BUFFER, vbo);
    glBufferData(GL_ARRAY_BUFFER, sizeof(triangle), triangle, GL_STATIC_DRAW);

    // Enable layout(location = 0) in vec3 position
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), static_cast<void *>(nullptr));
    glEnableVertexAttribArray(0);

    constexpr glm::vec3 eye(0.0f, 0.0f, 1.0f);    // origin of camera
    constexpr glm::vec3 center(0.0f, 0.0f, 0.0f); // center of point looked
    constexpr glm::vec3 up(0.0f, 1.0f, 0.0f);     // general direction of the up value

    glm::mat4 model_view = glm::lookAt(eye, center, up);

    constexpr float left = -1.0f, right = 1.0f;
    constexpr float bottom = -1.0f, top = 1.0f;
    constexpr float near = 1.0f, far = 100.0f;

    glm::mat4 proj = glm::frustum(left, right, bottom, top, near, far);

    // Send to shader (assuming standard OpenGL)
    const GLint view_loc = glGetUniformLocation(program_id, "model_projection_matrix");
    glUniformMatrix4fv(view_loc, 1, GL_FALSE, &model_view[0][0]);

    const GLint proj_loc = glGetUniformLocation(program_id, "projection_matrix");
    glUniformMatrix4fv(proj_loc, 1, GL_FALSE, &proj[0][0]);

    glBindVertexArray(0); // optional: unbind
}


int main(const int argc, char **argv) {
    (void) argc;
    (void) argv;

    const auto window = init_glfw();
    init_glew();

    auto shaders = std::vector<std::unique_ptr<Shader> >();

    shaders.emplace_back(Shader::make_shader(GL_VERTEX_SHADER, "src/vertex.shd"));
    shaders.emplace_back(Shader::make_shader(GL_FRAGMENT_SHADER, "src/fragment.shd"));

    const auto program = Program::make_program(shaders);
    (void) program;

    setup_geometry(program->get_id());

    while (!glfwWindowShouldClose(window)) {
        // background color
        glClearColor(0.5f, 0.1f, 0.5f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        // glUseProgram(program->get_id());
        glBindVertexArray(vao);
        glDrawArrays(GL_TRIANGLES, 0, 3);

        glfwSwapBuffers(window);
        glfwPollEvents();
    }
}
