#pragma once
#include "gamebryo/corelibs/nicollision/nisegment.h"
#include "gamebryo/corelibs/nicollision/nitrigon.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"

class _CapsuleTriangleData {
public:
    NiSegment m_kSegment;
    NiPoint3 m_kVelocity;
    NiTrigon m_kTri;
    float m_fRSqr;
    float m_fS0;
    float m_fT0;
    float m_fT1;
};
