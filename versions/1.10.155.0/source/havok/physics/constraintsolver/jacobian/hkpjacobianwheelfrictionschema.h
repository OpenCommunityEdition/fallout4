#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/physics/constraint/data/hkpconstraintinfo.h"
#include "havok/physics/constraintsolver/jacobian/hkpjacobianelement.h"

class hkpSolverResults;

class hkpJacobianWheelFrictionSchema : public hkpJacobianSchemaInfo::WheelFriction {
public:
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkpJacobianWheelFrictionSchema);
    void initWheelFriction(float, float, hkpSolverResults *);
    void unpackSolverResultsPtr(hkpSolverResults *&) const;
    hkpJacDouble2Bil m_jac;
    float m_invJac01;
    float m_maxImpulse;
    hkpSolverResults *m_solverResults;
};
