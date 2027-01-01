#include "bsmain/xinisetting.h"
#include "game/interface/hud/hudexperiencemeter.h"
#include "game/interface/hud/hudmodes.h"
#include "shared/misc/xgamesetting.h"

extern SettingT<GameSettingCollection> sHUDXP;

SettingT<INISettingCollection> bWrapLevelPercentBetween("bWrapLevelPercentBetween:Interface", true);

HUDExperienceMeter::HUDExperienceMeter(const Scaleform::GFx::Value &arFlashObject, const char *apMemberName)
    : HUDComponentBase(arFlashObject, apMemberName, nsHUDModes::QExperienceMeterModesA()), XPLabel(GetMember("xptext")),
      XPBar(GetMember("LevelUPBar")), LevelUpText(GetMember("LeveUpTextClip")), NumberText(GetMember("NumberText")), ShowingSyncedXP(false) {
    XPLabel.SetText(sHUDXP.String());
}

HUDExperienceMeter::~HUDExperienceMeter() {}
