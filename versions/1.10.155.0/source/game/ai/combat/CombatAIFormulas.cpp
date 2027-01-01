#include "game/ai/actor.h"
#include "game/ai/combat/combataiformulas.h"
#include "shared/tesforms/objects/tescombatstyle.h"

float CombatAIFormulas::CalcOffensiveMult(Actor *apActor) {
    return apActor->GetCombatStyle()->QGeneralData()->fOffensiveMult;
}

float CombatAIFormulas::CalcDefensiveMult(Actor *apActor) {
    return apActor->GetCombatStyle()->QGeneralData()->fDefensiveMult;
}

float CombatAIFormulas::Interpolate(float afValue, float afOutputRangeMin, float afOutputRangeMax) {
    return (afOutputRangeMax - afOutputRangeMin) * afValue + afOutputRangeMin;
}

float CombatAIFormulas::Approach(float afValue, float afDesiredValue, float afPercent) {
    return (afDesiredValue - afValue) * afPercent + afValue;
}
