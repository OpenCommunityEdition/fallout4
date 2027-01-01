#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/physics/constraint/data/hkpconstraintinfo.h"
#include "havok/physics/constraintsolver/jacobian/hkpjacobianelement.h"

class hkpJacobian1dLinearLimitsSchema : public hkpJacobianSchemaInfo::LinearLimits1D {
public:
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkpJacobian1dLinearLimitsSchema);
    void init1dLinearLimits(float afValue, float afValue2) {
        float fValue = m_jac.m_linear0.m_quad.m128_f32[0];
        m_minRhs = afValue;
        m_maxRhs = afValue2;
        m_jac.m_linear0.m_quad.m128_f32[0] = fValue + 1.1920929e-07f;
        m_jac.m_linear0.m_quad.m128_i8[0] = 8;
    }
    hkp1Lin2AngJacobian m_jac;
    float m_minRhs;
    float m_maxRhs;
    float m_padding[2];
};
