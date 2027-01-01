#include "bsmain/xinisetting.h"
#include "game/interface/hud/hudcomponentbase.h"
#include "game/interface/hud/hudmodes.h"
#include "game/interface/hud/hudradiationmeter.h"

extern SettingT<INISettingCollection> uRadCounterFadeInDurationMS;
extern SettingT<INISettingCollection> uRadCounterFadeOutDurationMS;

SettingT<INISettingCollection> uRadCounterFadeInDurationMS("uRadCounterFadeInDurationMS:Interface", 100u);
SettingT<INISettingCollection> uRadCounterFadeOutDurationMS("uRadCounterFadeOutDurationMS:Interface", 250u);

HUDRadiationMeter::HUDRadiationMeter(const Scaleform::GFx::Value &arFlashObject, const char *apMemberName)
    : HUDComponentBase(arFlashObject, apMemberName, nsHUDModes::QRadiationMeterModesA()), RadsNumber_tf(GetMember("RadsNumber_tf")),
      RADS_tf(GetMember("RADS_tf")), RadsIcon_mc(GetMember("RadsIcon_mc")) {
    SetDisplayWarningColor(true);

    ShaderFXObjectsA.Add(&RadsNumber_tf);
    ShaderFXObjectsA.Add(&RADS_tf);
    ShaderFXObjectsA.Add(&RadsIcon_mc);

    RADS_tf.SetText("$RADS");
    RadsNumber_tf.SetText(" ");
}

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
