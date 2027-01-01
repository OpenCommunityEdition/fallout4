#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/physics/constraint/data/hkpconstraintinfo.h"
#include "havok/physics/constraintsolver/jacobian/hkpjacobianelement.h"

class hkpSolverResults;

class hkpJacobian3dFrictionSchema : public hkpJacobianSchemaInfo::Friction3D {
public:
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkpJacobian3dFrictionSchema);
    void init3dFriction(const hkpJacTriple2Bil1Ang *, float, float, float, hkpSolverResults *);
    void unpackSolverResultsPtr(hkpSolverResults *&) const;
    hkpJacTriple2Bil1Ang m_jac;
    float m_invJac01;
    float m_maxImpulse;
    float m_contactRadius;
    unsigned int m_padding3;
    hkpSolverResults *m_solverResults;
    unsigned int m_padding2[2];
};
