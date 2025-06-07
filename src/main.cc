#include <algorithm>
#include <cmath>
#include <numbers>

#include "program.hh"
#include "shader.hh"

#include "math/transform.hh"
#include "math/matrix.hh"
#include "objects/cube.hh"
#include "textures/texture.hh"

// global variables

// constexpr GLfloat triangles[] = {
//     // Triangle 1
//     0.0f,  0.5f, -1.0f,
//    -0.5f, -0.5f, -1.0f,
//     0.5f, -0.5f, -1.0f,
//
//    // Triangle 2 (to the right)
//     1.0f,  0.5f, -1.0f,
//     0.5f, -0.5f, -1.0f,
//     1.5f, -0.5f, -1.0f,
//
//    // Triangle 3 (to the left)
//    -1.0f,  0.5f, -1.0f,
//    -1.5f, -0.5f, -1.0f,
//    -0.5f, -0.5f, -1.0f,
// };

//auto triangles = Cube::make_cube_at(minimc::math::Vector3{0, 0, 0});
std::vector<float> vertices = {
    // First triangle
    // Position (x, y, z)       Texture coords (u, v)
    -0.5f, -0.5f, -1.0f,        0.0f, 0.0f,  // Bottom left
     0.5f, -0.5f, -1.0f,        1.0f, 0.0f,  // Bottom right
     0.5f,  0.5f, -1.0f,        1.0f, 1.0f,  // Top right
    
    // Second triangle
    -0.5f, -0.5f, -1.0f,        0.0f, 0.0f,  // Bottom left
     0.5f,  0.5f, -1.0f,        1.0f, 1.0f,  // Top right
    -0.5f,  0.5f, -1.0f,        0.0f, 1.0f   // Top left
}; 

struct Camera {
    minimc::math::Vector3 eye = {0.0f, 0.0f, 1.0f};
    minimc::math::Vector3 center = {0.0f, 0.0f, 0.0f};
    minimc::math::Vector3 left = {-1.0f, 0.0f, 0.0f};
    minimc::math::Vector3 up = {0.0f, 1.0f, 0.0f};

    float yaw = 0.0f; // rotation around Y
    float pitch = 0.0f; // rotation around X

    float lastX = 400.0f, lastY = 300.0f;
    bool first_mouse = true;

    void update(const minimc::math::Vector3 &direction) {
        // Calculate forward direction
        // const auto forward = (center - eye).normalize();
        // const auto right = forward.cross_product(up).normalize();
        // const auto up_dir = up.normalize();
        //
        // // Move in camera-local axes
        // eye += right * delta[0];
        // eye += up_dir * delta[1];
        // eye += forward * delta[2];

        eye += direction;
        // center += direction;
    }
};

Camera global_camera;
GLuint vao, vbo;
GLint global_program_id;

// callbacks

void error_callback(int, const char *description) {
    std::cerr << "GLFW Error: " << description << "\n";
}

void framebuffer_size_callback(GLFWwindow *, int width, int height) {
    glViewport(0, 0, width, height);
}

void update_view(const GLint program_id) {
    const minimc::math::Matrix4 model_view = minimc::math::look_at(global_camera.eye,
                                                                   global_camera.center,
                                                                   global_camera.up);
    const GLfloat *model_view_ptr = model_view.to_array();

    // Send to shader -> model_projection_matrix
    const GLint view_loc = glGetUniformLocation(program_id, "model_projection_matrix");
    glUniformMatrix4fv(view_loc, 1, GL_FALSE, model_view_ptr);
}

void update_projection(const GLint program_id) {
    constexpr float left = -1.0f, right = 1.0f;
    constexpr float bottom = -1.0f, top = 1.0f;
    constexpr float near = 1.0f, far = 100.0f;

    const minimc::math::Matrix4 proj = minimc::math::frustum(left, right, bottom, top, near, far);
    const GLfloat *proj_ptr = proj.to_array();

    // Send to shader -> projection_matrix
    const GLint proj_loc = glGetUniformLocation(program_id, "projection_matrix");
    glUniformMatrix4fv(proj_loc, 1, GL_FALSE, proj_ptr);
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
    float yoffset = static_cast<float>(global_camera.lastY - ypos);

    global_camera.lastX = xpos;
    global_camera.lastY = ypos;

    xoffset *= sensitivity;
    yoffset *= sensitivity;

    global_camera.yaw += xoffset;
    global_camera.pitch += yoffset;

    global_camera.pitch = std::clamp(global_camera.pitch, -89.9f, 89.9f);

    // Convert yaw/pitch to a direction vector
    const float rad_yaw = to_rad(global_camera.yaw);
    const float rad_pitch = to_rad(global_camera.pitch);

    const minimc::math::Vector3 direction{
        std::cos(rad_yaw) * std::cos(rad_pitch),
        std::sin(rad_pitch),
        std::sin(rad_yaw) * std::cos(rad_pitch)
    };
    global_camera.center = global_camera.eye + direction;

    update_view(global_program_id);
}

void key_callback(GLFWwindow *window, const int key, int scancode, int action, int mods) {
    (void) window;
    (void) key;
    (void) scancode;
    (void) action;
    (void) mods;

    // if (action == GLFW_PRESS && key == GLFW_KEY_W) {
    //     global_camera.eye += minimc::math::Vector3{0.0f, 0.0f, -0.1f};
    // } else if (action == GLFW_PRESS && key == GLFW_KEY_S) {
    //     global_camera.eye += minimc::math::Vector3{0.0f, 0.0f, 0.1f};
    // } else if (action == GLFW_PRESS && key == GLFW_KEY_A) {
    //     global_camera.eye += minimc::math::Vector3{-0.1f, 0.0f, 0.0f};
    // } else if (action == GLFW_PRESS && key == GLFW_KEY_D) {
    //     global_camera.eye += minimc::math::Vector3{0.1f, 0.0f, 0.0f};
    // } else if (action == GLFW_PRESS && key == GLFW_KEY_SPACE) {
    //     global_camera.eye += minimc::math::Vector3{0.0f, 0.1f, 0.0f};
    // } else if (action == GLFW_PRESS && key == GLFW_KEY_LEFT) {
    //     global_camera.eye += minimc::math::Vector3{0.0f, -0.1f, 0.0f};
    // }

    // update_projection(global_program_id);
}

// end of callbacks

void processInput(GLFWwindow *window) {
    constexpr float speed = 0.05f;

    if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS) {
        glfwSetWindowShouldClose(window, 1);
    }

    minimc::math::Vector3 total_movement = {0.0f, 0.0f, 0.0f};

    // Front and back movement
    if (glfwGetKey(window, GLFW_KEY_W) == GLFW_PRESS) {
        const auto movement = minimc::math::Vector3{0.0f, 0.0f, -speed};
        total_movement += movement;
    } else if (glfwGetKey(window, GLFW_KEY_S) == GLFW_PRESS) {
        const auto movement = minimc::math::Vector3{0.0f, 0.0f, speed};
        total_movement += movement;
    }

    // Left and right movement
    if (glfwGetKey(window, GLFW_KEY_A) == GLFW_PRESS) {
        const auto movement = minimc::math::Vector3{speed, 0.0f, 0.0f};
        total_movement += movement;
    } else if (glfwGetKey(window, GLFW_KEY_D) == GLFW_PRESS) {
        const auto movement = minimc::math::Vector3{-speed, 0.0f, 0.0f};
        total_movement += movement;
    }

    // Up and down movement
    if (glfwGetKey(window, GLFW_KEY_SPACE) == GLFW_PRESS) {
        const auto movement = minimc::math::Vector3{0.0f, speed, 0.0f};
        total_movement += movement;
    } else if (glfwGetKey(window, GLFW_KEY_LEFT_SHIFT) == GLFW_PRESS) {
        const auto movement = minimc::math::Vector3{0.0f, -speed, 0.0f};
        total_movement += movement;
    }

    global_camera.update(total_movement);
}

GLFWwindow *init_glfw() {
    if (!glfwInit()) {
        return nullptr;
    }
    glfwSetErrorCallback(error_callback);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
    GLFWwindow *window = glfwCreateWindow(800, 800, "GLFW Window", nullptr, nullptr);
    glfwMakeContextCurrent(window);
    glfwSetFramebufferSizeCallback(window, framebuffer_size_callback);
    glfwSetCursorPosCallback(window, mouse_callback);
    glfwSetInputMode(window, GLFW_CURSOR, GLFW_CURSOR_DISABLED);
    // glfwSetKeyCallback(window, key_callback);

    return window;
}

bool init_glew() {
    return (glewInit() == GLEW_OK);
};


void setup_geometry(const GLint program_id) {
    glGenVertexArrays(1, &vao);
    glBindVertexArray(vao);

    glGenBuffers(1, &vbo);

    glBindVertexArray(vao);
    glBindBuffer(GL_ARRAY_BUFFER, vbo);
    glBufferData(GL_ARRAY_BUFFER, vertices.size() * sizeof(float), vertices.data(), GL_STATIC_DRAW);

    // Enable layout(location = 0) in vec3 position
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 5 * sizeof(float), static_cast<void *>(nullptr));
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, 5 * sizeof(float), (void*)(2 * sizeof(float)));
    glEnableVertexAttribArray(1);

    update_view(program_id);
    update_projection(program_id);

    // glBindVertexArray(0); // optional: unbind
}

unsigned int setup_texture(const std::string& texture_name) {
    unsigned int texture_id;
    glGenTextures(1, &texture_id);
    glBindTexture(GL_TEXTURE_2D, texture_id);

    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);

    Texture block_texture("textures/" + texture_name + ".ppm");

    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, 16, 16, 0, GL_RGB, GL_FLOAT, block_texture.get_pixels().data());

    return texture_id;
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
    global_program_id = program->get_id();
    program->use();

    setup_geometry(program->get_id());

    unsigned int texture_id = setup_texture("grass_block_side");

    while (!glfwWindowShouldClose(window)) {
        processInput(window);

        // background color
        glClearColor(0.5f, 0.1f, 0.5f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        update_view(global_program_id);

        glBindTexture(GL_TEXTURE_2D, texture_id);

        glBindVertexArray(vao);
        glDrawArrays(GL_TRIANGLES, 0, vertices.size() / 5);

        glfwSwapBuffers(window);
        glfwPollEvents();
    }
    glDeleteTextures(1, &texture_id);
}
