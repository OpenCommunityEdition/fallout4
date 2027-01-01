#include "bscore/bstevent.h"
#include "bsmain/xinisetting.h"
#include "bssystem/bstsmartpointer.h"
#include "game/interface/hud/hudevents.h"
#include "game/interface/hud/hudradiationmodel.h"
#include "game/magic/activeeffect.h"

SettingT<INISettingCollection> bAccumulateInstantDamage("bAccumulateInstantDamage:Interface", false);
SettingT<INISettingCollection> uInstantRadiationDisplayDurationMS("uInstantRadiationDisplayDurationMS:Interface", 1000u);
SettingT<INISettingCollection> uRadRadiationSoundFadeMS("uRadRadiationSoundFadeMS:Interface", 250u);
SettingT<INISettingCollection> uRadWarningDisplayTimeMS("uRadWarningDisplayTimeMS:Interface", 1000u);
SettingT<INISettingCollection> uRadiationSoundDurationMS("uRadiationSoundDurationMS:Interface", 2000u);
SettingT<INISettingCollection> fPowerArmorEnvironmentalRadsMultiplier("fPowerArmorEnvironmentalRadsMultiplier:Interface", 5.0f);

bool PlayerRadiationDamageData::operator==(const PlayerRadiationDamageData &arRHS) const {
    return spEffect == arRHS.spEffect;
}

PlayerRadiationDamageData::PlayerRadiationDamageData(const BSTSmartPointer<ActiveEffect, BSTSmartPointerIntrusiveRefCount> &arspEffect) :
                                                     spEffect(arspEffect) {}

void HUDRadiationModel::LogRadiationSources() {}

BSEventNotifyControl HUDRadiationModel::ProcessEvent(const EndLoadGameEvent &arEndLoadGameEvent,
                                                     BSTEventSource<EndLoadGameEvent> *apTEventSource) {
    AcquireActiveRadiationEffects();
    return Continue;
}
