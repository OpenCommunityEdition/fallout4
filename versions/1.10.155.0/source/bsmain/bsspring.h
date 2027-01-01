#pragma once

namespace BSSpring {

template <class T>
class SpringState {
    // TODO SpringState: its parameters differ between instantiations
public:
    void Simulate(float afTimeDeltaSec, const T & arTarget);
    void Reset();
    T Position;
    T Velocity;
    float fSpringConstant;
};

}  // namespace BSSpring
