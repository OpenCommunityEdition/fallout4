#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bsscraparray.h"
#include "bscore/bstscrapset.h"
#include "bsmain/xinisetting.h"
#include "shared/formcomponents/ikeywordformbase.h"
#include "shared/misc/xgamesetting.h"
#include "shared/tesforms/objects/tesobjectweap.local.h"

SettingT<INISettingCollection> bLaserSights("bLaserSights:Combat", false);
SettingT<INISettingCollection> bAimSights("bAimSights:Combat", false);
SettingT<INISettingCollection> bForceNPCsUseAmmo("bForceNPCsUseAmmo:Combat", false);
SettingT<INISettingCollection> f1PArrowTiltUpAngle("f1PArrowTiltUpAngle:Combat", 2.0f);
SettingT<INISettingCollection> f3PArrowTiltUpAngle("f3PArrowTiltUpAngle:Combat", 2.5f);

namespace WeaponUtils { namespace {

CollectCalculationIdentifiers::CollectCalculationIdentifiers(BSTScrapSet<SubgraphIdentifier> &arImportantIdentifiersA, const BSScrapArray<const IKeywordFormBase *> &arRaceKeywordBaseA) : rImportantIdentifiersA(arImportantIdentifiersA), rRaceKeywordBaseA(arRaceKeywordBaseA) {}

}}  // namespace WeaponUtils

namespace WeaponProperties {

SettingT<GameSettingCollection> fPropModScaleWeapfSpeed("fPropModScaleWeapfSpeed", 1.0f);
SettingT<GameSettingCollection> sPropModNameWeapfSpeed("sPropModNameWeapfSpeed", "fSpeed");
SettingT<GameSettingCollection> fPropModScaleWeapfReloadSpeed("fPropModScaleWeapfReloadSpeed", 1.0f);
SettingT<GameSettingCollection> sPropModNameWeapfReloadSpeed("sPropModNameWeapfReloadSpeed", "fReloadSpeed");
SettingT<GameSettingCollection> fPropModScaleWeapfReach("fPropModScaleWeapfReach", 1.0f);
SettingT<GameSettingCollection> sPropModNameWeapfReach("sPropModNameWeapfReach", "fReach");
SettingT<GameSettingCollection> fPropModScaleWeapfMinRange("fPropModScaleWeapfMinRange", 1.0f);
SettingT<GameSettingCollection> sPropModNameWeapfMinRange("sPropModNameWeapfMinRange", "fMinRange");
SettingT<GameSettingCollection> fPropModScaleWeapfMaxRange("fPropModScaleWeapfMaxRange", 1.0f);
SettingT<GameSettingCollection> sPropModNameWeapfMaxRange("sPropModNameWeapfMaxRange", "fMaxRange");
SettingT<GameSettingCollection> fPropModScaleWeapfAttackDelaySec("fPropModScaleWeapfAttackDelaySec", 1.0f);
SettingT<GameSettingCollection> sPropModNameWeapfAttackDelaySec("sPropModNameWeapfAttackDelaySec", "fAttackDelaySec");
SettingT<GameSettingCollection> fPropModScaleWeapfDamageToWeaponMult("fPropModScaleWeapfDamageToWeaponMult", 1.0f);
SettingT<GameSettingCollection> sPropModNameWeapfDamageToWeaponMult("sPropModNameWeapfDamageToWeaponMult", "fDamageToWeaponMult");
SettingT<GameSettingCollection> fPropModScaleWeapfOutOfRangeDamageMult("fPropModScaleWeapfOutOfRangeDamageMult", 1.0f);
SettingT<GameSettingCollection> sPropModNameWeapfOutOfRangeDamageMult("sPropModNameWeapfOutOfRangeDamageMult", "fOutOfRangeDamageMult");
SettingT<GameSettingCollection> fPropModScaleWeapfSecondaryDamage("fPropModScaleWeapfSecondaryDamage", 1.0f);
SettingT<GameSettingCollection> sPropModNameWeapfSecondaryDamage("sPropModNameWeapfSecondaryDamage", "fSecondaryDamage");
SettingT<GameSettingCollection> fPropModScaleWeapfCriticalChargeBonus("fPropModScaleWeapfCriticalChargeBonus", 1.0f);
SettingT<GameSettingCollection> sPropModNameWeapfCriticalChargeBonus("sPropModNameWeapfCriticalChargeBonus", "fCriticalChargeBonus");
SettingT<GameSettingCollection> fPropModScaleWeapeHitBehavior("fPropModScaleWeapeHitBehavior", 1.0f);
SettingT<GameSettingCollection> sPropModNameWeapeHitBehavior("sPropModNameWeapeHitBehavior", "eHitBehavior");
SettingT<GameSettingCollection> fPropModScaleWeapusRank("fPropModScaleWeapusRank", 1.0f);
SettingT<GameSettingCollection> sPropModNameWeapusRank("sPropModNameWeapusRank", "usRank");
SettingT<GameSettingCollection> fPropModScaleWeapusAmmoCapacity("fPropModScaleWeapusAmmoCapacity", 1.0f);
SettingT<GameSettingCollection> sPropModNameWeapusAmmoCapacity("sPropModNameWeapusAmmoCapacity", "usAmmoCapacity");
SettingT<GameSettingCollection> fPropModScaleWeapfCriticalDamageMult("fPropModScaleWeapfCriticalDamageMult", 1.0f);
SettingT<GameSettingCollection> sPropModNameWeapfCriticalDamageMult("sPropModNameWeapfCriticalDamageMult", "fCriticalDamageMult");
SettingT<GameSettingCollection> fPropModScaleWeapeType("fPropModScaleWeapeType", 1.0f);
SettingT<GameSettingCollection> sPropModNameWeapeType("sPropModNameWeapeType", "eType");
SettingT<GameSettingCollection> fPropModScaleWeapusAttackDamage("fPropModScaleWeapusAttackDamage", 1.0f);
SettingT<GameSettingCollection> sPropModNameWeapusAttackDamage("sPropModNameWeapusAttackDamage", "usAttackDamage");
SettingT<GameSettingCollection> fPropModScaleWeapuiValue("fPropModScaleWeapuiValue", 1.0f);
SettingT<GameSettingCollection> sPropModNameWeapuiValue("sPropModNameWeapuiValue", "uiValue");
SettingT<GameSettingCollection> fPropModScaleWeapfWeight("fPropModScaleWeapfWeight", 1.0f);
SettingT<GameSettingCollection> sPropModNameWeapfWeight("sPropModNameWeapfWeight", "fWeight");
SettingT<GameSettingCollection> fPropModScaleWeapfAimModelMinConeDegrees("fPropModScaleWeapfAimModelMinConeDegrees", 1.0f);

SettingT<GameSettingCollection> sPropModNameWeapfAimModelMinConeDegrees("sPropModNameWeapfAimModelMinConeDegrees",
    "fAimModelMinConeDegrees");

SettingT<GameSettingCollection> fPropModScaleWeapfAimModelMaxConeDegrees("fPropModScaleWeapfAimModelMaxConeDegrees", 1.0f);

SettingT<GameSettingCollection> sPropModNameWeapfAimModelMaxConeDegrees("sPropModNameWeapfAimModelMaxConeDegrees",
    "fAimModelMaxConeDegrees");

SettingT<GameSettingCollection> fPropModScaleWeapfAimModelConeIncreasePerShot("fPropModScaleWeapfAimModelConeIncreasePerShot", 1.0f);

SettingT<GameSettingCollection> sPropModNameWeapfAimModelConeIncreasePerShot("sPropModNameWeapfAimModelConeIncreasePerShot",
    "fAimModelConeIncreasePerShot");

SettingT<GameSettingCollection> fPropModScaleWeapfAimModelConeDecreasePerSec("fPropModScaleWeapfAimModelConeDecreasePerSec", 1.0f);

SettingT<GameSettingCollection> sPropModNameWeapfAimModelConeDecreasePerSec("sPropModNameWeapfAimModelConeDecreasePerSec",
    "fAimModelConeDecreasePerSec");

SettingT<GameSettingCollection> fPropModScaleWeapuAimModelConeDecreaseDelayMs("fPropModScaleWeapuAimModelConeDecreaseDelayMs", 1.0f);

SettingT<GameSettingCollection> sPropModNameWeapuAimModelConeDecreaseDelayMs("sPropModNameWeapuAimModelConeDecreaseDelayMs",
    "uAimModelConeDecreaseDelayMs");

SettingT<GameSettingCollection> fPropModScaleWeapfAimModelConeSneakMultiplier("fPropModScaleWeapfAimModelConeSneakMultiplier", 1.0f);

SettingT<GameSettingCollection> sPropModNameWeapfAimModelConeSneakMultiplier("sPropModNameWeapfAimModelConeSneakMultiplier",
    "fAimModelConeSneakMultiplier");

SettingT<GameSettingCollection> fPropModScaleWeapfAimModelRecoilDiminishSpringForce("fPropModScaleWeapfAimModelRecoilDiminishSpringForce",
    1.0f);

SettingT<GameSettingCollection> sPropModNameWeapfAimModelRecoilDiminishSpringForce("sPropModNameWeapfAimModelRecoilDiminishSpringForce",
    "fAimModelRecoilDiminishSpringForce");

SettingT<GameSettingCollection> fPropModScaleWeapfAimModelRecoilDiminishSightsMult("fPropModScaleWeapfAimModelRecoilDiminishSightsMult",
    1.0f);

SettingT<GameSettingCollection> sPropModNameWeapfAimModelRecoilDiminishSightsMult("sPropModNameWeapfAimModelRecoilDiminishSightsMult",
    "fAimModelRecoilDiminishSightsMult");

SettingT<GameSettingCollection> fPropModScaleWeapfAimModelRecoilMaxDegPerShot("fPropModScaleWeapfAimModelRecoilMaxDegPerShot", 1.0f);

SettingT<GameSettingCollection> sPropModNameWeapfAimModelRecoilMaxDegPerShot("sPropModNameWeapfAimModelRecoilMaxDegPerShot",
    "fAimModelRecoilMaxDegPerShot");

SettingT<GameSettingCollection> fPropModScaleWeapfAimModelRecoilMinDegPerShot("fPropModScaleWeapfAimModelRecoilMinDegPerShot", 1.0f);

SettingT<GameSettingCollection> sPropModNameWeapfAimModelRecoilMinDegPerShot("sPropModNameWeapfAimModelRecoilMinDegPerShot",
    "fAimModelRecoilMinDegPerShot");

SettingT<GameSettingCollection> fPropModScaleWeapfAimModelRecoilHipMult("fPropModScaleWeapfAimModelRecoilHipMult", 1.0f);
SettingT<GameSettingCollection> sPropModNameWeapfAimModelRecoilHipMult("sPropModNameWeapfAimModelRecoilHipMult", "fAimModelRecoilHipMult");
SettingT<GameSettingCollection> fPropModScaleWeapuAimModelRecoilShotsForRunaway("fPropModScaleWeapuAimModelRecoilShotsForRunaway", 1.0f);

SettingT<GameSettingCollection> sPropModNameWeapuAimModelRecoilShotsForRunaway("sPropModNameWeapuAimModelRecoilShotsForRunaway",
    "uAimModelRecoilShotsForRunaway");

SettingT<GameSettingCollection> fPropModScaleWeapfAimModelRecoilArcDeg("fPropModScaleWeapfAimModelRecoilArcDeg", 1.0f);
SettingT<GameSettingCollection> sPropModNameWeapfAimModelRecoilArcDeg("sPropModNameWeapfAimModelRecoilArcDeg", "fAimModelRecoilArcDeg");
SettingT<GameSettingCollection> fPropModScaleWeapfAimModelRecoilArcRotateDeg("fPropModScaleWeapfAimModelRecoilArcRotateDeg", 1.0f);

SettingT<GameSettingCollection> sPropModNameWeapfAimModelRecoilArcRotateDeg("sPropModNameWeapfAimModelRecoilArcRotateDeg",
    "fAimModelRecoilArcRotateDeg");

SettingT<GameSettingCollection> fPropModScaleWeapfAimModelConeIronSightsMultiplier("fPropModScaleWeapfAimModelConeIronSightsMultiplier",
    1.0f);

SettingT<GameSettingCollection> sPropModNameWeapfAimModelConeIronSightsMultiplier("sPropModNameWeapfAimModelConeIronSightsMultiplier",
    "fAimModelConeIronSightsMultiplier");

SettingT<GameSettingCollection> fPropModScaleWeapfAimModelBaseStability("fPropModScaleWeapfAimModelBaseStability", 1.0f);
SettingT<GameSettingCollection> sPropModNameWeapfAimModelBaseStability("sPropModNameWeapfAimModelBaseStability", "fAimModelBaseStability");
SettingT<GameSettingCollection> fPropModScaleWeapfFOVMult("fPropModScaleWeapfFOVMult", 1.0f);
SettingT<GameSettingCollection> sPropModNameWeapfFOVMult("sPropModNameWeapfFOVMult", "fFOVMult");
SettingT<GameSettingCollection> fPropModScaleWeapfFireSeconds("fPropModScaleWeapfFireSeconds", 1.0f);
SettingT<GameSettingCollection> sPropModNameWeapfFireSeconds("sPropModNameWeapfFireSeconds", "fFireSeconds");
SettingT<GameSettingCollection> fPropModScaleWeapfSightedTransitionSeconds("fPropModScaleWeapfSightedTransitionSeconds", 1.0f);

SettingT<GameSettingCollection> sPropModNameWeapfSightedTransitionSeconds("sPropModNameWeapfSightedTransitionSeconds",
    "fSightedTransitionSeconds");

SettingT<GameSettingCollection> fPropModScaleWeapcNumProjectiles("fPropModScaleWeapcNumProjectiles", 1.0f);
SettingT<GameSettingCollection> sPropModNameWeapcNumProjectiles("sPropModNameWeapcNumProjectiles", "cNumProjectiles");
SettingT<GameSettingCollection> fPropModScaleWeappAttackSound("fPropModScaleWeappAttackSound", 1.0f);
SettingT<GameSettingCollection> sPropModNameWeappAttackSound("sPropModNameWeappAttackSound", "pAttackSound");
SettingT<GameSettingCollection> fPropModScaleWeappAttackSound2D("fPropModScaleWeappAttackSound2D", 1.0f);
SettingT<GameSettingCollection> sPropModNameWeappAttackSound2D("sPropModNameWeappAttackSound2D", "pAttackSound2D");
SettingT<GameSettingCollection> fPropModScaleWeappAttackLoop("fPropModScaleWeappAttackLoop", 1.0f);
SettingT<GameSettingCollection> sPropModNameWeappAttackLoop("sPropModNameWeappAttackLoop", "pAttackLoop");
SettingT<GameSettingCollection> fPropModScaleWeappAttackFailSound("fPropModScaleWeappAttackFailSound", 1.0f);
SettingT<GameSettingCollection> sPropModNameWeappAttackFailSound("sPropModNameWeappAttackFailSound", "pAttackFailSound");
SettingT<GameSettingCollection> fPropModScaleWeappIdleSound("fPropModScaleWeappIdleSound", 1.0f);
SettingT<GameSettingCollection> sPropModNameWeappIdleSound("sPropModNameWeappIdleSound", "pIdleSound");
SettingT<GameSettingCollection> fPropModScaleWeappEquipSound("fPropModScaleWeappEquipSound", 1.0f);
SettingT<GameSettingCollection> sPropModNameWeappEquipSound("sPropModNameWeappEquipSound", "pEquipSound");
SettingT<GameSettingCollection> fPropModScaleWeappUnEquipSound("fPropModScaleWeappUnEquipSound", 1.0f);
SettingT<GameSettingCollection> sPropModNameWeappUnEquipSound("sPropModNameWeappUnEquipSound", "pUnEquipSound");
SettingT<GameSettingCollection> fPropModScaleWeappFastEquipSound("fPropModScaleWeappFastEquipSound", 1.0f);
SettingT<GameSettingCollection> sPropModNameWeappFastEquipSound("sPropModNameWeappFastEquipSound", "pFastEquipSound");
SettingT<GameSettingCollection> fPropModScaleWeappImpactDataSet("fPropModScaleWeappImpactDataSet", 1.0f);
SettingT<GameSettingCollection> sPropModNameWeappImpactDataSet("sPropModNameWeappImpactDataSet", "pImpactDataSet");
SettingT<GameSettingCollection> fPropModScaleWeappAmmo("fPropModScaleWeappAmmo", 1.0f);
SettingT<GameSettingCollection> sPropModNameWeappAmmo("sPropModNameWeappAmmo", "pAmmo");
SettingT<GameSettingCollection> fPropModScaleWeappNPCAddAmmoList("fPropModScaleWeappNPCAddAmmoList", 1.0f);
SettingT<GameSettingCollection> sPropModNameWeappNPCAddAmmoList("sPropModNameWeappNPCAddAmmoList", "pNPCAddAmmoList");
SettingT<GameSettingCollection> fPropModScaleWeappEquipSlot("fPropModScaleWeappEquipSlot", 1.0f);
SettingT<GameSettingCollection> sPropModNameWeappEquipSlot("sPropModNameWeappEquipSlot", "pEquipSlot");
SettingT<GameSettingCollection> fPropModScaleWeappEffect("fPropModScaleWeappEffect", 1.0f);
SettingT<GameSettingCollection> sPropModNameWeappEffect("sPropModNameWeappEffect", "pEffect");
SettingT<GameSettingCollection> fPropModScaleWeapeSoundLevel("fPropModScaleWeapeSoundLevel", 1.0f);
SettingT<GameSettingCollection> sPropModNameWeapeSoundLevel("sPropModNameWeapeSoundLevel", "eSoundLevel");
SettingT<GameSettingCollection> sPropModNameWeapEnchantment("sPropModNameWeapEnchantment", "Enchantment");
SettingT<GameSettingCollection> fPropModScaleWeapfSoundLevelMult("fPropModScaleWeapfSoundLevelMult", 1.0f);
SettingT<GameSettingCollection> sPropModNameWeapfSoundLevelMult("sPropModNameWeapfSoundLevelMult", "fSoundLevelMult");
SettingT<GameSettingCollection> fPropModScaleWeapcAccuracyBonus("fPropModScaleWeapcAccuracyBonus", 1.0f);
SettingT<GameSettingCollection> sPropModNameWeapcAccuracyBonus("sPropModNameWeapcAccuracyBonus", "cAccuracyBonus");
SettingT<GameSettingCollection> fPropModScaleWeapfAttackSeconds("fPropModScaleWeapfAttackSeconds", 1.0f);
SettingT<GameSettingCollection> sPropModNameWeapfAttackSeconds("sPropModNameWeapfAttackSeconds", "fAttackSeconds");
SettingT<GameSettingCollection> fPropModScaleWeapfAttackActionPointCost("fPropModScaleWeapfAttackActionPointCost", 1.0f);
SettingT<GameSettingCollection> sPropModNameWeapfAttackActionPointCost("sPropModNameWeapfAttackActionPointCost", "fAttackActionPointCost");
SettingT<GameSettingCollection> fPropModScaleWeapfFullPowerSeconds("fPropModScaleWeapfFullPowerSeconds", 1.0f);
SettingT<GameSettingCollection> sPropModNameWeapfFullPowerSeconds("sPropModNameWeapfFullPowerSeconds", "fFullPowerSeconds");
SettingT<GameSettingCollection> fPropModScaleWeapfMinPowerPerShot("fPropModScaleWeapfMinPowerPerShot", 1.0f);
SettingT<GameSettingCollection> sPropModNameWeapfMinPowerPerShot("sPropModNameWeapfMinPowerPerShot", "fMinPowerPerShot");
SettingT<GameSettingCollection> fPropModScaleWeapeStaggerValue("fPropModScaleWeapeStaggerValue", 1.0f);
SettingT<GameSettingCollection> sPropModNameWeapeStaggerValue("sPropModNameWeapeStaggerValue", "eStaggerValue");
SettingT<GameSettingCollection> fPropModScaleWeapfColorRemappingIndex("fPropModScaleWeapfColorRemappingIndex", 1.0f);
SettingT<GameSettingCollection> sPropModNameWeapfColorRemappingIndex("sPropModNameWeapfColorRemappingIndex", "fColorRemappingIndex");

}  // namespace WeaponProperties

SettingT<GameSettingCollection> fCombatSneakHandMult("fCombatSneakHandMult", 1.0f);
SettingT<GameSettingCollection> fCombatSneak1HSwordMult("fCombatSneak1HSwordMult", 2.0f);
SettingT<GameSettingCollection> fCombatSneak1HDaggerMult("fCombatSneak1HDaggerMult", 2.0f);
SettingT<GameSettingCollection> fCombatSneak1HAxeMult("fCombatSneak1HAxeMult", 2.0f);
SettingT<GameSettingCollection> fCombatSneak1HMaceMult("fCombatSneak1HMaceMult", 2.0f);
SettingT<GameSettingCollection> fCombatSneak2HSwordMult("fCombatSneak2HSwordMult", 1.0f);
SettingT<GameSettingCollection> fCombatSneak2HAxeMult("fCombatSneak2HAxeMult", 1.0f);
SettingT<GameSettingCollection> fCombatSneakBowMult("fCombatSneakBowMult", 2.0f);
SettingT<GameSettingCollection> fCombatSneakStaffMult("fCombatSneakStaffMult", 1.0f);
SettingT<GameSettingCollection> fCombatSneakGunMult("fCombatSneakGunMult", 2.0f);
SettingT<GameSettingCollection> fCombatSneakGrenadeMult("fCombatSneakGrenadeMult", 2.0f);
SettingT<GameSettingCollection> fCombatSneakMineMult("fCombatSneakMineMult", 2.0f);
SettingT<GameSettingCollection> fStaggerDaggerAR("fStaggerDaggerAR", 5.0f);
SettingT<GameSettingCollection> fStagger1WeapAR("fStagger1WeapAR", 10.0f);
SettingT<GameSettingCollection> fStagger2WeapAR("fStagger2WeapAR", 15.0f);
SettingT<GameSettingCollection> fStaggerBowAR("fStaggerBowAR", 5.0f);
