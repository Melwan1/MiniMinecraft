#include "game.hh"

#include <algorithm>
#include <cmath>
#include <functional>
#include <memory>

#include <camera.hh>
#include <mutex>
#include <program.hh>
#include <shader.hh>
#include <thread>
#include <vertex.hh>

#include <hud/screen.hh>
#include <math/matrix.hh>
#include <math/transform.hh>
#include <objects/cube.hh>
#include <textures/character.hh>
#include <textures/texture_array.hh>
#include <textures/texture_manager.hh>

#include <world/super_flat_world_generator.hh>
#include <world/world_generator.hh>

namespace minimc {

    // callback dispatches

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

    void Game::scroll_callback_dispatch(GLFWwindow *window, double xoffset, double yoffset) {
        auto *game = static_cast<Game *>(glfwGetWindowUserPointer(window));
        if (game) {
            game->scroll_callback(window, xoffset, yoffset);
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
        std::cout << "Framebuffer size: " << width << " x " << height << "\n";

        // int framebuffer_width, framebuffer_height;
        // glfwGetFramebufferSize(display_info_.window_, &framebuffer_width, &framebuffer_height);
        // std::cout << "Framebuffer size: " << framebuffer_width << " x " << framebuffer_height << "\n";
        //
        // int window_width, window_height;
        // glfwGetWindowSize(display_info_.window_, &window_width, &window_height);
        // std::cout << "Window size: " << window_width << " x " << window_height << "\n";

        // int fb_width, fb_height;
        // glfwGetFramebufferSize(display_info_.window_, &fb_width, &fb_height);
        //
        // display_info_.window_width_ = fb_width;
        // display_info_.window_height_ = fb_height;
        // display_info_.aspect_ratio_ = static_cast<float>(fb_width) / static_cast<float>(fb_height);

        // It is useless to update anything if the window is not visible
        if (width == 0 && height == 0) {
            return;
        }

        display_info_.window_width_ = width;
        display_info_.window_height_ = height;
        display_info_.aspect_ratio_ = static_cast<float>(width) / static_cast<float>(height);

        glViewport(0, 0, display_info_.window_width_, display_info_.window_height_);

        update_fbo_window_size();
        update_projection(render_camera_.get());
        // update_projection(screen_camera_.get());

        // Update the size of the UI
        reset_screen_ui();

        update_screen_vao();

        glfwSwapBuffers(display_info_.window_);
        glfwPostEmptyEvent();
    }

    void Game::mouse_cursor_callback(GLFWwindow *window, const double x, const double y) {
        (void) window;

        if (!mouse_.focused) {
            return;
        }

        // std::cout << "Cursor callback: " << x << ", " << y << std::endl;

        constexpr float sensitivity = 0.1f;

        if (mouse_.first_mouse) {
            mouse_.last_x = x;
            mouse_.last_y = y;
            mouse_.first_mouse = false;
        }

        float x_offset = static_cast<float>(mouse_.last_x - x);
        float y_offset = static_cast<float>(mouse_.last_y - y);

        if (mouse_.free_crosshair) {
            static double pixel_border = 5;

            mouse_.last_x = std::ranges::clamp(x, pixel_border, display_info_.window_width_ - pixel_border);
            mouse_.last_y = std::ranges::clamp(y, pixel_border, display_info_.window_height_ - pixel_border);

            glfwSetCursorPos(window, mouse_.last_x, mouse_.last_y);

            screen_->update_crosshair(display_info_.window_width_, display_info_.window_height_, x, y);

            screen_vertices_ = screen_->get_vector();
            update_screen_vao();
            return;
        }

        mouse_.last_x = x;
        mouse_.last_y = y;

        x_offset *= sensitivity;
        y_offset *= sensitivity;

        process_mouse_camera_movement(render_camera_.get(), x_offset, y_offset);
        process_mouse_camera_movement(screen_camera_.get(), x_offset, y_offset);
    }

    void Game::mouse_button_callback(GLFWwindow *window, const int button, int action, int mods) {
        (void) window;
        (void) mods;

        if (button == GLFW_MOUSE_BUTTON_LEFT) {
            static int mouse_left_click_state = GLFW_RELEASE;

            // Release left click detected
            if (action == GLFW_RELEASE && mouse_left_click_state == GLFW_PRESS) {
                // Window is focused -> mouse will be visible and game "stopped"
                if (mouse_.focused) {
                    // glfwSetInputMode(window, GLFW_CURSOR, GLFW_CURSOR_NORMAL);
                    // global_mouse_.focused = false;
                    // global_mouse_.first_mouse = true;

                    // Delete a blocks
                    if (instant_break_mode_) {
                        // if (cubes_->remove_cube_at(selected_block_face_)) {
                        //     render_vertices_ = cubes_->get_vector();
                        //     update_render_vao();
                        //
                        //     std::cout << "Removed block" << std::endl;
                        // }

                        if (world_generator_->remove_cube_at(selected_block_face_)) {
                            modification_needed_ = true;
                            // render_vertices_ = world_generator_->get_vertices();
                            // update_render_vao();

                            std::cout << "Removed block" << std::endl;
                        }
                    }
                }
                // Window is not focused -> mouse will not be visible and game "resumed"
                else {
                    glfwSetInputMode(window, GLFW_CURSOR, GLFW_CURSOR_DISABLED);
                    mouse_.focused = true;
                }
            }
            mouse_left_click_state = action;
        } else if (button == GLFW_MOUSE_BUTTON_RIGHT) {
            static int mouse_right_click_state = GLFW_RELEASE;

            // Release right click detected
            if (action == GLFW_RELEASE && mouse_right_click_state == GLFW_PRESS) {
                // Window is focused
                if (mouse_.focused) {

                    // Create a new block
                    // if (cubes_->add_cube_next_to(selected_block_face_,
                    // hotbar_->slots[hotbar_->selected_hotbar_slot].block))
                    // {
                    //     render_vertices_ = cubes_->get_vector();
                    //     update_render_vao();
                    //
                    //     std::cout << "Added block" << std::endl;
                    // }

                    // Waiting for the pending modifications to end
                    while (modifications_running) {
                        std::this_thread::sleep_for(std::chrono::milliseconds(1));
                    }

                    if (world_generator_->add_cube_next_to(selected_block_face_,
                                                           hotbar_->slots[hotbar_->selected_hotbar_slot].block,
                                                           static_cast<FaceType>(selected_block_face_[3]))) {
                        modification_needed_ = true;
                        std::cout << "Added block" << std::endl;
                    }
                }
            }
            mouse_right_click_state = action;
        } else if (button == GLFW_MOUSE_BUTTON_MIDDLE) {
            static int mouse_middle_click_state = GLFW_RELEASE;

            // Release middle click detected
            if (action == GLFW_RELEASE && mouse_middle_click_state == GLFW_PRESS) {
                // Window is focused
                if (mouse_.focused) {

                    // Add the selected block to the current hotbar slot
                    // if (const auto cube_info = cubes_->get_cube_info(selected_block_face_)) {
                    //     update_hotbar_item_slot(selected_hotbar_slot_, cube_info->cube_type, NO_ITEM, 1);
                    // }

                    if (const auto cube_info = world_generator_->get_cube_info(selected_block_face_)) {
                        update_hotbar_item_slot(hotbar_->selected_hotbar_slot, cube_info->block_name, NO_ITEM, 1);
                    }
                }
            }
            mouse_middle_click_state = action;
        }
    }

    void Game::scroll_callback(GLFWwindow *window, double xoffset, double yoffset) {
        (void) window;
        (void) xoffset;
        if (yoffset == 1 || yoffset == -1) {
            if (yoffset == 1) {
                hotbar_->selected_hotbar_slot = (hotbar_->selected_hotbar_slot + 1) % 9;
            } else {
                hotbar_->selected_hotbar_slot = 8 - (9 - hotbar_->selected_hotbar_slot) % 9;
            }
            update_hotbar_selected_slot(hotbar_->selected_hotbar_slot);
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

            // The window is not focused so no input should be tested
            if (!mouse_.focused) {
                return;
            }

            // Unfocus window
            if (key == GLFW_KEY_TAB) {
                glfwSetInputMode(window, GLFW_CURSOR, GLFW_CURSOR_NORMAL);
                mouse_.focused = false;
                mouse_.first_mouse = true;
            } else if (key == GLFW_KEY_F) {
                // Exit free crosshair mode
                if (mouse_.free_crosshair) {
                    mouse_.free_crosshair = false;

                    glfwSetInputMode(window, GLFW_CURSOR, GLFW_CURSOR_DISABLED);

                    // Put back the crosshair in the middle
                    mouse_.last_x = static_cast<float>(display_info_.window_width_) / 2;
                    mouse_.last_y = static_cast<float>(display_info_.window_height_) / 2;
                    glfwSetCursorPos(window, mouse_.last_x, mouse_.last_y);

                    // Update the crosshair (back to middle)
                    screen_->update_crosshair(display_info_.window_width_, display_info_.window_height_, mouse_.last_x,
                                              mouse_.last_y);
                    screen_vertices_ = screen_->get_vector();
                    update_screen_vao();
                }
                // Enter free crosshair mode
                else {
                    mouse_.free_crosshair = true;

                    glfwSetInputMode(window, GLFW_CURSOR, GLFW_CURSOR_DISABLED);

                    // Put back the crosshair in the middle
                    mouse_.last_x = static_cast<float>(display_info_.window_width_) / 2;
                    mouse_.last_y = static_cast<float>(display_info_.window_height_) / 2;
                    glfwSetCursorPos(window, mouse_.last_x, mouse_.last_y);

                    // No need to update the crosshair
                }
            } else if (key == GLFW_KEY_Q) {
                // Remove the hotbar item
                update_hotbar_item_slot(hotbar_->selected_hotbar_slot, NO_BLOCK, NO_ITEM, 0);
            } else if (key == GLFW_KEY_I) {
                // Toggle instant_break_mode
                instant_break_mode_ = !instant_break_mode_;
            } else if (key == GLFW_KEY_G) {
                // Switch current item to the next one in enum
                update_hotbar_item_slot(
                        hotbar_->selected_hotbar_slot,
                        static_cast<BlockType>((hotbar_->slots[hotbar_->selected_hotbar_slot].block + 1) %
                                               ALWAYS_AT_END_ENUM_SIZE),
                        NO_ITEM, hotbar_->slots[hotbar_->selected_hotbar_slot].number);
            } else if (key == GLFW_KEY_F11) {

                static bool fullscreen_mode = false;
                if (!fullscreen_mode) {
                    glfwSetWindowMonitor(window, display_info_.primary_monitor_, 0, 0, display_info_.video_mode_->width,
                                         display_info_.video_mode_->height, display_info_.video_mode_->refreshRate);
                } else {
                    glfwSetWindowMonitor(window, nullptr, 0, 0, display_info_.window_width_,
                                         display_info_.window_height_, GLFW_DONT_CARE);
                }
                fullscreen_mode = !fullscreen_mode;
            } else if (key == GLFW_KEY_F12) {
                screen_camera_->active = !screen_camera_->active;
                update_projection(screen_camera_.get());
            } else {
                unsigned int slot = 0;
                for (int key_macro = GLFW_KEY_1; key_macro <= GLFW_KEY_9; key_macro++) {
                    if (key == key_macro) {
                        update_hotbar_selected_slot(slot);
                        break;
                    }
                    slot++;
                }
            }
        }
    }

    // end of callbacks

    void Game::process_mouse_camera_movement(Camera *camera, float x_offset, float y_offset) const {
        if (!camera->active) {
            return;
        }

        camera->yaw += x_offset;
        camera->pitch += y_offset;

        // Head rotation is limited : from ground to sky
        camera->pitch = std::clamp(camera->pitch, -89.9f, 89.9f);

        // Convert yaw/pitch to a direction vector
        const float rad_yaw = math::to_rad(camera->yaw);
        const float rad_pitch = math::to_rad(camera->pitch);

        const math::Vector3 direction{std::cos(rad_yaw) * std::cos(rad_pitch), std::sin(rad_pitch),
                                      std::sin(rad_yaw) * std::cos(rad_pitch)};

        camera->looking_direction = direction.normalize();
        camera->forward = math::Vector3{camera->looking_direction[0], 0.0f, camera->looking_direction[2]}.normalize();
        camera->right = camera->forward.cross_product(camera->up).normalize();

        update_view(camera);
    }

    void Game::process_constant_movement_input(GLFWwindow *window, Camera *camera) {
        if (!camera->active) {
            return;
        }

        static constexpr float speed = 0.05f;

        math::Vector3 total_movement = {0.0f, 0.0f, 0.0f};

        // Front and back movement (along camera's forward direction)
        if (glfwGetKey(window, GLFW_KEY_W) == GLFW_PRESS) {
            total_movement += camera->forward * speed;
        } else if (glfwGetKey(window, GLFW_KEY_S) == GLFW_PRESS) {
            total_movement += camera->forward * -speed;
        }

        // Left and right movement (along camera's right direction)
        if (glfwGetKey(window, GLFW_KEY_A) == GLFW_PRESS) {
            total_movement += camera->right * speed;
        } else if (glfwGetKey(window, GLFW_KEY_D) == GLFW_PRESS) {
            total_movement += camera->right * -speed;
        }

        // Up and down movement (world Y-axis, or use camera's up vector)
        if (glfwGetKey(window, GLFW_KEY_SPACE) == GLFW_PRESS) {
            total_movement += camera->up * speed;
        } else if (glfwGetKey(window, GLFW_KEY_LEFT_SHIFT) == GLFW_PRESS) {
            total_movement += camera->up * -speed;
        }

        camera->origin += total_movement;

        update_view(camera);
    }

    void Game::update_selected_block_face(const float block_face[4]) {
        render_program_->use();

        selected_block_face_ = {block_face[0], block_face[1], block_face[2], block_face[3]};

        glUniform4fv(uniform_locations_["selected_block_face"], 1, block_face);
    }

    void Game::update_block_destroy_stage(const int block_destroy_state) {
        static int last_stage = -10001000;

        if (last_stage == block_destroy_state) {
            return;
        }

        last_stage = block_destroy_state;


        render_program_->use();

        glUniform1i(uniform_locations_["block_destroy_stage"], block_destroy_state);
    }

    void Game::update_fbo_window_size() const {
        render_program_->use();
        // Render texture attachment
        glBindTexture(GL_TEXTURE_2D, fbo_texture_id_);
        glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA8, display_info_.window_width_, display_info_.window_height_, 0, GL_RGBA,
                     GL_UNSIGNED_BYTE, nullptr);
        // Object-picking texture attachment
        glBindTexture(GL_TEXTURE_2D, fbo_picking_id_);
        glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA32F, display_info_.window_width_, display_info_.window_height_, 0,
                     GL_RGBA, GL_FLOAT, nullptr);

        text_renderer_program_->use();
        // Text texture
        glBindTexture(GL_TEXTURE_2D, text_fbo_texture_id_);
        glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA8, display_info_.window_width_, display_info_.window_height_, 0, GL_RGBA,
                     GL_UNSIGNED_BYTE, nullptr);

        screen_program_->use();
        glUniform1i(uniform_locations_.at("window_height"), display_info_.window_height_);
        glUniform1i(uniform_locations_.at("window_width"), display_info_.window_width_);
    }

    void Game::update_view(const Camera *camera, const bool force) const {
        if (!camera->active && !force) {
            return;
        }

        const math::Matrix4 look_at = math::look_at(camera->looking_direction, camera->up);
        const math::Matrix4 position_translation = translation(-camera->origin);
        const math::Matrix4 model_view = position_translation * look_at;

        const GLfloat *model_view_ptr = model_view.to_array();

        if (camera == render_camera_.get()) {
            render_program_->use();

            // Send to render shader -> model_projection_matrix
            glUniformMatrix4fv(uniform_locations_.at("model_projection_matrix"), 1, GL_FALSE, model_view_ptr);
        } else if (camera == screen_camera_.get()) {
            screen_program_->use();

            // Send to screen shader -> screen_model_projection_matrix
            glUniformMatrix4fv(uniform_locations_.at("screen_model_projection_matrix"), 1, GL_FALSE, model_view_ptr);
        }
    }

    void Game::update_projection(Camera *camera) {
        if (camera == render_camera_.get()) {
            render_program_->use();

            // -1.0f 1.0f is for square ratio
            float left = -1.0f, right = 1.0f;
            float bottom = -1.0f, top = 1.0f;
            float near = 10.0f, far = 100.0f;

            // For different aspect ratios adapt the perspective to always perceive cubes
            if (display_info_.aspect_ratio_ > 1.0f) {
                bottom = bottom / display_info_.aspect_ratio_;
                top = top / display_info_.aspect_ratio_;
            } else if (display_info_.aspect_ratio_ < 1.0f) {
                left = left * display_info_.aspect_ratio_;
                right = right * display_info_.aspect_ratio_;
            }

            const math::Matrix4 proj = math::frustum(left, right, bottom, top, near, far);
            const GLfloat *proj_ptr = proj.to_array();

            // Send to render shader -> projection_matrix
            glUniformMatrix4fv(uniform_locations_.at("projection_matrix"), 1, GL_FALSE, proj_ptr);

        } else if (camera == screen_camera_.get()) {
            screen_program_->use();

            float left = -1.0f, right = 1.0f;
            float bottom = -1.0f, top = 1.0f;
            float near = -10.0f, far = 10.0f;

            math::Matrix4 proj;
            if (camera->active) {
                proj = math::ortho(left, right, bottom, top, 0.0f, far);
            } else {
                proj = math::ortho(left, right, bottom, top, near, far);
            }
            const GLfloat *proj_ptr = proj.to_array();

            // Send to screen shader -> screen_projection_matrix
            glUniformMatrix4fv(uniform_locations_.at("screen_projection_matrix"), 1, GL_FALSE, proj_ptr);
        }
    }

    void Game::update_destroy_block_animation() {
        // No need for destroy block animation if the destroying of blocks is instant
        if (instant_break_mode_) {
            return;
        }

        render_program_->use();

        static bool block_hit = false;
        static math::Vector3 last_block_hit;
        static int loop_i = 0;

        static constexpr int coyote_loop_length = 30;
        static constexpr int block_destroying_default_loop_length = 60;

        // Block is left-clicked
        if (glfwGetMouseButton(display_info_.window_, GLFW_MOUSE_BUTTON_1) == GLFW_PRESS) {

            // Block clicked but no longer selected
            if (block_hit && math::Vector3(selected_block_face_) != last_block_hit) {
                block_hit = false;
            }

            // No cube clicked
            // auto cube_clicked_info = cubes_->get_cube_info(selected_block_face_);
            auto cube_clicked_info = world_generator_->get_cube_info(selected_block_face_);
            if (!cube_clicked_info.has_value()) {
                block_hit = false;
                update_block_destroy_stage(-1);
                return;
            }

            // Block hit for the first time
            if (!block_hit) {
                loop_i = 0;
                last_block_hit = selected_block_face_;
                block_hit = true;
            }

            ++loop_i;

            int stage = loop_i * 10 / block_destroying_default_loop_length;

            // Block is destroyed
            if (stage >= 10) {
                block_hit = false;
                update_block_destroy_stage(-1);

                // Actually delete the block
                // if (cubes_->remove_cube_at(selected_block_face_)) {
                // render_vertices_ = cubes_->get_vector();
                if (world_generator_->remove_cube_at(selected_block_face_)) {
                    modification_needed_ = true;
                    // render_vertices_ = world_generator_->get_vertices();
                    // update_render_vao();

                    std::cout << "Removed block" << std::endl;
                }
            }
            // Update the block animation stage
            else {
                update_block_destroy_stage(
                        block_texture_array_->get_texture_id(("destroy_stage_" + std::to_string(stage))));
            }
        } else {
            // No block hit so nothing to do
            if (!block_hit) {
                return;
            }

            // Block no longer selected
            if (math::Vector3(selected_block_face_) != last_block_hit) {
                block_hit = false;
                update_block_destroy_stage(-1);
                return;
            }

            loop_i = loop_i - block_destroying_default_loop_length / coyote_loop_length;
            loop_i = std::clamp(loop_i, -1, block_destroying_default_loop_length);

            if (loop_i < 0) {
                update_block_destroy_stage(-1);
                return;
            }

            int stage = loop_i * 10 / block_destroying_default_loop_length;
            update_block_destroy_stage(stage);

            // Decrease the destroy stage of the block
            update_block_destroy_stage(
                    block_texture_array_->get_texture_id(("destroy_stage_" + std::to_string(stage))));
        }
    }

    void Game::update_cube_rotation_animation() {
        // Cube rotation animation
        screen_program_->use();

        static math::Matrix4 initial_rotation = math::x_rotation(math::to_rad(45)) * math::z_rotation(math::to_rad(45));

        static int degree_rotation = 0;

        static constexpr int speed_factor = 4;

        const math::Matrix4 animation_rotation_matrix =
                initial_rotation * math::y_rotation(math::to_rad(degree_rotation / speed_factor));
        const GLfloat *animation_rotation_matrix_ptr = animation_rotation_matrix.to_array();


        degree_rotation = (degree_rotation + 1) % (360 * speed_factor);

        // Send to screen shader -> animation_rotation_matrix_ptr
        glUniformMatrix4fv(uniform_locations_.at("animation_rotation_matrix"), 1, GL_FALSE,
                           animation_rotation_matrix_ptr);
    }

    void Game::update_hotbar_selected_slot(const unsigned int hotbar_slot) {
        hotbar_->selected_hotbar_slot = hotbar_slot;
        screen_->update_hotbar_selection_slot(hotbar_->selected_hotbar_slot);

        screen_vertices_ = screen_->get_vector();
        update_screen_vao();
    }

    void Game::update_hotbar_item_slot(unsigned int hotbar_slot, BlockType block, ItemType item, int number) {
        bool empty_slot = hotbar_->slots[hotbar_slot].number == 0;
        const bool is_block = block != NO_BLOCK;
        const bool flat_texture = item != NO_ITEM;
        bool item_changed = (block != NO_BLOCK ? hotbar_->slots[hotbar_slot].block != block
                                               : hotbar_->slots[hotbar_slot].item != item);

        // Deleting the slot texture
        if (!empty_slot) {
            if (number == 0 || hotbar_->slots[hotbar_slot].flat_texture != flat_texture) {
                screen_->delete_hotbar_item_slot(hotbar_slot);
                item_changed = true;
                empty_slot = true;
            }
        }

        // Changing the textures if the block changed at this slot
        if (item_changed && number != 0) {
            if (is_block) {
                for (int basic_face_type = 0; basic_face_type < (flat_texture ? 1 : 6); ++basic_face_type) {
                    FaceType alternative_face_type;
                    if (basic_face_type < 4) {
                        alternative_face_type = SIDE;
                    } else {
                        alternative_face_type = SWITCH;
                    }
                    for (auto map_face_type: {static_cast<FaceType>(basic_face_type), alternative_face_type, ALL}) {
                        if (block_texture_array_->get_block_texture_id_map().at(block).contains(map_face_type)) {
                            hotbar_->slots[hotbar_slot].texture_indexes[basic_face_type] =
                                    block_texture_array_->get_block_texture_id_map().at(block).at(map_face_type);
                            break;
                        }
                    }
                }
            } else {
                hotbar_->slots[hotbar_slot].texture_indexes[0] = block_texture_array_->get_item_texture_id_map()[item];
            };
        }

        // Update of the Hotbar class with the new information
        hotbar_->slots[hotbar_slot].number = number;
        hotbar_->slots[hotbar_slot].block = block;
        hotbar_->slots[hotbar_slot].item = item;

        // Adding the slot texture or updating the already existing one
        if (empty_slot) {
            // Adding the new type of item
            hotbar_->slots[hotbar_slot].flat_texture = flat_texture;
            screen_->add_hotbar_item_slot(hotbar_slot);
        } else {
            // Updating the same type of item
            screen_->update_hotbar_item_slot(hotbar_slot);
            hotbar_->slots[hotbar_slot].flat_texture = flat_texture;
        }

        screen_vertices_ = screen_->get_vector();
        update_screen_vao();
    }

    GLFWwindow *Game::init_glfw() {
        if (!glfwInit()) {
            return nullptr;
        }
        glfwSetErrorCallback(error_callback);

        glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
        glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
        glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

        // Get monitor dimensions
        display_info_.primary_monitor_ = glfwGetPrimaryMonitor();
        display_info_.video_mode_ = glfwGetVideoMode(display_info_.primary_monitor_);

        // For Fullscreen
        // display_info_.window_ = glfwCreateWindow(mode->width, mode->height, "GLFW Window - MiniMC", primary_monitor_,
        // nullptr);

        display_info_.window_width_ = display_info_.video_mode_->width;
        display_info_.window_height_ = display_info_.video_mode_->height;

        display_info_.window_ = glfwCreateWindow(display_info_.window_width_, display_info_.window_height_,
                                                 "GLFW Window - MiniMC", nullptr, nullptr);

        glfwMakeContextCurrent(display_info_.window_);
        // The size of the framebuffer does not change when the resize window callback is called
        // if the following line remains
        int window_width;
        int window_height;
        glfwGetFramebufferSize(display_info_.window_, &window_width, &window_height);
        display_info_.aspect_ratio_ = static_cast<float>(window_width) / static_cast<float>(window_height);
        glViewport(0, 0, display_info_.window_width_, display_info_.window_height_);

        glfwSetFramebufferSizeCallback(display_info_.window_, framebuffer_size_callback_dispatch);
        glfwSetCursorPosCallback(display_info_.window_, mouse_cursor_callback_dispatch);
        glfwSetInputMode(display_info_.window_, GLFW_CURSOR, GLFW_CURSOR_DISABLED);
        glfwSetKeyCallback(display_info_.window_, key_callback_dispatch);
        glfwSetMouseButtonCallback(display_info_.window_, mouse_button_callback_dispatch);
        glfwSetScrollCallback(display_info_.window_, scroll_callback_dispatch);

        glEnable(GL_DEPTH_TEST);
        // Clockwise backface-culling
        glEnable(GL_CULL_FACE);
        glCullFace(GL_BACK);
        glFrontFace(GL_CW);

        // Enable alpha
        // glEnable(GL_BLEND);
        // glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
        // WARNING, it fucks the framebuffers up especially object-picking

        // Set the class pointer to be returned when called by glfwGetWindowUserPointer(window)
        glfwSetWindowUserPointer(display_info_.window_, this);

        return display_info_.window_;
    }

    bool Game::init_glew() { return (glewInit() == GLEW_OK); }

    void Game::init_programs() {
        // Render Program
        std::vector<std::unique_ptr<Shader>> render_shaders;
        render_shaders.emplace_back(Shader::make_shader(GL_VERTEX_SHADER, "src/shaders/render.vert"));
        render_shaders.emplace_back(Shader::make_shader(GL_FRAGMENT_SHADER, "src/shaders/render.frag"));

        render_program_ = Program::make_program(render_shaders);

        // Screen Quad Render Program used after the FBO
        std::vector<std::unique_ptr<Shader>> screen_shaders;
        screen_shaders.emplace_back(Shader::make_shader(GL_VERTEX_SHADER, "src/shaders/screen_quad.vert"));
        screen_shaders.emplace_back(Shader::make_shader(GL_FRAGMENT_SHADER, "src/shaders/screen_quad.frag"));

        screen_program_ = Program::make_program(screen_shaders);

        std::vector<std::unique_ptr<Shader>> text_renderer_shaders;
        text_renderer_shaders.emplace_back(Shader::make_shader(GL_VERTEX_SHADER, "src/shaders/text_render.vert"));
        text_renderer_shaders.emplace_back(Shader::make_shader(GL_FRAGMENT_SHADER, "src/shaders/text_render.frag"));

        text_renderer_program_ = Program::make_program(text_renderer_shaders);
    }

    void Game::init_uniform_locations() {
        // Render program uniforms
        static std::vector<std::string> render_program_uniforms = {"selected_block_face",     "projection_matrix",
                                                                   "model_projection_matrix", "block_texture",
                                                                   "selected_block_texture",  "block_destroy_stage"};
        for (const std::string &uniform_name: render_program_uniforms) {
            uniform_locations_[uniform_name] = glGetUniformLocation(render_program_->get_id(), uniform_name.c_str());
        }

        // Screen program uniforms
        static std::vector<std::string> screen_program_uniforms = {"window_height",
                                                                   "window_width",
                                                                   "screen_texture",
                                                                   "hotbar_texture",
                                                                   "hotbar_selection_texture",
                                                                   "crosshair_texture",
                                                                   "item_block_texture",
                                                                   "screen_projection_matrix",
                                                                   "screen_model_projection_matrix",
                                                                   "animation_rotation_matrix",
                                                                   "text_texture"};
        for (const std::string &uniform_name: screen_program_uniforms) {
            uniform_locations_[uniform_name] = glGetUniformLocation(screen_program_->get_id(), uniform_name.c_str());
        }

        static std::vector<std::string> text_renderer_program_uniforms = {"projection", "scale", "font_texture"};

        for (const std::string &uniform_name: text_renderer_program_uniforms) {
            uniform_locations_[uniform_name] =
                    glGetUniformLocation(text_renderer_program_->get_id(), uniform_name.c_str());
        }
    }

    void Game::init_textures() {
        block_texture_array_ = TextureArray::make_unique(16, 16);
        block_texture_array_->load_directory("textures/blocks/");
        block_texture_array_->load_directory("textures/items/");

        texture_manager_ = TextureManager::make_unique("textures/hud/");
    }

    void Game::init_fbo() {
        render_program_->use();

        glGenFramebuffers(1, &fbo_);
        glBindFramebuffer(GL_FRAMEBUFFER, fbo_);

        // Create render texture -> color attachment 0 (RGBA)
        glGenTextures(1, &fbo_texture_id_);
        glBindTexture(GL_TEXTURE_2D, fbo_texture_id_);
        glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA8, display_info_.window_width_, display_info_.window_height_, 0, GL_RGBA,
                     GL_UNSIGNED_BYTE, nullptr);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
        glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, fbo_texture_id_, 0);

        // Create depth renderbuffer
        glGenRenderbuffers(1, &fbo_depth_id_);
        glBindRenderbuffer(GL_RENDERBUFFER, fbo_depth_id_);
        glRenderbufferStorage(GL_RENDERBUFFER, GL_DEPTH_COMPONENT, display_info_.window_width_,
                              display_info_.window_height_);
        glFramebufferRenderbuffer(GL_FRAMEBUFFER, GL_DEPTH_ATTACHMENT, GL_RENDERBUFFER, fbo_depth_id_);

        // Create picking id texture -> color attachment 1 (RGBA)
        glGenTextures(1, &fbo_picking_id_);
        glBindTexture(GL_TEXTURE_2D, fbo_picking_id_);
        glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA32F, display_info_.window_width_, display_info_.window_height_, 0,
                     GL_RGBA, GL_FLOAT, nullptr);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
        glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT1, GL_TEXTURE_2D, fbo_picking_id_, 0);

        // When drawing triangles drawing in both color_attachments
        constexpr GLenum drawBuffers[2] = {GL_COLOR_ATTACHMENT0, GL_COLOR_ATTACHMENT1};
        glDrawBuffers(2, drawBuffers);

        if (glCheckFramebufferStatus(GL_FRAMEBUFFER) != GL_FRAMEBUFFER_COMPLETE) {
            std::cerr << "FBO setup failed!" << std::endl;
        }

        glBindFramebuffer(GL_FRAMEBUFFER, 0); // unbind
    }

    void Game::init_text_vao() {
        text_renderer_program_->use();

        glGenVertexArrays(1, &render_text_vao_);
        glBindVertexArray(render_text_vao_);

        glGenBuffers(1, &render_text_vbo_);

        // vec2 float position
        glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, sizeof(float) * 4, static_cast<void *>(nullptr));
        glEnableVertexAttribArray(0);

        // vec2 float uv
        glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, sizeof(float) * 4, (void *) (2 * sizeof(float)));
        glEnableVertexAttribArray(1);

        glBindVertexArray(0); // optional: unbind
    }

    void Game::init_render_vao() {
        render_program_->use();

        glGenVertexArrays(1, &render_vao_);
        glBindVertexArray(render_vao_);

        glGenBuffers(1, &render_vbo_);

        glBindVertexArray(render_vao_);
        glBindBuffer(GL_ARRAY_BUFFER, render_vbo_);
        glBufferData(GL_ARRAY_BUFFER, render_vertices_.size() * sizeof(Vertex), render_vertices_.data(),
                     GL_STATIC_DRAW);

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

    void Game::init_screen_vao() {
        screen_program_->use();

        glGenVertexArrays(1, &screen_vao_);
        glBindVertexArray(screen_vao_);

        glGenBuffers(1, &screen_vbo_);

        glBindVertexArray(screen_vao_);
        glBindBuffer(GL_ARRAY_BUFFER, screen_vbo_);
        glBufferData(GL_ARRAY_BUFFER, screen_vertices_.size() * sizeof(ScreenVertex), screen_vertices_.data(),
                     GL_STATIC_DRAW);

        // vec3 float position
        glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, sizeof(ScreenVertex), static_cast<void *>(nullptr));
        glEnableVertexAttribArray(0);

        // vec2 float uv
        glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, sizeof(ScreenVertex), (void *) (3 * sizeof(float)));
        glEnableVertexAttribArray(1);

        // int TextureType texture type !! WARNING AttribIPointer and not AttribPointer ... !!
        glVertexAttribIPointer(2, 1, GL_INT, sizeof(ScreenVertex), (void *) (5 * sizeof(float)));
        glEnableVertexAttribArray(2);

        // int item texture index  !! WARNING AttribIPointer and not AttribPointer ... !!
        glVertexAttribIPointer(3, 1, GL_INT, sizeof(ScreenVertex), (void *) (5 * sizeof(float) + (1 * sizeof(int))));
        glEnableVertexAttribArray(3);

        // vec3 float position
        glVertexAttribPointer(4, 3, GL_FLOAT, GL_FALSE, sizeof(ScreenVertex),
                              (void *) (5 * sizeof(float) + (2 * sizeof(int))));
        glEnableVertexAttribArray(4);


        glBindVertexArray(0); // optional: unbind
    }

    void Game::update_render_vao() const {
        render_program_->use();

        glBindVertexArray(render_vao_);
        glBindBuffer(GL_ARRAY_BUFFER, render_vbo_);
        glBufferData(GL_ARRAY_BUFFER, render_vertices_.size() * sizeof(Vertex), render_vertices_.data(),
                     GL_STATIC_DRAW);

        glBindVertexArray(0); // unbind
    }

    void Game::update_screen_vao() const {
        screen_program_->use();

        glBindVertexArray(screen_vao_);
        glBindBuffer(GL_ARRAY_BUFFER, screen_vbo_);
        glBufferData(GL_ARRAY_BUFFER, screen_vertices_.size() * sizeof(ScreenVertex), screen_vertices_.data(),
                     GL_STATIC_DRAW);

        glBindVertexArray(0); // unbind
    }

    void Game::init_render_text_buffers() {
        text_renderer_program_->use();

        glGenFramebuffers(1, &text_fbo_);
        glBindFramebuffer(GL_FRAMEBUFFER, text_fbo_);

        glGenTextures(1, &text_fbo_texture_id_);
        glBindTexture(GL_TEXTURE_2D, text_fbo_texture_id_);
        glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA8, display_info_.window_width_, display_info_.window_height_, 0, GL_RGBA,
                     GL_UNSIGNED_BYTE, nullptr);

        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);

        glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, text_fbo_texture_id_, 0);

        constexpr GLenum drawBuffer = GL_COLOR_ATTACHMENT0;
        glDrawBuffers(1, &drawBuffer);

        if (glCheckFramebufferStatus(GL_FRAMEBUFFER) != GL_FRAMEBUFFER_COMPLETE) {
            std::cerr << "FBO setup failed!" << std::endl;
        }

        glBindFramebuffer(GL_FRAMEBUFFER, 0);
    }

    void Game::init_font() {
        std::string charset = "0123456789ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz :+-/";
        // load the characters in the map
        for (char c: charset) {
            int row = c / 16;
            int col = c % 16;
            Character character = {static_cast<float>(8 * col) / 128,
                                   static_cast<float>(8 * row) / 128,
                                   5.f / 128.f,
                                   7.f / 128.f,
                                   5,
                                   7};
            font_characters_[c] = character;
        }
    }

    void Game::render_text(const std::string &text, int start_x, int start_y, float scale,
                           const math::Matrix4 &projection) const {
        text_renderer_program_->use();

        glBindFramebuffer(GL_FRAMEBUFFER, text_fbo_);

        bind_text_program_textures();

        glUniformMatrix4fv(uniform_locations_.at("projection"), 1, GL_FALSE, projection.to_array());
        glUniform1f(uniform_locations_.at("scale"), scale);

        std::vector<float> vertices;
        vertices.resize(text.size() * 24);

        float current_x = start_x;
        int vector_index = 0;
        for (char c: text) {
            if (!font_characters_.contains(c)) {
                // unknown character
                c = ' ';
            }

            Character character = font_characters_.at(c);
            float xpos = current_x;
            float ypos = start_y;
            float width = character.pixel_width * scale;
            float height = character.pixel_height * scale;
            float character_vertices[] = {xpos,
                                          ypos + height,
                                          character.x,
                                          character.y,
                                          xpos,
                                          ypos,
                                          character.x,
                                          character.y + character.height,
                                          xpos + width,
                                          ypos,
                                          character.x + character.width,
                                          character.y + character.height,

                                          xpos,
                                          ypos + height,
                                          character.x,
                                          character.y,
                                          xpos + width,
                                          ypos,
                                          character.x + character.width,
                                          character.y + character.height,
                                          xpos + width,
                                          ypos + height,
                                          character.x + character.width,
                                          character.y};

            for (int i = 0; i < 24; i++) {
                vertices[vector_index++] = character_vertices[i];
            }

            current_x += 6.0f * scale;
        }

        glDisable(GL_CULL_FACE);
        // glDisable(GL_DEPTH_TEST);
        // glEnable(GL_BLEND);
        // glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

        glBindVertexArray(render_text_vao_);
        glBindBuffer(GL_ARRAY_BUFFER, render_text_vbo_);
        glBufferData(GL_ARRAY_BUFFER, vertices.size() * sizeof(float), vertices.data(), GL_STATIC_DRAW);

        glDrawArrays(GL_TRIANGLES, 0, vertices.size() / 4);

        glBindVertexArray(0);

        glDisable(GL_BLEND);
        glEnable(GL_DEPTH_TEST);
    }

    void Game::bind_text_program_textures() const {
        text_renderer_program_->use();

        // Rebind textures to correct units
        glActiveTexture(GL_TEXTURE0);
        glBindTexture(GL_TEXTURE_2D, texture_manager_->get_texture_id("ascii"));
        glUniform1i(uniform_locations_.at("font_texture"), 0);
    }


    void Game::bind_render_program_textures() const {
        render_program_->use();

        // Rebind textures to correct units
        glActiveTexture(GL_TEXTURE0);
        glBindTexture(GL_TEXTURE_2D_ARRAY, block_texture_array_->get_texture_array_id());
        glUniform1i(uniform_locations_.at("block_texture"), 0);

        glActiveTexture(GL_TEXTURE1);
        glBindTexture(GL_TEXTURE_2D, texture_manager_->get_selected_block_texture_id());
        glUniform1i(uniform_locations_.at("selected_block_texture"), 1);
    }

    void Game::bind_screen_program_textures() const {
        screen_program_->use();

        glActiveTexture(GL_TEXTURE0);
        glBindTexture(GL_TEXTURE_2D, fbo_texture_id_);
        glUniform1i(uniform_locations_.at("screen_texture"), 0);

        glActiveTexture(GL_TEXTURE1);
        glBindTexture(GL_TEXTURE_2D, texture_manager_->get_texture_id("hotbar"));
        glUniform1i(uniform_locations_.at("hotbar_texture"), 1);

        glActiveTexture(GL_TEXTURE2);
        glBindTexture(GL_TEXTURE_2D, texture_manager_->get_texture_id("hotbar_selection"));
        glUniform1i(uniform_locations_.at("hotbar_selection_texture"), 2);

        glActiveTexture(GL_TEXTURE3);
        glBindTexture(GL_TEXTURE_2D, texture_manager_->get_texture_id("crosshair"));
        glUniform1i(uniform_locations_.at("crosshair_texture"), 3);

        glActiveTexture(GL_TEXTURE4);
        glBindTexture(GL_TEXTURE_2D_ARRAY, block_texture_array_->get_texture_array_id());
        glUniform1i(uniform_locations_.at("item_block_texture"), 4);

        glActiveTexture(GL_TEXTURE5);
        glBindTexture(GL_TEXTURE_2D, text_fbo_texture_id_);
        glUniform1i(uniform_locations_.at("text_texture"), 5);
    }

    void Game::reset_screen_ui() {
        // Reset the vector of vertices
        screen_->reset();
        screen_->update_ratio(display_info_.aspect_ratio_);

        screen_->add_screen();
        screen_->add_hotbar();
        screen_->add_hotbar_selection_slot(hotbar_->selected_hotbar_slot);
        screen_->add_hotbar_item_slots();

        // Crosshair
        float x, y;
        if (mouse_.first_mouse || !mouse_.free_crosshair) {
            x = static_cast<float>(display_info_.window_width_) / 2;
            y = static_cast<float>(display_info_.window_height_) / 2;
            mouse_.first_mouse = false;
        } else {
            x = mouse_.last_x;
            y = mouse_.last_y;
        }

        screen_->add_crosshair(display_info_.window_width_, display_info_.window_height_, x, y);

        // Update
        screen_vertices_ = screen_->get_vector();
    }

    Game::Game() {
        // Initialization of GLFW
        display_info_.window_ = init_glfw();
        // Initialization of GLEW
        init_glew();

        // Initialization of programs
        init_programs();

        // Initialization of the locations of the shader uniforms once
        init_uniform_locations();

        // Initialization of the Frame Buffer Object
        init_fbo();
        // Initialization of textures
        init_textures();

        // init of text rendering
        init_font();
        // Initialization of the Text program buffers
        init_render_text_buffers();

        // Generate cubes
        // cubes_ = Cube::make_unique(block_texture_array_.get());
        // cubes_->add_test_world();
        // render_vertices_ = cubes_->get_vector();

        // Initialize the cameras
        render_camera_ =
                Camera::make_unique({4.0f, 6.8f, 4.0f}, {0.0f, 0.0f, 1.0f}, {1.0f, 0.0f, 0.0f}, {0.0f, 1.0f, 0.0f});

        world_generator_ = SuperFlatWorldGenerator::make_unique(block_texture_array_.get());
        world_generator_->init_structures();

        world_generator_->load_chunks_around_player({render_camera_->origin[0], render_camera_->origin[2]}, 2);
        render_vertices_ = world_generator_->get_vertices();

        screen_camera_ =
                Camera::make_unique({0.0f, 0.0f, -1.0f}, {0.0f, 0.0f, 1.0f}, {1.0f, 0.0f, 0.0f}, {0.0f, 1.0f, 0.0f});
        screen_camera_->active = false;

        // Generate hotbar
        hotbar_ = Hotbar::make_unique(texture_manager_->get_texture("hotbar"));

        // Generate screen UI
        screen_ = Screen::make_unique(hotbar_.get());

        // Give the debug wool in the inventory
        update_hotbar_item_slot(0, DEBUG_WOOL, NO_ITEM, 1);
        update_hotbar_item_slot(1, DEBUG_WOOL, APPLE, 1);
        // Give an apple and a golden apple in the inventory
        update_hotbar_item_slot(6, SPAWNER, NO_ITEM, 1);
        update_hotbar_item_slot(7, NO_BLOCK, GOLDEN_APPLE, 1);
        update_hotbar_item_slot(8, NO_BLOCK, APPLE, 1);

        // Initialization of VAO for cubes
        init_render_vao();
        // Initialization of VAO for the text program
        init_text_vao();
        // Initialization of VAO for the screen UI
        init_screen_vao();

        // Update the view and projection uniform matrix
        update_view(render_camera_.get(), true);
        update_view(screen_camera_.get(), true);
        update_projection(render_camera_.get());
        update_projection(screen_camera_.get());

        // Initialize the block destroy stage
        update_block_destroy_stage(-1);
    }

    std::unique_ptr<Game> Game::make_unique() { return std::make_unique<Game>(); }

    void Game::loading_chunk_thread() {
        chunk_loader_thread_ = std::thread([this]() {
            while (!glfwWindowShouldClose(display_info_.window_)) {
                auto pos = std::pair<float, float>(render_camera_->origin[0], render_camera_->origin[2]);

                while (modifications_running) {
                    std::this_thread::sleep_for(std::chrono::milliseconds(1));
                }

                if (!loading_chunk_update_needed_) {

                    loading_chunks_running_ = true;
                    if (world_generator_->load_chunks_around_player(pos, 2)) {
                        loading_chunk_update_needed_ = true;
                    }
                    loading_chunks_running_ = false;
                }

                std::this_thread::sleep_for(std::chrono::milliseconds(1000));
            }
        });
    }

    int Game::loop() {

        // Launch the thread for the loading chunks
        loading_chunk_thread();

        while (!glfwWindowShouldClose(display_info_.window_)) {
            if (mouse_.focused == false) {
                // Only wait for keyboard events when the window is not focused
                glfwPollEvents();
                continue;
            }

            process_constant_movement_input(display_info_.window_, render_camera_.get());
            process_constant_movement_input(display_info_.window_, screen_camera_.get());
            update_cube_rotation_animation();

            // Only do it once the chunks are loaded
            if (!loading_chunks_running_ && (loading_chunk_update_needed_ || modification_needed_)) {
                modifications_running = true;
                world_generator_->do_pending_modifications();
                render_vertices_ = world_generator_->get_vertices();
                update_render_vao();
                modifications_running = false;

                modification_needed_ = false;
                loading_chunk_update_needed_ = false;
            }

            glEnable(GL_CULL_FACE);
            // Enable alpha blending
            glEnable(GL_BLEND);
            glBlendFunci(0, GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA); // GL_COLOR_ATTACHMENT0
            // disable alpha blending for picking buffer
            glDisablei(GL_BLEND, 1); // GL_COLOR_ATTACHMENT1

            glBindVertexArray(render_vao_);
            bind_render_program_textures();

            // Bind Framebuffer
            glBindFramebuffer(GL_FRAMEBUFFER, fbo_);

            // Background color
            glClearColor(135.f / 255.f, 206.f / 255.f, 236.f / 255.f, 0.99f);
            glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

            // Draw the triangles
            glDrawArrays(GL_TRIANGLES, 0, render_vertices_.size());

            // Read FBO for picking ids
            glReadBuffer(GL_COLOR_ATTACHMENT1);
            int x, y;

            // Get the data of the block focused by the cursor
            float pixel_block_face[4];
            if (mouse_.free_crosshair) {
                x = static_cast<int>(mouse_.last_x) % display_info_.window_width_;
                y = display_info_.window_height_ - static_cast<int>(mouse_.last_y) % display_info_.window_height_;
                glReadPixels(x, y, 1, 1, GL_RGBA, GL_FLOAT, &pixel_block_face);
            } else {
                x = display_info_.window_width_ / 2;
                y = display_info_.window_height_ - (display_info_.window_height_ / 2);
                glReadPixels(x, y, 1, 1, GL_RGBA, GL_FLOAT, &pixel_block_face);
            }

            // Can't interact with blocks too far away from the camera
            float depth_value = 0.0f;
            glReadPixels(x, y, 1, 1, GL_DEPTH_COMPONENT, GL_FLOAT, &depth_value);
            if (depth_value < 0.55) {
                update_selected_block_face(pixel_block_face);
            } else {
                update_selected_block_face(math::Vector4{0, 0, 0, -1}.to_array());
            }
            update_destroy_block_animation();

            // Bind default framebuffer in case of error and render to screen the previous texture
            glClearColor(0.0f, 0.0f, 0.0f, 0.0f);

            // Unbind framebuffer
            glBindFramebuffer(GL_FRAMEBUFFER, 0);

            int clear_val = 0;
            glClearBufferiv(GL_COLOR, 1, &clear_val); // attachment index 1

            // Clear screen before drawing the quad
            glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

            text_renderer_program_->use();

            glBindFramebuffer(GL_FRAMEBUFFER, text_fbo_);
            // Background color
            glClearColor(0.f / 255.f, 0.0f, 236.f / 255.f, 0.99f);
            render_text("Position: 147 / -15 / 123", 50, 200, 4, math::ortho(-1, 1, -1, 1, -10, 10));

            // Unbind framebuffer
            glBindFramebuffer(GL_FRAMEBUFFER, 0);

            // Background color
            glClearColor(135.f / 255.f, 0.0f, 0.0f, 0.99f);

            // Use another shader that renders the ui
            screen_program_->use();

            // Clear screen before drawing the quad
            glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

            // Enable alpha blending but with ppm texture it is made in the shader
            glEnable(GL_BLEND);
            glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

            glDisable(GL_CULL_FACE);

            glBindVertexArray(screen_vao_);
            bind_screen_program_textures();

            // Draw the triangles
            glDrawArrays(GL_TRIANGLES, 0, screen_vertices_.size());

            glfwSwapBuffers(display_info_.window_);
            glfwPollEvents();
        }

        return 0;
    }
} // namespace minimc
