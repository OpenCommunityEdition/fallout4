#pragma once
#include "gamebryo/corelibs/nicollision/nitrigon.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"

class _SphereTriangleData {
public:
    NiPoint3 m_kCenter;  // 0x0
    NiPoint3 m_kVelocity;  // 0xc
    NiTrigon m_kTri;  // 0x18
    float m_fRSqr;  // 0x3c
    float m_fT0;  // 0x40
    float m_fT1;  // 0x44
};
