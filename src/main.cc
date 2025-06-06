#include <algorithm>
#include <cmath>

#include "program.hh"
#include "shader.hh"

#include "math/transform.hh"
#include "math/matrix.hh"

// global variables

constexpr GLfloat triangle[] = {
    // Positions (x, y, z)
    0.0f, 0.5f, -1.0f,
    -0.5f, -0.5f, -1.0f,
    0.5f, -0.5f, -1.0f,
};

struct camera {
    minimc::math::Vector3 eye = {0.0f, 0.0f, 1.0f};
    minimc::math::Vector3 center = {0.0f, 0.0f, 0.0f};
    minimc::math::Vector3 up = {0.0f, 1.0f, 0.0f};

    float yaw = -90.0f; // rotation around Y
    float pitch = 0.0f; // rotation around X

    float lastX = 400.0f, lastY = 300.0f;
    bool first_mouse = true;
};

camera global_camera;
GLuint vao, vbo;

// callbacks

void error_callback(int, const char* description) {
    std::cerr << "GLFW Error: " << description << "\n";
}

void framebuffer_size_callback(GLFWwindow*, int width, int height) {
    glViewport(0, 0, width, height);
}


double to_rad(const double degree_angle) {
    return degree_angle * std::numbers::pi / 180.0f;
}

void mouse_callback(GLFWwindow *window, const double xpos, const double ypos) {
    (void) window;

    constexpr float sensitivity = 0.1f;

    if (global_camera.first_mouse) {
        global_camera.lastX = xpos;
        global_camera.lastY = ypos;
        global_camera.first_mouse = false;
    }

    float xoffset = static_cast<float>(xpos - global_camera.lastX);
    float yoffset = static_cast<float>(global_camera.lastY - ypos); // inverted Y

    global_camera.lastX = xpos;
    global_camera.lastY = ypos;

    xoffset *= sensitivity;
    yoffset *= sensitivity;

    global_camera.yaw += xoffset;
    global_camera.pitch += yoffset;

    global_camera.pitch = std::clamp(global_camera.pitch, -89.0f, 89.0f);

    // Convert spherical angles to direction vector
    const float rad_yaw = to_rad(global_camera.yaw);
    const float rad_pitch = to_rad(global_camera.pitch);

    const minimc::math::Vector4 new_center{
        std::cos(rad_yaw) * std::cos(rad_pitch), std::sin(rad_pitch),
        std::sin(rad_yaw) * std::cos(rad_pitch), 0.0f
    };

    global_camera.center = new_center.normalize();
}

// enf of callbacks

void processInput(GLFWwindow *window) {
    if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS) {
        glfwSetWindowShouldClose(window, 1);
    }
}

GLFWwindow *init_glfw() {
    if (!glfwInit()) {
        return nullptr;
    }
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
    GLFWwindow *window = glfwCreateWindow(800, 800, "GLFW Window", nullptr, nullptr);
    glfwMakeContextCurrent(window);
    glfwSetFramebufferSizeCallback(window, framebuffer_size_callback);
    glfwSetCursorPosCallback(window, mouse_callback);
    glfwSetInputMode(window, GLFW_CURSOR, GLFW_CURSOR_CAPTURED);


    return window;
}

bool init_glew() {
    return (glewInit() == GLEW_OK);
};

void init_POV() {
}

void update_view(const GLint program_id) {
    const minimc::math::Matrix4 model_view = minimc::math::look_at(global_camera.eye,
                                                                   global_camera.center,
                                                                   global_camera.up);
    const GLfloat *model_view_ptr = model_view.to_array();

    // Send to shader (assuming standard OpenGL)
    const GLint view_loc = glGetUniformLocation(program_id, "model_projection_matrix");
    glUniformMatrix4fv(view_loc, 1, GL_FALSE, model_view_ptr);
}

void update_projection(const GLint program_id) {
    constexpr float left = -1.0f, right = 1.0f;
    constexpr float bottom = -1.0f, top = 1.0f;
    constexpr float near = 1.0f, far = 100.0f;

    const minimc::math::Matrix4 proj = minimc::math::frustum(left, right, bottom, top, near, far);
    const GLfloat *proj_ptr = proj.to_array();

    const GLint proj_loc = glGetUniformLocation(program_id, "projection_matrix");
    glUniformMatrix4fv(proj_loc, 1, GL_FALSE, proj_ptr);
}

void setup_geometry(const GLint program_id) {
    glGenVertexArrays(1, &vao);
    glBindVertexArray(vao);

    glGenBuffers(1, &vbo);

    glBindVertexArray(vao);
    glBindBuffer(GL_ARRAY_BUFFER, vbo);
    glBufferData(GL_ARRAY_BUFFER, sizeof(triangle), triangle, GL_STATIC_DRAW);

    // Enable layout(location = 0) in vec3 position
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), static_cast<void *>(nullptr));
    glEnableVertexAttribArray(0);

    update_view(program_id);
    update_projection(program_id);

    // glBindVertexArray(0); // optional: unbind
}


int main(const int argc, char **argv) {
    (void) argc;
    (void) argv;

    glfwSetErrorCallback(error_callback);

    const auto window = init_glfw();
    init_glew();

    auto shaders = std::vector<std::unique_ptr<Shader> >();

    shaders.emplace_back(Shader::make_shader(GL_VERTEX_SHADER, "src/vertex.shd"));
    shaders.emplace_back(Shader::make_shader(GL_FRAGMENT_SHADER, "src/fragment.shd"));

    const auto program = Program::make_program(shaders);
    program->use();

    setup_geometry(program->get_id());

    while (!glfwWindowShouldClose(window)) {
        // background color
        glClearColor(0.5f, 0.1f, 0.5f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
        
        update_view(program->get_id());

        glBindVertexArray(vao);
        glDrawArrays(GL_TRIANGLES, 0, sizeof(triangle) / sizeof(triangle[0]));

        glfwSwapBuffers(window);
        glfwPollEvents();
    }
}
