#include "bsmain/setting.h"
#include "shared/ai/actionpoints.h"
#include "shared/misc/xgamesetting.h"

extern SettingT<GameSettingCollection> fActionPointsRestoreRate;

SettingT<GameSettingCollection> fActionPointsAttackUnarmed("fActionPointsAttackUnarmed", 1.0f);
SettingT<GameSettingCollection> fActionPointsAttackOneHandMelee("fActionPointsAttackOneHandMelee", 1.0f);
SettingT<GameSettingCollection> fActionPointsAttackTwoHandMelee("fActionPointsAttackTwoHandMelee", 1.0f);
SettingT<GameSettingCollection> fActionPointsAttackMagic("fActionPointsAttackMagic", 1.0f);
SettingT<GameSettingCollection> fActionPointsAttackRanged("fActionPointsAttackRanged", 20.0f);
SettingT<GameSettingCollection> fActionPointsReload("fActionPointsReload", 10.0f);
SettingT<GameSettingCollection> fActionPointsSwitchWeapon("fActionPointsSwitchWeapon", 1.0f);
SettingT<GameSettingCollection> fActionPointsToggleWeaponDrawn("fActionPointsToggleWeaponDrawn", 1.0f);
SettingT<GameSettingCollection> fActionPointsHeal("fActionPointsHeal", 1.0f);
SettingT<GameSettingCollection> fActionPointsPowerAttackMult("fActionPointsPowerAttackMult", 1.5f);
SettingT<GameSettingCollection> fActionPointsRunAndGunMult("fActionPointsRunAndGunMult", 0.5f);
SettingT<GameSettingCollection> fActionPointsVATSMeleeMult("fActionPointsVATSMeleeMult", 5.0f);
SettingT<GameSettingCollection> fActionPointsRestoreRate("fActionPointsRestoreRate", 1.0f);

float ActionPoints::GetActionPointsRestoreRate() {
    return fActionPointsRestoreRate.Float();
}
