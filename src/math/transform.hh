#pragma once

#include <GL/glew.h>

#include "matrix.hh"

namespace minimc::math {
    Matrix4 translation(const Vector3 &direction);
    Matrix4 x_rotation(double rad_angle);
    Matrix4 y_rotation(double rad_angle);
    Matrix4 z_rotation(double rad_angle);

    Matrix4 look_at(const Vector3 &looking_direction, const Vector3 &up);

    Matrix4 look_at(const Vector3 &eye, const Vector3 &center, const Vector3 &up);

    Matrix4 look_at(const GLfloat &eyeX, const GLfloat &eyeY, const GLfloat &eyeZ, const GLfloat &centerX,
                    const GLfloat &centerY, const GLfloat &centerZ, const GLfloat &upX, const GLfloat &upY,
                    const GLfloat &upZ);

    Matrix4 frustum(const GLfloat &left, const GLfloat &right, const GLfloat &bottom, const GLfloat &top,
                    const GLfloat &near, const GLfloat &far);

    Matrix4 ortho(const GLfloat &left, const GLfloat &right, const GLfloat &bottom, const GLfloat &top,
                  const GLfloat &near, const GLfloat &far);

    double to_rad(double degree_angle);
} // namespace minimc::math
