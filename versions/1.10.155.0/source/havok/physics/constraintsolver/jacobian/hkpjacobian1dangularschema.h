#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/physics/constraint/data/hkpconstraintinfo.h"
#include "havok/physics/constraintsolver/jacobian/hkpjacobianelement.h"

class hkpJacobian1dAngularSchema : public hkpJacobianSchemaInfo::Angular1D {
public:
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkpJacobian1dAngularSchema);
    void init() {
        m_jac.m_angular[0].m_quad.m128_f32[0] = m_jac.m_angular[0].m_quad.m128_f32[0] + 1.1920929e-07f;
        m_jac.m_angular[0].m_quad.m128_i8[0] = 12;
    }
    hkp2AngJacobian m_jac;
};
