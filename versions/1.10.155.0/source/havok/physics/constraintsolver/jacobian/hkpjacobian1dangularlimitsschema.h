#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/physics/constraint/data/hkpconstraintinfo.h"
#include "havok/physics/constraintsolver/jacobian/hkpjacobianelement.h"

class hkpJacobian1dAngularLimitsSchema : public hkpJacobianSchemaInfo::AngularLimits1D {
public:
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkpJacobian1dAngularLimitsSchema);
    void init1dAngularLimits(float minRhs, float maxRhs, float tau) {
        float fValue = m_jac.m_angular[0].m_quad.m128_f32[0];
        m_minRhs = minRhs;
        m_maxRhs = maxRhs;
        m_tau = tau;
        m_jac.m_angular[0].m_quad.m128_f32[0] = fValue + 1.1920929e-07f;
        m_jac.m_angular[0].m_quad.m128_i8[0] = 13;
    }
    hkp2AngJacobian m_jac;
    float m_minRhs;
    float m_maxRhs;
    float m_tau;
    float m_padding;
};
