#pragma once

#include <GL/glew.h>
#include <ostream>

#include "forward.hh"

namespace minimc::math
{
    struct Point4
    {
        GLfloat x;
        GLfloat y;
        GLfloat z;
        GLfloat t;

        Point4(GLfloat x, GLfloat y, GLfloat z, GLfloat t);

        Point4 operator-() const;

        Point4 operator+(const Vector4& v) const;
        Point4 operator-(const Vector4& v) const;

        Vector4 operator-(const Point4& v) const;

        friend std::ostream& operator<<(std::ostream& out, const Point4& point);
    };
} // namespace minimc::math
