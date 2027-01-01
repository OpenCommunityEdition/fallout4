#include "bsmain/xinisetting.h"

SettingT<INISettingCollection> bUseFuzzyPicking("bUseFuzzyPicking:Interface", true);
SettingT<INISettingCollection> fActivatePickRadius_G("fActivatePickRadius:Interface", 16.0f);
SettingT<INISettingCollection> fActivatePickLength_G("fActivatePickLength:Interface", 180.0f);
SettingT<INISettingCollection> fLargeActivatePickLength_G("fLargeActivatePickLength_G:Interface", 500.0f);
SettingT<INISettingCollection> f3rdPersonCameraPickBoost_G("f3rdPersonCameraPickBoost:Interface", 20.0f);
SettingT<INISettingCollection> f3rdPersonCameraBoneHeightMult_G("f3rdPersonCameraBoneHeightMult:Interface", 3.0f);
SettingT<INISettingCollection> iMaxViewCasterPicksFuzzy("iMaxViewCasterPicksFuzzy:Interface", 5);
SettingT<INISettingCollection> iMaxViewCasterPicksHavok("iMaxViewCasterPicksHavok:Interface", 10);
SettingT<INISettingCollection> iMaxViewCasterPicksGamebryo("iMaxViewCasterPicksGamebryo:Interface", 10);
SettingT<INISettingCollection> fMaxActivateHeadingDiff_G("fMaxActivateHeadingDiff:Interface", 0.0f);
SettingT<INISettingCollection> fCommandActivatePickRadius_G("fCommandActivatePickRadius:Interface", 32.0f);
SettingT<INISettingCollection> fMinTerminalActivateDotProduct("fMinTerminalActivateDotProduct:Gameplay", 0.0f);
SettingT<INISettingCollection> fTeammateCommandMenuDegrees("fTeammateCommandMenuDegrees:Combat", 16.0f);
