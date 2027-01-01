#include "f4_common.h"
#include <intrin.h>
#include <xmmintrin.h>
#include <emmintrin.h>
#include <stdio.h>
#include <stdarg.h>
#include <windows.h>
#include <string.h>
#include <stdlib.h>
#include <locale.h>
#include <ctype.h>
#include "hkPlanarPrelude.h"

// @f4 0x141654090
// hkVector4f::setRotatedDir   hkvector4f.cpp:12
namespace f4m_1416540a0 {
struct Matrix_1416540a0
{
    __m128 row0;                  
    __m128 row1;                  
    __m128 row2;                  
};

void hkVector4f_setRotatedDir(__m128* output, const Matrix_1416540a0* matrix, const __m128* vector)
{
    __m128 v = *vector;
    __m128 y = _mm_shuffle_ps(v, v, 0x55);
    __m128 x = _mm_shuffle_ps(v, v, 0);
    __m128 z = _mm_shuffle_ps(v, v, 0xaa);
    y = _mm_mul_ps(y, matrix->row1);
    x = _mm_mul_ps(x, matrix->row0);
    z = _mm_mul_ps(z, matrix->row2);
    y = _mm_add_ps(y, x);
    y = _mm_add_ps(y, z);
    *output = y;
}
}   // namespace f4m_1416540a0

// @f4 0x141654130
// hkVector4f::setTransformedPos   hkvector4f.cpp:22
namespace f4m_141654140 {
class hkTransformf;

class hkVector4f
{
public:
    // src: PC_PDB_2019 0x141654140
    void setTransformedPos(const hkTransformf& a, const hkVector4f& b);

    __m128 m_quad;
};

class hkRotationf
{
public:
    __m128 m_rows[3];
};

class hkTransformf
{
public:
    hkRotationf m_rotation;   // 0x00, 0x10, 0x20
    hkVector4f m_translation; // 0x30
};

void hkVector4f::setTransformedPos(const hkTransformf& a, const hkVector4f& b)
{
    const __m128 v = b.m_quad;
    const __m128 y = _mm_shuffle_ps(v, v, 0x55);
    const __m128 x = _mm_shuffle_ps(v, v, 0x00);
    const __m128 z = _mm_shuffle_ps(v, v, 0xAA);

    m_quad = _mm_add_ps(
        _mm_add_ps(
            _mm_add_ps(_mm_mul_ps(y, a.m_rotation.m_rows[1]), _mm_mul_ps(x, a.m_rotation.m_rows[0])),
            _mm_mul_ps(z, a.m_rotation.m_rows[2])),
        a.m_translation.m_quad);
}
}   // namespace f4m_141654140

// @f4 0x1416542d0
// hkVector4f::setTransformedPos   hkvector4f.cpp:32
namespace f4m_1416542e0 {
#define g_vectorfConstants g_vectorfConstants_f

// src: PC_PDB_2019 0x1416542e0
void setTransformedPosWithScale(hkVector4f& output, const hkQsTransformf& transform, hkVector4fParameter point)
{
    hkVector4f scaled;
    scaled.load<4, HK_IO_SIMD_ALIGNED>(&point(0));
    scaled.mul(transform.getScale());
    hkVector4f rotated;
    rotated._setRotatedDir(transform.getRotation(), scaled);
    output.setAdd(transform.getTranslation(), rotated);
}
}   // namespace f4m_1416542e0

// @f4 0x141654510
// hkVector4f::_setTransformedInversePos   hkvector4f.inl:710
namespace f4m_141654520 {
#define g_vectorfConstants g_vectorfConstants_f
#define g_vectordConstants g_vectordConstants_f
#define hkSse_floatTwo hkMath_hkSse_floatTwo
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf
void (hkVector4f::*force_emit)(const hkQTransformf&, hkVector4fParameter) = &hkVector4f::_setTransformedInversePos;
}   // namespace f4m_141654520

// @f4 0x141654590
// hkVector4f::_setTransformedInversePos   hkvector4f.inl:693
namespace f4m_1416545a0 {
#define g_vectorfConstants g_vectorfConstants_f
#define g_vectordConstants g_vectordConstants_f
#define hkSse_floatTwo hkMath_hkSse_floatTwo
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf
void (hkVector4f::*force_emit)(const hkQsTransformf&, hkVector4fParameter) = &hkVector4f::_setTransformedInversePos;
}   // namespace f4m_1416545a0

// @f4 0x141654630
// hkVector4f::_setTransformedPos   hkvector4f.inl:703
namespace f4m_141654640 {
// src: PC_PDB_2019 0x141654640

extern const __m128 DAT_143828570;

class hkSimdFloat32
{
public:
    __m128 m_quad;
    __forceinline hkSimdFloat32() {}
    __forceinline hkSimdFloat32(__m128 q) : m_quad(q) {}
    __forceinline hkSimdFloat32 operator*(const hkSimdFloat32& o) const {
        return _mm_mul_ps(m_quad, o.m_quad);
    }
    __forceinline hkSimdFloat32 operator-(const hkSimdFloat32& o) const {
        return _mm_sub_ps(m_quad, o.m_quad);
    }
};

class hkQuaternionf;
class hkQTransformf;

class hkVector4f
{
public:
    __m128 m_quad;

    __forceinline hkVector4f() {}
    __forceinline hkVector4f(__m128 q) : m_quad(q) {}

    __forceinline void setMul(const hkVector4f& a, const hkSimdFloat32& r) {
        m_quad = _mm_mul_ps(a.m_quad, r.m_quad);
    }
    __forceinline void addMul(const hkVector4f& a, const hkSimdFloat32& r) {
        m_quad = _mm_add_ps(m_quad, _mm_mul_ps(r.m_quad, a.m_quad));
    }
    __forceinline hkSimdFloat32 dot3(const hkVector4f& b) const
    {
        __m128 p = _mm_mul_ps(m_quad, b.m_quad);
        __m128 y = _mm_shuffle_ps(p, p, 0x55);
        __m128 x = _mm_shuffle_ps(p, p, 0x00);
        __m128 z = _mm_shuffle_ps(p, p, 0xaa);
        __m128 xy = _mm_add_ps(y, x);
        return _mm_add_ps(xy, z);
    }
    __forceinline void setCross(const hkVector4f& a, const hkVector4f& b)
    {
        __m128 a_shuf = _mm_shuffle_ps(a.m_quad, a.m_quad, 0xc9);
        __m128 b_shuf = _mm_shuffle_ps(b.m_quad, b.m_quad, 0xc9);
        __m128 p1 = _mm_mul_ps(b_shuf, a.m_quad);
        __m128 p2 = _mm_mul_ps(a_shuf, b.m_quad);
        __m128 diff = _mm_sub_ps(p1, p2);
        m_quad = _mm_shuffle_ps(diff, diff, 0xc9);
    }
    __forceinline void setAdd(const hkVector4f& a, const hkVector4f& b) {
        m_quad = _mm_add_ps(a.m_quad, b.m_quad);
    }
    __forceinline void _setRotatedDir(const hkQuaternionf& quat, const hkVector4f& direction);
    void _setTransformedPos(const hkQTransformf& a, const hkVector4f& b);
};

class hkQuaternionf
{
public:
    hkVector4f m_vec;

    __forceinline const hkVector4f& getImag() const { return m_vec; }
    __forceinline hkSimdFloat32 getRealPart() const {
        return _mm_shuffle_ps(m_vec.m_quad, m_vec.m_quad, 0xff);
    }
};

__forceinline void hkVector4f::_setRotatedDir(const hkQuaternionf& quat, const hkVector4f& direction)
{
    const hkVector4f& u = quat.getImag();
    const hkSimdFloat32 s = quat.getRealPart();

    hkVector4f cross;
    __m128 b_shuf = _mm_shuffle_ps(direction.m_quad, direction.m_quad, 0xc9);
    __m128 a_shuf = _mm_shuffle_ps(u.m_quad, u.m_quad, 0xc9);
    __m128 p1 = _mm_mul_ps(b_shuf, u.m_quad);
    __m128 p2 = _mm_mul_ps(a_shuf, direction.m_quad);
    cross.m_quad = _mm_shuffle_ps(_mm_sub_ps(p1, p2), _mm_sub_ps(p1, p2), 0xc9);

    hkVector4f result;
    result.setMul(direction, s * s - DAT_143828570);
    result.addMul(u, u.dot3(direction));
    result.addMul(cross, s);

    setAdd(result, result);
}

class hkQTransformf
{
public:
    hkQuaternionf m_rotation;    // 0x00 (16 bytes)
    hkVector4f m_translation;    // 0x10 (16 bytes)
};

void hkVector4f::_setTransformedPos(const hkQTransformf& a, const hkVector4f& b)
{
    hkVector4f v;
    hkVector4f dir(*(__m128*)&b.m_quad);
    v._setRotatedDir(a.m_rotation, dir);
    v.m_quad = _mm_add_ps(v.m_quad, a.m_translation.m_quad);
    m_quad = v.m_quad;
}
}   // namespace f4m_141654640

// @f4 0x1416546b0
// hkVector4f::_setTransformedPos   hkvector4f.inl:685
namespace f4m_1416546c0 {
extern "C" const __m128 DAT_143828570;

struct Vec4f_1416546c0
{
    __m128 m_quad;

    __forceinline void mul(const Vec4f_1416546c0& a)
    {
        m_quad = _mm_mul_ps(m_quad, a.m_quad);
    }

    __forceinline void setMul(const Vec4f_1416546c0& a, __m128 r)
    {
        m_quad = _mm_mul_ps(a.m_quad, r);
    }

    __forceinline void addMul(const Vec4f_1416546c0& a, __m128 r)
    {
        m_quad = _mm_add_ps(m_quad, _mm_mul_ps(a.m_quad, r));
    }

    __forceinline void setAdd(const Vec4f_1416546c0& a, const Vec4f_1416546c0& b)
    {
        m_quad = _mm_add_ps(a.m_quad, b.m_quad);
    }

    __forceinline __m128 dot3(const Vec4f_1416546c0& a) const
    {
        const __m128 x2 = _mm_mul_ps(m_quad, a.m_quad);
        const __m128 xySum = _mm_add_ps(_mm_shuffle_ps(x2, x2, 0x55), _mm_shuffle_ps(x2, x2, 0x00));
        const __m128 z = _mm_shuffle_ps(x2, x2, 0xaa);
        return _mm_add_ps(z, xySum);
    }

    __forceinline void setCross(const Vec4f_1416546c0& v0, const Vec4f_1416546c0& v1)
    {
        const __m128 cross0 = _mm_mul_ps(v0.m_quad, _mm_shuffle_ps(v1.m_quad, v1.m_quad, 0xc9));
        const __m128 cross1 = _mm_mul_ps(v1.m_quad, _mm_shuffle_ps(v0.m_quad, v0.m_quad, 0xc9));
        const __m128 diff = _mm_sub_ps(cross0, cross1);
        m_quad = _mm_shuffle_ps(diff, diff, 0xc9);
    }

    __forceinline void _setRotatedDir(const Vec4f_1416546c0& quat, const Vec4f_1416546c0& direction)
    {
        __m128 qreal = _mm_shuffle_ps(quat.m_quad, quat.m_quad, 0xff);
        __m128 q2minus1 = _mm_sub_ps(_mm_mul_ps(qreal, qreal), DAT_143828570);

        Vec4f_1416546c0 ret;
        ret.setMul(direction, q2minus1);

        __m128 imagDotDir = quat.dot3(direction);
        ret.addMul(quat, imagDotDir);

        Vec4f_1416546c0 imagCrossDir;
        imagCrossDir.setCross(quat, direction);
        ret.addMul(imagCrossDir, qreal);

        setAdd(ret, ret);
    }

    void _setTransformedPos(const struct QsTransformf_1416546c0& a, const Vec4f_1416546c0& b);
};

struct QsTransformf_1416546c0
{
    Vec4f_1416546c0 m_translation;
    Vec4f_1416546c0 m_rotation;
    Vec4f_1416546c0 m_scale;
};

// src: PC_PDB_2019 0x1416546c0
void Vec4f_1416546c0::_setTransformedPos(const QsTransformf_1416546c0& a, const Vec4f_1416546c0& b)
{
    Vec4f_1416546c0 temp = b;
    temp.mul(a.m_scale);
    temp._setRotatedDir(a.m_rotation, temp);
    setAdd(temp, a.m_translation);
}
}   // namespace f4m_1416546c0
