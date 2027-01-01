#include "bshavok/bhkcharacterstate.h"
#include "bshavok/bhkcharacterstatejumping.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/source/physics/physics/extensions/charactercontrol/statemachine/hknpcharacterstate.h"

bhkCharacterStateJumping::bhkCharacterStateJumping() {}

hknpCharacterState::hknpCharacterStateType bhkCharacterStateJumping::getType() const {
    return hknpCharacterState::HK_CHARACTER_JUMPING;
}
