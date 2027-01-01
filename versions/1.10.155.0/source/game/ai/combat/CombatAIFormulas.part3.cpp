#include "f4_common.h"
#include <emmintrin.h>
#include "NiPoint3.h"
#include <math.h>
#include "BSTArray.h"
#include <intrin.h>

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
