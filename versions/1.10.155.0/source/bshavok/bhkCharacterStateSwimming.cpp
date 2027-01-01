#include "bshavok/bhkcharacterstate.h"
#include "bshavok/bhkcharacterstateswimming.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/source/physics/physics/extensions/charactercontrol/statemachine/hknpcharacterstate.h"

bhkCharacterStateSwimming::bhkCharacterStateSwimming() {}

hknpCharacterState::hknpCharacterStateType bhkCharacterStateSwimming::getType() const {
    return hknpCharacterState::HK_CHARACTER_USER_STATE_0;
}
