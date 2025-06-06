#include "vector4.hh"

#include <cmath>

#include "point4.hh"

namespace minimc::math
{
    Vector4::Vector4(const GLfloat x, const GLfloat y, const GLfloat z,
                     const GLfloat t)
        : x(x)
        , y(y)
        , z(z)
        , t(t)
    {}

    Vector4::Vector4(const Point4& point1, const Point4& point2)
        : x(point2.x - point1.x)
        , y(point2.y - point1.y)
        , z(point2.z - point1.z)
        , t(point2.t - point1.t)
    {}

    Vector4 Vector4::operator-() const
    {
        return { -x, -y, -z, -t };
    }

    Vector4 Vector4::operator*(const GLfloat& l) const
    {
        return { x * l, y * l, z * l, t * l };
    }

    Vector4 Vector4::operator/(const GLfloat& l) const
    {
        return { x / l, y / l, z / l, t / l };
    }

    Vector4 Vector4::operator+(const Vector4& v) const
    {
        return { x + v.x, y + v.y, z + v.z, t + v.t };
    }

    Vector4 Vector4::operator-(const Vector4& v) const
    {
        return { x - v.x, y - v.y, z - v.z, t - v.t };
    }

    GLfloat Vector4::operator*(const Vector4& v) const
    {
        return x * v.x + y * v.y + z * v.z + t * v.t;
    }

    GLfloat Vector4::euclidian_norm() const
    {
        return std::sqrt(x * x + y * y + z * z);
    }

    Vector4 Vector4::normalize() const
    {
        return *this / euclidian_norm();
    }

    Vector4 operator*(const GLfloat& l, const Vector4& v)
    {
        return v * l;
    }

    GLfloat angle(const Vector4& v1, const Vector4& v2)
    {
        return std::acos((v1 * v2)
                         / (v1.euclidian_norm() * v2.euclidian_norm()));
    }

    std::ostream& operator<<(std::ostream& out, const Vector4& vect)
    {
        return out << "[" << vect.x << ", " << vect.y << ", " << vect.z << ", "
                   << vect.t << "]";
    }

    Vector4 cross_product(const Vector4& lhs, const Vector4& rhs)
    {
        return { lhs.y * rhs.z - lhs.z * rhs.y, lhs.z * rhs.x - lhs.x * rhs.z,
                 lhs.x * rhs.y - lhs.y * rhs.x, 0 };
    };
} // namespace minimc::math