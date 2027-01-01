#include "f4_common.h"
#include "Actor.h"
#include "TESObjectREFR.h"
#include "Setting.h"
#include <intrin.h>
#include "NiPoint3.h"
#include <math.h>

// @f4 0x14123dfb0
// CombatAIFormulas::CalcMeleeAttackChance   combataiformulas_melee.cpp:68
namespace f4m_14123dfc0 {
extern float AITimer_fTimer;
extern const float DAT_142c48d60;

class AITimeStamp {
public:
  float fTime;
  float GetAge() const { return AITimer_fTimer - fTime; }
};
class CombatState {
public:
  char stateData[0x58];
  AITimeStamp LastAttackTimeStamp;
  char moreState[0x64 - 0x5c];
  AITimeStamp TargetIncapacitatedTimeStamp;
};
class CombatController {
public:
  char controllerState[0x48];
  CombatState *pCombatState;
};
class TESRace {
public:
  char raceComponents[0x1d8];
  unsigned flags;
  bool HasFlag(unsigned bit) const { return ((flags >> bit) & 1) != 0; }
};
class TESCombatStyle {
public:
  char formData[0x50];
  float fMeleeAttackIncapacitatedMult;
  float fMeleeAttackIncapacitatedMultMin;
  char moreData[0x74 - 0x58];
  float fMeleeAttackRecentlyIncapacitatedMult;
};
class TESObjectREFR {};
class Actor : public TESObjectREFR {
public:
  char refrState[0x130];
  unsigned actorStateFlags;
  char actorState[0x328 - 0x134];
  CombatController *pCombatController;
  char moreState[0x418 - 0x330];
  TESRace *pRace;
  unsigned GetMeleeAttackState() const { return (actorStateFlags >> 25) & 7; }
  TESCombatStyle *GetCombatStyle() const;
  bool GetBlocking() const;
};

extern SettingT<GameSettingCollection> fCombatAttackChanceMin;
extern SettingT<GameSettingCollection> fCombatAttackChanceMax;
extern SettingT<GameSettingCollection> fCombatAttackChanceBlockingSwingMult;
extern SettingT<GameSettingCollection> fCombatAttackChanceBlockingMultMin;
extern SettingT<GameSettingCollection> fCombatAttackChanceBlockingMultMax;
extern SettingT<GameSettingCollection> fCombatAttackWhenIncapacitatedTimeLimit;
extern SettingT<GameSettingCollection> fCombatAttackChanceCrippledMultipleMult;
extern SettingT<GameSettingCollection> fCombatAttackChanceCrippledSingleMult;
extern SettingT<GameSettingCollection> fCombatAttackChanceLastAttackBonusTime;
extern SettingT<GameSettingCollection> fCombatAttackChanceLastAttackBonus;

extern float CombatAIFormulas_CalcModifiedOffensiveMult(Actor *apActor);
extern float CombatAIFormulas_Interpolate(float afValue, float afOutputRangeMin, float afOutputRangeMax);
extern bool CombatUtilities_IsTargetIncapacitated(Actor *apTarget);
extern bool CombatUtilities_IsActorUsingMagic(Actor *apActor);
extern float CombatAIFormulas_CalcDefensiveMult(Actor *apActor);
extern unsigned int CombatFormulas_GetNumCrippledAttackConditions(const Actor &arActor);
extern float CombatAIFormulas_Interpolate_2(float afValue, float afInputRangeMin, float afInputRangeMax, float afOutputRangeMin, float afOutputRangeMax);

static inline float Max(float a, float b) { return a > b ? a : b; }

static inline float GetCrippledMult(Actor *apActor) {
  if (apActor->pRace->HasFlag(19)) {
    unsigned uiCrippled = CombatFormulas_GetNumCrippledAttackConditions(*apActor);
    if (uiCrippled > 1)
      return fCombatAttackChanceCrippledMultipleMult.uValue.f;
    if (uiCrippled)
      return fCombatAttackChanceCrippledSingleMult.uValue.f;
  }
  return DAT_142c48d60;
}

class CombatAIFormulas {
public:
  static float CalcMeleeAttackChance(Actor *apActor, Actor *apTarget);
};

// src: PC_PDB_2019 0x14123dfc0
float CombatAIFormulas::CalcMeleeAttackChance(Actor *apActor, Actor *apTarget) {
  float fChance = CombatAIFormulas_Interpolate(CombatAIFormulas_CalcModifiedOffensiveMult(apActor), fCombatAttackChanceMin.uValue.f,
                                fCombatAttackChanceMax.uValue.f);
  if (CombatUtilities_IsTargetIncapacitated(apTarget)) {
    TESCombatStyle *pStyle = apActor->GetCombatStyle();
    fChance *= Max(pStyle->fMeleeAttackIncapacitatedMult, pStyle->fMeleeAttackIncapacitatedMultMin);
  } else if (apActor->GetBlocking()) {
    unsigned eState = apTarget->GetMeleeAttackState();
    if (eState - 1 <= 1)
      fChance *= fCombatAttackChanceBlockingSwingMult.uValue.f;
    else if (!CombatUtilities_IsActorUsingMagic(apTarget))
      fChance *= CombatAIFormulas_Interpolate(CombatAIFormulas_CalcDefensiveMult(apActor), fCombatAttackChanceBlockingMultMax.uValue.f,
                               fCombatAttackChanceBlockingMultMin.uValue.f);
  }
  if (apActor->pCombatController) {
    AITimeStamp incapacitated = apActor->pCombatController->pCombatState->TargetIncapacitatedTimeStamp;
    if (incapacitated.GetAge() < fCombatAttackWhenIncapacitatedTimeLimit.uValue.f)
      fChance *= apActor->GetCombatStyle()->fMeleeAttackRecentlyIncapacitatedMult;
  }
  fChance *= GetCrippledMult(apActor);
  if (apActor->pCombatController) {
    AITimeStamp lastAttack = apActor->pCombatController->pCombatState->LastAttackTimeStamp;
    float fAge = lastAttack.GetAge();
    float fBonusTime = fCombatAttackChanceLastAttackBonusTime.uValue.f;
    fAge = fAge < fBonusTime ? fAge : fBonusTime;
    fChance *= CombatAIFormulas_Interpolate_2(fAge, 0.0f, fBonusTime, DAT_142c48d60, fCombatAttackChanceLastAttackBonus.uValue.f);
  }
  return fChance;
}
}   // namespace f4m_14123dfc0

// @f4 0x14123e360
// CombatAIFormulas::CalcBlockAttackChance   combataiformulas_melee.cpp:185
namespace f4m_14123e370 {
extern float DAT_14371d6a8;
extern float DAT_14371d690;
extern float AITimer_fTimer;
extern float DAT_14371d858;

float LerpByFactor(float a, float b, float c);

class Actor;

struct CombatStyleStub
{
    char pad00[0x70];
    float fMult;        // 0x70
};

class TESCombatStyle : public CombatStyleStub {};

float CombatAIFormulas_CalcDefensiveMult(Actor* apActor);

struct AITimeStamp
{
    float fTime;
};

struct ProcessStub
{
    char pad00[0x64];
    AITimeStamp stamp;  // 0x64
};

inline float TimeSince(AITimeStamp ts) { return AITimer_fTimer - ts.fTime; }

struct ControllerStub
{
    char pad00[0x48];
    ProcessStub* pProc; // 0x48
};

class Actor
{
public:
    TESCombatStyle* GetCombatStyle() const;

    char pad00[0x328];
    ControllerStub* pCombatController;  // 0x328
};

struct CombatAIFormulas
{
    static float CalcBlockAttackChance(Actor* apActor);
};

// src: PC_PDB_2019 0x14123e370
float CombatAIFormulas::CalcBlockAttackChance(Actor* apActor)
{
    float fChance = LerpByFactor(CombatAIFormulas_CalcDefensiveMult(apActor), DAT_14371d690, DAT_14371d6a8);
    if (apActor->pCombatController)
    {
        float fElapsed = TimeSince(apActor->pCombatController->pProc->stamp);
        if (fElapsed < DAT_14371d858)
            fChance *= apActor->GetCombatStyle()->fMult;
    }
    return fChance;
}
}   // namespace f4m_14123e370

// @f4 0x14123e410
// CombatAIFormulas::CalcBlockChance   combataiformulas_melee.cpp:211
namespace f4m_14123e420 {
struct Actor;
struct BlockChanceShield;
struct BlockChanceCombatStyle;

extern "C"
{
    extern float DAT_14371d738;
    extern float DAT_14371d750;
    extern float DAT_14371d768;
    extern float DAT_14371d858;
    extern float AITimer_fTimer;

    float CombatAIFormulas_CalcDefensiveMult(Actor* apActor);
    float CombatAIFormulas_Interpolate(float value, float minimum, float maximum);
    BlockChanceShield* Actor_GetCurrentShield(Actor* apActor, BlockChanceShield* shield);
    BlockChanceCombatStyle* Actor_GetCombatStyle(Actor* apActor);
}

struct CombatState
{
    char pad[0x64];
    struct AITimeStamp
    {
        float fTimeStamp;
    } fLastIncapacitatedTimeStamp;
};

struct CombatController
{
    char pad[0x48];
    CombatState* pCombatState;
};

struct Actor
{
    char pad[0x328];
    CombatController* pCombatController;
};

struct ShieldInstanceData
{
    void** vtable;
    long refCount;
};

struct ShieldInstanceRef
{
    ShieldInstanceData* pPtr;
};

struct BlockChanceShield
{
    void* pObject;
    ShieldInstanceRef spInstanceData;
};

struct CombatStyleMeleeData
{
    float fAttackIncapacitatedMult;
    float fPowerAttackIncapacitatedMult;
    float fPowerAttackBlockingMult;
    float fBashMult;
    float fBashRecoiledMult;
    float fBashAttackMult;
    float fBashPowerAttackMult;
    float fSpecialAttackMult;
    float fBlockWhenIncapacitatedMult;
};

struct BlockChanceCombatStyle
{
    char pad[0x50];
    CombatStyleMeleeData MeleeData;
};

struct CombatAIFormulas
{
    static float CalcBlockChance(Actor* apActor);
};

// src: PC_PDB_2019 0x14123e420
float CombatAIFormulas::CalcBlockChance(Actor* apActor)
{
    float defensiveMult = CombatAIFormulas_CalcDefensiveMult(apActor);
    float blockChance = CombatAIFormulas_Interpolate(defensiveMult, DAT_14371d738, DAT_14371d750);
    BlockChanceShield currentShield;
    BlockChanceShield* shield = Actor_GetCurrentShield(apActor, &currentShield);
    ShieldInstanceData* instanceData = currentShield.spInstanceData.pPtr;
    bool noShield = shield->pObject == nullptr;

    if (instanceData != nullptr && _InterlockedDecrement(&instanceData->refCount) == 0)
    {
        reinterpret_cast<void (__fastcall *)(ShieldInstanceData*, unsigned int)>(instanceData->vtable[0])(instanceData, 1);
    }

    if (noShield)
    {
        blockChance *= DAT_14371d768;
    }

    CombatController* combatController = apActor->pCombatController;
    if (combatController != nullptr)
    {
        CombatState::AITimeStamp lastIncapacitatedTimeStamp = combatController->pCombatState->fLastIncapacitatedTimeStamp;
        float timeSinceIncapacitated = AITimer_fTimer - lastIncapacitatedTimeStamp.fTimeStamp;
        if (timeSinceIncapacitated < DAT_14371d858)
        {
            return blockChance * Actor_GetCombatStyle(apActor)->MeleeData.fBlockWhenIncapacitatedMult;
        }
    }

    return blockChance;
}
}   // namespace f4m_14123e420

// @f4 0x14123e770
// CombatAIFormulas::CalcParryChance   combataiformulas_melee.cpp:327
namespace f4m_14123e780 {
float LerpByFactor(float factor, float from, float to); // src: the import's mangled name

extern float AITimer_fTimer; // the running game time, in seconds
extern float DAT_14371d870; // 0.0
extern float DAT_14371d888; // 1.0
extern float DAT_14371d858; // 1.0 (seconds)

// A time stamp (copied as a whole).
struct FUN_14123e780_Stamp
{
    float time;
};

struct FUN_14123e780_State
{
    uint8_t             unk00[0x64];
    FUN_14123e780_Stamp lastHit; // 0x64
};

struct FUN_14123e780_Link
{
    uint8_t              unk00[0x48];
    FUN_14123e780_State* state; // 0x48
};

struct FUN_14123e780_Settings
{
    uint8_t unk00[0x70];
    float   scale; // 0x70
};

// Reasoned: a factor from 0 to 1, scaled down for one second after the last hit.
struct FUN_14123e780_Actor
{
    float                   CombatAIFormulas_CalcDefensiveMult();
    FUN_14123e780_Settings* Actor_GetCombatStyle();
    float                   CombatAIFormulas_CalcParryChance();

    uint8_t             unk000[0x328];
    FUN_14123e780_Link* link; // 0x328
};

float FUN_14123e780_Actor::CombatAIFormulas_CalcParryChance()
{
    float factor = LerpByFactor(CombatAIFormulas_CalcDefensiveMult(), DAT_14371d870, DAT_14371d888);
    if (link)
    {
        FUN_14123e780_Stamp stamp = link->state->lastHit;
        if (AITimer_fTimer - stamp.time < DAT_14371d858)
            factor *= Actor_GetCombatStyle()->scale;
    }
    return factor;
}
}   // namespace f4m_14123e780
