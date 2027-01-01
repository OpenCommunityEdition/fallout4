#pragma once
#include "havok/physics/constraintsolver/jacobian/hkpjacobianelement.h"
#include "havok/source/physics/constraint/data/hkpconstraintinfo.h"

class hkpJacobianPairContactSchema : public hkpJacobianSchemaInfo::PairContact {
public:
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    void initPairContact(const hkpJacDouble2Bil &, float, int);
    hkpJacDouble2Bil m_jac;  // 0x0
    float m_invJac01;  // 0x60
    float m_padding[3];  // 0x64
};
