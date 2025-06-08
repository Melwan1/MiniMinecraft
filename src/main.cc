#include <algorithm>
#include <cmath>
#include <numbers>

#include "camera.hh"
#include "program.hh"
#include "shader.hh"

#include "math/matrix.hh"
#include "math/transform.hh"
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

Cube cubes = Cube::make_cube_at(minimc::math::Vector3{1, 1, 1}, 1.0f).add_cube_at(minimc::math::Vector3{-4, -4, -4}, 3.0f);

auto vertices = cubes.get_vector();

// std::vector<float> vertices = {
//         // First triangle
//         // Position (x, y, z)       Texture coords (u, v)
//         -0.5f, -0.5f, -1.0f, 0.0f, 0.0f, // Bottom left
//         0.5f, -0.5f, -1.0f, 1.0f, 0.0f, // Bottom right
//         0.5f, 0.5f, -1.0f, 1.0f, 1.0f, // Top right
//
//         // Second triangle
//         -0.5f, -0.5f, -1.0f, 0.0f, 0.0f, // Bottom left
//         0.5f, 0.5f, -1.0f, 1.0f, 1.0f, // Top right
//         -0.5f, 0.5f, -1.0f, 0.0f, 1.0f // Top left
// };

minimc::Mouse global_mouse;
minimc::Camera global_camera;
GLuint vao, vbo;
GLint global_program_id;

// callbacks

void error_callback(int, const char *description) { std::cerr << "GLFW Error: " << description << "\n"; }

void framebuffer_size_callback(GLFWwindow *, int width, int height) { glViewport(0, 0, width, height); }

void update_view(const GLint program_id) {
    const minimc::math::Matrix4 look_at = minimc::math::look_at(global_camera.looking_direction, global_camera.up);
    const minimc::math::Matrix4 position_translation = minimc::math::translation(-global_camera.origin);
    const minimc::math::Matrix4 model_view = position_translation * look_at;

    const GLfloat *model_view_ptr = model_view.to_array();
    // Send to shader -> model_projection_matrix-t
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

double to_rad(const double degree_angle) { return degree_angle * std::numbers::pi / 180.0f; }

void mouse_cursor_callback(GLFWwindow *window, const double x, const double y) {
    (void) window;

    constexpr float sensitivity = 0.1f;

    if (global_mouse.first_mouse) {
        global_mouse.last_x = x;
        global_mouse.last_y = y;
        global_mouse.first_mouse = false;
    }

    float x_offset = static_cast<float>(global_mouse.last_x - x);
    float y_offset = static_cast<float>(global_mouse.last_y - y);

    global_mouse.last_x = x;
    global_mouse.last_y = y;

    x_offset *= sensitivity;
    y_offset *= sensitivity;

    global_camera.yaw += x_offset;
    global_camera.pitch += y_offset;

    // Head rotation is limited : from ground to sky
    global_camera.pitch = std::clamp(global_camera.pitch, -89.9f, 89.9f);

    // Convert yaw/pitch to a direction vector
    const float rad_yaw = to_rad(global_camera.yaw);
    const float rad_pitch = to_rad(global_camera.pitch);

    const minimc::math::Vector3 direction{std::cos(rad_yaw) * std::cos(rad_pitch), std::sin(rad_pitch),
                                          std::sin(rad_yaw) * std::cos(rad_pitch)};

    global_camera.looking_direction = direction.normalize();
    global_camera.forward =
            minimc::math::Vector3{global_camera.looking_direction[0], 0.0f, global_camera.looking_direction[2]}
                    .normalize();
    global_camera.right = global_camera.forward.cross_product(global_camera.up).normalize();

    update_view(global_program_id);
}

void mouse_button_callback(GLFWwindow *window, const int button, int action, int mods) {
    (void) window;
    (void) mods;

    if (button == GLFW_MOUSE_BUTTON_LEFT) {
        static int mouse_left_click_state = GLFW_RELEASE;

        // Release left click detected
        if (action == GLFW_RELEASE && mouse_left_click_state == GLFW_PRESS) {
            // Window is focused -> mouse will be visible and game "stopped"
            if (global_mouse.focused) {
                glfwSetInputMode(window, GLFW_CURSOR, GLFW_CURSOR_NORMAL);
                global_mouse.focused = false;
                global_mouse.first_mouse = true;
            }
            // Window is not focused -> mouse will not be visible and game "resumed"
            else {
                glfwSetInputMode(window, GLFW_CURSOR, GLFW_CURSOR_DISABLED);
                global_mouse.focused = true;
            }
        }
        mouse_left_click_state = action;
    }
}

void key_callback(GLFWwindow *window, const int key, int scancode, int action, int mods) {
    (void) scancode;
    (void) mods;

    if (action == GLFW_PRESS) {
        // Exit window
        if (key == GLFW_KEY_ESCAPE) {
            glfwSetWindowShouldClose(window, 1);
        }

        // Unfocus window
        if (key == GLFW_KEY_TAB && global_mouse.focused) {
            glfwSetInputMode(window, GLFW_CURSOR, GLFW_CURSOR_NORMAL);
            global_mouse.focused = false;
            global_mouse.first_mouse = true;
        }
    }
}

// end of callbacks

void process_constant_input(GLFWwindow *window) {
    static constexpr float speed = 0.05f;

    minimc::math::Vector3 total_movement = {0.0f, 0.0f, 0.0f};

    // Front and back movement (along camera's forward direction)
    if (glfwGetKey(window, GLFW_KEY_W) == GLFW_PRESS) {
        total_movement += global_camera.forward * speed;
    } else if (glfwGetKey(window, GLFW_KEY_S) == GLFW_PRESS) {
        total_movement += global_camera.forward * -speed;
    }

    // Left and right movement (along camera's right direction)
    if (glfwGetKey(window, GLFW_KEY_A) == GLFW_PRESS) {
        total_movement += global_camera.right * speed;
    } else if (glfwGetKey(window, GLFW_KEY_D) == GLFW_PRESS) {
        total_movement += global_camera.right * -speed;
    }

    // Up and down movement (world Y-axis, or use camera's up vector)
    if (glfwGetKey(window, GLFW_KEY_SPACE) == GLFW_PRESS) {
        total_movement += global_camera.up * speed;
    } else if (glfwGetKey(window, GLFW_KEY_LEFT_SHIFT) == GLFW_PRESS) {
        total_movement += global_camera.up * -speed;
    }

    global_camera.origin += total_movement;
}

GLFWwindow *init_glfw() {
    if (!glfwInit()) {
        return nullptr;
    }
    glfwSetErrorCallback(error_callback);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
    GLFWwindow *window = glfwCreateWindow(1920, 1080, "GLFW Window - MiniMC", nullptr, nullptr);
    glfwMakeContextCurrent(window);
    glfwSetFramebufferSizeCallback(window, framebuffer_size_callback);
    glfwSetCursorPosCallback(window, mouse_cursor_callback);
    glfwSetInputMode(window, GLFW_CURSOR, GLFW_CURSOR_DISABLED);
    glfwSetKeyCallback(window, key_callback);
    glfwSetMouseButtonCallback(window, mouse_button_callback);

    glEnable(GL_DEPTH_TEST);
    // Clockwise backface-culling
    glEnable(GL_CULL_FACE);
    glCullFace(GL_BACK);
    glFrontFace(GL_CW);

    return window;
}

bool init_glew() { return (glewInit() == GLEW_OK); };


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
    glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, 5 * sizeof(float), (void *) (3 * sizeof(float)));
    glEnableVertexAttribArray(1);

    update_view(program_id);
    update_projection(program_id);

    // glBindVertexArray(0); // optional: unbind
}

unsigned int setup_texture(const std::string &texture_name) {
    unsigned int texture_id;
    glGenTextures(1, &texture_id);
    glBindTexture(GL_TEXTURE_2D, texture_id);

    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);

    Texture block_texture("textures/" + texture_name + ".ppm");

    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, block_texture.get_width(), block_texture.get_height(), 0, GL_RGB, GL_FLOAT,
                 block_texture.get_pixels().data());

    glGenerateMipmap(GL_TEXTURE_2D);

    return texture_id;
}


int main(const int argc, char **argv) {
    (void) argc;
    (void) argv;

    const auto window = init_glfw();
    init_glew();

    auto shaders = std::vector<std::unique_ptr<Shader>>();

    shaders.emplace_back(Shader::make_shader(GL_VERTEX_SHADER, "src/vertex.shd"));
    shaders.emplace_back(Shader::make_shader(GL_FRAGMENT_SHADER, "src/fragment.shd"));

    const auto program = Program::make_program(shaders);
    global_program_id = program->get_id();
    program->use();

    setup_geometry(program->get_id());

    unsigned int texture_id = setup_texture("grass_block_side");

    while (!glfwWindowShouldClose(window)) {
        if (global_mouse.focused == false) {
            glfwPollEvents();
            continue;
        }

        process_constant_input(window);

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
