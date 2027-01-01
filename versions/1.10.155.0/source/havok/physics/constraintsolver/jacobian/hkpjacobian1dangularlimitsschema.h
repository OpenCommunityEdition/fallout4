#pragma once
#include "havok/physics/constraintsolver/jacobian/hkpjacobianelement.h"
#include "havok/source/physics/constraint/data/hkpconstraintinfo.h"

class hkpJacobian1dAngularLimitsSchema : public hkpJacobianSchemaInfo::AngularLimits1D {
public:
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    void init1dAngularLimits(float minRhs, float maxRhs, float tau);
    hkp2AngJacobian m_jac;  // 0x0
    float m_minRhs;  // 0x20
    float m_maxRhs;  // 0x24
    float m_tau;  // 0x28
    float m_padding;  // 0x2c
};
