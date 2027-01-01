#pragma once
#include "gamebryo/corelibs/nimain/nipoint3.h"

class NiSegment;
class NiStream;

class NiSegment {
public:
    NiSegment();
    NiPoint3 GetPoint(float fS) const;
    bool operator==(const NiSegment & kSegment) const;
    bool operator!=(const NiSegment & kSegment) const;
    void LoadBinary(NiStream & kStream);
    void SaveBinary(NiStream & kStream);
    NiPoint3 m_kOrigin;  // 0x0
    NiPoint3 m_kDirection;  // 0xc
};
