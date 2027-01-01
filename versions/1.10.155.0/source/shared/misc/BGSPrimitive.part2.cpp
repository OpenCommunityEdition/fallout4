#include "f4_common.h"
#include "NiPoint3.h"
#include <math.h>

// @f4 0x1401bc2a0
// BGSPrimitive::Compare   bgsprimitive.cpp:71
namespace f4m_1401bc2b0 {
// addr: 0x1401bc2b0
// src: reasoned name

struct Vec_1401bc2b0 {
    float x, y, z;
};

struct Source_1401bc2b0 {
    uint64_t pad;
    uint32_t field8;
    Vec_1401bc2b0 vec;
};

bool BGSPrimitive_Compare(Source_1401bc2b0* a, Source_1401bc2b0* b)
{
    Vec_1401bc2b0 v = a->vec;
    if (b->vec.x != v.x || b->vec.y != v.y || b->vec.z != v.z) return true;
    uint32_t d0 = a->field8, d1 = b->field8;
    if (d0 != d1) return true;
    return false;
}
}   // namespace f4m_1401bc2b0

// @f4 0x1401bc360
// BGSPrimitivePlane::SetRadii   bgsprimitive.cpp:295
namespace f4m_1401bc370 {
// Stand-in for the source record; the function reads two floats, at +0 and +8.
struct SourcePair
{
    float first;
    float unused04;
    float second;
};

// Stand-in for the destination record; the three written fields are at +0xc, +0x10 and +0x14.
struct DestinationPair
{
    unsigned char unused00[0xc];
    float firstAbs;
    unsigned int cleared;
    float secondAbs;
};

// Copies the absolute values of two source floats into the destination and clears the
// dword slot between them.  // src: layout from the two loads and three stores
void BGSPrimitivePlane_SetRadii(DestinationPair* destination, const SourcePair* source)
{
    float a = source->first;
    float b = source->second;
    float aa = fabsf(a);
    float bb = fabsf(b);
    destination->cleared = 0;
    destination->firstAbs = aa;
    destination->secondAbs = bb;
}
}   // namespace f4m_1401bc370
