#include "bsmain/xinisetting.h"
#include "game/interface/hud/hudcomponentbase.h"
#include "game/interface/hud/hudradiationmeter.h"

extern SettingT<INISettingCollection> uRadCounterFadeInDurationMS;
extern SettingT<INISettingCollection> uRadCounterFadeOutDurationMS;

SettingT<INISettingCollection> uRadCounterFadeInDurationMS("uRadCounterFadeInDurationMS:Interface", 100u);
SettingT<INISettingCollection> uRadCounterFadeOutDurationMS("uRadCounterFadeOutDurationMS:Interface", 250u);

void HUDRadiationMeter::BeginRadiationWarning() {
    SetFadeDurationMS(uRadCounterFadeInDurationMS.UInt());
    EnableWidgetDisplay();
}

void HUDRadiationMeter::OnRadWarningExpired() {
    SetFadeDurationMS(uRadCounterFadeOutDurationMS.UInt());
    DisableWidgetDisplay();
}

void HUDRadiationMeter::UpdateDisplayObject() {
    UpdateRadsCounter();
    HUDComponentBase::UpdateDisplayObject();
}
