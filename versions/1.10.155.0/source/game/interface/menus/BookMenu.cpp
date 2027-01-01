#include "bsmain/xinisetting.h"
#include "game/interface/menus/bookmenu.local.h"

SettingT<INISettingCollection> fBookPosHeightPercentage("fBookPosHeightPercentage:Interface", 0.5f);
SettingT<INISettingCollection> fBookPosWidthPercentage("fBookPosWidthPercentage:Interface", 0.5f);
SettingT<INISettingCollection> fBookDistance("fBookDistance:Interface", 110.0f);
SettingT<INISettingCollection> fNoteDistance("fNoteDistance:Interface", 36.0f);
SettingT<INISettingCollection> fBookOpenTime("fBookOpenTime:Interface", 1000.0f);
SettingT<INISettingCollection> fBookXRotation("fBookXRotation:Interface", -25.0f);
SettingT<INISettingCollection> fBookMenuLightPosX("fBookMenuLightPosX:Interface", 0.0f);
SettingT<INISettingCollection> fBookMenuLightPosY("fBookMenuLightPosY:Interface", 0.0f);
SettingT<INISettingCollection> fBookMenuLightPosZ("fBookMenuLightPosZ:Interface", 80.0f);
SettingT<INISettingCollection> fBookMenuLightDiffuseX("fBookMenuLightDiffuseX:Interface", 1.0f);
SettingT<INISettingCollection> fBookMenuLightDiffuseY("fBookMenuLightDiffuseY:Interface", 1.0f);
SettingT<INISettingCollection> fBookMenuLightDiffuseZ("fBookMenuLightDiffuseZ:Interface", 1.0f);
SettingT<INISettingCollection> fBookMenuLightSpecularX("fBookMenuLightSpecularX:Interface", 650.0f);
SettingT<INISettingCollection> fBookMenuLightSpecularY("fBookMenuLightSpecularY:Interface", 0.0f);
SettingT<INISettingCollection> fBookMenuLightSpecularZ("fBookMenuLightSpecularZ:Interface", 0.0f);
SettingT<INISettingCollection> fBookMenuLightDimmerVal("fBookMenuLightDimmerVal:Interface", 1.33f);

namespace {

bool LocationRotationInterpolator::GetFinished() {
    return bFinished;
}

}  // namespace
