#pragma once
#include "havok/common/base/math/header/hkmathheadermxclasses.h"
#include "havok/common/base/math/vector/hksimdfloat32.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/source/common/base/types/hkbasetypes.h"

class hkSimdFloat32;
class hkVector4f;
class hkVector4fComparison;
class hknpSolverVelocity;
struct hknpContactSolverTemp;
struct hknpManifoldSolverInfo;
template <int T> struct hknpMxContactJacobianBase;

template <int T>
struct SolverVelocityPointers {
    // TODO SolverVelocityPointers: DEPENDENT SolverVelocityPointers()
    // TODO m_isAnyDynamicB: its type differs between instantiations, such as unsigned int
    const hknpMxContactJacobianBase<T> * m_jac;
    hkPadSpu<hknpSolverVelocity *> m_solverVel[2];
    hknpSolverVelocity * m_solverVelA[1];
    hknpSolverVelocity * m_solverVelB[1];
};

template <int T>
struct PackedScalarTypeDiscrimiator {
    typedef hkSimdFloat32 Type;
    // TODO toVector4: DEPENDENT toVector4(const hkSimdFloat32 &, hkVector4f &)
    // TODO zeroComponent: DEPENDENT zeroComponent(DEPENDENT, hkSimdFloat32 *)
};

template <int T, int U>
struct VelocitiesForContactPoints {
    typedef hkSimdFloat32 PackedScalarType;
    VelocitiesForContactPoints(const hknpMxContactJacobianBase<1> * jac, hknpContactSolverTemp * temps);
    VelocitiesForContactPoints();
    void zeroIfFalse(const hkVector4fComparison & comp, hkSimdFloat32 & v);
    void zeroIfFalse(const hkVector4fComparison & comp, hkVector4f & v);
    void calcMax(const hkVector4f & in0, const hkSimdFloat32 & in1, hkVector4f * out);
    void calcMax(const hkVector4f & in0, const hkVector4f & in1, hkVector4f * out);
    void checkOK();
    void zeroSumImpulses();
    const hknpMxContactJacobianBase<1> * m_jac;
    int m_jacobianId;
    hknpContactSolverTemp * m_temps;
    hkMxVector<1> m_linear0;
    hkMxVector<1> m_linearVelocityA;
    hkMxVector<1> m_angularVelocityA;
    hkMxVector<1> m_invInertiaA;
    hkMxVector<1> m_linearVelocityB;
    hkMxVector<1> m_angularVelocityB;
    hkMxVector<1> m_invInertiaB;
    hkSimdFloat32 m_sumImpulses;
    hkSimdFloat32 m_sumImpulsesUnclipped;
};

template <int T>
struct ExportRhs {
    // TODO m_impulseApplied: its type differs between instantiations, such as ?
    const hknpMxContactJacobianBase<T> * m_jac;
    hknpContactSolverTemp * m_temps;
    hkVector4f m_frictionMultiplier;
    hknpManifoldSolverInfo * m_manifoldSolverInfo[1];
};
