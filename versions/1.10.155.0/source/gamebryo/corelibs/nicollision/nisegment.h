#pragma once
#include "gamebryo/corelibs/nimain/nipoint3.h"

class NiSegment;
class NiStream;

class NiSegment {
public:
    NiSegment() {
        m_kOrigin.x = NiPoint3::ZERO.x;
        m_kOrigin.y = NiPoint3::ZERO.y;
        m_kOrigin.z = NiPoint3::ZERO.z;
        m_kDirection.x = NiPoint3::ZERO.x;
        m_kDirection.y = NiPoint3::ZERO.y;
        m_kDirection.z = NiPoint3::ZERO.z;
    }
    NiPoint3 GetPoint(float fS) const;
    bool operator==(const NiSegment &kSegment) const;
    bool operator!=(const NiSegment &kSegment) const;
    void LoadBinary(NiStream &kStream);
    void SaveBinary(NiStream &kStream);
    NiPoint3 m_kOrigin;
    NiPoint3 m_kDirection;
};
