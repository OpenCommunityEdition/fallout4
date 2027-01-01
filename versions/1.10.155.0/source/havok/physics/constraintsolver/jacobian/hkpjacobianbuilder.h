#pragma once
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"

class hkpVelocityAccumulator;

namespace hkJacobianBuilder {

struct build2LinearAndRhsInfo {
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(build2LinearAndRhsInfo);
    const hkpVelocityAccumulator *m_opaA;
    const hkpVelocityAccumulator *m_opaB;
    hkVector4f m_positionA;
    hkVector4f m_positionB;
    hkVector4f m_direction0;
    hkVector4f m_direction1;
    hkVector4f m_pulleyPivotA;
    hkVector4f m_pulleyPivotB;
    float m_ropeLength;
    float m_leverageRatio;
    float m_rhsFactor;
    float m_virtMassFactor;
};

}  // namespace hkJacobianBuilder
