#include "bsmain/xinisetting.h"
#include "game/interface/hud/hudcomponentbase.h"
#include "game/interface/hud/hudradiationmeter.h"

SettingT<INISettingCollection> uRadCounterFadeInDurationMS("uRadCounterFadeInDurationMS:Interface", 100u);
SettingT<INISettingCollection> uRadCounterFadeOutDurationMS("uRadCounterFadeOutDurationMS:Interface", 250u);

void HUDRadiationMeter::UpdateDisplayObject() {
    UpdateRadsCounter();
    HUDComponentBase::UpdateDisplayObject();
}
