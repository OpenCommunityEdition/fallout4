#include "bsmain/setting.h"
#include "shared/ai/actionpoints.h"
#include "shared/misc/xgamesetting.h"
#include "shared/tesforms/objects/tesobjectweapdef.h"

extern SettingT<GameSettingCollection> *pActionPointsMap[12];
extern SettingT<GameSettingCollection> fActionPointsRestoreRate;

#ifdef BETAVERSION
extern const char *pActionPointsString[12];
#endif

SettingT<GameSettingCollection> fActionPointsAttackUnarmed("fActionPointsAttackUnarmed", 1.0f);
SettingT<GameSettingCollection> fActionPointsAttackOneHandMelee("fActionPointsAttackOneHandMelee", 1.0f);
SettingT<GameSettingCollection> fActionPointsAttackTwoHandMelee("fActionPointsAttackTwoHandMelee", 1.0f);
SettingT<GameSettingCollection> fActionPointsAttackMagic("fActionPointsAttackMagic", 1.0f);
SettingT<GameSettingCollection> fActionPointsAttackRanged("fActionPointsAttackRanged", 20.0f);
SettingT<GameSettingCollection> fActionPointsReload("fActionPointsReload", 10.0f);
SettingT<GameSettingCollection> fActionPointsSwitchWeapon("fActionPointsSwitchWeapon", 1.0f);
SettingT<GameSettingCollection> fActionPointsToggleWeaponDrawn("fActionPointsToggleWeaponDrawn", 1.0f);
SettingT<GameSettingCollection> fActionPointsHeal("fActionPointsHeal", 1.0f);

ActionPoints::Action ActionPoints::GetAttackAction(WEAPON_TYPE aeWeaponType) {
    if (static_cast<unsigned int>(aeWeaponType) <= 11) {
        switch (aeWeaponType) {
        case WEAPON_HAND_TO_HAND:
            return ACTION_ATTACK_UNARMED;
        case WEAPON_TWO_HAND_SWORD:
        case WEAPON_TWO_HAND_AXE:
            return ACTION_ATTACK_TWO_HAND_MELEE;
        case WEAPON_BOW:
        case WEAPON_GUN:
            return ACTION_ATTACK_RANGED;
        default:
            return ACTION_ATTACK_ONE_HAND_MELEE;
        }
    }
    return ACTION_COUNT;
}

float ActionPoints::GetBaseActionPoints(ActionPoints::Action aeAction) {
    if (static_cast<unsigned int>(aeAction) <= 11)
        return pActionPointsMap[aeAction]->uValue.f;
    return 0.0f;
}

SettingT<GameSettingCollection> fActionPointsPowerAttackMult("fActionPointsPowerAttackMult", 1.5f);
SettingT<GameSettingCollection> fActionPointsRunAndGunMult("fActionPointsRunAndGunMult", 0.5f);
SettingT<GameSettingCollection> fActionPointsVATSMeleeMult("fActionPointsVATSMeleeMult", 5.0f);

float ActionPoints::GetActionPoints(ActionPoints::Action aeAction, bool abVATS, bool abSpecialAttack) {
    float fresult = 0.0f;
    if (static_cast<unsigned int>(aeAction) <= 11)
        fresult = pActionPointsMap[aeAction]->uValue.f;
    return AdjustActionPoints(aeAction, fresult, abVATS, abSpecialAttack);
}

SettingT<GameSettingCollection> fActionPointsRestoreRate("fActionPointsRestoreRate", 1.0f);

float ActionPoints::GetActionPointsRestoreRate() {
    return fActionPointsRestoreRate.Float();
}

#ifdef BETAVERSION
const char *ActionPoints::GetActionPointsString(ActionPoints::Action aeAction) {
    return pActionPointsString[aeAction];
}
#endif

bool ActionPoints::IsAttackAction(ActionPoints::Action aeAction) {
    return static_cast<unsigned int>(aeAction) <= 4;
}

bool ActionPoints::IsMeleeAttackAction(ActionPoints::Action aeAction) {
    return static_cast<unsigned int>(aeAction) <= 2;
}
