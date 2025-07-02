#pragma once

#include <GL/glew.h>
#include <GLFW/glfw3.h>

namespace minimc {

    struct DisplayInfo {
        GLFWwindow *window_;

        GLFWmonitor *primary_monitor_;
        const GLFWvidmode *video_mode_;

        GLint window_width_ = 1920;
        GLint window_height_ = 1080;
        float aspect_ratio_;
    };

} // namespace minimc
