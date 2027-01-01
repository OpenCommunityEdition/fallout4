#pragma once
#include "havok/physics/constraintsolver/jacobian/hkpjacobianelement.h"

namespace hkSolverExport {

// What is left of the right hand side after the velocities were integrated.
template <class VELOCITY_ACCUMULATOR>
inline const hkSimdFloat32 integrateRhs(const VELOCITY_ACCUMULATOR &mA, const VELOCITY_ACCUMULATOR &mB, const hkp1Lin2AngJacobian *jac, const hkSimdFloat32 &factor, const hkSimdFloat32 &rhs) {
    hkVector4f a;
    a.setMul(jac->m_angular[0], mA.getSumAngularVel());
    hkVector4f d;
    d.setSub(mA.getSumLinearVel(), mB.getSumLinearVel());
    hkVector4f b;
    b.setMul(jac->m_angular[1], mB.getSumAngularVel());
    hkVector4f vel;
    vel.setMul(jac->m_linear0, d);
    b.add(a);
    b.add(vel);
    const hkSimdFloat32 changeRhs = b.horizontalAdd<3>() * factor;
    return rhs - changeRhs;
}

template <class VELOCITY_ACCUMULATOR>
inline const hkSimdFloat32 integrateAngularRhs(const VELOCITY_ACCUMULATOR &mA, const VELOCITY_ACCUMULATOR &mB, const hkp2AngJacobian *jac, const hkSimdFloat32 &factor, const hkSimdFloat32 &rhs) {
    hkVector4f a;
    a.setMul(jac->m_angular[0], mA.getSumAngularVel());
    hkVector4f b;
    b.setMul(jac->m_angular[1], mB.getSumAngularVel());
    hkVector4f vel;
    vel.setAdd(b, a);
    return rhs - vel.horizontalAdd<3>() * factor;
}

}  // namespace hkSolverExport
