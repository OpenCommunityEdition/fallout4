#include "f4_common.h"
#include "Actor.h"
#include "TESObjectREFR.h"
#include "BSTArray.h"
#include "BSSpinLock.h"

// @f4 0x14123f560
// CombatAIFormulas::CalcRangedModifiedOffensiveMult   combataiformulas_ranged.cpp:132
namespace f4m_14123f570 {
// Tuning constants and bounds used by the ranged offensive multiplier.
extern const float DAT_142c48d60;
extern const float DAT_142c48d68;
extern float DAT_14371d8a0;
extern float DAT_14371d8b8;
extern float DAT_14371d8d0;

extern "C" float CombatAIFormulas_CalcModifiedOffensiveMult(void* actor);
extern "C" float CombatAIFormulas_Interpolate(float value, float min, float max, float weight, float base);
extern "C" float CombatAIFormulas_Approach(float from, float to, float t);

struct CombatInventory
{
    char pad0[0x1c4];
    float fEffectiveDistanceMin;
};

struct CombatController
{
    char pad0[0x50];
    CombatInventory* pCombatInventory;
};

struct Actor
{
    char pad0[0x328];
    CombatController* pCombatController;
};

// CombatAIFormulas::CalcRangedModifiedOffensiveMult  // src: PDB 1.10.155
float CombatAIFormulas_CalcRangedModifiedOffensiveMult(Actor* arActor)
{
    float result = CombatAIFormulas_CalcModifiedOffensiveMult(arActor);
    if (result < DAT_14371d8a0)
    {
        float effectiveMin;
        if (arActor->pCombatController != nullptr)
            effectiveMin = arActor->pCombatController->pCombatInventory->fEffectiveDistanceMin;
        else
            effectiveMin = DAT_142c48d68;

        float closeFactor = CombatAIFormulas_Interpolate(effectiveMin, DAT_14371d8b8, DAT_14371d8d0, DAT_142c48d60, 0.0f);
        return CombatAIFormulas_Approach(result, DAT_14371d8a0, closeFactor);
    }
    return result;
}
}   // namespace f4m_14123f570

// @f4 0x14123f6a0
// CombatAIFormulas::CalcRangedBowAttackHoldTime   combataiformulas_ranged.cpp:171
namespace f4m_14123f6b0 {
class CombatUtilities {
public:
    static float GetAttackerTargetExtents(const TESObjectREFR*, const TESObjectREFR*);
    static float CalculateDistanceSquared(const TESObjectREFR*, const TESObjectREFR*);
};

class CombatAIFormulas {
public:
    static float CalcRangedModifiedOffensiveMult(Actor&);
    static float CalcRangedBowAttackHoldTime(Actor* apActor, Actor* apTarget);
};

namespace BSRandom {
    float Float(float, float);
}

float LerpByFactor(float, float, float);

extern float DAT_14371e338;
extern float DAT_142c48d60;
extern float DAT_14371e2f0;
extern float DAT_14371e308;
extern float DAT_14371e320;

// src: PC_PDB_2019 0x14123f6b0
float CombatAIFormulas::CalcRangedBowAttackHoldTime(Actor* apActor, Actor* apTarget)
{
    float modifiedMult = CombatAIFormulas::CalcRangedModifiedOffensiveMult(*apActor);
    float constVal = DAT_14371e338;
    float extents = CombatUtilities::GetAttackerTargetExtents(apActor, apTarget);
    float distSq = CombatUtilities::CalculateDistanceSquared(apActor, apTarget);
    float threshold = extents + constVal + (distSq - distSq);
    threshold = threshold * threshold;
    float val = modifiedMult;
    if (distSq < threshold) {
        val = DAT_142c48d60;
    }
    float lerped = LerpByFactor(val, DAT_14371e308, DAT_14371e2f0);
    return BSRandom::Float(DAT_14371e320, lerped);
}
}   // namespace f4m_14123f6b0

// @f4 0x141240b10
// <lambda_c794d27392c70766537e8a53bf51a6e6>::operator()   combataiformulas_ranged.cpp:446
namespace f4m_141240b20 {
// Stand-ins for the owner and its collaborators (Q5 flagged until include/ has them).
struct Node141240b20 {
    void* f00;              // +0x00
};

struct Other141240b20 {
    uint64_t unk00;         // +0x00
    uint64_t unk08;         // +0x08
    uint64_t unk10;         // +0x10
    uint32_t f18;           // +0x18
};

class Owner141240b20 {
public:
    Node141240b20* root;    // +0x00
    float* pval;            // +0x08

    int lambda_c794d273_op_call(Other141240b20* o);
};

extern float CombatAIFormulas_CalcTimeUntilReload(void*, Other141240b20*, uint32_t);

int Owner141240b20::lambda_c794d273_op_call(Other141240b20* o)
{
    float r = CombatAIFormulas_CalcTimeUntilReload(root->f00, o, o->f18);
    float cur = *pval;
    *pval = (cur < r) ? cur : r;
    return 1;
}
}   // namespace f4m_141240b20

// @f4 0x141240e50
// <lambda_4a42bf540d5e21f40d5e25a3949ca5fb>::operator()   aiprocess.h:1453
namespace f4m_141240e60 {
struct Actor;

struct WeaponEntry {
    uint64_t uiPad00[3];
    uint32_t uiEquipIndex;
};

struct ActorHolder {
    Actor* pActor;
};

struct Context {
    ActorHolder* pActorHolder;
    float* pMinTime;
};

struct Functor {
    Context* pContext;
};

float CombatAIFormulas_CalcTimeUntilReload(Actor* apActor, const WeaponEntry& arWeapon, uint32_t auiEquipIndex);

int32_t lambda_4a42bf54_op_call(const Functor* apFunctor, const WeaponEntry& arWeapon)
{
    Context* pContext = apFunctor->pContext;
    float fTime = CombatAIFormulas_CalcTimeUntilReload(pContext->pActorHolder->pActor, arWeapon, arWeapon.uiEquipIndex);
    float* pMinTime = pContext->pMinTime;
    *pMinTime = (*pMinTime < fTime) ? *pMinTime : fTime;
    return 1;
}
}   // namespace f4m_141240e60
