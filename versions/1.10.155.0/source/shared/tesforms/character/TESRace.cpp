#include "bsmain/xinisetting.h"
#include "shared/misc/xgamesetting.h"

SettingT<INISettingCollection> bValidateStanceData("bValidateStanceData:Animation", false);
SettingT<GameSettingCollection> fDefaultHealth("fDefaultHealth", 50.0f);
SettingT<GameSettingCollection> fDefaultActionPoints("fDefaultActionPoints", 50.0f);
SettingT<GameSettingCollection> fDefaultStamina("fDefaultStamina", 50.0f);
SettingT<GameSettingCollection> fDefaultMass("fDefaultMass", 1.0f);
