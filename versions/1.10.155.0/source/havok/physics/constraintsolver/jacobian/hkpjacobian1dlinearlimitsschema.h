#pragma once
#include "havok/physics/constraintsolver/jacobian/hkpjacobianelement.h"
#include "havok/source/physics/constraint/data/hkpconstraintinfo.h"

class hkpJacobian1dLinearLimitsSchema : public hkpJacobianSchemaInfo::LinearLimits1D {
public:
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    void init1dLinearLimits(float, float);
    hkp1Lin2AngJacobian m_jac;  // 0x0
    float m_minRhs;  // 0x30
    float m_maxRhs;  // 0x34
    float m_padding[2];  // 0x38
};
