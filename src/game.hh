#pragma once

#include <GL/glew.h>
#include <GLFW/glfw3.h>
#include <memory>
#include <vector>

#include "camera.hh"
#include "hud/hotbar.hh"
#include "hud/screen.hh"
#include "hud/screen_vertex.hh"
#include "mouse.hh"
#include "objects/cube.hh"
#include "program.hh"
#include "textures/texture_array.hh"
#include "textures/texture_manager.hh"
#include "vertex.hh"
#include "world/super_flat_world_generator.hh"

namespace minimc {

    class Game {
    public:
        unsigned int get_window_width() const;
        unsigned int get_window_height() const;
        float get_aspect_ratio() const;
        TextureManager *get_texture_manager() const;

        static void framebuffer_size_callback_dispatch(GLFWwindow *window, int width, int height);
        static void mouse_cursor_callback_dispatch(GLFWwindow *window, double x, double y);
        static void mouse_button_callback_dispatch(GLFWwindow *window, int button, int action, int mods);
        static void scroll_callback_dispatch(GLFWwindow *window, double xoffset, double yoffset);
        static void key_callback_dispatch(GLFWwindow *window, int key, int scancode, int action, int mods);

        static void error_callback(int, const char *description);
        void framebuffer_size_callback(GLFWwindow *, int width, int height);
        void mouse_cursor_callback(GLFWwindow *window, double x, double y);
        void mouse_button_callback(GLFWwindow *window, int button, int action, int mods);
        void scroll_callback(GLFWwindow *window, double xoffset, double yoffset);
        void key_callback(GLFWwindow *window, int key, int scancode, int action, int mods);
        void process_mouse_camera_movement(Camera *camera, float x_offset, float y_offset) const;

        void process_constant_movement_input(GLFWwindow *window, Camera *camera);
        void update_fbo_window_size() const;

        void update_selected_block_face(const float block_face[4]);
        void update_block_destroy_stage(int block_destroy_state);
        void update_view(const Camera *camera, bool force = false) const;
        void update_projection(Camera *camera);
        void update_destroy_block_animation();
        void update_cube_rotation_animation();

        void update_hotbar_selected_slot(unsigned int hotbar_slot);
        void update_hotbar_item_slot(unsigned int hotbar_slot, BlockType block, ItemType item, int number);

        void update_render_vao() const;
        void update_screen_vao() const;

        void bind_render_program_textures() const;
        void bind_screen_program_textures() const;

        void reset_screen_ui();

        GLFWwindow *init_glfw();
        bool init_glew();
        void init_programs();
        void init_uniform_locations();
        void init_textures();
        void init_fbo();
        void init_render_vao();
        void init_screen_vao();
        void init_screen_view();

        Game();
        static std::unique_ptr<Game> make_unique();

        int loop();

    private:
        GLFWmonitor *primary_monitor_;
        const GLFWvidmode *video_mode_;
        GLFWwindow *window_;

        GLint window_width_ = 1920;
        GLint window_height_ = 1080;
        float aspect_ratio_;

        math::Vector4 selected_block_face_;

        std::unique_ptr<WorldGenerator> world_generator_;
        std::unique_ptr<Cube> cubes_;
        std::vector<Vertex> render_vertices_;

        std::unique_ptr<Screen> screen_;
        std::vector<ScreenVertex> screen_vertices_;

        std::unique_ptr<Program> render_program_;
        std::unique_ptr<Program> screen_program_;

        std::unique_ptr<TextureArray> block_texture_array_;
        std::unique_ptr<TextureManager> texture_manager_;

        // Uniform locations
        std::map<std::string, GLint> uniform_locations_;

        unsigned int selected_hotbar_slot_ = 0;

        std::unique_ptr<Hotbar> hotbar_;

        Mouse mouse_;
        std::unique_ptr<Camera> render_camera_;
        std::unique_ptr<Camera> screen_camera_;

        GLuint render_vao_, render_vbo_;
        GLuint screen_vao_, screen_vbo_;

        GLuint fbo_, fbo_texture_id_, fbo_depth_id_, fbo_picking_id_;

        bool instant_break_mode_ = false;
    };
} // namespace minimc
