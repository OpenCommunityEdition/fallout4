#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/physics/constraint/data/hkpconstraintinfo.h"
#include "havok/physics/constraintsolver/jacobian/hkpjacobianelement.h"
#include "havok/physics/constraintsolver/solve/hkpsolverinfo.h"

class hkpJacobian1dLinearMotorSchema : public hkpJacobianSchemaInfo::LinearMotor1D {
public:
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkpJacobian1dLinearMotorSchema);
    hkp1dMotorSolverInfo &init1dLinearMotor();
    hkp1Lin2AngJacobian m_jac;
    hkp1dMotorSolverInfo m_motorSolverInfo;
    float m_padding[3];
};
