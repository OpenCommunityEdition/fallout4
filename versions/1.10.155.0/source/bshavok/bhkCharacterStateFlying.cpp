#include "bshavok/bhkcharactercontroller.h"
#include "bshavok/bhkcharacterstateflying.h"
#include "havok/source/physics/physics/extensions/charactercontrol/statemachine/hknpcharacterstate.h"

hknpCharacterState::hknpCharacterStateType bhkCharacterStateFlying::getType() const {
    return hknpCharacterState::HK_CHARACTER_FLYING;
}

void bhkCharacterStateFlying::Update(bhkCharacterController &arInput) {}
