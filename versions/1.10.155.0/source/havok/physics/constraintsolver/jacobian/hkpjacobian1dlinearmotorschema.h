#pragma once
#include "havok/physics/constraintsolver/jacobian/hkpjacobianelement.h"
#include "havok/source/physics/constraint/data/hkpconstraintinfo.h"
#include "havok/source/physics/constraintsolver/solve/hkpsolverinfo.h"

class hkpJacobian1dLinearMotorSchema : public hkpJacobianSchemaInfo::LinearMotor1D {
public:
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hkp1dMotorSolverInfo & init1dLinearMotor();
    hkp1Lin2AngJacobian m_jac;  // 0x0
    hkp1dMotorSolverInfo m_motorSolverInfo;  // 0x30
    float m_padding[3];  // 0x44
};
