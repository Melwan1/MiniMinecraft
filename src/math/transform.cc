#include "transform.hh"

#include "point4.hh"

namespace minimc::math
{

    Matrix4 look_at(const GLfloat& eyeX, const GLfloat& eyeY,
                    const GLfloat& eyeZ, const GLfloat& centerX,
                    const GLfloat& centerY, const GLfloat& centerZ,
                    const GLfloat& upX, const GLfloat& upY, const GLfloat& upZ)
    {
        const Point4 eye(eyeX, eyeY, eyeZ, 0.0f);
        const Point4 center(centerX, centerY, centerZ, 0.0f);
        const Vector4 up = Vector4(upX, upY, upZ, 0.0f).normalize();

        const Vector4 f = -(center - eye).normalize();
        const Vector4 s = cross_product(f, up);
        const Vector4 u = cross_product(s, f);

        return Matrix4(s, u, f, { 0, 0, 0, 1 });
    }

    Matrix4 frustum(const GLfloat& left, const GLfloat& right,
                    const GLfloat& bottom, const GLfloat& top,
                    const GLfloat& near, const GLfloat& far)
    {
        GLfloat A = (right + left) / (right - left);
        GLfloat B = (top + bottom) / (top - bottom);
        GLfloat C = (near + far) / (near - far);
        GLfloat D = 2 * near * far / (near - far);

        GLfloat I1 = 2 * near / (right - left);
        GLfloat I2 = 2 * near / (top - bottom);

        return Matrix4({ { I1, 0, A, 0 },
                         { 0, I2, B, 0 },
                         { 0, 0, C, D },
                         { 0, 0, -1, 0 } });
    }
} // namespace minimc::math
