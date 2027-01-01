#pragma once
#include "havok/physics/constraintsolver/jacobian/hkpjacobianelement.h"
#include "havok/source/physics/constraint/data/hkpconstraintinfo.h"

class hkpJacobian1dFrictionSchema : public hkpJacobianSchemaInfo::Friction1D {
public:
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    void init1dFriction(float maxImpulse);
    hkp1Lin2AngJacobian m_jac;  // 0x0
    float m_maxImpulse;  // 0x30
    float m_padding[3];  // 0x34
};
