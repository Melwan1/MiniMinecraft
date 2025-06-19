#include "game.hh"

#include <algorithm>
#include <cmath>
#include <functional>
#include <numbers>

#include "camera.hh"
#include "program.hh"
#include "shader.hh"
#include "vertex.hh"

#include "math/matrix.hh"
#include "math/transform.hh"
#include "objects/cube.hh"
#include "textures/texture.hh"
#include "textures/texture_array.hh"
#include "textures/texture_manager.hh"

// callback dispatches

std::unique_ptr<Game> Game::make_unique() { return std::make_unique<Game>(); }
void Game::framebuffer_size_callback_dispatch(GLFWwindow *window, int width, int height) {
    auto *game = static_cast<Game *>(glfwGetWindowUserPointer(window));
    if (game) {
        game->framebuffer_size_callback(window, width, height);
    }
}

void Game::mouse_cursor_callback_dispatch(GLFWwindow *window, double x, double y) {
    auto *game = static_cast<Game *>(glfwGetWindowUserPointer(window));
    if (game) {
        game->mouse_cursor_callback(window, x, y);
    }
}

void Game::mouse_button_callback_dispatch(GLFWwindow *window, int button, int action, int mods) {
    auto *game = static_cast<Game *>(glfwGetWindowUserPointer(window));
    if (game) {
        game->mouse_button_callback(window, button, action, mods);
    }
}

void Game::key_callback_dispatch(GLFWwindow *window, int key, int scancode, int action, int mods) {
    auto *game = static_cast<Game *>(glfwGetWindowUserPointer(window));
    if (game) {
        game->key_callback(window, key, scancode, action, mods);
    }
}


// callbacks

void Game::error_callback(int, const char *description) { std::cerr << "GLFW Error: " << description << "\n"; }

void Game::framebuffer_size_callback(GLFWwindow *, int width, int height) {
    glViewport(0, 0, width, height);
    window_width = width;
    window_height = height;

    update_fbo_window();
}

void Game::mouse_cursor_callback(GLFWwindow *window, const double x, const double y) {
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

void Game::mouse_button_callback(GLFWwindow *window, const int button, int action, int mods) {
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

void Game::key_callback(GLFWwindow *window, const int key, int scancode, int action, int mods) {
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


void Game::update_selected_block_face(const float block_face[4]) {
    const GLint view_loc = glGetUniformLocation(global_program_id, "selected_block_face");
    glUniform4fv(view_loc, 1, block_face);
}

void Game::update_view(const GLint program_id) {
    const minimc::math::Matrix4 look_at = minimc::math::look_at(global_camera.looking_direction, global_camera.up);
    const minimc::math::Matrix4 position_translation = minimc::math::translation(-global_camera.origin);
    const minimc::math::Matrix4 model_view = position_translation * look_at;

    const GLfloat *model_view_ptr = model_view.to_array();
    // Send to shader -> model_projection_matrix
    const GLint view_loc = glGetUniformLocation(program_id, "model_projection_matrix");
    glUniformMatrix4fv(view_loc, 1, GL_FALSE, model_view_ptr);
}

void Game::update_projection(const GLint program_id) {
    constexpr float left = -1.0f, right = 1.0f;
    constexpr float bottom = -1.0f, top = 1.0f;
    constexpr float near = 1.0f, far = 100.0f;

    const minimc::math::Matrix4 proj = minimc::math::frustum(left, right, bottom, top, near, far);
    const GLfloat *proj_ptr = proj.to_array();

    // Send to shader -> projection_matrix
    const GLint proj_loc = glGetUniformLocation(program_id, "projection_matrix");
    glUniformMatrix4fv(proj_loc, 1, GL_FALSE, proj_ptr);
}

double Game::to_rad(const double degree_angle) { return degree_angle * std::numbers::pi / 180.0f; }

void Game::process_constant_input(GLFWwindow *window) {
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

GLFWwindow *Game::init_glfw() {
    if (!glfwInit()) {
        return nullptr;
    }
    glfwSetErrorCallback(error_callback);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

    // For Fullscreen
    // GLFWmonitor* primaryMonitor = glfwGetPrimaryMonitor();
    // const GLFWvidmode* mode = glfwGetVideoMode(primaryMonitor);
    // GLFWwindow* window = glfwCreateWindow(mode->width, mode->height, "GLFW Window - MiniMC", primaryMonitor,
    // nullptr);

    window = glfwCreateWindow(window_width, window_height, "GLFW Window - MiniMC", nullptr, nullptr);

    glfwMakeContextCurrent(window);

    glfwSetFramebufferSizeCallback(window, framebuffer_size_callback_dispatch);
    glfwSetCursorPosCallback(window, mouse_cursor_callback_dispatch);
    glfwSetInputMode(window, GLFW_CURSOR, GLFW_CURSOR_DISABLED);
    glfwSetKeyCallback(window, key_callback_dispatch);
    glfwSetMouseButtonCallback(window, mouse_button_callback_dispatch);

    glEnable(GL_DEPTH_TEST);
    // Clockwise backface-culling
    glEnable(GL_CULL_FACE);
    glCullFace(GL_BACK);
    glFrontFace(GL_CW);

    // Enable alpha
    glEnable(GL_BLEND);
    // glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA); BEWARE, it fucks the framebuffers up especially object picking

    // Set the class pointer to be returned when called by glfwGetWindowUserPointer(window)
    glfwSetWindowUserPointer(window, this);

    return window;
}

bool Game::init_glew() { return (glewInit() == GLEW_OK); };

void Game::setup_fbo() {
    glGenFramebuffers(1, &fbo);
    glBindFramebuffer(GL_FRAMEBUFFER, fbo);

    // Create color attachment (RGBA8 or something)
    glGenTextures(1, &fbo_texture_id);
    glBindTexture(GL_TEXTURE_2D, fbo_texture_id);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA8, window_width, window_height, 0, GL_RGBA, GL_UNSIGNED_BYTE, nullptr);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
    glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, fbo_texture_id, 0);

    // Create depth renderbuffer
    glGenRenderbuffers(1, &fbo_depth_id);
    glBindRenderbuffer(GL_RENDERBUFFER, fbo_depth_id);
    glRenderbufferStorage(GL_RENDERBUFFER, GL_DEPTH_COMPONENT, window_width, window_height);
    glFramebufferRenderbuffer(GL_FRAMEBUFFER, GL_DEPTH_ATTACHMENT, GL_RENDERBUFFER, fbo_depth_id);

    // Create picking id texture
    glGenTextures(1, &fbo_picking_id);
    glBindTexture(GL_TEXTURE_2D, fbo_picking_id);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA32F, window_width, window_height, 0, GL_RGBA, GL_FLOAT, nullptr);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
    glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT1, GL_TEXTURE_2D, fbo_picking_id, 0);

    constexpr GLenum drawBuffers[2] = {GL_COLOR_ATTACHMENT0, GL_COLOR_ATTACHMENT1};
    glDrawBuffers(2, drawBuffers);

    if (glCheckFramebufferStatus(GL_FRAMEBUFFER) != GL_FRAMEBUFFER_COMPLETE) {
        std::cerr << "FBO setup failed!" << std::endl;
    }

    glBindFramebuffer(GL_FRAMEBUFFER, 0); // unbind
}

void Game::update_fbo_window() const {
    glBindTexture(GL_TEXTURE_2D, fbo_texture_id);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA8, window_width, window_height, 0, GL_RGBA, GL_UNSIGNED_BYTE, nullptr);
    // Similarly for the picking attachment:
    glBindTexture(GL_TEXTURE_2D, fbo_picking_id);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA32F, window_width, window_height, 0, GL_RGBA, GL_FLOAT, nullptr);

    glfwSwapBuffers(window);
}

void Game::setup_vbo(const GLint program_id) {
    glGenVertexArrays(1, &vao);
    glBindVertexArray(vao);

    glGenBuffers(1, &vbo);

    glBindVertexArray(vao);
    glBindBuffer(GL_ARRAY_BUFFER, vbo);
    glBufferData(GL_ARRAY_BUFFER, vertices.size() * sizeof(Vertex), vertices.data(), GL_STATIC_DRAW);

    // vec3 float position
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, sizeof(Vertex), static_cast<void *>(nullptr));
    glEnableVertexAttribArray(0);

    // vec3 float cube_position
    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void *) (3 * sizeof(float)));
    glEnableVertexAttribArray(1);

    // vec2 float uv
    glVertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void *) (6 * sizeof(float)));
    glEnableVertexAttribArray(2);

    // int texture index !! WARNING AttribIPointer and not AttribPointer ... !!
    glVertexAttribIPointer(3, 1, GL_INT, sizeof(Vertex), (void *) (8 * sizeof(float)));
    glEnableVertexAttribArray(3);

    // int face_type !! WARNING AttribIPointer and not AttribPointer ... !!
    glVertexAttribIPointer(4, 1, GL_INT, sizeof(Vertex), (void *) (8 * sizeof(float) + (1 * sizeof(int))));
    glEnableVertexAttribArray(4);

    update_view(program_id);
    update_projection(program_id);

    glBindVertexArray(0); // optional: unbind
}

void Game::setup_screen_quad_vbo() {
    glGenVertexArrays(1, &screen_quad_vao);
    glBindVertexArray(screen_quad_vao);

    glGenBuffers(1, &screen_quad_vbo);

    glBindVertexArray(screen_quad_vao);
    glBindBuffer(GL_ARRAY_BUFFER, screen_quad_vbo);
    glBufferData(GL_ARRAY_BUFFER, quad_vertices.size() * sizeof(Vertex), quad_vertices.data(), GL_STATIC_DRAW);

    // vec3 float position
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, sizeof(Vertex), static_cast<void *>(nullptr));
    glEnableVertexAttribArray(0);

    // vec3 float cube_position
    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void *) (3 * sizeof(float)));
    glEnableVertexAttribArray(1);

    // vec2 float uv
    glVertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void *) (6 * sizeof(float)));
    glEnableVertexAttribArray(2);

    // int texture index !! WARNING AttribIPointer and not AttribPointer ... !!
    glVertexAttribIPointer(3, 1, GL_INT, sizeof(Vertex), (void *) (8 * sizeof(float)));
    glEnableVertexAttribArray(3);

    // int face_type !! WARNING AttribIPointer and not AttribPointer ... !!
    glVertexAttribIPointer(4, 1, GL_INT, sizeof(Vertex), (void *) (8 * sizeof(float) + (1 * sizeof(int))));
    glEnableVertexAttribArray(4);

    glBindVertexArray(0); // optional: unbind
}

void Game::bind_render_program_textures(const TextureArray &block_texture_array, TextureManager &texture_manager,
                                        const std::string &texture_name) const {
    // Rebind textures to correct units
    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_2D_ARRAY, block_texture_array.get_texture_array_id());
    glUniform1i(block_texture_array_location, 0);

    glActiveTexture(GL_TEXTURE1);
    glBindTexture(GL_TEXTURE_2D, texture_manager.get_texture_id(texture_name));
    glUniform1i(selected_block_texture_location, 1);
}

void Game::bind_screen_quad_texture() const {
    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_2D, fbo_texture_id);
}

int Game::main(const int argc, char **argv) {
    (void) argc;
    (void) argv;

    const auto window = init_glfw();
    init_glew();

    // Render Program
    auto render_shaders = std::vector<std::unique_ptr<Shader>>();
    render_shaders.emplace_back(Shader::make_shader(GL_VERTEX_SHADER, "src/shaders/render.vert"));
    render_shaders.emplace_back(Shader::make_shader(GL_FRAGMENT_SHADER, "src/shaders/render.frag"));

    const auto program = Program::make_program(render_shaders);
    global_program_id = program->get_id();
    program->use();

    // Set up the Frame Buffer Object
    setup_fbo();

    // Screen Quad Render Program used after the FBO
    auto screen_shaders = std::vector<std::unique_ptr<Shader>>();
    screen_shaders.emplace_back(Shader::make_shader(GL_VERTEX_SHADER, "src/shaders/screen_quad.vert"));
    screen_shaders.emplace_back(Shader::make_shader(GL_FRAGMENT_SHADER, "src/shaders/screen_quad.frag"));

    const auto screen_program = Program::make_program(screen_shaders);

    // std::cout << "1\n";
    // TextureManager texture_manager("textures/");
    // std::cout << "2\n";
    // unsigned int texture_id = texture_manager.get_texture_id("grass_block_side");
    // glGenerateMipmap(GL_TEXTURE_2D);

    TextureArray block_texture_array = TextureArray(16, 16);
    block_texture_array.load_directory("textures/blocks/");

    TextureManager texture_manager = TextureManager("textures/ui/");

    block_texture_array_location = glGetUniformLocation(global_program_id, "block_texture");
    selected_block_texture_location = glGetUniformLocation(global_program_id, "selected_block_texture");
    bind_render_program_textures(block_texture_array, texture_manager, "selection");

    // Generate cubes
    Cube cubes = Cube(block_texture_array.get_texture_id_map());

    cubes.add_cube_at(minimc::math::Vector3{1, 1, 1}, 1.0f, GRASS);
    cubes.add_cube_at(minimc::math::Vector3{-4, -4, -4}, 3.0f, DIRT);
    cubes.add_cube_at(minimc::math::Vector3{2, -3, -1}, 0.5f, MOSS);

    vertices = cubes.get_vector();

    // Set up VBO for cubes
    setup_vbo(program->get_id());

    // Generate quad with 2 triangles
    Cube quad = Cube(block_texture_array.get_texture_id_map());

    quad.add_face({-1, 1, 0}, {-1, -1, 0}, {1, -1, 0}, {1, 1, 0}, BlockName::NO_BLOCK, FaceType::NO_FACE);

    quad_vertices = quad.get_vector();

    // Set up VBO for quad
    setup_screen_quad_vbo();

    // float last_block_face[4];

    while (!glfwWindowShouldClose(window)) {
        if (global_mouse.focused == false) {
            glfwPollEvents();
            continue;
        }

        process_constant_input(window);
        update_view(global_program_id);

        glBindVertexArray(vao);
        bind_render_program_textures(block_texture_array, texture_manager, "selection");

        // Bind Framebuffer
        glBindFramebuffer(GL_FRAMEBUFFER, fbo);

        // Background color
        glClearColor(0.5f, 0.1f, 0.5f, 0.99f);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        glDrawArrays(GL_TRIANGLES, 0, vertices.size());

        // Read FBO for picking ids
        glReadBuffer(GL_COLOR_ATTACHMENT1);

        float pixel_block_face[4]; // default if nothing is picked
        int x = window_width / 2;
        int y = window_height - (window_height / 2);
        glReadPixels(x, y, 1, 1, GL_RGBA, GL_FLOAT, &pixel_block_face);

        update_selected_block_face(pixel_block_face);

        // if (last_block_face[0] != pixel_block_face[0] || last_block_face[1] != pixel_block_face[1] ||
        //     last_block_face[2] != pixel_block_face[2] || last_block_face[3] != pixel_block_face[3]) {
        //     last_block_face[0] = pixel_block_face[0];
        //     last_block_face[1] = pixel_block_face[1];
        //     last_block_face[2] = pixel_block_face[2];
        //     last_block_face[3] = pixel_block_face[3];
        //
        //     std::cout << "PIXEL SELECTED : " << pixel_block_face[0] << " " << pixel_block_face[1] << " "
        //           << pixel_block_face[2] << " " << pixel_block_face[3] << std::endl;
        //     update_selected_block_face(pixel_block_face);
        // }

        float depth_value = 0.0f;
        glReadPixels(x, y, 1, 1, GL_DEPTH_COMPONENT, GL_FLOAT, &depth_value);

        // std::cout << "Depth at (" << x << ", " << y << ") is: " << depth_value << std::endl;

        // Bind default framebuffer in case of error and render to screen the previous texture
        glClearColor(0.0f, 0.0f, 0.0f, 0.0f);

        // Unbind framebuffer
        glBindFramebuffer(GL_FRAMEBUFFER, 0);

        int clear_val = 0;
        glClearBufferiv(GL_COLOR, 1, &clear_val); // attachment index 1

        // Clear screen before drawing the quad
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        // Use another simple shader that renders a full-screen quad
        screen_program->use();

        glDisable(GL_DEPTH_TEST); // Doesn't need depth

        glBindVertexArray(screen_quad_vao);
        bind_screen_quad_texture();

        glDrawArrays(GL_TRIANGLE_STRIP, 0, quad_vertices.size());

        glEnable(GL_DEPTH_TEST);
        program->use();

        glfwSwapBuffers(window);
        glfwPollEvents();
    }

    // glDeleteTextures(1, &texture_id);

    return 0;
}
