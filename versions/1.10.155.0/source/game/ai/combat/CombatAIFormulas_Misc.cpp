#include "bscore/bstarray.h"
#include "bsmain/setting.h"
#include "game/ai/actor.h"
#include "game/ai/combat/combataiformulas.h"
#include "game/ai/combat/combatcontroller.h"
#include "game/ai/combat/combatgroup.h"
#include "game/ai/combat/combatstate.h"
#include "game/ai/combat/combatutilities.h"
#include "shared/misc/xgamesetting.h"
#include "shared/tesforms/objects/tescombatstyle.h"
#include "shared/tesforms/world/tesobjectrefr.h"

extern SettingT<GameSettingCollection> fCombatMaximumOptimalRangeMultMax;
extern SettingT<GameSettingCollection> fCombatMaximumOptimalRangeMultMid;
extern SettingT<GameSettingCollection> fCombatMaximumOptimalRangeMultMin;
extern SettingT<GameSettingCollection> fCombatOptimalRangeMultMax;
extern SettingT<GameSettingCollection> fCombatOptimalRangeMultMid;
extern SettingT<GameSettingCollection> fCombatOptimalRangeMultMin;
extern SettingT<GameSettingCollection> fCombatOptimalRangeTargetVisibilityMultMax;
extern SettingT<GameSettingCollection> fCombatOptimalRangeTargetVisibilityMultMin;
extern SettingT<GameSettingCollection> fCombatOptimalRangeTargetVisibilityThresholdMax;
extern SettingT<GameSettingCollection> fCombatOptimalRangeTargetVisibilityThresholdMin;
extern SettingT<GameSettingCollection> iCombatOptimalRangeTargetVisibilityGroupCount;
extern SettingT<GameSettingCollection> fCombatAvoidThreatChanceMax;
extern SettingT<GameSettingCollection> fCombatAvoidThreatChanceMin;
extern SettingT<GameSettingCollection> fCombatDodgeChanceMax;
extern SettingT<GameSettingCollection> fCombatDodgeChanceMin;
extern SettingT<GameSettingCollection> fCombatEvadeChanceMax;
extern SettingT<GameSettingCollection> fCombatEvadeChanceMin;
extern SettingT<GameSettingCollection> fCombatPathingRefLocationUpdateTimeDistanceMax;
extern SettingT<GameSettingCollection> fCombatPathingRefLocationUpdateTimeDistanceMin;
extern SettingT<GameSettingCollection> fCombatPathingRefLocationUpdateTimeMax;
extern SettingT<GameSettingCollection> fCombatPathingRefLocationUpdateTimeMin;
extern SettingT<GameSettingCollection> fCombatSearchStartWaitDistanceMax;
extern SettingT<GameSettingCollection> fCombatSearchStartWaitDistanceMin;
extern SettingT<GameSettingCollection> fCombatSearchStartWaitTimeMax;
extern SettingT<GameSettingCollection> fCombatSearchStartWaitTimeMin;
extern SettingT<GameSettingCollection> fCombatDetectionRangeMax;
extern SettingT<GameSettingCollection> fCombatDetectionRangeOffset;
extern SettingT<GameSettingCollection> fCombatInventoryDesiredRangeScoreMultMax;
extern SettingT<GameSettingCollection> fCombatInventoryDesiredRangeScoreMultMid;
extern SettingT<GameSettingCollection> fCombatInventoryDesiredRangeScoreMultMin;

float CombatAIFormulas::CalcDetectionRange(Actor &arActor, Actor &arTarget) {
    float fCalculateDetectionRange = arActor.CalculateDetectionRange(arTarget, 0.0f);
    if (fCalculateDetectionRange - fCombatDetectionRangeOffset.Float() > fCombatDetectionRangeMax.Float())
        return fCombatDetectionRangeMax.Float();
    if (fCalculateDetectionRange - fCombatDetectionRangeOffset.Float() < 0.0f)
        return 0.0f;
    return fCalculateDetectionRange - fCombatDetectionRangeOffset.Float();
}

float CombatAIFormulas::CalcOptimalRangeMult(Actor *apActor) {
    TESCombatStyle *pcombatStyle = apActor->GetCombatStyle();
    float fdefensiveMultOffset = Interpolate(CalcDefensiveMultOffset(apActor), fCombatMaximumOptimalRangeMultMin.uValue.f,
        fCombatMaximumOptimalRangeMultMid.uValue.f, fCombatMaximumOptimalRangeMultMax.uValue.f);
    float ftargetVisibilityMult = Interpolate(pcombatStyle->QRangeMult() * 2.0f - 1.0f, fCombatOptimalRangeMultMin.uValue.f,
        fCombatOptimalRangeMultMid.uValue.f, fCombatOptimalRangeMultMax.uValue.f);
    float fmult = 1.0f;
    if (apActor->QCombatController()
        && apActor->GetCombatGroup()->GetMemberCount() >= iCombatOptimalRangeTargetVisibilityGroupCount.uValue.i)
        fmult = Interpolate(apActor->QCombatController()->GetCombatState()->QTargetVisibility(),
            fCombatOptimalRangeTargetVisibilityThresholdMin.uValue.f, fCombatOptimalRangeTargetVisibilityThresholdMax.uValue.f,
            fCombatOptimalRangeTargetVisibilityMultMin.uValue.f, fCombatOptimalRangeTargetVisibilityMultMax.uValue.f);
    return ftargetVisibilityMult * fdefensiveMultOffset * fmult;
}

float CombatAIFormulas::CalcDesiredRangeScoreMult(Actor *apActor) {
    return Interpolate(CalcDefensiveMultOffset(apActor), fCombatInventoryDesiredRangeScoreMultMin.Float(),
        fCombatInventoryDesiredRangeScoreMultMid.Float(), fCombatInventoryDesiredRangeScoreMultMax.Float());
}

float CombatAIFormulas::CalcPathRefLocationUpdateTime(Actor *apActor, TESObjectREFR *apRef) {
    float fdistanceSquared = CombatUtilities::CalculateDistanceSquared(apActor, apRef);
    return Interpolate(fdistanceSquared,
        fCombatPathingRefLocationUpdateTimeDistanceMin.uValue.f * fCombatPathingRefLocationUpdateTimeDistanceMin.uValue.f,
        fCombatPathingRefLocationUpdateTimeDistanceMax.uValue.f * fCombatPathingRefLocationUpdateTimeDistanceMax.uValue.f,
        fCombatPathingRefLocationUpdateTimeMin.uValue.f, fCombatPathingRefLocationUpdateTimeMax.uValue.f);
}

float CombatAIFormulas::CalcAvoidThreatChance(Actor *apActor) {
    return Interpolate(apActor->GetCombatStyle()->QAvoidThreatChance(), fCombatAvoidThreatChanceMin.uValue.f,
        fCombatAvoidThreatChanceMax.uValue.f);
}

float CombatAIFormulas::CalcDodgeChance(Actor *apActor) {
    return Interpolate(apActor->GetCombatStyle()->QDodgeThreatChance(), fCombatDodgeChanceMin.uValue.f, fCombatDodgeChanceMax.uValue.f);
}

float CombatAIFormulas::CalcEvadeChance(Actor *apActor) {
    return Interpolate(apActor->GetCombatStyle()->QEvadeThreatChance(), fCombatEvadeChanceMin.uValue.f, fCombatEvadeChanceMax.uValue.f);
}

float CombatAIFormulas::CalcSearchStartWaitTime(Actor *apActor, Actor *apTarget) {
    float fwaitTime = CombatUtilities::CalculateDistanceSquared(apActor, apTarget);
    return Interpolate(fwaitTime, fCombatSearchStartWaitDistanceMin.uValue.f * fCombatSearchStartWaitDistanceMin.uValue.f,
        fCombatSearchStartWaitDistanceMax.uValue.f * fCombatSearchStartWaitDistanceMax.uValue.f, fCombatSearchStartWaitTimeMin.uValue.f,
        fCombatSearchStartWaitTimeMax.uValue.f);
}
