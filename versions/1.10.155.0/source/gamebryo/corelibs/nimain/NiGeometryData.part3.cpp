#include "f4_common.h"
#include <float.h>
#include <xmmintrin.h>

// @f4 0x141bb03a0
// NiBound::operator!=   nibound.inl:66
namespace f4m_141bb03b0 {
// A four-float vector.  src: reasoned name
struct Vec4 {
    float m_fX, m_fY, m_fZ, m_fW;
};

// Tells whether the two vectors differ.  src: reasoned name
bool NiBound_op_differs(const Vec4* a, const Vec4* b)
{
    int nEqual = a->m_fX == b->m_fX && a->m_fY == b->m_fY &&
                 a->m_fZ == b->m_fZ && a->m_fW == b->m_fW;

    return (uint8_t)nEqual == 0;
}
}   // namespace f4m_141bb03b0

// @f4 0x141bb03e0
// NiColorA::operator!=   nicolor.h:209
namespace f4m_141bb03f0 {
struct Vector4 { float x; float y; float z; float w; };
static __forceinline bool Equal4(const Vector4& a, const Vector4& b)
{
    return a.x == b.x && a.y == b.y && a.z == b.z && a.w == b.w;
}
bool NiColorA_op_differs(const Vector4* a, const Vector4* b)
{
    return !Equal4(*a, *b);
}
}   // namespace f4m_141bb03f0
