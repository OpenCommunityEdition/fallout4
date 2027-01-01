#include "bsmain/setting.h"
#include "game/ai/actor.h"
#include "game/ai/combat/combataiformulas.h"
#include "shared/misc/xgamesetting.h"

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
