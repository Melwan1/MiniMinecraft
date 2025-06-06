#include "point4.hh"
#include "vector4.hh"

#include <GL/glew.h>


namespace minimc::math
{
    Point4::Point4(const GLfloat x, const GLfloat y, const GLfloat z,
                   const GLfloat t)
        : x(x)
        , y(y)
        , z(z)
        , t(t)
    {}

    Point4 Point4::operator-() const
    {
        return { -x, -y, -z, -t };
    }

    Point4 Point4::operator+(const Vector4& v) const
    {
        return { x + v.x, y + v.y, z + v.z, t + v.t };
    }

    Point4 Point4::operator-(const Vector4& v) const
    {
        return { x - v.x, y - v.y, z - v.z, t - v.t };
    }

    Vector4 Point4::operator-(const Point4& v) const
    {
        return Vector4(v, *this);
    }

    std::ostream& operator<<(std::ostream& out, const Point4& point)
    {
        return out << "(" << point.x << ", " << point.y << ", " << point.z
                   << ", " << point.t << ")";
    }
} // namespace minimc::math