#include "f4_common.h"


// @f4 0x141c076e0
// NiSegment::operator!=   nisegment.cpp:33
namespace f4m_141c076f0 {
class NiPoint3 {
public:
    float x, y, z;

    bool operator==(const NiPoint3& rhs) const
    {
        return x == rhs.x && y == rhs.y && z == rhs.z;
    }
};

class NiSegment {
public:
    NiPoint3 origin;
    NiPoint3 direction;

    bool operator==(const NiSegment& rhs) const
    {
        return origin == rhs.origin && direction == rhs.direction;
    }
    bool operator!=(const NiSegment& rhs) const;
};

// src: PC_PDB_2019 0x141c076f0
bool NiSegment::operator!=(const NiSegment& rhs) const
{
    return !(*this == rhs);
}
}   // namespace f4m_141c076f0
