#pragma once
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/source/common/base/types/hkbasetypes.h"

class hkVector4f;
class hkpSolverResults;

class hkp1dLinearBilateralConstraintInfo {
public:
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hkp1dLinearBilateralConstraintInfo();
    hkVector4f m_pivotA;  // 0x0
    hkVector4f m_pivotB;  // 0x10
    hkVector4f m_constrainedDofW;  // 0x20
};

class hkp1dLinearBilateralUserTauConstraintInfo : public hkp1dLinearBilateralConstraintInfo {
public:
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hkPadSpu<float> m_tau;  // 0x30
    hkPadSpu<float> m_damping;  // 0x34
};

class hkp1dAngularBilateralConstraintInfo {
public:
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hkp1dAngularBilateralConstraintInfo();
    hkVector4f m_zeroErrorAxisAinW;  // 0x0
    hkVector4f m_constrainedDofW;  // 0x10
    hkVector4f m_perpZeroErrorAxisBinW;  // 0x20
};

class hkp1dLinearLimitInfo : public hkp1dLinearBilateralConstraintInfo {
public:
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hkPadSpu<float> m_min;  // 0x30
    hkPadSpu<float> m_max;  // 0x34
};

class hkp1dAngularFrictionInfo {
public:
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hkPadSpu<const hkVector4f *> m_constrainedDofW;  // 0x0
    hkPadSpu<hkpSolverResults *> m_lastSolverResults;  // 0x8
    hkPadSpu<float> m_maxFrictionTorque;  // 0x10
    hkPadSpu<int> m_numFriction;  // 0x14
};

class hkp1dLinearFrictionInfo {
public:
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hkVector4f m_pivot;  // 0x0
    hkVector4f m_constrainedDofW;  // 0x10
    hkPadSpu<float> m_maxFrictionForce;  // 0x20
    hkPadSpu<hkpSolverResults *> m_lastSolverResults;  // 0x28
};

class hkp1dAngularLimitInfo {
public:
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hkVector4f m_constrainedDofW;  // 0x0
    hkPadSpu<float> m_min;  // 0x10
    hkPadSpu<float> m_max;  // 0x14
    hkPadSpu<float> m_computedAngle;  // 0x18
    hkPadSpu<float> m_tau;  // 0x1c
};

class hkpPulleyConstraintInfo {
public:
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hkVector4f m_positionA;  // 0x0
    hkVector4f m_positionB;  // 0x10
    hkVector4f m_pulleyPivotA;  // 0x20
    hkVector4f m_pulleyPivotB;  // 0x30
    hkPadSpu<float> m_ropeLength;  // 0x40
    hkPadSpu<float> m_leverageOnBodyB;  // 0x44
};
