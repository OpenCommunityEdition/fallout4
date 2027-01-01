#pragma once
#include "gamebryo/corelibs/nimain/nipoint3.h"

class NiStream;
class NiTrigon;

class NiTrigon {
public:
    NiTrigon();
    NiPoint3 GetPoint(float fS0, float fS1) const;
    NiPoint3 GetNormal() const;
    bool operator==(const NiTrigon & kTri) const;
    bool operator!=(const NiTrigon & kTri) const;
    void LoadBinary(NiStream & kStream);
    void SaveBinary(NiStream & kStream);
    NiPoint3 m_kOrigin;  // 0x0
    NiPoint3 m_kEdge0;  // 0xc
    NiPoint3 m_kEdge1;  // 0x18
};
