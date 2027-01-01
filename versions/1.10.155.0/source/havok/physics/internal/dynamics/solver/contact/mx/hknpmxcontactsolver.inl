#pragma once
#include "havok/common/base/math/header/hkmathheadermxclasses.h"
#include "havok/common/base/math/vector/hksimdfloat32.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/physics/internal/dynamics/solver/contact/mx/hknpmxcontactjacobian.h"
#include "havok/physics/internal/dynamics/solver/contact/mx/hknpmxcontactsolver.h"
#include "havok/physics/physics/dynamics/solver/hknpsolvervelocity.h"

class hkSimdFloat32;
class hkVector4f;
class hkVector4fComparison;
struct hknpManifoldSolverInfo;

namespace hknpContactSolverFunctions {

inline void negate(const hkSimdFloat32 &in, hkSimdFloat32 &out) {
    out = -in;
}

inline void zeroIfTrue(const hkVector4fComparison &comp, hkSimdFloat32 &v) {
    v.setSelect(comp, hkSimdFloat32::getConstant<HK_QUADREAL_0>(), v);
}

inline void getMaxImpulse(const hkVector4f &maxImpulse, hkSimdFloat32 &out) {
    out = maxImpulse.getComponent<0>();
}

}  // namespace hknpContactSolverFunctions

template <int N>
struct SolverVelocityPointers {
    template <int I>
    void step();
    SolverVelocityPointers() { m_isAnyDynamicB = 0; }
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
    VelocitiesForContactPoints(const hknpMxContactJacobianBase<1> *__restrict jac, hknpContactSolverTemp *__restrict temps) : m_jac(jac), m_temps(temps) {}
    VelocitiesForContactPoints();
    void zeroIfFalse(const hkVector4fComparison &comp, hkSimdFloat32 &v) { v.zeroIfFalse(comp); }
    void zeroIfFalse(const hkVector4fComparison &comp, hkVector4f &v);
    void calcMax(const hkVector4f &in0, const hkSimdFloat32 &in1, hkVector4f *out) { out->m_quad = _mm_max_ps(in0.m_quad, in1.m_real); }
    void calcMax(const hkVector4f &in0, const hkVector4f &in1, hkVector4f *out);
    void checkOK() {}
    void zeroSumImpulses() {
        m_sumImpulses.setZero();
        m_sumImpulsesUnclipped.setZero();
    }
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
    template <int I>
    void step() const;
    const hknpMxContactJacobianBase<N> *m_jac;
    hknpContactSolverTemp *m_temps;
    hkVector4f m_frictionMultiplier;
    float *m_impulseApplied[1];
    hknpManifoldSolverInfo *m_manifoldSolverInfo[1];
};

template <int N>
template <int I>
inline void SolverVelocityPointers<N>::step() {
    const int isLinkFlipped = m_jac->m_manifoldData[I].m_isLinkFlipped;
    m_solverVelA[I] = m_solverVel[isLinkFlipped] + m_jac->m_manifoldData[I].m_solverVelIdA;
    m_solverVelB[I] = m_solverVel[1 - isLinkFlipped] + m_jac->m_manifoldData[I].m_solverVelIdB;
    m_isAnyDynamicB |= m_jac->m_manifoldData[I].m_solverVelIdB;
}

template <int N>
template <int I>
inline void ExportRhs<N>::step() const {
    if (m_jac->m_manifoldData[I].m_collisionCacheInMainMemory) {
        hkVector4f *__restrict impulses = reinterpret_cast<hkVector4f *>(m_impulseApplied[I]);
        const hkSimdFloat32 frictionMultiplier = m_frictionMultiplier.getComponent<I>();
        hkVector4f applied;
        applied.load<4>(m_temps->m_impulseApplied[0]);
        *impulses = applied;
        frictionMultiplier.store<1>(reinterpret_cast<hkHalf *>(m_manifoldSolverInfo[I]));
    }
}
