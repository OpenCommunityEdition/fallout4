#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/physics/constraint/data/hkpconstraintinfo.h"
#include "havok/physics/constraintsolver/jacobian/hkpjacobianelement.h"
#include "havok/physics/constraintsolver/jacobian/hkpjacobianschema.h"

class hkpJacobian1dBilateralSchema : public hkpJacobianSchemaInfo::Bilateral1D {
public:
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkpJacobian1dBilateralSchema);
    void init1dBilateral(const hkp1Lin2AngJacobian *__restrict jac, float maxImpulse) {
        if (maxImpulse == 3.40282e+38f) {
            hkpJacobianSchema::setType(reinterpret_cast<hkpJacobianSchema *>(this), hkpJacobianSchema::SCHEMA_TYPE_1D_BILATERAL);
        } else {
            m_jac.setUserValue(maxImpulse);
            hkpJacobianSchema::setType(reinterpret_cast<hkpJacobianSchema *>(this), hkpJacobianSchema::SCHEMA_TYPE_1D_BILATERAL_WITH_IMPULSE_LIMIT);
        }
    }
    hkp1Lin2AngJacobian m_jac;
};

class hkpJacobian1dBilateralUserTauSchema : public hkpJacobianSchemaInfo::BilateralUserTau1D {
public:
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkpJacobian1dBilateralUserTauSchema);
    void init1dBilateralUserTau(float tau, float damping) {
        float fValue = m_jac.m_linear0.m_quad.m128_f32[0];
        m_tau = tau;
        m_damping = damping;
        m_jac.m_linear0.m_quad.m128_f32[0] = fValue + 1.1920929e-07f;
        m_jac.m_linear0.m_quad.m128_i8[0] = 7;
    }
    hkp1Lin2AngJacobian m_jac;
    float m_tau;
    float m_damping;
    float m_padding[2];
};
