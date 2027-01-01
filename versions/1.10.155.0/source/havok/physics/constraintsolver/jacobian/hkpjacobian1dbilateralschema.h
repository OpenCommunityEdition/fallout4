#pragma once
#include "havok/physics/constraintsolver/jacobian/hkpjacobianelement.h"
#include "havok/source/physics/constraint/data/hkpconstraintinfo.h"

class hkpJacobian1dBilateralSchema : public hkpJacobianSchemaInfo::Bilateral1D {
public:
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    void init1dBilateral(const hkp1Lin2AngJacobian *, float);
    hkp1Lin2AngJacobian m_jac;  // 0x0
};

class hkpJacobian1dBilateralUserTauSchema : public hkpJacobianSchemaInfo::BilateralUserTau1D {
public:
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    void init1dBilateralUserTau(float tau, float damping);
    hkp1Lin2AngJacobian m_jac;  // 0x0
    float m_tau;  // 0x30
    float m_damping;  // 0x34
    float m_padding[2];  // 0x38
};
