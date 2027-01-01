#include "bsmain/xinisetting.h"
#include "game/interface/hud/hudfatiguewarning.h"
#include "game/interface/hud/hudmodes.h"
#include "shared/misc/xgamesetting.h"

extern SettingT<GameSettingCollection> sFatigueWarningString;

SettingT<INISettingCollection> uFatigueWarningDisplayDurationMS("uFatigueWarningDisplayDurationMS:Interface", 1000u);

HUDFatigueWarning::HUDFatigueWarning(const Scaleform::GFx::Value &arFlashObject, const char *apMemberName)
    : HUDComponentBase(arFlashObject, apMemberName, nsHUDModes::QActionPointsMeterModesA()), FatigueWarning_tf(GetMember("FatigueWarning_tf")),
      FatigueHead_mc(GetMember("FatigueHead_mc")) {
    SetDisplayWarningColor(true);

    ShaderFXObjectsA.Add(&FatigueWarning_tf);
    ShaderFXObjectsA.Add(&FatigueHead_mc);

    FatigueWarning_tf.SetText(sFatigueWarningString.String());
}
