#include "matrix4.hh"

namespace minimc::math
{
    Matrix4::Matrix4()
        : v1_(Vector4(0, 0, 0, 0))
        , v2_(Vector4(0, 0, 0, 0))
        , v3_(Vector4(0, 0, 0, 0))
        , v4_(Vector4(0, 0, 0, 0))
    {}

    Matrix4::Matrix4(const Vector4& v1, const Vector4& v2, const Vector4& v3,
                     const Vector4& v4)
        : v1_(v1)
        , v2_(v2)
        , v3_(v3)
        , v4_(v4)
    {}

    Matrix4 Matrix4::transpose() const
    {
        const Vector4 v1t = { v1_.x, v2_.x, v3_.x, v4_.x };
        const Vector4 v2t = { v1_.y, v2_.y, v3_.y, v4_.y };
        const Vector4 v3t = { v1_.z, v2_.z, v3_.z, v4_.z };
        const Vector4 v4t = { v1_.t, v2_.t, v3_.t, v4_.t };

        return { v1t, v2t, v3t, v4t };
    }

    void Matrix4::operator*=(const Matrix4& rhs)
    {
        const Matrix4 rhst = rhs.transpose();

        const Vector4 new_v1 = { v1_ * rhst.v1_, v1_ * rhst.v2_, v1_ * rhst.v3_,
                                 v1_ * rhst.v4_ };
        const Vector4 new_v2 = { v2_ * rhst.v1_, v2_ * rhst.v2_, v2_ * rhst.v3_,
                                 v2_ * rhst.v4_ };
        const Vector4 new_v3 = { v3_ * rhst.v1_, v3_ * rhst.v2_, v3_ * rhst.v3_,
                                 v3_ * rhst.v4_ };
        const Vector4 new_v4 = { v4_ * rhst.v1_, v4_ * rhst.v2_, v4_ * rhst.v3_,
                                 v4_ * rhst.v4_ };

        v1_ = new_v1;
        v2_ = new_v2;
        v3_ = new_v3;
        v4_ = new_v4;
    }

    Matrix4 Matrix4::identity()
    {
        return {
            { 1, 0, 0, 0 }, { 0, 1, 0, 0 }, { 0, 0, 1, 0 }, { 0, 0, 0, 1 }
        };
    }

    const GLfloat * Matrix4::ptr() const {
        const auto float_ptr = new GLfloat[16];

        // Ugly as shit lol but I don't care
        float_ptr[0] = v1_.x;
        float_ptr[1] = v1_.y;
        float_ptr[2] = v1_.z;
        float_ptr[3] = v1_.t;
        float_ptr[4] = v2_.x;
        float_ptr[5] = v2_.y;
        float_ptr[6] = v2_.z;
        float_ptr[7] = v2_.t;
        float_ptr[8] = v3_.x;
        float_ptr[9] = v3_.y;
        float_ptr[10] = v3_.z;
        float_ptr[11] = v3_.t;
        float_ptr[12] = v4_.x;
        float_ptr[13] = v4_.y;
        float_ptr[14] = v4_.z;
        float_ptr[15] = v4_.t;

        return float_ptr;
    }

    std::ostream& operator<<(std::ostream& os, const Matrix4& rhs)
    {
        os << "[" << rhs.v1_ << ",\n";
        os << " " << rhs.v2_ << ",\n";
        os << " " << rhs.v3_ << ",\n";
        os << " " << rhs.v4_ << "]\n";

        return os;
    }
} // namespace minimc::math
