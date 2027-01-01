#pragma once
#include "havok/physics/constraintsolver/jacobian/hkpjacobianelement.h"
#include "havok/source/physics/constraint/data/hkpconstraintinfo.h"

class hkpJacobianSingleContactSchema : public hkpJacobianSchemaInfo::SingleContact {
public:
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    void initSingleContact(const hkp1Lin2AngJacobian &, int);
    hkp1Lin2AngJacobian m_jac;  // 0x0
};
