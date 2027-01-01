#include "bscore/bstsingleton.h"
#include "shared/formcomponents/tesform.h"
#include "shared/tesforms/gameplay/bgsdefaultobjectmanager.h"
#include "shared/tesforms/objects/tescombatstyle.h"

CombatStyleGeneralData::CombatStyleGeneralData() : fOffensiveMult(0.5f), fDefensiveMult(0.5f), fGroupOffensiveMult(1.0f),
                                               fMeleeScoreMult(1.0f), fMagicScoreMult(1.0f), fRangedScoreMult(1.0f), fShoutScoreMult(1.0f),
                                               fUnarmedScoreMult(1.0f), fStaffScoreMult(1.0f), fAvoidThreatChance(0.2f),
                                               fDodgeThreatChance(0.2f), fEvadeThreatChance(0.2f) {}

CombatStyleMeleeData::CombatStyleMeleeData() : fAttackIncapacitatedMult(1.0f), fPowerAttackIncapacitatedMult(1.0f),
                                           fPowerAttackBlockingMult(1.0f), fBashMult(1.0f), fBashRecoiledMult(1.0f), fBashAttackMult(1.0f),
                                           fBashPowerAttackMult(1.0f), fSpecialAttackMult(0.1f), fBlockWhenIncapacitatedMult(1.0f),
                                           fAttackWhenIncapacitatedMult(1.0f) {}

CombatStyleRangedData::CombatStyleRangedData() : fAccuracyMult(0.75f) {}

CombatStyleCloseRangeData::CombatStyleCloseRangeData() : fCircleMult(0.2f), fFallbackMult(0.2f), fFlankDistanceMult(0.2f),
                                                     fStalkTimeMult(0.2f), fChargeDistanceMult(0.2f), fFlipThrowProbability(0.0f),
                                                     fSprintChargeProbability(0.0f), fSideswipeProbability(0.0f), iThrowMaxTargets(1),
                                                     fFlankVarianceMult(0.5f) {}

CombatStyleLongRangeData::CombatStyleLongRangeData() : fStrafeMult(0.5f), fAdjustRangeMult(0.5f), fCrouchMult(0.5f), fWaitMult(0.5f),
                                                   fRangeMult(0.5f) {}

CombatStyleCoverData::CombatStyleCoverData() : fCoverSearchDistanceMult(0.5f) {}

CombatStyleFlightData::CombatStyleFlightData() : fHoverChance(0.5f), fDiveBombChance(1.0f), fGroundAttackChance(0.5f),
                                             fHoverTimeMult(0.5f), fGroundAttackTimeMult(0.5f), fPerchAttackChance(0.5f),
                                             fPerchAttackTimeMult(0.5f), fFlyingAttackChance(0.75f) {}

TESCombatStyle *TESCombatStyle::GetDefaultCombatStyle() {
    if (BSTSingletonImplicit<BGSDefaultObjectManager>::QInstance().GetInitialized())
        return static_cast<TESCombatStyle *>(BGSDefaultObjectManager::GetDefaultObject(DO_COMBAT_STYLE));
    return 0;
}

TESCombatStyle::~TESCombatStyle() {}
