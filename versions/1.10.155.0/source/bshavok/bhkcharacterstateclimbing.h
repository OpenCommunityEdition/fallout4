#pragma once
#include "bshavok/bhkcharacterstate.h"
#include "havok/source/physics/physics/extensions/charactercontrol/statemachine/hknpcharacterstate.h"

class bhkCharacterController;

class bhkCharacterStateClimbing : public bhkCharacterState {
public:
    bhkCharacterStateClimbing();
    virtual hknpCharacterState::hknpCharacterStateType getType() const;
    virtual void Update(bhkCharacterController & arInput);
};
