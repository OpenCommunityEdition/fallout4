#include "bscore/bssimplelist.h"
#include "bsmain/xinisetting.h"
#include "game/ai/combat/vats.h"
#include "game/ai/combat/vats.local.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "shared/magic/magicitem.h"
#include "shared/tesforms/gameplay/bgscamerapath.h"
#include "shared/tesforms/gameplay/bgscamerashot.h"

SettingT<INISettingCollection> fVATSPathGenTimeMax("fVATSPathGenTimeMax:VATS", 1.0f);
SettingT<INISettingCollection> bVATSDisable("bVATSDisable:VATS", true);
SettingT<INISettingCollection> bVATSForceRanged("bVATSForceRanged:VATS", false);
SettingT<INISettingCollection> bVATSMultipleCombatants("bVATSMultipleCombatants:VATS", false);
SettingT<INISettingCollection> bVATSAllowNoKill("bVATSAllowNoKill:VATS", false);
SettingT<INISettingCollection> bVATSIgnoreProjectileTest("bVATSIgnoreProjectileTest:VATS", false);
SettingT<INISettingCollection> bVATSRangedSelective("bVATSRangedSelective:VATS", true);
SettingT<INISettingCollection> bVATSPlayerDeath("bVATSPlayerDeath:VATS", true);
SettingT<INISettingCollection> bVATSCriticalDeathPlayback("bVATSCriticalDeathPlayback:VATS", false);
SettingT<INISettingCollection> fVATSLightLevelMin("fVATSLightLevelMin:VATS", -100.0f);
SettingT<INISettingCollection> fVATSLightLevelMax("fVATSLightLevelMax:VATS", 400.0f);
SettingT<INISettingCollection> fVATSLightAngle("fVATSLightAngle:VATS", 0.0f);
SettingT<INISettingCollection> fVATSLightDistance("fVATSLightDistance:VATS", 100.0f);
SettingT<INISettingCollection> fVATSLightElevation("fVATSLightElevation:VATS", 100.0f);
SettingT<INISettingCollection> fVatsLightColorR("fVatsLightColorR:VATS", 0.7f);
SettingT<INISettingCollection> fVatsLightColorG("fVatsLightColorG:VATS", 0.7f);
SettingT<INISettingCollection> fVatsLightColorB("fVatsLightColorB:VATS", 0.7f);
SettingT<INISettingCollection> fVATSKillMoveEnd("fVATSKillMoveEnd:VATS", 4.0f);
SettingT<INISettingCollection> fVATSCastingAfterKillDelay("fVATSCastingAfterKillDelay:VATS", 1.2f);
SettingT<INISettingCollection> bVatsDebug("bVatsDebug:VATS", false);
SettingT<INISettingCollection> fVATSAttackTimeSecMin("fVATSAttackTimeSecMin:VATS", 0.3f);
SettingT<INISettingCollection> fVATSProjectileMissLimitDeg("fVATSProjectileMissLimitDeg:VATS", 5.0f);
SettingT<INISettingCollection> fVATSProjectileHide3DAngleDeg("fVATSProjectileHide3DAngleDeg:VATS", 20.0f);
SettingT<INISettingCollection> fVATSSightedEnterSec("fVATSSightedEnterSec:VATS", 0.5f);
SettingT<INISettingCollection> fVATSReloadMinTimeMult("fVATSReloadMinTimeMult:VATS", 0.66f);

void VATSCameraContext::ResetDolly() {
    DollyStartingPos = NiPoint3::ZERO;
    fDollyStartTime = -1.0f;
    fDollyPercentage = 0.0f;
    fDollyTime = 0.0f;
    bDollyToNewPos = false;
}

BSSimpleList<BGSCameraShot *> *VATS::GetCameraList() const {
    return rCameraContext.pCameraList;
}

BGSCameraPath *VATS::QCameraPath() const {
    return rCameraContext.pCameraPath;
}

int VATS::QCameraAction() const {
    return rCameraContext.eCameraAction;
}

namespace {

float VATSCalculator::QEnemyDamage() const {
    return fEnemyDamage;
}

}  // namespace

SettingT<INISettingCollection> fVATSRangedLowHealthPercent("fVATSRangedLowHealthPercent:VATS", 5.0f);
SettingT<INISettingCollection> fVATSRangedPercentSneakKill("fVATSRangedPercentSneakKill:VATS", 20.0f);
SettingT<INISettingCollection> fVATSRangedPercentTargetNoThreat("fVATSRangedPercentTargetNoThreat:VATS", 10.0f);
SettingT<INISettingCollection> fVATSRangedTargetLowLevelMult("fVATSRangedTargetLowLevelMult:VATS", 0.3f);
SettingT<INISettingCollection> fVATSRangedPercentMin("fVATSRangedPercentMin:VATS", 50.0f);
SettingT<INISettingCollection> fVATSRangedLongDistance("fVATSRangedLongDistance:VATS", 2500.0f);

namespace {

WouldKillAllCombatantsAlreadyHaveTargetFunctor::WouldKillAllCombatantsAlreadyHaveTargetFunctor(MagicItem *apSpell, bool abDualCasting) : pSpell(apSpell), bIsDualCasting(abDualCasting), bWouldKillAll(true) {}

}  // namespace
