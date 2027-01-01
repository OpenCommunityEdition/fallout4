#include "bsmain/xinisetting.h"
#include "shared/misc/xgamesetting.h"

SettingT<INISettingCollection> uAmmoWeightPrecision("uAmmoWeightPrecision:Interface", 3u);
SettingT<GameSettingCollection> fItemCompare_Worse3Ratio("fItemCompare_Worse3Ratio", 0.6f);
SettingT<GameSettingCollection> fItemCompare_Worse2Ratio("fItemCompare_Worse2Ratio", 0.8f);
SettingT<GameSettingCollection> fItemCompare_Worse1Ratio("fItemCompare_Worse1Ratio", 1.0f);
SettingT<GameSettingCollection> fItemCompare_Better3Ratio("fItemCompare_Better3Ratio", 1.4f);
SettingT<GameSettingCollection> fItemCompare_Better2Ratio("fItemCompare_Better2Ratio", 1.2f);
SettingT<GameSettingCollection> fItemCompare_Better1Ratio("fItemCompare_Better1Ratio", 1.0f);
