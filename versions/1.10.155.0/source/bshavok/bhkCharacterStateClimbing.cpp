#include "bshavok/bhkcharacterstateclimbing.h"
#include "havok/source/physics/physics/extensions/charactercontrol/statemachine/hknpcharacterstate.h"

hknpCharacterState::hknpCharacterStateType bhkCharacterStateClimbing::getType() const {
    return hknpCharacterState::HK_CHARACTER_CLIMBING;
}
