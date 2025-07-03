#include "transform.hh"

#include <complex>
#include <numbers>

#include "matrix.hh"
#include "vector.hh"

namespace minimc::math {
    Matrix4 translation(const Vector3 &direction) {
        return Matrix4({{1, 0, 0, 0}, {0, 1, 0, 0}, {0, 0, 1, 0}, {direction[0], direction[1], direction[2], 1}});
    }

    Matrix4 x_rotation(const double rad_angle) {
        return Matrix4({{1, 0, 0, 0},
                        {0, static_cast<float>(cos(rad_angle)), static_cast<float>(sin(rad_angle)), 0},
                        {0, static_cast<float>(-sin(rad_angle)), static_cast<float>(cos(rad_angle)), 0},
                        {0, 0, 0, 1}});
    }

    Matrix4 y_rotation(const double rad_angle) {
        return Matrix4({{static_cast<float>(cos(rad_angle)), 0, static_cast<float>(-sin(rad_angle)), 0},
                        {0, 1, 0, 0},
                        {static_cast<float>(sin(rad_angle)), 0, static_cast<float>(cos(rad_angle)), 0},
                        {0, 0, 0, 1}});
    }

    Matrix4 z_rotation(const double rad_angle) {
        return Matrix4({{static_cast<float>(cos(rad_angle)), static_cast<float>(-sin(rad_angle)), 0, 0},
                        {static_cast<float>(sin(rad_angle)), static_cast<float>(cos(rad_angle)), 0, 0},
                        {0, 0, 1, 0},
                        {0, 0, 0, 1}});
    }


    Matrix4 look_at(const Vector3 &looking_direction, const Vector3 &up) {
        const Vector3 f = -(looking_direction).normalize();
        const Vector3 s = f.cross_product(up).normalize(); // Should normalize this
        const Vector3 u = s.cross_product(f);

        return {{s[0], u[0], f[0], 0.0f}, {s[1], u[1], f[1], 0.0f}, {s[2], u[2], f[2], 0.0f}, {0.0f, 0.0f, 0.0f, 1.0f}};
    }

    Matrix4 look_at(const Vector3 &eye, const Vector3 &center, const Vector3 &up) {
        return look_at((center - eye), up);
    }

    Matrix4 look_at(const GLfloat &eyeX, const GLfloat &eyeY, const GLfloat &eyeZ, const GLfloat &centerX,
                    const GLfloat &centerY, const GLfloat &centerZ, const GLfloat &upX, const GLfloat &upY,
                    const GLfloat &upZ) {
        const Vector3 eye({eyeX, eyeY, eyeZ});
        const Vector3 center({centerX, centerY, centerZ});
        const Vector3 up = Vector3({upX, upY, upZ});

        return look_at(eye, center, up);
    }

    Matrix4 frustum(const GLfloat &left, const GLfloat &right, const GLfloat &bottom, const GLfloat &top,
                    const GLfloat &near, const GLfloat &far) {
        GLfloat A = (right + left) / (right - left);
        GLfloat B = (top + bottom) / (top - bottom);
        GLfloat C = (near + far) / (near - far);
        GLfloat D = (2 * near * far) / (near - far);

        GLfloat I1 = (2 * near) / (right - left);
        GLfloat I2 = (2 * near) / (top - bottom);

        return Matrix4({{I1, 0, A, 0}, {0, I2, B, 0}, {0, 0, C, D}, {0, 0, -1, 0}});
    }

    Matrix4 ortho(const GLfloat &left, const GLfloat &right, const GLfloat &bottom, const GLfloat &top,
                  const GLfloat &near, const GLfloat &far) {
        GLfloat tx = -(right + left) / (right - left);
        GLfloat ty = -(top + bottom) / (top - bottom);
        GLfloat tz = -(far + near) / (far - near);

        GLfloat I1 = 2 / (right - left);
        GLfloat I2 = 2 / (top - bottom);
        GLfloat I3 = -2 / (far - near);

        return Matrix4({{I1, 0, 0, tx}, {0, I2, 0, ty}, {0, 0, I3, tz}, {0, 0, 0, 1}});
    }

    double to_rad(const double degree_angle) { return degree_angle * std::numbers::pi / 180.0f; }
} // namespace minimc::math
