#pragma once

#include <GL/glew.h>
#include <fstream>

#include "vector4.hh"

namespace minimc::math
{
    class Matrix4
    {
    private:
        Vector4 v1_;
        Vector4 v2_;
        Vector4 v3_;
        Vector4 v4_;

    public:
        Matrix4();
        Matrix4(const Vector4& v1, const Vector4& v2, const Vector4& v3,
                const Vector4& v4);
        ~Matrix4() = default;

        Matrix4 transpose() const;
        void operator*=(const Matrix4& rhs);

        const GLfloat * ptr() const;

        static Matrix4 identity();
        friend std::ostream& operator<<(std::ostream& os, const Matrix4& rhs);
    };
} // namespace minimc::math