#include "f4_common.h"
#include <float.h>
#include <xmmintrin.h>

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
