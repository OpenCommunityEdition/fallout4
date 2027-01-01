#pragma once
#include "havok/physics/constraintsolver/jacobian/hkpjacobianelement.h"
#include "havok/source/physics/constraint/data/hkpconstraintinfo.h"

class hkpSolverResults;

class hkpJacobianWheelFrictionSchema : public hkpJacobianSchemaInfo::WheelFriction {
public:
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    void initWheelFriction(float, float, hkpSolverResults *);
    void unpackSolverResultsPtr(hkpSolverResults *&) const;
    hkpJacDouble2Bil m_jac;  // 0x0
    float m_invJac01;  // 0x60
    float m_maxImpulse;  // 0x64
    hkpSolverResults * m_solverResults;  // 0x68
};
