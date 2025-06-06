#pragma once

#include <GL/glew.h>
#include <ostream>

#include "forward.hh"

namespace minimc::math
{
    struct Vector4
    {
        GLfloat x = 0;
        GLfloat y = 0;
        GLfloat z = 0;
        GLfloat t = 0;

        Vector4(GLfloat x, GLfloat y, GLfloat z, GLfloat t);
        Vector4(const Point4& point1, const Point4& point2);
        Vector4 operator-() const;

        Vector4 operator*(const GLfloat& l) const;
        Vector4 operator/(const GLfloat& l) const;

        Vector4 operator+(const Vector4& v) const;
        Vector4 operator-(const Vector4& v) const;

        float operator*(const Vector4& v) const;

        float euclidian_norm() const;
        Vector4 normalize() const;

        friend std::ostream& operator<<(std::ostream& out, const Vector4& vect);
    };

    Vector4 operator*(const GLfloat& l, const Vector4& v);
    float angle(const Vector4& v1, const Vector4& v2);
    Vector4 cross_product(const Vector4& lhs, const Vector4& rhs);
} // namespace minimc::math
