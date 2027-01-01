#pragma once
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/types/hkbasetypes.h"

class hkVector4f;
class hkpSolverResults;

class hkp1dLinearBilateralConstraintInfo {
public:
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkp1dLinearBilateralConstraintInfo);
    hkp1dLinearBilateralConstraintInfo() {}
    hkVector4f m_pivotA;
    hkVector4f m_pivotB;
    hkVector4f m_constrainedDofW;
};

class hkp1dLinearBilateralUserTauConstraintInfo : public hkp1dLinearBilateralConstraintInfo {
public:
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkp1dLinearBilateralUserTauConstraintInfo);
    hkPadSpu<float> m_tau;
    hkPadSpu<float> m_damping;
};

class hkp1dAngularBilateralConstraintInfo {
public:
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkp1dAngularBilateralConstraintInfo);
    hkp1dAngularBilateralConstraintInfo() {}
    hkVector4f m_zeroErrorAxisAinW;
    hkVector4f m_constrainedDofW;
    hkVector4f m_perpZeroErrorAxisBinW;
};

class hkp1dLinearLimitInfo : public hkp1dLinearBilateralConstraintInfo {
public:
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkp1dLinearLimitInfo);
    hkPadSpu<float> m_min;
    hkPadSpu<float> m_max;
};

class hkp1dAngularFrictionInfo {
public:
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkp1dAngularFrictionInfo);
    hkPadSpu<const hkVector4f *> m_constrainedDofW;
    hkPadSpu<hkpSolverResults *> m_lastSolverResults;
    hkPadSpu<float> m_maxFrictionTorque;
    hkPadSpu<int> m_numFriction;
};

class hkp1dLinearFrictionInfo {
public:
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkp1dLinearFrictionInfo);
    hkVector4f m_pivot;
    hkVector4f m_constrainedDofW;
    hkPadSpu<float> m_maxFrictionForce;
    hkPadSpu<hkpSolverResults *> m_lastSolverResults;
};

class hkp1dAngularLimitInfo {
public:
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkp1dAngularLimitInfo);
    hkVector4f m_constrainedDofW;
    hkPadSpu<float> m_min;
    hkPadSpu<float> m_max;
    hkPadSpu<float> m_computedAngle;
    hkPadSpu<float> m_tau;
};

class hkpPulleyConstraintInfo {
public:
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkpPulleyConstraintInfo);
    hkVector4f m_positionA;
    hkVector4f m_positionB;
    hkVector4f m_pulleyPivotA;
    hkVector4f m_pulleyPivotB;
    hkPadSpu<float> m_ropeLength;
    hkPadSpu<float> m_leverageOnBodyB;
};
