#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/physics/constraint/data/hkpconstraintinfo.h"
#include "havok/physics/constraintsolver/jacobian/hkpjacobianelement.h"

class hkpJacobian1dFrictionSchema : public hkpJacobianSchemaInfo::Friction1D {
public:
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkpJacobian1dFrictionSchema);
    void init1dFriction(float maxImpulse) {
        float fValue = m_jac.m_linear0.m_quad.m128_f32[0];
        m_maxImpulse = maxImpulse;
        m_jac.m_linear0.m_quad.m128_f32[0] = fValue + 1.1920929e-07f;
        m_jac.m_linear0.m_quad.m128_i8[0] = 9;
    }
    hkp1Lin2AngJacobian m_jac;
    float m_maxImpulse;
    float m_padding[3];
};
