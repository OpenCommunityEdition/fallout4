#include "f4_common.h"
#include <stdint.h>

// @f4 0x141bfe350
// NiCapsule::operator!=   nicapsule.cpp:28
namespace f4m_141bfe360 {
class NiSegment {
    float origin[3], direction[3];
public:
    bool operator==(const NiSegment&) const;
};
class NiCapsule {
    NiSegment m_kSegment;
    float m_fRadius;
public:
    bool operator==(const NiCapsule& other) const {
        return m_kSegment == other.m_kSegment && m_fRadius == other.m_fRadius;
    }
    bool operator!=(const NiCapsule&) const;
};
// src: PC_PDB_2019 0x141bfe360
bool NiCapsule::operator!=(const NiCapsule& other) const {
    return !(*this == other);
}
}   // namespace f4m_141bfe360
