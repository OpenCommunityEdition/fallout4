#include <float.h>
#include "bscore/bscoremath.h"
#include "bscore/bsrandom.h"
#include "bsmain/setting.h"
#include "bspathfinding/imovementstate.h"
#include "game/ai/actor.h"
#include "game/ai/combat/combataiformulas.h"
#include "game/ai/combat/combatcontroller.h"
#include "game/ai/combat/combatdefs.h"
#include "game/ai/combat/combatinventory.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "shared/misc/xgamesetting.h"
#include "shared/tesforms/objects/tescombatstyle.h"
#include "shared/tesforms/world/tesobjectrefr.h"

extern SettingT<GameSettingCollection> fCombatStrafeChanceMax;
extern SettingT<GameSettingCollection> fCombatStrafeChanceMin;
extern SettingT<GameSettingCollection> fCombatStrafeChanceTargetAimBonus;
extern SettingT<GameSettingCollection> fCombatStrafeChanceTargetAimCone;
extern SettingT<GameSettingCollection> fCombatStrafeDelayTimeMax;
extern SettingT<GameSettingCollection> fCombatStrafeDelayTimeMin;
extern SettingT<GameSettingCollection> fCombatAdjustRangeChanceMax;
extern SettingT<GameSettingCollection> fCombatAdjustRangeChanceMin;
extern SettingT<GameSettingCollection> fCombatAdjustRangeDelayTimeMax;
extern SettingT<GameSettingCollection> fCombatAdjustRangeDelayTimeMin;
extern SettingT<GameSettingCollection> fCombatCrouchTimeMax;
extern SettingT<GameSettingCollection> fCombatCrouchTimeMin;
extern SettingT<GameSettingCollection> fCombatFindAttackLocationSearchDistanceMax;
extern SettingT<GameSettingCollection> fCombatFindAttackLocationSearchDistanceMid;
extern SettingT<GameSettingCollection> fCombatFindAttackLocationSearchDistanceMin;
extern SettingT<GameSettingCollection> fCombatOptimalMaxRangeOffsetMin;
extern SettingT<GameSettingCollection> fCombatOptimalMaxRangeOffsetMultMax;
extern SettingT<GameSettingCollection> fCombatOptimalMaxRangeOffsetMultMid;
extern SettingT<GameSettingCollection> fCombatOptimalMaxRangeOffsetMultMin;
extern SettingT<GameSettingCollection> fCombatOptimalMinRangeOffsetMin;
extern SettingT<GameSettingCollection> fCombatOptimalMinRangeOffsetMultMax;
extern SettingT<GameSettingCollection> fCombatOptimalMinRangeOffsetMultMid;
extern SettingT<GameSettingCollection> fCombatOptimalMinRangeOffsetMultMin;
extern SettingT<GameSettingCollection> fCombatRangedMovementMaxWaitTimeMax;
extern SettingT<GameSettingCollection> fCombatRangedMovementMaxWaitTimeMin;
extern SettingT<GameSettingCollection> fCombatRangedMovementMinWaitTimeMax;
extern SettingT<GameSettingCollection> fCombatRangedMovementMinWaitTimeMin;
extern SettingT<GameSettingCollection> fCombatStrafeDistanceMax;
extern SettingT<GameSettingCollection> fCombatStrafeDistanceMin;
extern SettingT<GameSettingCollection> fCombatStrafeMinDistanceRadiusMult;

float CombatAIFormulas::CalcRangedMovementWaitTime(Actor *apActor) {
    TESCombatStyle *pcombatStyle = apActor->GetCombatStyle();
    float fmaxTime = Interpolate(pcombatStyle->QWaitMult(), fCombatRangedMovementMinWaitTimeMin.uValue.f,
        fCombatRangedMovementMinWaitTimeMax.uValue.f);
    float fminTime = Interpolate(pcombatStyle->QWaitMult(), fCombatRangedMovementMaxWaitTimeMin.uValue.f,
        fCombatRangedMovementMaxWaitTimeMax.uValue.f);
    return RandomFloat(fmaxTime, fminTime);
}

float CombatAIFormulas::CalcStrafeDistance(Actor *apActor) {
    float fdistance = RandomFloat(fCombatStrafeDistanceMin.Float(), fCombatStrafeDistanceMax.Float());
    float xmm = fCombatStrafeMinDistanceRadiusMult.Float();
    float fValue = apActor->GetRadius();
    fValue *= xmm;
    if (fdistance > fValue)
        fValue = fdistance;
    return fValue;
}

float CombatAIFormulas::CalcStrafeChance(Actor *apActor, Actor *apTarget) {
    float fmaxAimHeadingLeft = 0.0f;
    float fchance = 0.0f;
    float fmaxAimHeadingRight = 0.0f;
    if (apActor->CanStrafe() || (apActor->GetMaximumAimHeadingAngles(fmaxAimHeadingLeft, fchance) && fmaxAimHeadingLeft >= DEG_90
        && fchance >= DEG_90)) {
        fmaxAimHeadingRight = Interpolate(apActor->GetCombatStyle()->QStrafeMult(), fCombatStrafeChanceMin.uValue.f,
            fCombatStrafeChanceMax.uValue.f);
        if (apTarget->IsPointInAimCone(apActor->GetLocationOnReference(), DEG_1 * fCombatStrafeChanceTargetAimCone.uValue.f))
            fmaxAimHeadingRight += fCombatStrafeChanceTargetAimBonus.uValue.f;
    }
    return fmaxAimHeadingRight;
}

float CombatAIFormulas::CalcStrafeDelayTime(Actor *apActor) {
    return Interpolate(apActor->GetCombatStyle()->QStrafeMult(), fCombatStrafeDelayTimeMax.uValue.f, fCombatStrafeDelayTimeMin.uValue.f);
}

float CombatAIFormulas::CalcAdjustRangeChance(Actor *apActor) {
    return Interpolate(apActor->GetCombatStyle()->QAdjustRangeMult(), fCombatAdjustRangeChanceMin.uValue.f,
        fCombatAdjustRangeChanceMax.uValue.f);
}

float CombatAIFormulas::CalcAdjustRangeDelayTime(Actor *apActor) {
    return Interpolate(apActor->GetCombatStyle()->QAdjustRangeMult(), fCombatAdjustRangeDelayTimeMax.uValue.f,
        fCombatAdjustRangeDelayTimeMin.uValue.f);
}

float CombatAIFormulas::CalcCrouchTime(Actor *apActor) {
    TESCombatStyle *pcombatStyle = apActor->GetCombatStyle();
    float ftime = Interpolate(pcombatStyle->QCrouchMult(), fCombatCrouchTimeMin.uValue.f, fCombatCrouchTimeMax.uValue.f);
    return RandomFloat(fCombatCrouchTimeMin.uValue.f, ftime);
}

void CombatAIFormulas::CalcOptimalRanges(Actor *apActor, const NiPoint3 &arTargetLocation, CombatRange &arOptimalRange) {
    CalcActiveOptimalRanges(apActor, arTargetLocation, arOptimalRange);
    float fmaxOffsetMult = arOptimalRange.QMaxRange() - arOptimalRange.QMinRange();
    float frangeSize = CalcOffensiveMultOffset(apActor);
    float fminOffsetMult = Interpolate(frangeSize, fCombatOptimalMinRangeOffsetMultMin.uValue.f,
        fCombatOptimalMinRangeOffsetMultMid.uValue.f, fCombatOptimalMinRangeOffsetMultMax.uValue.f);
    float foffensiveMultOffset = Interpolate(frangeSize, fCombatOptimalMaxRangeOffsetMultMin.uValue.f,
        fCombatOptimalMaxRangeOffsetMultMid.uValue.f, fCombatOptimalMaxRangeOffsetMultMax.uValue.f);
    float maxRangeOffsetMin = fCombatOptimalMaxRangeOffsetMin.uValue.f;
    float minRange = arOptimalRange.QMinRange();
    float maxRange = arOptimalRange.QMaxRange();
    float maxRangeOffset = foffensiveMultOffset * fmaxOffsetMult;
    if (maxRangeOffset <= maxRangeOffsetMin)
        maxRangeOffset = maxRangeOffsetMin;
    float adjustedMaxRange = maxRange - maxRangeOffset;
    if (adjustedMaxRange <= minRange)
        adjustedMaxRange = minRange;
    arOptimalRange.SetMaxRange(adjustedMaxRange);
    float minRangeOffsetMin = fCombatOptimalMinRangeOffsetMin.uValue.f;
    float minRangeOffset = fminOffsetMult * fmaxOffsetMult;
    if (minRangeOffset <= minRangeOffsetMin)
        minRangeOffset = minRangeOffsetMin;
    float adjustedMinRange = minRangeOffset + minRange;
    if (adjustedMinRange >= adjustedMaxRange)
        adjustedMinRange = adjustedMaxRange;
    arOptimalRange.SetMinRange(adjustedMinRange);
    CombatController *pCombatController = apActor->QCombatController();
    float inventoryMaxRange;
    if (pCombatController) {
        CombatInventory *pCombatInventory = pCombatController->QCombatInventory();
        float detectionRange = pCombatInventory->QDetectionRange();
        inventoryMaxRange = pCombatInventory->QMaxRange();
        if (inventoryMaxRange >= detectionRange)
            inventoryMaxRange = detectionRange;
    } else {
        inventoryMaxRange = FLT_MAX;
    }
    if (adjustedMaxRange >= inventoryMaxRange)
        adjustedMaxRange = inventoryMaxRange;
    arOptimalRange.SetMaxRange(adjustedMaxRange);
    if (adjustedMinRange < adjustedMaxRange)
        arOptimalRange.SetMinRange(adjustedMinRange);
    else
        arOptimalRange.SetMinRange(adjustedMaxRange);
}

float CombatAIFormulas::CalcFindAttackLocationSearchDistance(Actor *apActor) {
    return Interpolate(CalcOffensiveMultOffset(apActor), fCombatFindAttackLocationSearchDistanceMin.uValue.f,
        fCombatFindAttackLocationSearchDistanceMid.uValue.f, fCombatFindAttackLocationSearchDistanceMax.uValue.f);
}
