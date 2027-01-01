#pragma once
#include "bshavok/bhkcharacterstate.h"
#include "havok/source/physics/physics/extensions/charactercontrol/statemachine/hknpcharacterstate.h"

class bhkCharacterController;

class bhkCharacterStateOnGround : public bhkCharacterState {
public:
    bhkCharacterStateOnGround();
    virtual hknpCharacterState::hknpCharacterStateType getType() const;
    virtual void Update(bhkCharacterController & arInput);
protected:
    bool bKillVelocityOnLaunch;  // 0x10
};
