#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/physics/constraint/data/hkpconstraintinfo.h"
#include "havok/physics/constraintsolver/jacobian/hkpjacobianelement.h"

class hkpJacobian1dAngularFrictionSchema : public hkpJacobianSchemaInfo::AngularFriction1D {
public:
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkpJacobian1dAngularFrictionSchema);
    void init1dAngularFriction(float maxImpulse) {
        float fValue = m_jac.m_angular[0].m_quad.m128_f32[0];
        m_maxImpulse = maxImpulse;
        m_jac.m_angular[0].m_quad.m128_f32[0] = fValue + 1.1920929e-07f;
        m_jac.m_angular[0].m_quad.m128_i8[0] = 14;
    }
    hkp2AngJacobian m_jac;
    float m_maxImpulse;
    unsigned int m_frictionIndex;
    unsigned int m_padding[2];
};
