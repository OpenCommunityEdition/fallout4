#pragma once
#include "havok/common/base/math/matrix/hkrotationf.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"

class hkTransformf;

class hkpGenericConstraintDataParameters {
public:
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkpGenericConstraintDataParameters);
    hkVector4f m_pivotAw;
    hkVector4f m_pivotBw;
    hkRotationf m_linearBasisW;
    hkRotationf m_angularBasisAw;
    hkRotationf m_angularBasisBw;
    const hkTransformf *m_rbA;
    const hkTransformf *m_rbB;
    int m_currentResult;
};
