#include "f4_common.h"
#include <emmintrin.h>
#include "NiPoint3.h"
#include <math.h>
#include "BSTArray.h"
#include <intrin.h>

// @f4 0x14123b720
// CombatAIFormulas::CalcOffensiveMultOffset   combataiformulas.cpp:51
namespace f4m_14123b730 {
extern "C" void* Actor_GetCombatStyle(void* self);

extern "C" float CombatAIFormulas_CalcOffensiveMultOffset(void* self)
{
    void* a = Actor_GetCombatStyle(self);
    float value = *reinterpret_cast<float*>(reinterpret_cast<uint8_t*>(a) + 0x20);
    void* b = Actor_GetCombatStyle(self);
    value -= *reinterpret_cast<float*>(reinterpret_cast<uint8_t*>(b) + 0x24);
    return value;
}
}   // namespace f4m_14123b730

// @f4 0x14123b760
// CombatAIFormulas::CalcDefensiveMultOffset   combataiformulas.cpp:59
namespace f4m_14123b770 {
extern "C" void* Actor_GetCombatStyle(void* self);

extern "C" float CombatAIFormulas_CalcDefensiveMultOffset(void* self)
{
    void* a = Actor_GetCombatStyle(self);
    float hi = *reinterpret_cast<float*>(reinterpret_cast<uint8_t*>(a) + 0x24);
    void* b = Actor_GetCombatStyle(self);
    float lo = *reinterpret_cast<float*>(reinterpret_cast<uint8_t*>(b) + 0x20);
    return hi - lo;
}
}   // namespace f4m_14123b770

// @f4 0x14123b7a0
// CombatAIFormulas::CalcModifiedOffensiveMult   combataiformulas.cpp:67
namespace f4m_14123b7b0 {
extern "C" void* Actor_GetCombatStyle(void* self);
extern "C" float CombatAIFormulas_CalcGroupOffensiveMult(void* self);
extern "C" float DAT_14371cbe0;

extern "C" float CombatAIFormulas_CalcModifiedOffensiveMult(void* self)
{
    void* obj = Actor_GetCombatStyle(self);
    float xmm6 = *reinterpret_cast<float*>(reinterpret_cast<uint8_t*>(obj) + 0x20);
    float xmm0 = CombatAIFormulas_CalcGroupOffensiveMult(self);
    float xmm1 = DAT_14371cbe0;
    if (!(xmm0 > xmm1)) {
        xmm0 = xmm1;
    }
    return xmm0 * xmm6;
}
}   // namespace f4m_14123b7b0

// @f4 0x14123b7f0
// CombatAIFormulas::CalcModifiedOffensiveMultOffset   combataiformulas.cpp:80
namespace f4m_14123b800 {
struct Actor;
struct MovementType;

struct MovementTuning
{
    const void* vtable;
    uint32_t referenceCount;
    const char* name;
    MovementType* type;
    float scale;
    float offset;
};

extern float DAT_14371cbe0;
const MovementTuning* Actor_GetCombatStyle(const Actor* actor);
float CombatAIFormulas_CalcGroupOffensiveMult(const Actor* actor);

float CombatAIFormulas_CalcModifiedOffensiveMultOffset(const Actor* actor)
{
    const float scale = Actor_GetCombatStyle(actor)->scale;
    float movement = CombatAIFormulas_CalcGroupOffensiveMult(actor);
    const float minimum = DAT_14371cbe0;
    if (!(movement > minimum))
    {
        movement = minimum;
    }
    const MovementTuning* tuning = Actor_GetCombatStyle(actor);
    return movement * scale - tuning->offset;
}
}   // namespace f4m_14123b800

// @f4 0x14123b860
// CombatAIFormulas::CalcModifiedDefensiveMultOffset   combataiformulas.cpp:88
namespace f4m_14123b870 {
extern "C" void* Actor_GetCombatStyle(void* self);
extern "C" float CombatAIFormulas_CalcGroupOffensiveMult(void* self);
extern "C" float DAT_14371cbe0;

extern "C" float CombatAIFormulas_CalcModifiedDefensiveMultOffset(void* self)
{
    void* a = Actor_GetCombatStyle(self);
    float xmm6 = *reinterpret_cast<float*>(reinterpret_cast<uint8_t*>(a) + 0x24);
    void* b = Actor_GetCombatStyle(self);
    float xmm7 = *reinterpret_cast<float*>(reinterpret_cast<uint8_t*>(b) + 0x20);
    float xmm0 = CombatAIFormulas_CalcGroupOffensiveMult(self);
    float xmm1 = DAT_14371cbe0;
    if (!(xmm0 > xmm1)) {
        xmm0 = xmm1;
    }
    xmm0 = xmm0 * xmm7;
    xmm6 = xmm6 - xmm0;
    return xmm6;
}
}   // namespace f4m_14123b870

// @f4 0x14123b8d0
// CombatAIFormulas::CalcGroupOffensiveMult   combataiformulas.cpp:96
namespace f4m_14123b8e0 {
class TESCombatStyle {
public:
    uint8_t unk000[0x28];
    float fOffensiveMult;
};
class CombatTargetLocation;
bool CombatTargetLocation_CheckAngle(const CombatTargetLocation* pLoc, const NiPoint3& akOrigin, const NiPoint3& akTarget, float afAngle);
struct ActorHandle { uint32_t iBits; };
class Actor {
public:
    uint8_t unk000[0x14];
    uint32_t uiHandle;
    uint8_t unk018[0xd0 - 0x18];
    NiPoint3 kLocation;
    uint8_t unkdc[0x380 - 0xdc];
    uint32_t uiProcessStamp;
    uint8_t unk384[0x490 - 0x384];
};
class PlayerCharacter : public Actor {
public:
    uint8_t unk490[0xcc4 - 0x490];
    uint32_t uiGroupCount;
};
class CombatTargetMap;
CombatTargetLocation* CombatTargetMap_GetReservedTargetLocation(const CombatTargetMap* pMap, uint32_t auiID, const ActorHandle& arHandle);
ActorHandle* BSPointerHandleManagerInterface_GetCurrentHandle(ActorHandle* apOut, const Actor* apActor);
TESCombatStyle* Actor_GetCombatStyle(const Actor* apActor);
bool Actor_IsPointInAimCone(const Actor* pActor, const NiPoint3& akPoint, float afAngle);
extern uint32_t hPlayer;
extern PlayerCharacter* pPlayer;
extern CombatTargetMap* DAT_145ad8390;
extern const float DAT_142c48d60;
extern const float DAT_14371cbf8;
extern const float DEG_1_f;
extern const float DAT_142c49180;
class CombatAIFormulas {
public:
    static float CalcGroupOffensiveMult(const Actor* apActor);
};
// src: PC_PDB_2019 0x14123b8e0
float CombatAIFormulas::CalcGroupOffensiveMult(const Actor* apActor)
{
    float fMult = DAT_142c48d60;
    if (apActor->uiProcessStamp == hPlayer && pPlayer->uiGroupCount > 1) {
        TESCombatStyle* pStyle = Actor_GetCombatStyle(apActor);
        if (pStyle->fOffensiveMult < fMult) {
            float fCone = DEG_1_f * DAT_14371cbf8 * DAT_142c49180;
            if (Actor_IsPointInAimCone(pPlayer, apActor->kLocation, fCone)) {
                ActorHandle kHandle;
                uint32_t uiPlayerID = pPlayer->uiHandle;
                CombatTargetLocation* pLoc = CombatTargetMap_GetReservedTargetLocation(DAT_145ad8390, uiPlayerID, *BSPointerHandleManagerInterface_GetCurrentHandle(&kHandle, apActor));
                if (pLoc) {
                    if (!CombatTargetLocation_CheckAngle(pLoc, pPlayer->kLocation, apActor->kLocation, fMult))
                        return powf(pStyle->fOffensiveMult, (float)pPlayer->uiGroupCount - fMult);
                }
                return fMult;
            }
            return powf(pStyle->fOffensiveMult, (float)pPlayer->uiGroupCount - fMult);
        } else {
            return fMult;
        }
    }
    return fMult;
}
}   // namespace f4m_14123b8e0

// @f4 0x14123ba80
// CombatAIFormulas::Interpolate   combataiformulas.cpp:150
namespace f4m_14123ba90 {
// Blends between the two ranges depending on the factor.  src: reasoned name
float CombatAIFormulas_Interpolate(float fFactor, float fFrom, float fMiddle, float fTo)
{
    float fResult;

    if (fFactor > 0.0f)
        fResult = (fTo - fMiddle) * fFactor + fMiddle;
    else
        fResult = (fMiddle - fFrom) * (fFactor + 1.0f) + fFrom;

    return fResult;
}
}   // namespace f4m_14123ba90

// @f4 0x14123bb60
// <lambda_b234320dd108571be0a9083bc9c196d4>::operator()   combatmathutilities.h:346
namespace f4m_14123bb70 {
// A comparer whose test is whether a 16-bit key equals the value it is given.
struct KeyComparer
{
	bool lambda_b234320d_op_call(const unsigned short& a_key, unsigned short a_value) const;
};

bool KeyComparer::lambda_b234320d_op_call(const unsigned short& a_key, unsigned short a_value) const
{
	return a_key == a_value;
}
}   // namespace f4m_14123bb70

// @f4 0x14123bb70
// <lambda_b234320dd108571be0a9083bc9c196d4>::<helper_func_cdecl>   combatmathutilities.h:346
namespace f4m_14123bb80 {
struct UnkObject_14123bb80 {
    uint16_t unk00;
};

// Compares the object's 16-bit value with a candidate.
bool lambda_b234320d(UnkObject_14123bb80* obj, uint16_t candidate)
{
    return obj->unk00 == candidate;
}
}   // namespace f4m_14123bb80
