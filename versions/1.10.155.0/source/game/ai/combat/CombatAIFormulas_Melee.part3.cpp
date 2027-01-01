#include "f4_common.h"
#include "TESObjectREFR.h"
#include <emmintrin.h>
#include <intrin.h>

// @f4 0x14123e150
// CombatAIFormulas::CalcAttackChance   combataiformulas_melee.cpp:152
namespace f4m_14123e160 {
extern float DAT_142c48d60;

class BGSAttackData
{
public:
    char pad00[0x1c];
    float fAttackChance;        // 0x1c
    char pad20[0x8];
    uint32_t uiFlags;           // 0x28
    bool IsBlockable() const { return (uiFlags >> 2) & 1; }
};

class TESCombatStyle
{
public:
    char pad00[0x50];
    float fMultA;               // 0x50
    float fMultB;               // 0x54
    float fMultC;               // 0x58
};

class Actor : public TESObjectREFR
{
public:
    bool GetBlocking() const;
    TESCombatStyle* GetCombatStyle() const;
};

class CombatUtilities
{
public:
    static bool IsTargetWithinStrikeAngle(Actor* apActor, TESObjectREFR* apTarget, BGSAttackData* apAttackData, float afAngle, float* apOut, bool abFlag);
    static bool IsTargetIncapacitated(Actor* apActor);
};

class CombatAIFormulas
{
public:
    static float CalcAttackChance(Actor* apActor, Actor* apTarget, BGSAttackData* apAttackData);
};

// src: PC_PDB_2019 0x14123e160
float CombatAIFormulas::CalcAttackChance(Actor* apActor, Actor* apTarget, BGSAttackData* apAttackData)
{
    float fChance = apAttackData->fAttackChance;
    if (CombatUtilities::IsTargetIncapacitated(apTarget))
    {
        TESCombatStyle* pStyle = apActor->GetCombatStyle();
        fChance *= apAttackData->IsBlockable() ? pStyle->fMultB : pStyle->fMultA;
    }
    else if (apAttackData->IsBlockable())
    {
        if (apTarget->GetBlocking() && CombatUtilities::IsTargetWithinStrikeAngle(apTarget, apActor, 0, DAT_142c48d60, 0, false))
            fChance *= apActor->GetCombatStyle()->fMultC;
    }
    return fChance;
}
}   // namespace f4m_14123e160

// @f4 0x14123e220
// CombatAIFormulas::CalcMeleeRetargetAttackChance   combataiformulas_melee.cpp:118
namespace f4m_14123e230 {
extern const float DAT_142c48d60;
extern float DAT_14371d5b8;
extern float DAT_14371d5a0;
extern float DAT_14371d4c8;
extern float DAT_14371d4b0;
extern float AITimer_fTimer;
extern float DAT_14371d360;
extern float DAT_14371d348;

struct AITimeStamp {
    float fTimeStamp;

    float GetElapsedTime() const {
        return AITimer_fTimer - fTimeStamp;
    }
};

struct Block64 {
    uint64_t m_q0;
    uint64_t m_q1;
    uint64_t m_q2;
    uint64_t m_q3;
    uint64_t m_q4;
    uint64_t m_q5;
    uint64_t m_q6;
    uint64_t m_q7;
};

class TESCombatStyle {
public:
    Block64 m_blk0;
    Block64 m_blk1;
    Block64 m_blk2;
    uint64_t m_fieldC0;
    uint64_t m_fieldC8;
    uint64_t m_fieldD0;
    uint64_t m_fieldD8;
    uint32_t uiFlags;

    bool AllowMeleeRetarget() const {
        return (static_cast<uint8_t>(uiFlags >> 4) & 1) != 0;
    }
};

class TESRace {
public:
    Block64 m_blk0;
    Block64 m_blk1;
    Block64 m_blk2;
    Block64 m_blk3;
    Block64 m_blk4;
    Block64 m_blk5;
    Block64 m_blk6;
    uint64_t m_field1C0;
    uint64_t m_field1C8;
    uint64_t m_field1D0;
    uint32_t uiFlags;

    bool CanCripple() const {
        return (static_cast<uint8_t>(uiFlags >> 19) & 1) != 0;
    }
};

class CombatState {
public:
    Block64 m_blk0;
    uint64_t m_field40;
    uint64_t m_field48;
    uint64_t m_field50;
    AITimeStamp kLastAttackTime;

    AITimeStamp GetLastAttackTime() const {
        return kLastAttackTime;
    }
};

class CombatController {
public:
    Block64 m_blk0;
    uint64_t m_field40;
    CombatState* pCombatState;
};

class Actor {
public:
    Block64 m_blk0;
    Block64 m_blk1;
    Block64 m_blk2;
    Block64 m_blk3;
    Block64 m_blk4;
    Block64 m_blk5;
    Block64 m_blk6;
    Block64 m_blk7;
    Block64 m_blk8;
    Block64 m_blk9;
    Block64 m_blk10;
    Block64 m_blk11;
    uint64_t m_field300;
    uint64_t m_field308;
    uint64_t m_field310;
    uint64_t m_field318;
    uint64_t m_field320;
    CombatController* pCombatController;
    Block64 m_blk12;
    Block64 m_blk13;
    Block64 m_blk14;
    uint64_t m_field3F0;
    uint64_t m_field3F8;
    uint64_t m_field400;
    uint64_t m_field408;
    uint64_t m_field410;
    TESRace* pRace;

    TESCombatStyle* GetCombatStyle() const;
};

class CombatFormulas {
public:
    static unsigned int GetNumCrippledAttackConditions(const Actor& arActor);
};

class CombatAIFormulas {
public:
    static float CalcModifiedOffensiveMult(Actor* apActor);
    static float CalcMeleeRetargetAttackChance(Actor* apActor);
};

float LerpByFactor(float afFactor, float afMin, float afMax);
float MapRangeClamped(float afValue, float afInMin, float afInMax, float afOutMin, float afOutMax);

inline float GetCrippleAttackChanceMult(const Actor* apActor) {
    if (apActor->pRace->CanCripple()) {
        unsigned int uiCrippled = CombatFormulas::GetNumCrippledAttackConditions(*apActor);
        if (uiCrippled > 1) {
            return DAT_14371d4c8;
        }
        if (uiCrippled != 0) {
            return DAT_14371d4b0;
        }
    }
    return DAT_142c48d60;
}

// src: PC_PDB_2019 0x14123e230
float CombatAIFormulas::CalcMeleeRetargetAttackChance(Actor* apActor) {
    float fChance = 0.0f;
    if (apActor->GetCombatStyle()->AllowMeleeRetarget()) {
        fChance = LerpByFactor(CalcModifiedOffensiveMult(apActor), DAT_14371d5a0, DAT_14371d5b8);
        fChance *= GetCrippleAttackChanceMult(apActor);

        CombatController* pController = apActor->pCombatController;
        if (pController) {
            float fMaxTime = DAT_14371d360;
            float fElapsed = pController->pCombatState->GetLastAttackTime().GetElapsedTime();
            if (fElapsed >= fMaxTime) {
                fElapsed = fMaxTime;
            }
            fChance *= MapRangeClamped(fElapsed, 0.0f, fMaxTime, DAT_142c48d60, DAT_14371d348);
        }
    }
    return fChance;
}
}   // namespace f4m_14123e230

// @f4 0x14123e330
// CombatAIFormulas::CalcSpecialAttackChance   combataiformulas_melee.cpp:173
namespace f4m_14123e340 {
char* Actor_GetCombatStyle(void* object);
float CombatAIFormulas_Interpolate(float value, float low, float high);
extern float DAT_14371d5e8;
extern float DAT_14371d600;

// src: reasoned name (passes the float at offset 0x6C of the object Actor_GetCombatStyle returns, with the two global limits
// DAT_14371d5e8 and DAT_14371d600, on to CombatAIFormulas_Interpolate).
float CombatAIFormulas_CalcSpecialAttackChance(void* object)
{
    return CombatAIFormulas_Interpolate(*reinterpret_cast<float*>(Actor_GetCombatStyle(object) + 0x6C), DAT_14371d5e8, DAT_14371d600);
}
}   // namespace f4m_14123e340

// @f4 0x14123e6b0
// CombatAIFormulas::CalcBashChanceMult   combataiformulas_melee.cpp:307
namespace f4m_14123e6c0 {
struct Result_14123e6c0
{
    uint8_t unk00[0x5c];    
    float unk5c;            
    float unk60;            
    float unk64;            
    float unk68;            
};

struct Subject_14123e6c0
{
    uint8_t unk00[0x134];   
    uint8_t unk134;         
};

extern int BGSEquipIndex_INVALID;
extern float DAT_142c48d60;
extern float DAT_14371d300;

Result_14123e6c0* Actor_GetCombatStyle(void* first, Subject_14123e6c0* second);
bool Actor_IsPowerAttacking(Subject_14123e6c0* subject);
bool Actor_IsAttacking(Subject_14123e6c0* subject, int value);
bool Actor_GetBlocking(Subject_14123e6c0* subject);
bool CombatUtilities_IsTargetWithinStrikeAngle(Subject_14123e6c0* subject, void* first, int mode, float scale, void* unused, bool flag);

float CombatAIFormulas_CalcBashChanceMult(void* first, Subject_14123e6c0* second)
{
    Result_14123e6c0* result = Actor_GetCombatStyle(first, second);
    float value = result->unk5c;

    if (second->unk134 & 0xc0)
        value *= result->unk60;
    else if (Actor_IsPowerAttacking(second))
        value *= result->unk68;
    else if (Actor_IsAttacking(second, BGSEquipIndex_INVALID))
        value *= result->unk64;
    else if (Actor_GetBlocking(second))
        if (CombatUtilities_IsTargetWithinStrikeAngle(second, first, 0, DAT_142c48d60, 0, false))
            value *= DAT_14371d300;

    return value;
}
}   // namespace f4m_14123e6c0
