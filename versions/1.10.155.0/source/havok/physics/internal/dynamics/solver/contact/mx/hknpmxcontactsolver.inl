#pragma once
#include "havok/common/base/math/header/hkmathheadermxclasses.h"
#include "havok/common/base/math/vector/hksimdfloat32.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/types/hkbasetypes.h"

class hkSimdFloat32;
class hkVector4f;
class hkVector4fComparison;
class hknpSolverVelocity;
struct hknpContactSolverTemp;
struct hknpManifoldSolverInfo;
template <int SIZE> struct hknpMxContactJacobianBase;

template <int N>
struct SolverVelocityPointers {
    template <int N>
    void step();
    SolverVelocityPointers();
    const hknpMxContactJacobianBase<N> *m_jac;
    hkPadSpu<hknpSolverVelocity *> m_solverVel[2];
    hknpSolverVelocity *m_solverVelA[1];
    hknpSolverVelocity *m_solverVelB[1];
    unsigned int m_isAnyDynamicB;
};

template <int N>
struct PackedScalarTypeDiscrimiator {
    typedef hkSimdFloat32 Type;
    static void toVector4(const hkSimdFloat32 &, hkVector4f &);
    static void zeroComponent(int, hkSimdFloat32 *);
};

template <int N, int M>
struct VelocitiesForContactPoints {
    typedef hkSimdFloat32 PackedScalarType;
    template <int N, int M>
    void calculateAndApplyNormalForces(int, const hkVector4fComparison *__restrict, hkVector4f *__restrict);
    VelocitiesForContactPoints(const hknpMxContactJacobianBase<1> *jac, hknpContactSolverTemp *temps);
    VelocitiesForContactPoints();
    void zeroIfFalse(const hkVector4fComparison &comp, hkSimdFloat32 &v);
    void zeroIfFalse(const hkVector4fComparison &comp, hkVector4f &v);
    void calcMax(const hkVector4f &in0, const hkSimdFloat32 &in1, hkVector4f *out);
    void calcMax(const hkVector4f &in0, const hkVector4f &in1, hkVector4f *out);
    void checkOK();
    void zeroSumImpulses();
    const hknpMxContactJacobianBase<1> *m_jac;
    int m_jacobianId;
    hknpContactSolverTemp *m_temps;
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

template <int N>
struct ExportRhs {
    template <int N>
    void step() const;
    const hknpMxContactJacobianBase<N> *m_jac;
    hknpContactSolverTemp *m_temps;
    hkVector4f m_frictionMultiplier;
    float *m_impulseApplied[1];
    hknpManifoldSolverInfo *m_manifoldSolverInfo[1];
};
