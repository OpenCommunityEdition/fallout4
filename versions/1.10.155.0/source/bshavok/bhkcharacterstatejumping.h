#pragma once
#include "bshavok/bhkcharacterstate.h"
#include "havok/physics/physics/extensions/charactercontrol/statemachine/hknpcharacterstate.h"

class bhkCharacterController;

class bhkCharacterStateJumping : public bhkCharacterState {
public:
    bhkCharacterStateJumping();
    virtual hknpCharacterState::hknpCharacterStateType getType() const;
    virtual void Update(bhkCharacterController &arInput);
};
