#pragma once

#include <GL/glew.h>
#include <GLFW/glfw3.h>
#include <atomic>
#include <future>
#include <memory>
#include <thread>
#include <vector>

#include <math/matrix.hh>
#include <textures/character.hh>
#include "camera.hh"
#include "display_info.hh"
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

        void render_text_setup_buffers();
        void render_text(const std::string &text, int start_x, int start_y, float scale,
                         const math::Matrix4 &projection) const;
        void bind_text_program_textures() const;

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
        void init_text_vao();
        void init_screen_vao();
        void init_screen_view();
        void init_render_text_buffers();
        void init_font();

        Game();
        static std::unique_ptr<Game> make_unique();
        void loading_chunk_thread();

        int loop();

    private:
        DisplayInfo display_info_;

        math::Vector4 selected_block_face_;

        std::unique_ptr<WorldGenerator> world_generator_;
        // std::unique_ptr<Cube> cubes_;
        std::vector<Vertex> render_vertices_;

        std::unique_ptr<Screen> screen_;
        std::vector<ScreenVertex> screen_vertices_;

        std::unique_ptr<Program> render_program_;
        std::unique_ptr<Program> screen_program_;
        std::unique_ptr<Program> text_renderer_program_;

        std::unique_ptr<TextureArray> block_texture_array_;
        std::unique_ptr<TextureManager> texture_manager_;
        std::map<char, Character> font_characters_;

        // Uniform locations
        std::map<std::string, GLint> uniform_locations_;

        std::unique_ptr<Hotbar> hotbar_;

        Mouse mouse_;
        std::unique_ptr<Camera> render_camera_;
        std::unique_ptr<Camera> screen_camera_;

        GLuint render_vao_, render_vbo_;
        GLuint screen_vao_, screen_vbo_;
        GLuint render_text_vao_, render_text_vbo_;

        GLuint fbo_, fbo_texture_id_, fbo_depth_id_, fbo_picking_id_;
        GLuint text_fbo_, text_fbo_texture_id_, text_font_atlas_id_;

        bool instant_break_mode_ = false;
        bool update_depth_value_ = false;

        // Thread fields
        std::atomic<bool> loading_chunks_running_ = false;
        std::atomic<bool> modifications_running = false;

        std::atomic<bool> loading_chunk_update_needed_ = false;
        std::atomic<bool> modification_needed_ = false;

        std::thread chunk_loader_thread_;
    };
} // namespace minimc
