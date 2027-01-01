#include "bsmain/xinisetting.h"
#include "shared/misc/xgamesetting.h"

namespace PowerArmor {

SettingT<INISettingCollection> bPreloadPAEnter("bPreloadPAEnter:GamePlay", true);
SettingT<INISettingCollection> bPreloadPAExit("bPreloadPAExit:GamePlay", true);

}  // namespace PowerArmor

namespace {

SettingT<GameSettingCollection> fPowerArmorLimbDamageFactor("fPowerArmorLimbDamageFactor", 0.25f);
SettingT<GameSettingCollection> fPowerArmorLimbDamageBase("fPowerArmorLimbDamageBase", 0.0f);
SettingT<GameSettingCollection> fPowerArmorLimbArmorFactor("fPowerArmorLimbArmorFactor", 1.0f);
SettingT<GameSettingCollection> fPowerArmorLimbArmorBase("fPowerArmorLimbArmorBase", 0.0f);
SettingT<GameSettingCollection> fPowerArmorLimbArmorDmgReductionExp("fPowerArmorLimbArmorDmgReductionExp", 0.5f);
SettingT<GameSettingCollection> fPowerArmorLimbMinDamageReduction("fPowerArmorLimbMinDamageReduction", 0.01f);
SettingT<GameSettingCollection> fPowerArmorLimbMaxDamageReduction("fPowerArmorLimbMaxDamageReduction", 0.85f);

}  // namespace
