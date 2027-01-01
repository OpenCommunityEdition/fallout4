#include "f4_common.h"
#include <math.h>

// @f4 0x141c02620
// NiSphere::operator==   nisphere.cpp:22
namespace f4m_141c02630 {
extern "C" bool NiSphere_op_equals(const float* self, const float* other)
{
    if (self[0] == other[0] &&
        self[1] == other[1] &&
        self[2] == other[2] &&
        self[3] == other[3])
    {
        return true;
    }
    return false;
}
}   // namespace f4m_141c02630

// @f4 0x141c02660
// NiSphere::operator!=   nisphere.cpp:27
namespace f4m_141c02670 {
// A four-float vector.  src: reasoned name
struct Vec4 {
    float m_fX, m_fY, m_fZ, m_fW;
};

// Tells whether the two vectors differ.  src: reasoned name
bool NiSphere_op_differs(const Vec4* a, const Vec4* b)
{
    int nEqual = a->m_fX == b->m_fX && a->m_fY == b->m_fY &&
                 a->m_fZ == b->m_fZ && a->m_fW == b->m_fW;

    return (uint8_t)nEqual == 0;
}
}   // namespace f4m_141c02670
