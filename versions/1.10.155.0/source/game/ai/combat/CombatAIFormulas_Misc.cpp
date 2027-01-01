#include "bsmain/setting.h"
#include "game/ai/actor.h"
#include "game/ai/combat/combataiformulas.h"
#include "shared/misc/xgamesetting.h"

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

float CombatAIFormulas::CalcDesiredRangeScoreMult(Actor *apActor) {
    return Interpolate(CalcDefensiveMultOffset(apActor), fCombatInventoryDesiredRangeScoreMultMin.Float(),
        fCombatInventoryDesiredRangeScoreMultMid.Float(), fCombatInventoryDesiredRangeScoreMultMax.Float());
}
