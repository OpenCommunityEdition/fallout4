#pragma once
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/physics/constraintsolver/jacobian/hkpjacobianelement.h"
#include "havok/source/physics/constraint/data/hkpconstraintinfo.h"

class hkpSolverResults;

class hkpJacobian2dRollingFrictionSchema : public hkpJacobianSchemaInfo::RollingFriction2D {
public:
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    void init2dRollingFriction(const hkp2AngJacobian *, float, hkpSolverResults *, hkHalf);
    void unpackSolverResultsPtr(hkpSolverResults *&) const;
    hkp2AngJacobian m_jac0;  // 0x0
    hkp2AngJacobian m_jac1;  // 0x20
    float m_maxImpulse;  // 0x40
    hkpSolverResults * m_solverResults;  // 0x48
    hkHalf m_originalRollingFrictionMultiplier;  // 0x50
    hkHalf m_padding1;  // 0x52
};
