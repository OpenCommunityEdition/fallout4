#pragma once
#include "havok/physics/constraintsolver/accumulator/hkpvelocityaccumulator.h"
#include "havok/physics/constraintsolver/jacobian/hkpjacobianelement.h"
#include "havok/physics/constraintsolver/solve/hkpsolverelemtemp.h"
#include "havok/physics/constraintsolver/solve/hkpsolverinfo.h"

namespace hkSolver {

// The impulse is rhs - J * v, with a tau and a damping of the constraint's own in place of those of the solver.
template <class VELOCITY_ACCUMULATOR, class SOLVER_INFO>
__forceinline hkSimdFloat32 getLinearDv0UserTauWithCustomRhs(const hkp1Lin2AngJacobian &jac, const VELOCITY_ACCUMULATOR *__restrict mA, const VELOCITY_ACCUMULATOR *__restrict mB, const SOLVER_INFO &info, const hkSimdFloat32 &tau, const hkSimdFloat32 &damping, const hkSimdFloat32 &userRhs) {
    hkVector4f vel4;
    {
        hkVector4f linVelA;
        linVelA.setSub(mA->m_linearVel, mA->getSumLinearVel());
        hkVector4f angVelA;
        angVelA.setSub(mA->m_angularVel, mA->getSumAngularVel());

        hkVector4f linVelB;
        linVelB.setSub(mB->m_linearVel, mB->getSumLinearVel());
        hkVector4f angVelB;
        angVelB.setSub(mB->m_angularVel, mB->getSumAngularVel());

        linVelA.sub(linVelB);

        hkVector4f a;
        a.setMul(jac.m_angular[0], angVelA);
        hkVector4f b;
        b.setMul(jac.m_angular[1], angVelB);
        hkVector4f c;
        c.setMul(jac.m_linear0, linVelA);
        vel4.setAdd(a, b);
        vel4.add(c);
    }

    hkVector4f svel4;
    {
        hkVector4f linVelA = mA->getSumLinearVel();
        linVelA.sub(mB->getSumLinearVel());

        hkVector4f a;
        a.setMul(jac.m_angular[0], mA->getSumAngularVel());
        hkVector4f b;
        b.setMul(jac.m_angular[1], mB->getSumAngularVel());
        hkVector4f c;
        c.setMul(jac.m_linear0, linVelA);
        svel4.setAdd(a, b);
        svel4.add(c);
    }

    svel4.mul(tau * info.m_invIntegrateVelocityFactor.template getComponent<0>());
    vel4.mul(damping);
    vel4.add(svel4);

    const hkSimdFloat32 rhsUpdate = vel4.template horizontalAdd<3>();
    const hkSimdFloat32 ru = userRhs * tau - rhsUpdate;
    return ru;
}

template <class VELOCITY_ACCUMULATOR, class SOLVER_INFO>
__forceinline hkSimdFloat32 getLinearDv0UserTau(const hkp1Lin2AngJacobian &jac, const VELOCITY_ACCUMULATOR *__restrict mA, const VELOCITY_ACCUMULATOR *__restrict mB, const SOLVER_INFO &info, const hkSimdFloat32 &tau, const hkSimdFloat32 &damping) {
    return getLinearDv0UserTauWithCustomRhs(jac, mA, mB, info, tau, damping, jac.getRhsSr());
}

template <class VELOCITY_ACCUMULATOR, class SOLVER_INFO>
__forceinline hkSimdFloat32 getLinearDv0(const hkp1Lin2AngJacobian &jac, const VELOCITY_ACCUMULATOR *__restrict mA, const VELOCITY_ACCUMULATOR *__restrict mB, const SOLVER_INFO &info) {
    hkVector4f vel;
    vel.setSub(mA->m_linearVel, mB->m_linearVel);

    hkVector4f a;
    a.setMul(jac.m_angular[0], mA->m_angularVel);
    hkVector4f b;
    b.setMul(jac.m_angular[1], mB->m_angularVel);
    hkVector4f c;
    c.setMul(jac.m_linear0, vel);
    a.add(b);
    a.add(c);

    return jac.getRhsSr() - a.template horizontalAdd<3>();
}

template <class VELOCITY_ACCUMULATOR>
__forceinline hkSimdFloat32 getVelocity(const hkp1Lin2AngJacobian &jac, const VELOCITY_ACCUMULATOR *__restrict mA, const VELOCITY_ACCUMULATOR *__restrict mB) {
    hkVector4f vel;
    vel.setSub(mA->m_linearVel, mB->m_linearVel);

    hkVector4f a;
    a.setMul(mA->m_angularVel, jac.m_angular[0]);
    hkVector4f b;
    b.setMul(jac.m_angular[1], mB->m_angularVel);
    hkVector4f c;
    c.setMul(jac.m_linear0, vel);
    a.add(b);
    a.add(c);

    return a.template horizontalAdd<3>();
}

template <class VELOCITY_ACCUMULATOR, class SOLVER_INFO>
__forceinline hkSimdFloat32 getAngularDv0UserTauWithCustomRhs(const hkp2AngJacobian &jac, const VELOCITY_ACCUMULATOR *__restrict mA, const VELOCITY_ACCUMULATOR *__restrict mB, const SOLVER_INFO &info, const hkSimdFloat32 &tau, const hkSimdFloat32 &damping, const hkSimdFloat32 &userRhs) {
    hkVector4f vel4;
    {
        hkVector4f angVelA;
        angVelA.setSub(mA->m_angularVel, mA->getSumAngularVel());
        hkVector4f angVelB;
        angVelB.setSub(mB->m_angularVel, mB->getSumAngularVel());

        hkVector4f a;
        a.setMul(jac.m_angular[0], angVelA);
        hkVector4f b;
        b.setMul(jac.m_angular[1], angVelB);
        vel4.setAdd(a, b);
    }

    hkVector4f svel4;
    {
        hkVector4f a;
        a.setMul(jac.m_angular[0], mA->getSumAngularVel());
        hkVector4f b;
        b.setMul(jac.m_angular[1], mB->getSumAngularVel());
        svel4.setAdd(a, b);
    }

    svel4.mul(tau * info.m_invIntegrateVelocityFactor.template getComponent<0>());
    vel4.mul(damping);
    vel4.add(svel4);

    const hkSimdFloat32 rhsUpdate = vel4.template horizontalAdd<3>();
    const hkSimdFloat32 ru = userRhs * tau - rhsUpdate;
    return ru;
}

template <class VELOCITY_ACCUMULATOR, class SOLVER_INFO>
__forceinline hkSimdFloat32 getAngularDv0UserTau(const hkp2AngJacobian &jac, const VELOCITY_ACCUMULATOR *__restrict mA, const VELOCITY_ACCUMULATOR *__restrict mB, const SOLVER_INFO &info, const hkSimdFloat32 &tau, const hkSimdFloat32 &damping) {
    return getAngularDv0UserTauWithCustomRhs(jac, mA, mB, info, tau, damping, jac.getRhsSr());
}

template <class VELOCITY_ACCUMULATOR, class SOLVER_INFO>
__forceinline hkSimdFloat32 getAngularDv0(const hkp2AngJacobian &jac, const VELOCITY_ACCUMULATOR *__restrict mA, const VELOCITY_ACCUMULATOR *__restrict mB, const SOLVER_INFO &info) {
    hkVector4f a;
    a.setMul(jac.m_angular[0], mA->m_angularVel);
    hkVector4f b;
    b.setMul(jac.m_angular[1], mB->m_angularVel);
    hkVector4f vel;
    vel.setAdd(a, b);

    return jac.getRhsSr() - vel.template horizontalAdd<3>();
}

template <class VELOCITY_ACCUMULATOR, class SOLVER_INFO>
__forceinline hkSimdFloat32 getDv2Lin2Ang(const hkp2Lin2AngJacobian &jac, const VELOCITY_ACCUMULATOR *__restrict mA, const VELOCITY_ACCUMULATOR *__restrict mB, const SOLVER_INFO &info) {
    hkVector4f linA;
    linA.setMul(jac.m_linear[0], mA->m_linearVel);
    hkVector4f linB;
    linB.setMul(jac.m_linear[1], mB->m_linearVel);

    hkVector4f angA;
    angA.setMul(jac.m_angular[0], mA->m_angularVel);
    hkVector4f angB;
    angB.setMul(jac.m_angular[1], mB->m_angularVel);

    linA.sub(linB);

    angA.add(angB);
    angA.add(linA);

    return jac.getRhsSr() - angA.template horizontalAdd<3>();
}

template <class VELOCITY_ACCUMULATOR>
__forceinline void applyImpulse(const hkSimdFloat32 &impulse, const hkp1Lin2AngJacobian &jac, VELOCITY_ACCUMULATOR *__restrict mA, VELOCITY_ACCUMULATOR *__restrict mB, hkpSolverElemTemp *__restrict temp) {
    hkVector4f impulseA;
    impulseA.setMul(impulse, mA->m_invMasses);
    hkVector4f impulseB;
    impulseB.setMul(impulse, mB->m_invMasses);
    const hkSimdFloat32 linImpulseA = impulseA.template getComponent<3>();
    const hkSimdFloat32 linImpulseB = impulseB.template getComponent<3>();

    hkVector4f linA;
    linA.setMul(linImpulseA, jac.m_linear0);
    hkVector4f linB;
    linB.setMul(linImpulseB, jac.m_linear0);

    mA->m_linearVel.add(linA);
    mB->m_linearVel.sub(linB);

    hkVector4f angA;
    angA.setMul(impulseA, jac.m_angular[0]);
    hkVector4f angB;
    angB.setMul(impulseB, jac.m_angular[1]);

    hkSimdFloat32 impulseApplied;
    impulseApplied.template load<1>(&temp->m_impulseApplied);

    mA->m_angularVel.add(angA);
    mB->m_angularVel.add(angB);

    impulseApplied.add(impulse);
    impulseApplied.template store<1>(&temp->m_impulseApplied);
}

template <class VELOCITY_ACCUMULATOR>
__forceinline void applyImpulse2Lin2Ang(const hkSimdFloat32 &impulse, const hkp2Lin2AngJacobian &jac, VELOCITY_ACCUMULATOR *__restrict mA, VELOCITY_ACCUMULATOR *__restrict mB, hkpSolverElemTemp *__restrict temp) {
    hkVector4f impulseA;
    impulseA.setMul(impulse, mA->m_invMasses);
    hkVector4f impulseB;
    impulseB.setMul(impulse, mB->m_invMasses);

    hkSimdFloat32 impulseApplied;
    impulseApplied.template load<1>(&temp->m_impulseApplied);
    const hkSimdFloat32 linImpulseA = impulseA.template getComponent<3>();
    const hkSimdFloat32 linImpulseB = impulseB.template getComponent<3>();

    hkVector4f linA;
    linA.setMul(linImpulseA, jac.m_linear[0]);
    hkVector4f linB;
    linB.setMul(linImpulseB, jac.m_linear[1]);

    mA->m_linearVel.add(linA);
    mB->m_linearVel.sub(linB);

    hkVector4f angA;
    angA.setMul(impulseA, jac.m_angular[0]);
    hkVector4f angB;
    angB.setMul(impulseB, jac.m_angular[1]);
    impulseApplied.add(impulse);

    mA->m_angularVel.add(angA);
    mB->m_angularVel.add(angB);

    impulseApplied.template store<1>(&temp->m_impulseApplied);
}

template <class VELOCITY_ACCUMULATOR>
__forceinline void applyAngularImpulse(const hkSimdFloat32 &impulse, const hkp2AngJacobian &jac, VELOCITY_ACCUMULATOR *__restrict mA, VELOCITY_ACCUMULATOR *__restrict mB, hkpSolverElemTemp *__restrict temp) {
    hkVector4f impulseA;
    impulseA.setMul(impulse, mA->m_invMasses);
    hkVector4f impulseB;
    impulseB.setMul(impulse, mB->m_invMasses);

    hkSimdFloat32 impulseApplied;
    impulseApplied.template load<1>(&temp->m_impulseApplied);
    impulseApplied.add(impulse);

    hkVector4f angA;
    angA.setAddMul(mA->m_angularVel, impulseA, jac.m_angular[0]);
    hkVector4f angB;
    angB.setAddMul(mB->m_angularVel, impulseB, jac.m_angular[1]);
    mA->m_angularVel = angA;
    mB->m_angularVel = angB;

    impulseApplied.template store<1>(&temp->m_impulseApplied);
}

template <class VELOCITY_ACCUMULATOR>
__forceinline void applyLinearImpulse(const hkVector4f &impulseWs, const hkVector4f &angImpulseA, const hkVector4f &angImpulseB, VELOCITY_ACCUMULATOR *__restrict mA, VELOCITY_ACCUMULATOR *__restrict mB) {
    hkVector4f angA;
    angA.setMul(angImpulseA, mA->m_invMasses);
    hkVector4f angB;
    angB.setMul(mB->m_invMasses, angImpulseB);

    mA->m_angularVel.add(angA);
    mB->m_angularVel.sub(angB);

    const hkSimdFloat32 massInvA = mA->m_invMasses.template getComponent<3>();
    const hkSimdFloat32 massInvB = mB->m_invMasses.template getComponent<3>();

    hkVector4f linA;
    linA.setMul(massInvA, impulseWs);
    hkVector4f linB;
    linB.setMul(massInvB, impulseWs);

    mA->m_linearVel.add(linA);
    mB->m_linearVel.sub(linB);
}

template <class VELOCITY_ACCUMULATOR>
__forceinline void applyLocalAngularImpulse(const hkVector4f &impulseA, const hkVector4f &impulseB, VELOCITY_ACCUMULATOR *__restrict mA, VELOCITY_ACCUMULATOR *__restrict mB) {
    hkVector4f angA;
    angA.setMul(mA->m_invMasses, impulseA);
    hkVector4f angB;
    angB.setMul(mB->m_invMasses, impulseB);

    mA->m_angularVel.add(angA);
    mB->m_angularVel.add(angB);
}

}  // namespace hkSolver
