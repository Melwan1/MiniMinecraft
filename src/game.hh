#pragma once

#include <GL/glew.h>
#include <GLFW/glfw3.h>
#include <memory>
#include <vector>

#include "camera.hh"
#include "textures/texture_array.hh"
#include "textures/texture_manager.hh"
#include "vertex.hh"

class Game {
public:
    static std::unique_ptr<Game> make_unique();

    static void framebuffer_size_callback_dispatch(GLFWwindow *window, int width, int height);
    static void mouse_cursor_callback_dispatch(GLFWwindow *window, double x, double y);
    static void mouse_button_callback_dispatch(GLFWwindow *window, int button, int action, int mods);
    static void key_callback_dispatch(GLFWwindow *window, int key, int scancode, int action, int mods);

    static void error_callback(int, const char *description);
    void framebuffer_size_callback(GLFWwindow *, int width, int height);
    void mouse_cursor_callback(GLFWwindow *window, double x, double y);
    void mouse_button_callback(GLFWwindow *window, int button, int action, int mods);
    void key_callback(GLFWwindow *window, int key, int scancode, int action, int mods);

    void update_fbo_window() const;
    void setup_vbo(GLint program_id);
    void setup_screen_quad_vbo();
    void bind_render_program_textures(const TextureArray &block_texture_array, TextureManager &texture_manager,
                                      const std::string &texture_name) const;
    void bind_screen_quad_texture() const;

    void update_selected_block_face(const float block_face[4]);
    void update_view(GLint program_id);
    void update_projection(GLint program_id);
    static double to_rad(double degree_angle);
    void process_constant_input(GLFWwindow *window);
    GLFWwindow *init_glfw();
    bool init_glew();
    void setup_fbo();

    int main(int argc, char **argv);


private:
    GLFWwindow *window;

    GLint window_width = 1920;
    GLint window_height = 1080;

    std::vector<Vertex> vertices;
    std::vector<Vertex> quad_vertices;

    minimc::Mouse global_mouse;
    minimc::Camera global_camera;
    GLuint vao, vbo;
    GLuint screen_quad_vao, screen_quad_vbo;
    GLuint fbo, fbo_texture_id, fbo_depth_id, fbo_picking_id;
    GLint global_program_id;
    GLint block_texture_array_location, selected_block_texture_location;
};
