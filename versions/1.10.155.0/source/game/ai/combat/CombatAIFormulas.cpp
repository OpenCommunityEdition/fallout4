#include "bsmain/setting.h"
#include "game/ai/actor.h"
#include "game/ai/combat/combataiformulas.h"
#include "shared/misc/xgamesetting.h"
#include "shared/tesforms/objects/tescombatstyle.h"

extern SettingT<GameSettingCollection> fCombatGroupOffensiveMultMin;

float CombatAIFormulas::CalcOffensiveMult(Actor *apActor) {
    return apActor->GetCombatStyle()->QGeneralData()->fOffensiveMult;
}

float CombatAIFormulas::CalcDefensiveMult(Actor *apActor) {
    return apActor->GetCombatStyle()->QGeneralData()->fDefensiveMult;
}

float CombatAIFormulas::CalcOffensiveMultOffset(Actor *apActor) {
    TESCombatStyle *pcombatStyle = apActor->GetCombatStyle();
    float foffensiveMult = pcombatStyle->QOffensiveMult();
    TESCombatStyle *b = apActor->GetCombatStyle();
    foffensiveMult -= b->QDefensiveMult();
    return foffensiveMult;
}

float CombatAIFormulas::CalcDefensiveMultOffset(Actor *apActor) {
    TESCombatStyle *pcombatStyle = apActor->GetCombatStyle();
    float fdefensiveMult = pcombatStyle->QDefensiveMult();
    TESCombatStyle *b = apActor->GetCombatStyle();
    float lo = b->QOffensiveMult();
    return fdefensiveMult - lo;
}

float CombatAIFormulas::CalcModifiedOffensiveMult(Actor *apActor) {
    TESCombatStyle *pcombatStyle = apActor->GetCombatStyle();
    float fgroupOffensiveMult = pcombatStyle->QOffensiveMult();
    float foffensiveMult = CalcGroupOffensiveMult(apActor);
    float xmm = fCombatGroupOffensiveMultMin.uValue.f;
    if (!(foffensiveMult > xmm))
        foffensiveMult = xmm;
    return foffensiveMult * fgroupOffensiveMult;
}

float CombatAIFormulas::CalcModifiedOffensiveMultOffset(Actor *apActor) {
    float fdefensiveMult = apActor->GetCombatStyle()->QOffensiveMult();
    float movement = CalcGroupOffensiveMult(apActor);
    float minimum = fCombatGroupOffensiveMultMin.uValue.f;
    if (!(movement > minimum))
        movement = minimum;
    TESCombatStyle *pcombatStyle = apActor->GetCombatStyle();
    return movement * fdefensiveMult - pcombatStyle->QDefensiveMult();
}

float CombatAIFormulas::CalcModifiedDefensiveMultOffset(Actor *apActor) {
    float fdefensiveMult = apActor->GetCombatStyle()->QDefensiveMult();
    float xmm = apActor->GetCombatStyle()->QOffensiveMult();
    float fValue = CalcGroupOffensiveMult(apActor);
    float otherXmm = fCombatGroupOffensiveMultMin.uValue.f;
    if (!(fValue > otherXmm))
        fValue = otherXmm;
    fValue *= xmm;
    fdefensiveMult -= fValue;
    return fdefensiveMult;
}

float CombatAIFormulas::Interpolate(float afValue, float afOutputRangeMin, float afOutputRangeMax) {
    return (afOutputRangeMax - afOutputRangeMin) * afValue + afOutputRangeMin;
}

float CombatAIFormulas::Interpolate(float afValue, float afInputRangeMin, float afInputRangeMax, float afOutputRangeMin,
    float afOutputRangeMax) {
    float finputRangeValue = (afValue - afInputRangeMin) / (afInputRangeMax - afInputRangeMin);
    if (finputRangeValue > 1.0f) {
        finputRangeValue = 1.0f;
    } else if (finputRangeValue < 0.0f)
        finputRangeValue = 0.0f;
    return (afOutputRangeMax - afOutputRangeMin) * finputRangeValue + afOutputRangeMin;
}

float CombatAIFormulas::Interpolate(float afValue, float afOutputRangeMin, float afOutputRangeMid, float afOutputRangeMax) {
    float foutput;
    if (afValue > 0.0f)
        foutput = (afOutputRangeMax - afOutputRangeMid) * afValue + afOutputRangeMid;
    else
        foutput = (afOutputRangeMid - afOutputRangeMin) * (afValue + 1.0f) + afOutputRangeMin;
    return foutput;
}

float CombatAIFormulas::Interpolate(float afValue, float afMinValue, float afMidValue, float afMaxValue, float afOutputRangeMin,
    float afOutputRangeMid, float afOutputRangeMax) {
    float foutput;
    if (afValue > afMidValue) {
        foutput = (afValue - afMidValue) / (afMaxValue - afMidValue);
        if (foutput > 1.0f) {
            foutput = 1.0f;
        } else if (foutput < 0.0f)
            foutput = 0.0f;
        return (afOutputRangeMax - afOutputRangeMid) * foutput + afOutputRangeMid;
    } else {
        foutput = (afValue - afMinValue) / (afMidValue - afMinValue);
        if (foutput > 1.0f) {
            foutput = 1.0f;
        } else if (foutput < 0.0f)
            foutput = 0.0f;
        return (afOutputRangeMid - afOutputRangeMin) * foutput + afOutputRangeMin;
    }
}

float CombatAIFormulas::Approach(float afValue, float afDesiredValue, float afPercent) {
    return (afDesiredValue - afValue) * afPercent + afValue;
}
