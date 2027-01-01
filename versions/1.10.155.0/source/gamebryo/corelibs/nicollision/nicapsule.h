#pragma once
#include "gamebryo/corelibs/nicollision/nisegment.h"

class NiCapsule;
class NiStream;

class NiCapsule {
public:
    NiCapsule() : m_fRadius(0.0f) {}
    bool operator==(const NiCapsule &kCapsule) const;
    bool operator!=(const NiCapsule &kCapsule) const;
    void LoadBinary(NiStream &kStream);
    void SaveBinary(NiStream &kStream);
    NiSegment m_kSegment;
    float m_fRadius;
};
