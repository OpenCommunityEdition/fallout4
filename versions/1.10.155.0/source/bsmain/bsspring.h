#pragma once
#include "gamebryo/corelibs/nimain/nipoint2.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include <math.h>

namespace BSSpring {

// A critically damped spring that pulls Position to a target.
template <class T>
class SpringState {
public:
    SpringState() { Reset(); }

    void Simulate(float afTimeDeltaSec, const T &arTarget) {
        T delta = Position - arTarget;
        float fomega = sqrtf(fSpringConstant);
        float fdecay = expf(-fomega * afTimeDeltaSec);
        T newPosition = (delta + (Velocity + delta * fomega) * afTimeDeltaSec) * fdecay;
        T newVelocity = (Velocity - (Velocity * fomega + delta * fSpringConstant) * afTimeDeltaSec) * fdecay;
        Velocity = newVelocity;
        Position = arTarget + newPosition;
    }

    void Reset();

    T Position;
    T Velocity;
    float fSpringConstant;
};

template <> inline void SpringState<float>::Reset() {
    Position = 0.0f;
    Velocity = 0.0f;
    fSpringConstant = 1.0f;
}

template <> inline void SpringState<NiPoint2>::Reset() {
    Position = NiPoint2::ZERO;
    Velocity = NiPoint2::ZERO;
    fSpringConstant = 1.0f;
}

template <> inline void SpringState<NiPoint3>::Reset() {
    Position = NiPoint3::ZERO;
    Velocity = NiPoint3::ZERO;
    fSpringConstant = 1.0f;
}

}  // namespace BSSpring
