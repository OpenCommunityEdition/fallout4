#include "bshavok/bhkcharacterstate.h"
#include "bshavok/bhkcharacterstateinair.h"
#include "bsmain/xinisetting.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/source/physics/physics/extensions/charactercontrol/statemachine/hknpcharacterstate.h"

namespace {

SettingT<INISettingCollection> fInAirFallingCharGravityMult("fInAirFallingCharGravityMult:Havok", 1.85f);

}  // namespace

bhkCharacterStateInAir::bhkCharacterStateInAir() : fMaxVelocityDelta(2000.0f) {}

hknpCharacterState::hknpCharacterStateType bhkCharacterStateInAir::getType() const {
    return hknpCharacterState::HK_CHARACTER_IN_AIR;
}
