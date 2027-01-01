#include "f4_common.h"
#include <math.h>

// @f4 0x141c4b3e0
// NiBezFloatKey::Equal   nibezfloatkey.cpp:46
namespace f4m_141c4b3f0 {
struct Pair_141c4b3f0
{
    char pad00[0x8];
    float a;        // 0x08
    float b;        // 0x0c

    bool NiFloatKey_Equal(const Pair_141c4b3f0* other) const throw();
    bool NiBezFloatKey_Equal(const Pair_141c4b3f0* other) const;
};

bool Pair_141c4b3f0::NiBezFloatKey_Equal(const Pair_141c4b3f0* other) const
{
    if (!NiFloatKey_Equal(other))
        return false;
    return a == other->a && b == other->b;
}
}   // namespace f4m_141c4b3f0
