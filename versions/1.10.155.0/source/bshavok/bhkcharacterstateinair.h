#pragma once
#include "bshavok/bhkcharacterstate.h"
#include "havok/source/physics/physics/extensions/charactercontrol/statemachine/hknpcharacterstate.h"

class bhkCharacterController;

class bhkCharacterStateInAir : public bhkCharacterState {
public:
    bhkCharacterStateInAir();
    virtual hknpCharacterState::hknpCharacterStateType getType() const;
    virtual void Update(bhkCharacterController & arInput);
protected:
    float GetMaxVel();
    void SetMaxVel(float);
    float fMaxVelocityDelta;  // 0x10
};
