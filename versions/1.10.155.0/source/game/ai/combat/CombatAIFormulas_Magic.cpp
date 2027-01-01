#include "bscore/bsrandom.h"
#include "bsmain/setting.h"
#include "game/ai/actor.h"
#include "game/ai/combat/combataiformulas.h"
#include "shared/magic/magicitem.h"
#include "shared/misc/xgamesetting.h"

extern SettingT<GameSettingCollection> fCombatCastConcentrationOffensiveMagicWaitTimeMax;
extern SettingT<GameSettingCollection> fCombatCastConcentrationOffensiveMagicWaitTimeMin;
extern SettingT<GameSettingCollection> fCombatCastImmediateOffensiveMagicChanceMax;
extern SettingT<GameSettingCollection> fCombatCastImmediateOffensiveMagicChanceMin;
extern SettingT<GameSettingCollection> fCombatCastConcentrationOffensiveMagicChanceMax;
extern SettingT<GameSettingCollection> fCombatCastConcentrationOffensiveMagicChanceMin;

float CombatAIFormulas::CalcCastOffensiveImmediateMagicChance(Actor *apActor) {
    return Interpolate(CalcModifiedOffensiveMult(apActor), fCombatCastImmediateOffensiveMagicChanceMin.Float(),
        fCombatCastImmediateOffensiveMagicChanceMax.Float());
}

float CombatAIFormulas::CalcCastOffensiveConcentrationMagicChance(Actor *apActor) {
    return Interpolate(CalcModifiedOffensiveMult(apActor), fCombatCastConcentrationOffensiveMagicChanceMin.Float(),
        fCombatCastConcentrationOffensiveMagicChanceMax.Float());
}

float CombatAIFormulas::CalcCastOffensiveConcentrationMagicWaitTime(Actor *apActor, const MagicItem *apMagic) {
    float ftime = CalcModifiedOffensiveMult(apActor);
    float fbaseMult = Interpolate(ftime, fCombatCastConcentrationOffensiveMagicWaitTimeMax.uValue.f,
        fCombatCastConcentrationOffensiveMagicWaitTimeMin.uValue.f);
    float target = RandomFloat(fCombatCastConcentrationOffensiveMagicWaitTimeMin.uValue.f, fbaseMult);
    float current = const_cast<MagicItem *>(apMagic)->GetChargeTime();
    float diff = target - current;
    if (diff > fCombatCastConcentrationOffensiveMagicWaitTimeMin.uValue.f)
        return diff;
    return fCombatCastConcentrationOffensiveMagicWaitTimeMin.uValue.f;
}
