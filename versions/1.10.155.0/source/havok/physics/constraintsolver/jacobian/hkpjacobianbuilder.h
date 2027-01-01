#pragma once
#include "havok/common/base/math/vector/hkvector4f.h"

class hkpVelocityAccumulator;

namespace hkJacobianBuilder {

struct build2LinearAndRhsInfo {
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    const hkpVelocityAccumulator * m_opaA;  // 0x0
    const hkpVelocityAccumulator * m_opaB;  // 0x8
    hkVector4f m_positionA;  // 0x10
    hkVector4f m_positionB;  // 0x20
    hkVector4f m_direction0;  // 0x30
    hkVector4f m_direction1;  // 0x40
    hkVector4f m_pulleyPivotA;  // 0x50
    hkVector4f m_pulleyPivotB;  // 0x60
    float m_ropeLength;  // 0x70
    float m_leverageRatio;  // 0x74
    float m_rhsFactor;  // 0x78
    float m_virtMassFactor;  // 0x7c
};

}  // namespace hkJacobianBuilder
