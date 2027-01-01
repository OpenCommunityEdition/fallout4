#include "f4_common.h"
#include "Actor.h"
#include "TESObjectREFR.h"
#include "Setting.h"

// @f4 0x14123d8e0
// CombatAIFormulas::CalcCastOffensiveImmediateMagicHoldTime   combataiformulas_magic.cpp:50
namespace f4m_14123d8f0 {
class CombatUtilities {
public:
    static float GetAttackerTargetExtents(const TESObjectREFR*, const TESObjectREFR*);
    static float CalculateDistanceSquared(const TESObjectREFR*, const TESObjectREFR*);
};

class CombatAIFormulas {
public:
    static float CalcModifiedOffensiveMult(Actor*);
    static float CalcCastOffensiveImmediateMagicHoldTime(Actor* apActor, Actor* apTarget);
};

namespace BSRandom {
    float Float(float, float);
}

float LerpByFactor(float, float, float);

extern float DAT_143721e90;
extern float DAT_142c48d60;
extern float DAT_143721e60;
extern float DAT_143721e48;
extern float DAT_143721e78;

// src: PC_PDB_2019 0x14123d8f0
float CombatAIFormulas::CalcCastOffensiveImmediateMagicHoldTime(Actor* apActor, Actor* apTarget)
{
    float modifiedMult = CombatAIFormulas::CalcModifiedOffensiveMult(apActor);
    float constVal = DAT_143721e90;
    float extents = CombatUtilities::GetAttackerTargetExtents(apActor, apTarget);
    float distSq = CombatUtilities::CalculateDistanceSquared(apActor, apTarget);
    float threshold = extents + constVal + (distSq - distSq);
    threshold = threshold * threshold;
    float val = modifiedMult;
    if (!(distSq >= threshold)) {
        val = DAT_142c48d60;
    }
    float lerped = LerpByFactor(val, DAT_143721e60, DAT_143721e48);
    return BSRandom::Float(DAT_143721e78, lerped);
}
}   // namespace f4m_14123d8f0
