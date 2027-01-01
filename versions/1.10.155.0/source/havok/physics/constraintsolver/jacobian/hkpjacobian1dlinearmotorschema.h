#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/physics/constraint/data/hkpconstraintinfo.h"
#include "havok/physics/constraintsolver/jacobian/hkpjacobianelement.h"
#include "havok/physics/constraintsolver/solve/hkpsolverinfo.h"

class hkpJacobian1dLinearMotorSchema : public hkpJacobianSchemaInfo::LinearMotor1D {
public:
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkpJacobian1dLinearMotorSchema);
    hkp1dMotorSolverInfo &init1dLinearMotor() {
        m_jac.m_linear0.m_quad.m128_f32[0] = m_jac.m_linear0.m_quad.m128_f32[0] + 1.1920929e-07f;
        m_jac.m_linear0.m_quad.m128_i8[0] = 10;
        return m_motorSolverInfo;
    }
    hkp1Lin2AngJacobian m_jac;
    hkp1dMotorSolverInfo m_motorSolverInfo;
    float m_padding[3];
};
