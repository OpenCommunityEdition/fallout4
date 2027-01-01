#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/physics/constraint/data/hkpconstraintinfo.h"
#include "havok/physics/constraintsolver/jacobian/hkpjacobianelement.h"
#include "havok/physics/constraintsolver/solve/hkpsolverinfo.h"

class hkpJacobian1dAngularMotorSchema : public hkpJacobianSchemaInfo::AngularMotor1D {
public:
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkpJacobian1dAngularMotorSchema);
    hkp1dMotorSolverInfo &init1dAngularMotor();
    hkp2AngJacobian m_jac;
    hkp1dMotorSolverInfo m_motorSolverInfo;
    unsigned int m_motorIndex;
};
