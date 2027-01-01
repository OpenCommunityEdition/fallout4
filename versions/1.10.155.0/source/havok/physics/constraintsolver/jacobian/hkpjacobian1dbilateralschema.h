#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/physics/constraint/data/hkpconstraintinfo.h"
#include "havok/physics/constraintsolver/jacobian/hkpjacobianelement.h"

class hkpJacobian1dBilateralSchema : public hkpJacobianSchemaInfo::Bilateral1D {
public:
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkpJacobian1dBilateralSchema);
    void init1dBilateral(const hkp1Lin2AngJacobian *, float);
    hkp1Lin2AngJacobian m_jac;
};

class hkpJacobian1dBilateralUserTauSchema : public hkpJacobianSchemaInfo::BilateralUserTau1D {
public:
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkpJacobian1dBilateralUserTauSchema);
    void init1dBilateralUserTau(float tau, float damping);
    hkp1Lin2AngJacobian m_jac;
    float m_tau;
    float m_damping;
    float m_padding[2];
};
