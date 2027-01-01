#pragma once
#include "havok/physics/constraintsolver/jacobian/hkpjacobianelement.h"
#include "havok/source/physics/constraint/data/hkpconstraintinfo.h"

class hkpSolverResults;

class hkpJacobian3dFrictionSchema : public hkpJacobianSchemaInfo::Friction3D {
public:
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    void init3dFriction(const hkpJacTriple2Bil1Ang *, float, float, float, hkpSolverResults *);
    void unpackSolverResultsPtr(hkpSolverResults *&) const;
    hkpJacTriple2Bil1Ang m_jac;  // 0x0
    float m_invJac01;  // 0x80
    float m_maxImpulse;  // 0x84
    float m_contactRadius;  // 0x88
    unsigned int m_padding3;  // 0x8c
    hkpSolverResults * m_solverResults;  // 0x90
    unsigned int m_padding2[2];  // 0x98
};
