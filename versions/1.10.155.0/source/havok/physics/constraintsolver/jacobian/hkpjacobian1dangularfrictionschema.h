#pragma once
#include "havok/physics/constraintsolver/jacobian/hkpjacobianelement.h"
#include "havok/source/physics/constraint/data/hkpconstraintinfo.h"

class hkpJacobian1dAngularFrictionSchema : public hkpJacobianSchemaInfo::AngularFriction1D {
public:
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    void init1dAngularFriction(float maxImpulse);
    hkp2AngJacobian m_jac;  // 0x0
    float m_maxImpulse;  // 0x20
    unsigned int m_frictionIndex;  // 0x24
    unsigned int m_padding[2];  // 0x28
};
