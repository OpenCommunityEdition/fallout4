#include "bsmain/xinisetting.h"
#include "shared/misc/xgamesetting.h"

SettingT<GameSettingCollection> fAutoDoorActivateDistance("fAutoDoorActivateDistance", 350.0f);
SettingT<GameSettingCollection> fAutoDoorDisplayDistance("fAutoDoorDisplayDistance", 700.0f);
SettingT<INISettingCollection> fAutoDoorFadeSecs("fAutoDoorFadeSecs:General", 0.5f);
SettingT<INISettingCollection> fNormalDoorFadeWait("fNormalDoorFadeWait:General", 0.01f);
SettingT<INISettingCollection> fNormalDoorFadeSecs("fNormalDoorFadeSecs:General", 0.4f);
