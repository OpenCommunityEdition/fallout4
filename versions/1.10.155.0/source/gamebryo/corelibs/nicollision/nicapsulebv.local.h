#pragma once
#include "gamebryo/corelibs/nicollision/nisegment.h"
#include "gamebryo/corelibs/nicollision/nitrigon.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"

class _CapsuleTriangleData {
public:
    NiSegment m_kSegment;  // 0x0
    NiPoint3 m_kVelocity;  // 0x18
    NiTrigon m_kTri;  // 0x24
    float m_fRSqr;  // 0x48
    float m_fS0;  // 0x4c
    float m_fT0;  // 0x50
    float m_fT1;  // 0x54
};
