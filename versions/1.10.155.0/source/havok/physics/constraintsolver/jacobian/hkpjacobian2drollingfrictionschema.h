#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/physics/constraint/data/hkpconstraintinfo.h"
#include "havok/physics/constraintsolver/jacobian/hkpjacobianelement.h"

class hkpSolverResults;

class hkpJacobian2dRollingFrictionSchema : public hkpJacobianSchemaInfo::RollingFriction2D {
public:
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkpJacobian2dRollingFrictionSchema);
    void init2dRollingFriction(const hkp2AngJacobian *, float, hkpSolverResults *, hkHalf);
    void unpackSolverResultsPtr(hkpSolverResults *&) const;
    hkp2AngJacobian m_jac0;
    hkp2AngJacobian m_jac1;
    float m_maxImpulse;
    hkpSolverResults *m_solverResults;
    hkHalf m_originalRollingFrictionMultiplier;
    hkHalf m_padding1;
};
