#include "bsmain/xinisetting.h"
#include "game/ai/actor.h"
#include "game/interface/buildabot.local.h"
#include "shared/animation/bgssynchronizedanimationmanager.local.h"

namespace BuildABot {

ChangeRegistrationForTransformDelta::ChangeRegistrationForTransformDelta(Actor &arActor, bool abRegisterScene) : rActor(arActor), bRegisterScene(abRegisterScene) {}

SettingT<INISettingCollection> fBuildABotMouseRotationScalar("fBuildABotMouseRotationScalar:Interface", 0.1f);

void ShowOriginalMods() {}

}  // namespace BuildABot
