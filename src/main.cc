#include "program.hh"
#include "shader.hh"

#include "math/transform.hh"
#include "math/matrix.hh"

GLFWwindow *init_glfw() {
    glfwInit();
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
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

    const minimc::math::Matrix4 model_view = minimc::math::look_at(0.0f, 0.0f, 1.0f,
                                                             0.0f, 0.0f, 0.0f,
                                                             0.0f, 1.0f, 0.0f);
    const GLfloat *model_view_ptr = model_view.to_array();

    constexpr float left = -1.0f, right = 1.0f;
    constexpr float bottom = -1.0f, top = 1.0f;
    constexpr float near = 1.0f, far = 100.0f;

    const minimc::math::Matrix4 proj = minimc::math::frustum(left, right, bottom, top, near, far);
    const GLfloat *proj_ptr = proj.to_array();

    // Send to shader (assuming standard OpenGL)
    const GLint view_loc = glGetUniformLocation(program_id, "model_projection_matrix");
    glUniformMatrix4fv(view_loc, 1, GL_FALSE, model_view_ptr);

    const GLint proj_loc = glGetUniformLocation(program_id, "projection_matrix");
    glUniformMatrix4fv(proj_loc, 1, GL_FALSE, proj_ptr);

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

        glUseProgram(program->get_id());
        glBindVertexArray(vao);
        glDrawArrays(GL_TRIANGLES, 0, 3);

        glfwSwapBuffers(window);
        glfwPollEvents();
    }
}
