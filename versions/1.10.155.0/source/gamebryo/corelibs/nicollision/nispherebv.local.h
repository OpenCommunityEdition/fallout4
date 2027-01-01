#pragma once
#include "gamebryo/corelibs/nicollision/nitrigon.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"

class _SphereTriangleData {
public:
    NiPoint3 m_kCenter;
    NiPoint3 m_kVelocity;
    NiTrigon m_kTri;
    float m_fRSqr;
    float m_fT0;
    float m_fT1;
};
