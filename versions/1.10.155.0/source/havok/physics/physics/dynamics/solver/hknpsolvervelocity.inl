#pragma once

template <int T> class hkMxVector;

namespace hknpSolverVelocity_Implementation {

template <class T, class U>
struct GetAngularVelocityAction1 {
    GetAngularVelocityAction1(const T * velocities, hkMxVector<4> & angVelsOut);
    const T * m_velocities;
    hkMxVector<4> & m_angVelsOut;
};

template <class T, class U>
struct GetVelocitiesAction2 {
    // TODO GetVelocitiesAction2: DEPENDENT GetVelocitiesAction2(const T **, U &, U &)
    const T ** m_velocities;
    U & m_linVelsOut;
    U & m_angVelsOut;
};

template <class T, class U>
struct SetVelocitiesAction2 {
    // TODO SetVelocitiesAction2: DEPENDENT SetVelocitiesAction2(T **, const U &, const U &)
    T ** m_velocitiesOut;
    const U & m_linVels;
    const U & m_angVels;
};

template <class T, class U>
struct GetAllAction2 {
    // TODO GetAllAction2: DEPENDENT GetAllAction2(const T **, U &, U &, U &)
    const T ** m_velocities;
    U & m_linVelsOut;
    U & m_angVelsOut;
    U & m_invInertiasOut;
};

}  // namespace hknpSolverVelocity_Implementation
