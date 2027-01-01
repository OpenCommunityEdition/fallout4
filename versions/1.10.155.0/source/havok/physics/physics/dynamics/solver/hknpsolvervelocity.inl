#pragma once

template <int T> class hkMxVector;

namespace hknpSolverVelocity_Implementation {

template <class T, class U>
struct GetAngularVelocityAction1 {
    GetAngularVelocityAction1(const T *velocities, hkMxVector<4> &angVelsOut);
    const T *m_velocities;
    hkMxVector<4> &m_angVelsOut;
};

template <class T, class U>
struct GetVelocitiesAction2 {
    GetVelocitiesAction2(const T **velocities, U &linVelsOut, U &angVelsOut);
    const T **m_velocities;
    U &m_linVelsOut;
    U &m_angVelsOut;
};

template <class T, class U>
struct SetVelocitiesAction2 {
    SetVelocitiesAction2(T **velocitiesOut, const U &linVels, const U &angVels);
    T **m_velocitiesOut;
    const U &m_linVels;
    const U &m_angVels;
};

template <class T, class U>
struct GetAllAction2 {
    GetAllAction2(const T **velocities, U &linVelsOut, U &angVelsOut, U &invInertiasOut);
    const T **m_velocities;
    U &m_linVelsOut;
    U &m_angVelsOut;
    U &m_invInertiasOut;
};

}  // namespace hknpSolverVelocity_Implementation
