#include "bshavok/bhkcharacterstate.h"
#include "bshavok/bhkcharacterstatefloating.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/source/physics/physics/extensions/charactercontrol/statemachine/hknpcharacterstate.h"

bhkCharacterStateFloating::bhkCharacterStateFloating() {}

hknpCharacterState::hknpCharacterStateType bhkCharacterStateFloating::getType() const {
    return hknpCharacterState::HK_CHARACTER_USER_STATE_1;
}
