#pragma once

#include <iostream>

#define TEST_OPENGL_ERROR()                                                                                  \
    do                                                                                                       \
    {                                                                                                        \
        GLenum err = glGetError();                                                                           \
        if (err != GL_NO_ERROR)                                                                              \
            std::cerr << "OpenGL ERROR! file:" << __FILE__ << " line:" << __LINE__ << std::endl;             \
    } while (0)
