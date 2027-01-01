#include "bshavok/bhkcharacterstate.h"
#include "bshavok/bhkcharacterstateonground.h"
#include "bsmain/xinisetting.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/source/physics/physics/extensions/charactercontrol/statemachine/hknpcharacterstate.h"

bhkCharacterStateOnGround::bhkCharacterStateOnGround() : bKillVelocityOnLaunch(true) {}

hknpCharacterState::hknpCharacterStateType bhkCharacterStateOnGround::getType() const {
    return hknpCharacterState::HK_CHARACTER_ON_GROUND;
}

namespace {

SettingT<INISettingCollection> bUseUnsupportedCastS("bUseUnsupportedCast:HAVOK", true);
SettingT<INISettingCollection> fUnsupportedGravMultS("fUnsupportedGravMult:HAVOK", 4.0f);
SettingT<INISettingCollection> fUnsupportCastLengthS("fUnsupportCastLength:HAVOK", 1.0f);

}  // namespace
