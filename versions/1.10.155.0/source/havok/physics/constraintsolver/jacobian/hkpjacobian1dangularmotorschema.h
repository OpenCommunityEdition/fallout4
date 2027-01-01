#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/physics/constraint/data/hkpconstraintinfo.h"
#include "havok/physics/constraintsolver/jacobian/hkpjacobianelement.h"
#include "havok/physics/constraintsolver/solve/hkpsolverinfo.h"

class hkpJacobian1dAngularMotorSchema : public hkpJacobianSchemaInfo::AngularMotor1D {
public:
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkpJacobian1dAngularMotorSchema);
    hkp1dMotorSolverInfo &init1dAngularMotor() {
        m_jac.m_angular[0].m_quad.m128_f32[0] = m_jac.m_angular[0].m_quad.m128_f32[0] + 1.1920929e-07f;
        m_jac.m_angular[0].m_quad.m128_i8[0] = 15;
        return m_motorSolverInfo;
    }
    hkp2AngJacobian m_jac;
    hkp1dMotorSolverInfo m_motorSolverInfo;
    unsigned int m_motorIndex;
};
