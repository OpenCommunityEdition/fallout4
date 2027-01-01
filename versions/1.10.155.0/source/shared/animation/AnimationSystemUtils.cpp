#include "bsmain/xinisetting.h"

namespace {

SettingT<INISettingCollection> bApplyFootSyncVelocityChangeS("bApplyFootSyncVelocityChange:Animation", true);
SettingT<INISettingCollection> fMaxVelocityChangePercentS("fMaxVelocityAdjustPercent:Animation", 0.3f);

}  // namespace

SettingT<INISettingCollection> strPlayerCharacterBehavior1stPGraphPathAddition("strPlayerCharacterBehavior1stPGraphPathAddition:Animation",
    "_1stPerson\\");

SettingT<INISettingCollection> strPlayerCharacterBehavior1stPGraphName("strPlayerCharacterBehavior1stPGraphName:Animation",
    "FirstPersonBase.hkx");
