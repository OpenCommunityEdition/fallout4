#include "f4_common.h"
#include "Setting.h"
#include "NiRefObject.h"
#include "NiPoint3.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "TESForm.h"
#include <float.h>
#include <stdint.h>
#include <intrin.h>
#include <stddef.h>
#include <xmmintrin.h>

// @f4 0x14123f4c0
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_14123f4d0 {
extern unsigned char* DAT_1458cd0a0;
void BSResource_Streamer_RescheduleEntry(void* apList, void* apObject, unsigned int auiValue);

bool lambda_3917b636_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_14123f4d0

// @f4 0x14123f510
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_14123f520 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_4b841932_op_call(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458cd0a0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_14123f520

// @f4 0x14123f600
// CombatAIFormulas::CalcRangedBowAttackChance   combataiformulas_ranged.cpp:150
namespace f4m_14123f610 {
float LerpByFactor(float value, float from, float to);
float CombatAIFormulas_CalcRangedModifiedOffensiveMult(void* actor);
float CombatAIFormulas_Interpolate(float value, float fromLow, float fromHigh, float toLow, float toHigh);

extern float DAT_14371e290;
extern float DAT_14371e2a8;
extern float DAT_14371e2c0;
extern float DAT_14371e2d8;
extern float AITimer_fTimer;

struct TimeStamp {
    float seconds;
};

struct CombatState {
    uint8_t unk00[0x58];
    TimeStamp lastHit;
};

struct CombatProcess {
    uint8_t unk00[0x48];
    CombatState* state;
};

struct CombatActor {
    float CombatAIFormulas_CalcRangedBowAttackChance();

    uint8_t unk000[0x328];
    CombatProcess* process;
};

// The actor's aggression, raised while recently hit.
float CombatActor::CombatAIFormulas_CalcRangedBowAttackChance() {
    float base = LerpByFactor(CombatAIFormulas_CalcRangedModifiedOffensiveMult(this), DAT_14371e290, DAT_14371e2a8);
    if (process) {
        TimeStamp hit = process->state->lastHit;
        float elapsed = AITimer_fTimer - hit.seconds;
        float limit = DAT_14371e2c0;
        if (elapsed >= limit) {
            elapsed = limit;
        }
        return CombatAIFormulas_Interpolate(elapsed, 0.0f, limit, 0.0f, DAT_14371e2d8 * base) + base;
    }
    return base;
}
}   // namespace f4m_14123f610

// @f4 0x14123f750
// CombatAIFormulas::CalcRangedGunAttackChance   combataiformulas_ranged.cpp:189
namespace f4m_14123f760 {
extern float DAT_14371d918;
extern float DAT_14371d930;

float LerpByFactor(float, float, float);
float CombatAIFormulas_CalcRangedModifiedOffensiveMult();

float CombatAIFormulas_CalcRangedGunAttackChance()
{
    return LerpByFactor(CombatAIFormulas_CalcRangedModifiedOffensiveMult(), DAT_14371d918, DAT_14371d930);
}
}   // namespace f4m_14123f760

// @f4 0x14123f780
// CombatAIFormulas::CalcRangedGunFireWaitTime   combataiformulas_ranged.cpp:200
namespace f4m_14123f790 {
class TESRace {
public:
  char raceComponents[0x1d8];
  unsigned flags;
  bool HasFlag(unsigned bit) const { return ((flags >> bit) & 1) != 0; }
};

class IMovementState {
public:
  virtual void Unk00();
  virtual void Unk01();
  virtual void Unk02();
  virtual void Unk03();
  virtual void Unk04();
  virtual void Unk05();
  virtual void Unk06();
  virtual float GetCurrentSpeed() const;
};

class TESObjectREFR {};
class Actor : public TESObjectREFR {
public:
  char refrAndMagicTarget[0x128];
  IMovementState movementState;
  char actorState[0x418 - 0x130];
  TESRace *pRace;
};

extern const float TESObjectWEAP_fDefaultFireSeconds;

class TESObjectWEAP {
public:
  struct RangedData {
    char projectileSettings[8];
    float chargeTime;
  };
  struct InstanceData {
    char audioAndImpact[0x98];
    RangedData *pRangedData;
    char effects[0x28];
    float fSpeed;
    char range[0xc];
    float fAttackDelaySec;
  };
  RangedData *GetRangedData(const InstanceData *data) const {
    if (data && data->pRangedData)
      return data->pRangedData;
    return WeaponData.pRangedData;
  }
  float ChargeTime(const InstanceData *data) const {
    float result = TESObjectWEAP_fDefaultFireSeconds;
    RangedData *ranged = GetRangedData(data);
    if (ranged)
      result = ranged->chargeTime;
    return result;
  }
  float Speed(const InstanceData *data) const {
    return data ? data->fSpeed : WeaponData.fSpeed;
  }
  float AttackDelay(const InstanceData *data) const {
    return data ? data->fAttackDelaySec : WeaponData.fAttackDelaySec;
  }
  char formComponents[0x198];
  InstanceData WeaponData;
};
template <class T> class BGSObjectInstanceT {
public:
  T *object;
  typename T::InstanceData *data;
  float ChargeTime() const {
    T *weapon = object;
    return weapon->ChargeTime(data);
  }
  float Speed() const {
    T *weapon = object; return weapon->Speed(data);
  }
  float AttackDelay() const {
    T *weapon = object; return weapon->AttackDelay(data);
  }
};
typedef BGSObjectInstanceT<TESObjectWEAP> Weapon;
extern float CombatAIFormulas_CalcRangedModifiedOffensiveMult(Actor &);
extern float CombatAIFormulas_Interpolate_2(float, float, float);
extern float BSRandom_Float(float, float);
extern float CombatAIFormulas_CalcRangedGunRecoil(Actor *, const Weapon &);
extern float CombatAIFormulas_Interpolate(float, float, float, float, float);
extern unsigned CombatFormulas_GetNumCrippledAttackConditions(const Actor &);
extern SettingT<GameSettingCollection> fCombatRangedGunFireWaitTimeMin;
extern SettingT<GameSettingCollection> fCombatRangedGunFireWaitTimeMax;
extern SettingT<GameSettingCollection> fCombatRangedGunSemiAutoRecoilMin;
extern SettingT<GameSettingCollection> fCombatRangedGunSemiAutoRecoilMax;
extern SettingT<GameSettingCollection> fCombatRangedGunFireWaitRecoilTimeMin;
extern SettingT<GameSettingCollection> fCombatRangedGunFireWaitRecoilTimeMax;
extern SettingT<GameSettingCollection>
    fCombatRangedGunFireWaitCrippledMultipleTimeMin;
extern SettingT<GameSettingCollection>
    fCombatRangedGunFireWaitCrippledMultipleTimeMax;
extern SettingT<GameSettingCollection>
    fCombatRangedGunFireWaitCrippledSingleTimeMin;
extern SettingT<GameSettingCollection>
    fCombatRangedGunFireWaitCrippledSingleTimeMax;
extern SettingT<GameSettingCollection> fCombatRangedGunMovementSpeedThreshold;
extern SettingT<GameSettingCollection> fCombatRangedGunMovementSpeedMin;
extern SettingT<GameSettingCollection> fCombatRangedGunMovementSpeedMax;
extern SettingT<GameSettingCollection>
    fCombatRangedGunFireWaitMovementSpeedMultMin;
extern SettingT<GameSettingCollection>
    fCombatRangedGunFireWaitMovementSpeedMultMax;

static inline float CrippledTime(const Actor &arActor) {
  if (arActor.pRace->HasFlag(19)) {
    unsigned injuries = CombatFormulas_GetNumCrippledAttackConditions(arActor);
    if (injuries > 1)
      return BSRandom_Float(
          fCombatRangedGunFireWaitCrippledMultipleTimeMin.uValue.f,
          fCombatRangedGunFireWaitCrippledMultipleTimeMax.uValue.f);
    if (injuries)
      return BSRandom_Float(
          fCombatRangedGunFireWaitCrippledSingleTimeMin.uValue.f,
          fCombatRangedGunFireWaitCrippledSingleTimeMax.uValue.f);
  }
  return 0.0f;
}

class CombatAIFormulas {
public:
  static float CalcRangedGunFireWaitTime(Actor *, const Weapon &);
};

// src: PC_PDB_2019 0x14123f790
float CombatAIFormulas::CalcRangedGunFireWaitTime(Actor *apActor,
                                                  const Weapon &arWeapon) {
  TESObjectWEAP *weapon = arWeapon.object;
  const TESObjectWEAP::InstanceData *data = arWeapon.data;
  float time = weapon->AttackDelay(data) / weapon->Speed(data) -
               weapon->ChargeTime(data) / weapon->Speed(data);
  time = time > 0.0f ? time : 0.0f;
  float offensive = CombatAIFormulas_CalcRangedModifiedOffensiveMult(*apActor);
  float maxWait =
      CombatAIFormulas_Interpolate_2(offensive, fCombatRangedGunFireWaitTimeMax.uValue.f,
                    fCombatRangedGunFireWaitTimeMin.uValue.f);
  time += BSRandom_Float(0.0f, BSRandom_Float(0.0f, maxWait));
  float recoil = CombatAIFormulas_CalcRangedGunRecoil(apActor, arWeapon);
  time += CombatAIFormulas_Interpolate(recoil, fCombatRangedGunSemiAutoRecoilMin.uValue.f,
                        fCombatRangedGunSemiAutoRecoilMax.uValue.f,
                        fCombatRangedGunFireWaitRecoilTimeMin.uValue.f,
                        fCombatRangedGunFireWaitRecoilTimeMax.uValue.f);
  time += CrippledTime(*apActor);
  float speedMult = 0.0f;
  float speed = apActor->movementState.GetCurrentSpeed();
  if (speed >= fCombatRangedGunMovementSpeedThreshold.uValue.f) {
    float multMin = fCombatRangedGunFireWaitMovementSpeedMultMin.uValue.f;
    speedMult = BSRandom_Float(
        multMin,
        CombatAIFormulas_Interpolate(speed, fCombatRangedGunMovementSpeedMin.uValue.f,
                      fCombatRangedGunMovementSpeedMax.uValue.f, multMin,
                      fCombatRangedGunFireWaitMovementSpeedMultMax.uValue.f));
  }
  return (speedMult + 1.0f) * time;
}
}   // namespace f4m_14123f790

// @f4 0x14123f970
// CombatAIFormulas::CalcRangedGunSuppressionFireWaitTime   combataiformulas_ranged.cpp:233
namespace f4m_14123f980 {
class TESRace {
public:
  char raceComponents[0x1d8];
  unsigned flags;
  bool HasFlag(unsigned bit) const { return ((flags >> bit) & 1) != 0; }
};

class IMovementState {
public:
  virtual void Unk00();
  virtual void Unk01();
  virtual void Unk02();
  virtual void Unk03();
  virtual void Unk04();
  virtual void Unk05();
  virtual void Unk06();
  virtual float GetCurrentSpeed() const;
};

class TESObjectREFR {};
class Actor : public TESObjectREFR {
public:
  char refrAndMagicTarget[0x128];
  IMovementState movementState;
  char actorState[0x418 - 0x130];
  TESRace *pRace;
};

extern const float TESObjectWEAP_fDefaultFireSeconds;

class TESObjectWEAP {
public:
  struct RangedData {
    char projectileSettings[8];
    float chargeTime;
  };
  struct InstanceData {
    char audioAndImpact[0x98];
    RangedData *pRangedData;
    char effects[0x28];
    float fSpeed;
    char range[0xc];
    float fAttackDelaySec;
  };
  RangedData *GetRangedData(const InstanceData *data) const {
    if (data && data->pRangedData)
      return data->pRangedData;
    return WeaponData.pRangedData;
  }
  float ChargeTime(const InstanceData *data) const {
    float result = TESObjectWEAP_fDefaultFireSeconds;
    RangedData *ranged = GetRangedData(data);
    if (ranged)
      result = ranged->chargeTime;
    return result;
  }
  float Speed(const InstanceData *data) const {
    return data ? data->fSpeed : WeaponData.fSpeed;
  }
  float AttackDelay(const InstanceData *data) const {
    return data ? data->fAttackDelaySec : WeaponData.fAttackDelaySec;
  }
  char formComponents[0x198];
  InstanceData WeaponData;
};
template <class T> class BGSObjectInstanceT {
public:
  T *object;
  typename T::InstanceData *data;
  float ChargeTime() const {
    T *weapon = object;
    return weapon->ChargeTime(data);
  }
  float Speed() const {
    T *weapon = object; return weapon->Speed(data);
  }
  float AttackDelay() const {
    T *weapon = object; return weapon->AttackDelay(data);
  }
};
typedef BGSObjectInstanceT<TESObjectWEAP> Weapon;
extern float CombatAIFormulas_CalcRangedModifiedOffensiveMult(Actor &);
extern float CombatAIFormulas_Interpolate_2(float, float, float);
extern float BSRandom_Float(float, float);
extern float CombatAIFormulas_CalcRangedGunRecoil(Actor *, const Weapon &);
extern float CombatAIFormulas_Interpolate(float, float, float, float, float);
extern unsigned CombatFormulas_GetNumCrippledAttackConditions(const Actor &);
extern SettingT<GameSettingCollection> fCombatRangedGunSuppressionFireWaitTimeMin;
extern SettingT<GameSettingCollection> fCombatRangedGunSuppressionFireWaitTimeMax;
extern SettingT<GameSettingCollection> fCombatRangedGunSemiAutoRecoilMin;
extern SettingT<GameSettingCollection> fCombatRangedGunSemiAutoRecoilMax;
extern SettingT<GameSettingCollection> fCombatRangedGunSuppressionFireWaitRecoilTimeMin;
extern SettingT<GameSettingCollection> fCombatRangedGunSuppressionFireWaitRecoilTimeMax;
extern SettingT<GameSettingCollection>
    fCombatRangedGunFireWaitCrippledMultipleTimeMin;
extern SettingT<GameSettingCollection>
    fCombatRangedGunFireWaitCrippledMultipleTimeMax;
extern SettingT<GameSettingCollection>
    fCombatRangedGunFireWaitCrippledSingleTimeMin;
extern SettingT<GameSettingCollection>
    fCombatRangedGunFireWaitCrippledSingleTimeMax;
extern SettingT<GameSettingCollection> fCombatRangedGunMovementSpeedThreshold;
extern SettingT<GameSettingCollection> fCombatRangedGunMovementSpeedMin;
extern SettingT<GameSettingCollection> fCombatRangedGunMovementSpeedMax;
extern SettingT<GameSettingCollection>
    fCombatRangedGunFireWaitMovementSpeedMultMin;
extern SettingT<GameSettingCollection>
    fCombatRangedGunFireWaitMovementSpeedMultMax;

static inline float CrippledTime(const Actor &arActor) {
  if (arActor.pRace->HasFlag(19)) {
    unsigned injuries = CombatFormulas_GetNumCrippledAttackConditions(arActor);
    if (injuries > 1)
      return BSRandom_Float(
          fCombatRangedGunFireWaitCrippledMultipleTimeMin.uValue.f,
          fCombatRangedGunFireWaitCrippledMultipleTimeMax.uValue.f);
    if (injuries)
      return BSRandom_Float(
          fCombatRangedGunFireWaitCrippledSingleTimeMin.uValue.f,
          fCombatRangedGunFireWaitCrippledSingleTimeMax.uValue.f);
  }
  return 0.0f;
}

class CombatAIFormulas {
public:
  static float CalcRangedGunSuppressionFireWaitTime(Actor *, const Weapon &);
};

// src: PC_PDB_2019 0x14123f980
float CombatAIFormulas::CalcRangedGunSuppressionFireWaitTime(Actor *apActor,
                                                  const Weapon &arWeapon) {
  TESObjectWEAP *weapon = arWeapon.object;
  const TESObjectWEAP::InstanceData *data = arWeapon.data;
  float time = weapon->AttackDelay(data) / weapon->Speed(data) -
               weapon->ChargeTime(data) / weapon->Speed(data);
  time = time > 0.0f ? time : 0.0f;
  float offensive = CombatAIFormulas_CalcRangedModifiedOffensiveMult(*apActor);
  float maxWait =
      CombatAIFormulas_Interpolate_2(offensive, fCombatRangedGunSuppressionFireWaitTimeMax.uValue.f,
                    fCombatRangedGunSuppressionFireWaitTimeMin.uValue.f);
  time += BSRandom_Float(0.0f, BSRandom_Float(0.0f, maxWait));
  float recoil = CombatAIFormulas_CalcRangedGunRecoil(apActor, arWeapon);
  time += CombatAIFormulas_Interpolate(recoil, fCombatRangedGunSemiAutoRecoilMin.uValue.f,
                        fCombatRangedGunSemiAutoRecoilMax.uValue.f,
                        fCombatRangedGunSuppressionFireWaitRecoilTimeMin.uValue.f,
                        fCombatRangedGunSuppressionFireWaitRecoilTimeMax.uValue.f);
  time += CrippledTime(*apActor);
  float speedMult = 0.0f;
  float speed = apActor->movementState.GetCurrentSpeed();
  if (speed >= fCombatRangedGunMovementSpeedThreshold.uValue.f) {
    float multMin = fCombatRangedGunFireWaitMovementSpeedMultMin.uValue.f;
    speedMult = BSRandom_Float(
        multMin,
        CombatAIFormulas_Interpolate(speed, fCombatRangedGunMovementSpeedMin.uValue.f,
                      fCombatRangedGunMovementSpeedMax.uValue.f, multMin,
                      fCombatRangedGunFireWaitMovementSpeedMultMax.uValue.f));
  }
  return (speedMult + 1.0f) * time;
}
}   // namespace f4m_14123f980

// @f4 0x14123fb60
// CombatAIFormulas::CalcRangedGunBurstFireTime   combataiformulas_ranged.cpp:277
namespace f4m_14123fb70 {
class BSHandleRefObject : public NiRefObject
{
};

template <unsigned int IndexBits, unsigned int AgeBits>
class BSUntypedPointerHandle
{
public:
    unsigned int iHandle;  // guess
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {};

class BaseFormComponent
{
public:
    virtual ~BaseFormComponent();
};

class TESFile;
struct TESFileContainer { TESFile** pFiles; };

class TESForm : public BaseFormComponent
{
public:
    TESFileContainer SourceFiles;     // +08
    unsigned int iFormFlags;          // +10
    unsigned int iFormID;             // +14
    unsigned short sInGameFormFlags;  // +18
    unsigned char cFormType;          // +1A
};

template <class T> class BSTEventSink { public: virtual ~BSTEventSink(); };

template <class T>
class BSTEventSource
{
public:
    BSSpinLock mLock;
    BSTArray<BSTEventSink<T>*> pSinksA;
    BSTArray<BSTEventSink<T>*> pPendingRegistersA;
    BSTArray<BSTEventSink<T>*> pPendingUnregistersA;
    unsigned char cNotifying;
};

struct BSActiveGraphIfInactiveEvent;
struct BSAnimationGraphEvent;
namespace BGSInventoryListEvent { struct Event; }
namespace ActorValueEvents { struct ActorValueChangedEvent; }
class IAnimationGraphManagerHolder { public: virtual ~IAnimationGraphManagerHolder(); };
class IKeywordFormBase { public: virtual ~IKeywordFormBase(); };
class ActorValueOwner { public: virtual ~ActorValueOwner(); };

// Layout not modelled (48 bytes).
struct OBJ_REFR
{
    uint64_t uiUnknown00, uiUnknown08, uiUnknown10, uiUnknown18, uiUnknown20, uiUnknown28;   // meaning unknown
};
class TESObjectCELL;
class LOADED_REF_DATA;
class BGSInventoryList;

class TESObjectREFR : public TESForm, public BSHandleRefObject,
    public BSTEventSink<BSActiveGraphIfInactiveEvent>, public BSTEventSink<BSAnimationGraphEvent>,
    public BSTEventSink<BGSInventoryListEvent::Event>, public IAnimationGraphManagerHolder, public IKeywordFormBase,
    public ActorValueOwner, public BSTEventSource<ActorValueEvents::ActorValueChangedEvent>
{
public:
    TESObjectCELL* pParentCell;         // +0xB8
    OBJ_REFR data;                      // +0xC0
    LOADED_REF_DATA* pLoadedData;       // +0xF0
    BGSInventoryList* pInventoryList;   // +0xF8
    uint64_t uiUnknown100;              // meaning unknown
    unsigned short usRefScale;          // +0x108
    unsigned char eModelState;          // +0x10A
    bool bPredestroyed;                 // +0x10B
    uint32_t uiUnknown10C;              // meaning unknown
};

class MagicTarget
{
public:
    virtual ~MagicTarget();
    uint64_t uiUnknown08;   // meaning unknown
    uint64_t uiUnknown10;   // meaning unknown
};
class ActorState
{
public:
    virtual ~ActorState();
    uint64_t uiUnknown08;   // meaning unknown
};
class IPostAnimationChannelUpdateFunctor { public: virtual ~IPostAnimationChannelUpdateFunctor(); };
class BSMovementDataChangedEvent;
class BSTransformDeltaEvent;
class BSSubGraphActivationUpdate;
class bhkCharacterMoveFinishEvent;
class bhkNonSupportContactEvent;
class bhkCharacterStateChangeEvent;
struct MovementMessageUpdateRequestImmediate;
namespace PerkValueEvents { struct PerkValueChangedEvent; struct PerkEntryUpdatedEvent; }
struct ActorCPMEvent;
class BGSLocation; class AIProcess; class ActorMover; class BGSKeyword; class TESPackage; class CombatController;
class TESFaction; class BGSDialogueBranch; class ActorMagicCaster; class MagicItem; class CastPowerItem; class TESRace;
template <class T, class Owner> struct NiTFlags
{
    T flags;   // name is a guess
};
struct AITimeStamp { float fTimeStamp; };

class Actor : public TESObjectREFR, public MagicTarget, public ActorState,
    public BSTEventSink<BSMovementDataChangedEvent>, public BSTEventSink<BSTransformDeltaEvent>,
    public BSTEventSink<BSSubGraphActivationUpdate>, public BSTEventSink<bhkCharacterMoveFinishEvent>,
    public BSTEventSink<bhkNonSupportContactEvent>, public BSTEventSink<bhkCharacterStateChangeEvent>,
    public IPostAnimationChannelUpdateFunctor, public BSTEventSource<MovementMessageUpdateRequestImmediate>,
    public BSTEventSource<PerkValueEvents::PerkValueChangedEvent>,
    public BSTEventSource<PerkValueEvents::PerkEntryUpdatedEvent>, public BSTEventSource<ActorCPMEvent>
{
public:
    NiTFlags<unsigned int, Actor> m_uFlags;   // +0x2D0
    float fUpdateTargetTimer;                 // +0x2D4
    NiPoint3 EditorLocCoord;                  // +0x2D8
    NiPoint3 EditorLocRot;                    // +0x2E4
    TESForm* pEditorLocForm;                  // +0x2F0
    BGSLocation* pEditorLocation;             // +0x2F8
    AIProcess* pCurrentProcess;               // +0x300
    ActorMover* pActorMover;                  // +0x308
    BGSKeyword* pSpeakingAnimArchType;        // +0x310
    uint64_t uiUnknown318;                    // meaning unknown
    TESPackage* pInitialPackage;              // +0x320
    CombatController* pCombatController;      // +0x328
    TESFaction* pVendorFaction;               // +0x330
    uint64_t uiUnknown338, uiUnknown340, uiUnknown348, uiUnknown350, uiUnknown358, uiUnknown360,
        uiUnknown368;                         // meaning unknown
    BGSDialogueBranch* pExclusiveBranch;      // +0x370
    uint32_t uiUnknown378;                    // meaning unknown
    BSPointerHandle<TESObjectREFR> hDialogueItemTarget;   // +0x37C
    BSPointerHandle<Actor> hCurrentCombatTarget;          // +0x380
    BSPointerHandle<Actor> hMyKiller;                     // +0x384
    float fCheckMyDeadBodyTimer;              // +0x388
    float fVoiceTimer;                        // +0x38C
    float fVoiceLengthTotal;                  // +0x390
    float fUnderWaterTimer;                   // +0x394
    int iThiefCrimeStamp;                     // +0x398
    int iActionValue;                         // +0x39C
    float fTimeronAction;                     // +0x3A0
    AITimeStamp fCalculateVendorFactionTimer; // +0x3A4
    unsigned int iIntimidateBribeDayStamp;    // +0x3A8
    float fEquippedWeight;                    // +0x3AC
    uint64_t uiUnknown3B0, uiUnknown3B8, uiUnknown3C0;   // meaning unknown
    ActorMagicCaster* pMagicCastersA[4];      // +0x3C8
    MagicItem* pSelectedSpell[4];             // +0x3E8
    CastPowerItem* pCastPowerItems;           // +0x408
    TESForm* pSelectedPower;                  // +0x410
    TESRace* pRace;                           // +0x418
};

class TESFullName : public BaseFormComponent
{
public:
    uint64_t uiUnknown8;  // meaning unknown
};

class TESDescription : public BaseFormComponent
{
public:
    uint64_t uiUnknown8;   // meaning unknown
    uint64_t uiUnknown10;  // meaning unknown
};

class TESSpellList : public BaseFormComponent
{
public:
    uint64_t uiUnknown8;  // meaning unknown
};

class BGSSkinForm : public BaseFormComponent
{
public:
    uint64_t uiUnknown8;  // meaning unknown
};

class BGSBipedObjectForm : public BaseFormComponent
{
public:
    uint64_t uiUnknown8;  // meaning unknown
};

class BGSKeywordForm : public BaseFormComponent, public IKeywordFormBase
{
public:
    uint64_t uiUnknown10;  // meaning unknown
    uint64_t uiUnknown18;  // meaning unknown
};

class BGSAttackDataForm : public BaseFormComponent
{
public:
    uint64_t uiUnknown8;  // meaning unknown
};

class BGSPropertySheet : public BaseFormComponent
{
public:
    uint64_t uiUnknown8;  // meaning unknown
};

class BGSPreloadable : public BaseFormComponent
{
};

class TESModel : public BaseFormComponent
{
public:
    const char* cModel;         // 0x08 a BSFixedString in the game
    void* pTexturesA;           // 0x10
    void* pMaterialsA;          // 0x18
    uint32_t* pAddonsA;         // 0x20
    uint8_t uiNumTextures;      // 0x28
    uint8_t uiNumTexturesSRGB;  // 0x29
    uint8_t uiNumAddons;        // 0x2A
    uint8_t NumMaterials;       // 0x2B
    uint8_t cFlags;             // 0x2C
};

// Race record data; only the flags word is named (name is a guess).
struct RACE_DATA
{
    uint64_t uiUnknown0;   // meaning unknown
    uint64_t uiUnknown8;   // meaning unknown
    uint64_t uiUnknown10;  // meaning unknown
    uint64_t uiUnknown18;  // meaning unknown
    uint64_t uiUnknown20;  // meaning unknown
    uint64_t uiUnknown28;  // meaning unknown
    uint64_t uiUnknown30;  // meaning unknown
    uint64_t uiUnknown38;  // meaning unknown
    uint64_t uiUnknown40;  // meaning unknown
    uint64_t uiUnknown48;  // meaning unknown
    uint64_t uiUnknown50;  // meaning unknown
    uint32_t uiFlags;      // +0x58 guess
};

class TESRace : public TESForm, public TESFullName, public TESDescription, public TESSpellList,
                public BGSSkinForm, public BGSBipedObjectForm, public BGSKeywordForm, public BGSAttackDataForm,
                public BGSPropertySheet, public BGSPreloadable
{
public:
    TESModel pSkeletonModel[2];          // +0xC0
    TESModel pSkeletonChargenModel[2];   // +0x120
    RACE_DATA Data;                      // +0x180
};

class TESObject : public TESForm
{
};

// BoundData, ObjectTemplate, PreviewTransform and SoundTagComponent in the pdb; not used here.
class TESBoundObject : public TESObject
{
public:
    uint64_t uiUnknown20;  // meaning unknown
    uint64_t uiUnknown28;  // meaning unknown
    uint64_t uiUnknown30;  // meaning unknown
    uint64_t uiUnknown38;  // meaning unknown
    uint64_t uiUnknown40;  // meaning unknown
    uint64_t uiUnknown48;  // meaning unknown
    uint64_t uiUnknown50;  // meaning unknown
    uint64_t uiUnknown58;  // meaning unknown
    uint64_t uiUnknown60;  // meaning unknown
};

class BGSModelMaterialSwap : public BaseFormComponent
{
public:
    uint64_t uiUnknown8;   // meaning unknown
    uint64_t uiUnknown10;  // meaning unknown
    uint64_t uiUnknown18;  // meaning unknown
    uint64_t uiUnknown20;  // meaning unknown
    uint64_t uiUnknown28;  // meaning unknown
    uint64_t uiUnknown30;  // meaning unknown
    uint64_t uiUnknown38;  // meaning unknown
};

class TESIcon : public BaseFormComponent
{
public:
    uint64_t uiUnknown8;  // meaning unknown
};

class TESEnchantableForm : public BaseFormComponent
{
public:
    uint64_t uiUnknown8;   // meaning unknown
    uint64_t uiUnknown10;  // meaning unknown
};

class BGSDestructibleObjectForm : public BaseFormComponent
{
public:
    uint64_t uiUnknown8;  // meaning unknown
};

class BGSEquipType : public BaseFormComponent
{
public:
    uint64_t uiUnknown8;  // meaning unknown
};

class BGSMessageIcon : public BaseFormComponent
{
public:
    uint64_t uiUnknown8;   // meaning unknown
    uint64_t uiUnknown10;  // meaning unknown
};

class BGSPickupPutdownSounds : public BaseFormComponent
{
public:
    uint64_t uiUnknown8;   // meaning unknown
    uint64_t uiUnknown10;  // meaning unknown
};

class BGSBlockBashData : public BaseFormComponent
{
public:
    uint64_t uiUnknown8;   // meaning unknown
    uint64_t uiUnknown10;  // meaning unknown
};

class BGSInstanceNamingRulesForm : public BaseFormComponent
{
public:
    uint64_t uiUnknown8;  // meaning unknown
};

// Projectile record data; only the flags word is named (name is a guess).
class BGSProjectileData
{
public:
    uint32_t uiFlags;  // +0x00
};

class BGSProjectile : public TESBoundObject, public TESFullName, public TESModel, public BGSPreloadable,
                      public BGSDestructibleObjectForm
{
public:
    BGSProjectileData Data;  // +0xC0
};

class TESAmmo;

class TBO_InstanceData
{
public:
    virtual ~TBO_InstanceData();
    long uiRefCount;  // name is a guess
};

class TESObjectWEAP :
    public TESBoundObject,
    public TESFullName,
    public BGSModelMaterialSwap,
    public TESIcon,
    public TESEnchantableForm,
    public BGSDestructibleObjectForm,
    public BGSEquipType,
    public BGSPreloadable,
    public BGSMessageIcon,
    public BGSPickupPutdownSounds,
    public BGSBlockBashData,
    public BGSKeywordForm,
    public TESDescription,
    public BGSInstanceNamingRulesForm
{
public:
    // Type name from the SetupBowData symbol. SetFireSeconds writes the fire time.
    struct RangedData
    {
        BGSProjectile* pOverrideProjectile;  // +0x00 name is a guess (GetProjectile reads it first)
        float fFireSeconds;                  // +0x08
    };

    struct InstanceData : TBO_InstanceData
    {
        uint64_t uiUnknown10;  // meaning unknown
        uint64_t uiUnknown18;  // meaning unknown
        uint64_t uiUnknown20;  // meaning unknown
        uint64_t uiUnknown28;  // meaning unknown
        uint64_t uiUnknown30;  // meaning unknown
        uint64_t uiUnknown38;  // meaning unknown
        uint64_t uiUnknown40;  // meaning unknown
        uint64_t uiUnknown48;  // meaning unknown
        uint64_t uiUnknown50;  // meaning unknown
        uint64_t uiUnknown58;  // meaning unknown
        uint64_t uiUnknown60;  // meaning unknown
        TESAmmo* pAmmo;               // +0x68 name is a guess (passed to GetProjectile as the ammo)
        uint64_t uiUnknown70;  // meaning unknown
        uint64_t uiUnknown78;  // meaning unknown
        uint64_t uiUnknown80;  // meaning unknown
        uint64_t uiUnknown88;  // meaning unknown
        uint64_t uiUnknown90;  // meaning unknown
        RangedData* pRangedData;      // +0x98 name is a guess
        uint64_t uiUnknownA0;  // meaning unknown
        uint64_t uiUnknownA8;  // meaning unknown
        uint64_t uiUnknownB0;  // meaning unknown
        uint64_t uiUnknownB8;  // meaning unknown
        uint64_t uiUnknownC0;  // meaning unknown
        uint64_t uiUnknownC8;  // meaning unknown
        float fMaxRange;              // +0xD0 name is a guess: scaled into the burst distance limits
        uint32_t uiUnknownD4;  // meaning unknown
        uint64_t uiUnknownD8;  // meaning unknown
        uint64_t uiUnknownE0;  // meaning unknown
        uint64_t uiUnknownE8;  // meaning unknown
        uint64_t uiUnknownF0;  // meaning unknown
        uint64_t uiUnknownF8;  // meaning unknown
        uint64_t uiUnknown100; // meaning unknown
        uint64_t uiUnknown108; // meaning unknown
        unsigned int uiFlags;         // +0x110 name is a guess
    };

    BGSProjectile* GetProjectile(const TESAmmo* apAmmo, const InstanceData* apInstanceData) const;

    InstanceData weaponData;  // +0x198
};

class BSTSmartPointerIntrusiveRefCount;

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    T* pPtr;
};

class BGSObjectInstance
{
public:
    TESForm* pObject;                                  // +00
    BSTSmartPointer<TBO_InstanceData> spInstanceData;  // +08
};

template <class T>
class BGSObjectInstanceT : public BGSObjectInstance
{
};

class CombatUtilities
{
public:
    static float CalculateDistanceSquared(const TESObjectREFR* apRef, const TESObjectREFR* apOtherRef);  // parameter names are guesses
};

class CombatFormulas
{
public:
    static unsigned int GetNumCrippledAttackConditions(const Actor& arActor);  // parameter name is a guess
};

namespace BSRandom
{
    float Float(float afMin, float afMax);
}

float MapRangeClamped(float afValue, float afInMin, float afInMax, float afOutMin, float afOutMax);

class CombatAIFormulas
{
public:
    static float CalcRangedGunRecoil(Actor* apActor, const BGSObjectInstanceT<TESObjectWEAP>& arWeapon);
    static float Interpolate(float afValue, float afInMin, float afInMid, float afInMax, float afOutMin,
                             float afOutMid, float afOutMax);  // parameter names are guesses
    static float CalcRangedGunBurstFireTime(Actor* apActor, Actor* apTarget,
                                            const BGSObjectInstanceT<TESObjectWEAP>& arWeapon);
};

extern SettingT<GameSettingCollection> fCombatRangedGunAutomaticRecoilMin;
extern SettingT<GameSettingCollection> fCombatRangedGunAutomaticRecoilMid;
extern SettingT<GameSettingCollection> fCombatRangedGunAutomaticRecoilMax;
extern SettingT<GameSettingCollection> fCombatRangedGunBurstFireTimeMin;
extern SettingT<GameSettingCollection> fCombatRangedGunBurstFireTimeMid;
extern SettingT<GameSettingCollection> fCombatRangedGunBurstFireTimeMax;
extern SettingT<GameSettingCollection> fCombatRangedGunBurstFireTimeContinuous;
extern SettingT<GameSettingCollection> fCombatRangedGunChargeFireTimeMult;
extern SettingT<GameSettingCollection> fCombatRangedGunBurstFireTimeMinDistanceMult;
extern SettingT<GameSettingCollection> fCombatRangedGunBurstFireTimeMinDistance;
extern SettingT<GameSettingCollection> fCombatRangedGunBurstFireTimeMaxDistanceMult;
extern SettingT<GameSettingCollection> fCombatRangedGunBurstFireTimeMaxDistance;
extern SettingT<GameSettingCollection> fCombatRangedGunBurstFireTimeDistanceMult;
extern SettingT<GameSettingCollection> fCombatRangedGunBurstFireCrippledSingleMultMin;
extern SettingT<GameSettingCollection> fCombatRangedGunBurstFireCrippledSingleMultMax;
extern SettingT<GameSettingCollection> fCombatRangedGunBurstFireCrippledMultipleMultMin;
extern SettingT<GameSettingCollection> fCombatRangedGunBurstFireCrippledMultipleMultMax;
extern SettingT<GameSettingCollection> fCombatRangedGunBurstFireTimeVarianceMult;
extern const float TESObjectWEAP_fDefaultFireSeconds;  // default fire time (0.0) when the weapon has no ranged data

// src: PC_PDB_2019 0x14123fb70
float CombatAIFormulas::CalcRangedGunBurstFireTime(Actor* apActor, Actor* apTarget,
                                                   const BGSObjectInstanceT<TESObjectWEAP>& arWeapon)
{
    typedef TESObjectWEAP::InstanceData InstanceData;

    float fRecoil = CalcRangedGunRecoil(apActor, arWeapon);
    InstanceData* pData = static_cast<InstanceData*>(arWeapon.spInstanceData.pPtr);
    TESAmmo* pAmmo = pData ? pData->pAmmo : static_cast<TESObjectWEAP*>(arWeapon.pObject)->weaponData.pAmmo;
    BGSProjectile* pProjectile = static_cast<TESObjectWEAP*>(arWeapon.pObject)->GetProjectile(pAmmo, pData);

    float fFireTime;
    float fCrippledMult = 0.0f;
    if (fRecoil > 0.0f && !(pProjectile && (bool)((pProjectile->Data.uiFlags >> 12) & 1)))
    {
        fFireTime = Interpolate(fRecoil, fCombatRangedGunAutomaticRecoilMin.uValue.f,
            fCombatRangedGunAutomaticRecoilMid.uValue.f, fCombatRangedGunAutomaticRecoilMax.uValue.f,
            fCombatRangedGunBurstFireTimeMax.uValue.f, fCombatRangedGunBurstFireTimeMid.uValue.f,
            fCombatRangedGunBurstFireTimeMin.uValue.f);
    }
    else
    {
        fFireTime = fCombatRangedGunBurstFireTimeContinuous.uValue.f;
    }

    pData = static_cast<InstanceData*>(arWeapon.spInstanceData.pPtr);
    const bool bChargeFire = pData ? ((pData->uiFlags >> 9) & 1) != 0
        : ((static_cast<TESObjectWEAP*>(arWeapon.pObject)->weaponData.uiFlags >> 9) & 1) != 0;
    float fChargeTime;
    if (bChargeFire)
    {
        TESObjectWEAP* pWeapon = static_cast<TESObjectWEAP*>(arWeapon.pObject);
        float fFireSeconds = TESObjectWEAP_fDefaultFireSeconds;
        TESObjectWEAP::RangedData* pRangedData = (pData && pData->pRangedData) ? pData->pRangedData
            : pWeapon->weaponData.pRangedData;
        if (pRangedData)
            fFireSeconds = pRangedData->fFireSeconds;
        fChargeTime = fCombatRangedGunChargeFireTimeMult.uValue.f * fFireSeconds;
    }
    else
    {
        fChargeTime = 0.0f;
    }
    fFireTime += fChargeTime;

    float fDistanceSquared = CombatUtilities::CalculateDistanceSquared(apActor, apTarget);
    pData = static_cast<InstanceData*>(arWeapon.spInstanceData.pPtr);
    float fMinDistance = (pData ? pData->fMaxRange
        : static_cast<TESObjectWEAP*>(arWeapon.pObject)->weaponData.fMaxRange)
        * fCombatRangedGunBurstFireTimeMinDistanceMult.uValue.f;
    fMinDistance = fMinDistance > fCombatRangedGunBurstFireTimeMinDistance.uValue.f ? fMinDistance
        : fCombatRangedGunBurstFireTimeMinDistance.uValue.f;
    float fMaxDistance = (pData ? pData->fMaxRange
        : static_cast<TESObjectWEAP*>(arWeapon.pObject)->weaponData.fMaxRange)
        * fCombatRangedGunBurstFireTimeMaxDistanceMult.uValue.f;
    if (fMaxDistance >= fCombatRangedGunBurstFireTimeMaxDistance.uValue.f)
        fMaxDistance = fCombatRangedGunBurstFireTimeMaxDistance.uValue.f;
    float fDistanceMult = MapRangeClamped(fDistanceSquared, fMinDistance * fMinDistance,
        fMaxDistance * fMaxDistance, fCombatRangedGunBurstFireTimeDistanceMult.uValue.f,
        -fCombatRangedGunBurstFireTimeDistanceMult.uValue.f);

    const bool bCanBeCrippled = ((apActor->pRace->Data.uiFlags >> 19) & 1) != 0;  // name is a guess
    if (bCanBeCrippled)
    {
        unsigned int uiCrippled = CombatFormulas::GetNumCrippledAttackConditions(*apActor);
        if (uiCrippled > 1)
            fCrippledMult = BSRandom::Float(fCombatRangedGunBurstFireCrippledMultipleMultMin.uValue.f,
                fCombatRangedGunBurstFireCrippledMultipleMultMax.uValue.f);
        else if (uiCrippled != 0)
            fCrippledMult = BSRandom::Float(fCombatRangedGunBurstFireCrippledSingleMultMin.uValue.f,
                fCombatRangedGunBurstFireCrippledSingleMultMax.uValue.f);
    }

    float fVariance = BSRandom::Float(-fCombatRangedGunBurstFireTimeVarianceMult.uValue.f,
        fCombatRangedGunBurstFireTimeVarianceMult.uValue.f);
    return (fDistanceMult + 1.0f + fVariance + fCrippledMult) * fFireTime;
}
}   // namespace f4m_14123fb70

// @f4 0x14123fde0
// CombatAIFormulas::CalcRangedGunSuppressionBurstFireTime   combataiformulas_ranged.cpp:308
namespace f4m_14123fdf0 {
class TESRace {
public:
  char raceComponents[0x1d8];
  unsigned flags;
  bool HasFlag(unsigned bit) const { return ((flags >> bit) & 1) != 0; }
};

class TESObjectREFR {};
class Actor : public TESObjectREFR {
public:
  char actorState[0x418];
  TESRace *pRace;
};

extern const float TESObjectWEAP_fDefaultFireSeconds;
class TESAmmo;
class BGSProjectile {
public:
  char formData[0xc0];
  unsigned flags;
  bool IsContinuous() const { return ((flags >> 12) & 1) != 0; }
};

class TESObjectWEAP {
public:
  struct RangedData {
    char projectileSettings[8];
    float chargeTime;
  };
  struct InstanceData {
    char audioAndImpact[0x68];
    TESAmmo *pAmmo;
    char equipAndAim[0x28];
    RangedData *pRangedData;
    char effectsAndSpeed[0x30];
    float fMinRange;
    char handling[0x3c];
    unsigned uiFlags;
    bool HasFlag(unsigned bit) const { return ((uiFlags >> bit) & 1) != 0; }
  };
  RangedData *GetRangedData(const InstanceData *data) const {
    if (data && data->pRangedData)
      return data->pRangedData;
    return WeaponData.pRangedData;
  }
  float ChargeTime(const InstanceData *data) const {
    float result = TESObjectWEAP_fDefaultFireSeconds;
    RangedData *ranged = GetRangedData(data);
    if (ranged)
      result = ranged->chargeTime;
    return result;
  }
  char formComponents[0x198];
  InstanceData WeaponData;
};
template <class T> class BGSObjectInstanceT {
public:
  T *object;
  typename T::InstanceData *data;
  float ChargeTime() const {
    T *weapon = object;
    return weapon->ChargeTime(data);
  }
  float Range() const {
    return data ? data->fMinRange : object->WeaponData.fMinRange;
  }
  bool HasFlag(unsigned bit) const {
    return data ? data->HasFlag(bit) : object->WeaponData.HasFlag(bit);
  }
};
typedef BGSObjectInstanceT<TESObjectWEAP> Weapon;
extern float CombatAIFormulas_CalcRangedGunRecoil(Actor *, const Weapon &);
extern BGSProjectile *TESObjectWEAP_GetProjectile(const TESObjectWEAP *, const TESAmmo *,
                                    const TESObjectWEAP::InstanceData *);
extern float CombatAIFormulas_Interpolate_3(float, float, float, float, float, float, float);
extern float BSRandom_Float(float, float);
extern float CombatUtilities_CalculateDistanceSquared(const TESObjectREFR *, const TESObjectREFR *);
extern float CombatAIFormulas_Interpolate(float, float, float, float, float);
extern unsigned CombatFormulas_GetNumCrippledAttackConditions(const Actor &);
extern SettingT<GameSettingCollection> fCombatRangedGunAutomaticRecoilMin;
extern SettingT<GameSettingCollection> fCombatRangedGunAutomaticRecoilMid;
extern SettingT<GameSettingCollection> fCombatRangedGunAutomaticRecoilMax;
extern SettingT<GameSettingCollection>
    fCombatRangedGunSuppressionBurstFireTimeMax;
extern SettingT<GameSettingCollection>
    fCombatRangedGunSuppressionBurstFireTimeMid;
extern SettingT<GameSettingCollection>
    fCombatRangedGunSuppressionBurstFireTimeMin;
extern SettingT<GameSettingCollection>
    fCombatRangedGunSuppressionBurstFireTimeContinuousMin;
extern SettingT<GameSettingCollection>
    fCombatRangedGunSuppressionBurstFireTimeContinuousMax;
extern SettingT<GameSettingCollection> fCombatRangedGunChargeFireTimeMult;
extern SettingT<GameSettingCollection>
    fCombatRangedGunBurstFireTimeMinDistanceMult;
extern SettingT<GameSettingCollection> fCombatRangedGunBurstFireTimeMinDistance;
extern SettingT<GameSettingCollection>
    fCombatRangedGunBurstFireTimeMaxDistanceMult;
extern SettingT<GameSettingCollection> fCombatRangedGunBurstFireTimeMaxDistance;
extern SettingT<GameSettingCollection>
    fCombatRangedGunSuppressionBurstFireTimeDistanceMult;
extern SettingT<GameSettingCollection>
    fCombatRangedGunBurstFireCrippledMultipleMultMin;
extern SettingT<GameSettingCollection>
    fCombatRangedGunBurstFireCrippledMultipleMultMax;
extern SettingT<GameSettingCollection>
    fCombatRangedGunBurstFireCrippledSingleMultMin;
extern SettingT<GameSettingCollection>
    fCombatRangedGunBurstFireCrippledSingleMultMax;
extern SettingT<GameSettingCollection>
    fCombatRangedGunSuppressionBurstFireTimeVarianceMult;

class CombatAIFormulas {
public:
  static float CalcRangedGunSuppressionBurstFireTime(Actor *, Actor *,
                                                     const Weapon &);
};

// src: PC_PDB_2019 0x14123fdf0
float CombatAIFormulas::CalcRangedGunSuppressionBurstFireTime(
    Actor *apActor, Actor *apTarget, const Weapon &arWeapon) {
  float recoil = CombatAIFormulas_CalcRangedGunRecoil(apActor, arWeapon);
  const TESAmmo *ammo =
      arWeapon.data ? arWeapon.data->pAmmo : arWeapon.object->WeaponData.pAmmo;
  BGSProjectile *projectile =
      TESObjectWEAP_GetProjectile(arWeapon.object, ammo, arWeapon.data);
  float time;
  if (recoil > 0.0f && (!projectile || !projectile->IsContinuous()))
    time = CombatAIFormulas_Interpolate_3(recoil, fCombatRangedGunAutomaticRecoilMin.uValue.f,
                         fCombatRangedGunAutomaticRecoilMid.uValue.f,
                         fCombatRangedGunAutomaticRecoilMax.uValue.f,
                         fCombatRangedGunSuppressionBurstFireTimeMax.uValue.f,
                         fCombatRangedGunSuppressionBurstFireTimeMid.uValue.f,
                         fCombatRangedGunSuppressionBurstFireTimeMin.uValue.f);
  else
    time = BSRandom_Float(
        fCombatRangedGunSuppressionBurstFireTimeContinuousMin.uValue.f,
        fCombatRangedGunSuppressionBurstFireTimeContinuousMax.uValue.f);

  float charge =
      arWeapon.HasFlag(9)
          ? fCombatRangedGunChargeFireTimeMult.uValue.f * arWeapon.ChargeTime()
          : 0.0f;
  time += charge;
  float distance = CombatUtilities_CalculateDistanceSquared(apActor, apTarget);
  float nearRange =
      arWeapon.Range() * fCombatRangedGunBurstFireTimeMinDistanceMult.uValue.f;
  nearRange = nearRange > fCombatRangedGunBurstFireTimeMinDistance.uValue.f
                  ? nearRange
                  : fCombatRangedGunBurstFireTimeMinDistance.uValue.f;
  float farRange =
      arWeapon.Range() * fCombatRangedGunBurstFireTimeMaxDistanceMult.uValue.f;
  farRange = farRange >= fCombatRangedGunBurstFireTimeMaxDistance.uValue.f
                 ? fCombatRangedGunBurstFireTimeMaxDistance.uValue.f
                 : farRange;
  float distanceMult = CombatAIFormulas_Interpolate(
      distance, nearRange * nearRange, farRange * farRange,
      fCombatRangedGunSuppressionBurstFireTimeDistanceMult.uValue.f,
      -fCombatRangedGunSuppressionBurstFireTimeDistanceMult.uValue.f);
  float injuryMult = 0.0f;
  if (apActor->pRace->HasFlag(19)) {
    unsigned injuries = CombatFormulas_GetNumCrippledAttackConditions(*apActor);
    if (injuries > 1)
      injuryMult = BSRandom_Float(
          fCombatRangedGunBurstFireCrippledMultipleMultMin.uValue.f,
          fCombatRangedGunBurstFireCrippledMultipleMultMax.uValue.f);
    else if (injuries)
      injuryMult = BSRandom_Float(
          fCombatRangedGunBurstFireCrippledSingleMultMin.uValue.f,
          fCombatRangedGunBurstFireCrippledSingleMultMax.uValue.f);
  }
  float variance = BSRandom_Float(
      -fCombatRangedGunSuppressionBurstFireTimeVarianceMult.uValue.f,
      fCombatRangedGunSuppressionBurstFireTimeVarianceMult.uValue.f);
  return (1.0f + distanceMult + variance + injuryMult) * time;
}
}   // namespace f4m_14123fdf0

// @f4 0x141240060
// CombatAIFormulas::CalcRangedGunCooldownTime   combataiformulas_ranged.cpp:337
namespace f4m_141240070 {
class AIProcess;
class ActorMover;
class BGSKeyword;
class BGSLocation;
class CombatController;
class MovementControllerNPC;
class TESFaction;
class TESPackage;

// src: PC_PDB_2019 (base class extents and Actor fields)
class TESObjectREFR : public TESForm {
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint64_t : 64;
};

class MagicTarget {
public:
    virtual ~MagicTarget();
    uint64_t : 64;
    uint64_t : 64;
};

// src: PC_PDB_2019 (ActorState base extent)
class ActorState {
public:
    virtual void unresolvedVfunc0();
    virtual void unresolvedVfunc1();
    virtual void unresolvedVfunc2();
    virtual void unresolvedVfunc3();
    virtual void unresolvedVfunc4();
    virtual void unresolvedVfunc5();
    virtual void unresolvedVfunc6();
    virtual float GetMovementSpeed() const;  // src: reasoned from the movement-speed threshold

private:
    uint32_t movementFlags;
    uint32_t actionFlags;
};

// src: reasoned partial layout for the race flags
class TESRace : public TESForm {
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint64_t : 64; uint64_t : 64;
public:
    unsigned int raceFlags;

    bool UsesCrippledAttackCooldown() const  // src: reasoned from the cooldown calculation
    {
        return ((raceFlags >> 19) & 1u) != 0;
    }
};

class Actor : public TESObjectREFR, public MagicTarget, public ActorState {
    // Unmodeled event interfaces and event sources.
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint64_t : 64; uint64_t : 64;
    unsigned int m_uFlags;
    float fUpdateTargetTimer;
    NiPoint3 EditorLocCoord;
    NiPoint3 EditorLocRot;
    TESForm* pEditorLocForm;
    BGSLocation* pEditorLocation;
    AIProcess* pCurrentProcess;
    ActorMover* pActorMover;
    BGSKeyword* pSpeakingAnimArchType;
    MovementControllerNPC* spMovementController;
    TESPackage* pInitialPackage;
    CombatController* pCombatController;
    TESFaction* pVendorFaction;
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
public:
    TESRace* pRace;
};

// src: RTTI (intrusive reference count and instance data types)
struct BSIntrusiveRefCounted {
    unsigned int refCount;
};

class TBO_InstanceData : public BSIntrusiveRefCounted {
public:
    virtual ~TBO_InstanceData();
};

struct BSTSmartPointerIntrusiveRefCount;

template <class T, class RefCountPolicy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    T* get() const { return pointer; }

private:
    T* pointer;
};

// src: reasoned from the weapon overrides and bolt charge time
class TESObjectWEAP : public TESForm {
public:
    struct RangedData {
        uint64_t : 64;
        float boltChargeTime;
    };

    struct InstanceData : public TBO_InstanceData {
        uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
        uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
        uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
        uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
        uint64_t : 64;
        RangedData* rangedData;
        uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
        uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
        uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
        uint64_t : 64; uint64_t : 64;
        unsigned int flags;

        bool HasChargingAttack() const
        {
            return (flags & (1u << 9)) != 0;
        }
    };

private:
    // Other weapon form components precede the default instance data.
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint64_t : 64; uint64_t : 64;
public:
    InstanceData weaponData;

    float GetBoltChargeTime(const InstanceData* instanceData) const;

};

// src: PC_PDB_2019 (object instance layout and template)
class BGSObjectInstance {
public:
    TESForm* object;
    BSTSmartPointer<TBO_InstanceData> instanceData;
};

template <class T>
class BGSObjectInstanceT : public BGSObjectInstance {
public:
    const T* GetObject() const { return static_cast<const T*>(object); }
    const typename T::InstanceData* GetInstanceData() const
    {
        return static_cast<const typename T::InstanceData*>(instanceData.get());
    }
};

class CombatAIFormulas {
public:
    static float CalcRangedGunCooldownTime(Actor* apActor, const BGSObjectInstanceT<TESObjectWEAP>& arWeapon);
    static float CalcRangedModifiedOffensiveMult(Actor& actor);
    static float CalcRangedGunRecoil(Actor* actor, const BGSObjectInstanceT<TESObjectWEAP>& weapon);
    static float Interpolate(float value, float min, float mid, float max,
                             float minResult, float midResult, float maxResult);
};

class CombatFormulas {
public:
    static unsigned int GetNumCrippledAttackConditions(const Actor& actor);
};

namespace BSRandom {
    float Float(float min, float max);
}

float LerpByFactor(float factor, float max, float min);
float MapRangeClamped(float value, float min, float max, float minResult, float maxResult);

extern const float TESObjectWEAP_fDefaultFireSeconds;
extern const float DAT_142c48d60;

inline float TESObjectWEAP::GetBoltChargeTime(const InstanceData* instanceData) const
{
    float chargeTime = TESObjectWEAP_fDefaultFireSeconds;
    const RangedData* rangedData;
    if ((instanceData && (rangedData = instanceData->rangedData)) ||
        (rangedData = weaponData.rangedData)) {
        chargeTime = rangedData->boltChargeTime;
    }
    return chargeTime;
}

// src: PC_PDB_2019 (game settings)
extern SettingT<GameSettingCollection> fCombatRangedGunCooldownTimeMax;
extern SettingT<GameSettingCollection> fCombatRangedGunCooldownTimeMin;
extern SettingT<GameSettingCollection> fCombatRangedGunChargeCooldownTimeMult;
extern SettingT<GameSettingCollection> fCombatRangedGunAutomaticRecoilMin;
extern SettingT<GameSettingCollection> fCombatRangedGunAutomaticRecoilMid;
extern SettingT<GameSettingCollection> fCombatRangedGunAutomaticRecoilMax;
extern SettingT<GameSettingCollection> fCombatRangedGunCooldownRecoilTimeMax;
extern SettingT<GameSettingCollection> fCombatRangedGunCooldownRecoilTimeMid;
extern SettingT<GameSettingCollection> fCombatRangedGunCooldownRecoilTimeMin;
extern SettingT<GameSettingCollection> fCombatRangedGunCooldownCrippledMultipleTimeMax;
extern SettingT<GameSettingCollection> fCombatRangedGunCooldownCrippledMultipleTimeMin;
extern SettingT<GameSettingCollection> fCombatRangedGunCooldownCrippledSingleTimeMax;
extern SettingT<GameSettingCollection> fCombatRangedGunCooldownCrippledSingleTimeMin;
extern SettingT<GameSettingCollection> fCombatRangedGunMovementSpeedThreshold;
extern SettingT<GameSettingCollection> fCombatRangedGunMovementSpeedMax;
extern SettingT<GameSettingCollection> fCombatRangedGunMovementSpeedMin;
extern SettingT<GameSettingCollection> fCombatRangedGunCooldownMovementSpeedMultMin;
extern SettingT<GameSettingCollection> fCombatRangedGunCooldownMovementSpeedMultMax;
extern SettingT<GameSettingCollection> fCombatRangedGunCooldownTimeVarianceMult;

// src: reasoned from the race gate and crippled attack count
// Q14: Keep the random draws in their respective return branches.
static inline float CalcCrippledCooldown(const Actor& actor)
{
    if (actor.pRace->UsesCrippledAttackCooldown()) {
        const unsigned int conditions = CombatFormulas::GetNumCrippledAttackConditions(actor);
        if (conditions > 1) {
            return BSRandom::Float(fCombatRangedGunCooldownCrippledMultipleTimeMin.uValue.f,
                                   fCombatRangedGunCooldownCrippledMultipleTimeMax.uValue.f);
        }
        if (conditions != 0) {
            return BSRandom::Float(fCombatRangedGunCooldownCrippledSingleTimeMin.uValue.f,
                                   fCombatRangedGunCooldownCrippledSingleTimeMax.uValue.f);
        }
    }
    return 0.0f;
}

// src: PC_PDB_2019 0x141240070
float CombatAIFormulas::CalcRangedGunCooldownTime(Actor* apActor, const BGSObjectInstanceT<TESObjectWEAP>& arWeapon)
{
    const float offense = CalcRangedModifiedOffensiveMult(*apActor);
    const float maxCooldown = LerpByFactor(offense, fCombatRangedGunCooldownTimeMax.uValue.f,
                                         fCombatRangedGunCooldownTimeMin.uValue.f);
    const float cooldown = BSRandom::Float(0.0f, BSRandom::Float(0.0f, maxCooldown));

    const TESObjectWEAP::InstanceData* instanceData = arWeapon.GetInstanceData();
    // Q14: Select the charging-attack flag separately in each branch.
    bool usesChargingAttack;
    if (instanceData) {
        usesChargingAttack = instanceData->HasChargingAttack();
    } else {
        usesChargingAttack = arWeapon.GetObject()->weaponData.HasChargingAttack();
    }

    float chargeCooldown;
    if (usesChargingAttack) {
        const TESObjectWEAP* weapon = arWeapon.GetObject();
        const float chargeTime = weapon->GetBoltChargeTime(arWeapon.GetInstanceData());
        chargeCooldown = fCombatRangedGunChargeCooldownTimeMult.uValue.f * chargeTime;
    } else {
        chargeCooldown = 0.0f;
    }

    const float recoil = CalcRangedGunRecoil(apActor, arWeapon);
    const float recoilCooldown = Interpolate(recoil, fCombatRangedGunAutomaticRecoilMin.uValue.f,
        fCombatRangedGunAutomaticRecoilMid.uValue.f, fCombatRangedGunAutomaticRecoilMax.uValue.f,
        fCombatRangedGunCooldownRecoilTimeMax.uValue.f, fCombatRangedGunCooldownRecoilTimeMid.uValue.f,
        fCombatRangedGunCooldownRecoilTimeMin.uValue.f);
    float totalCooldown = recoilCooldown + (chargeCooldown + cooldown);

    totalCooldown += CalcCrippledCooldown(*apActor);

    const float movementSpeed = apActor->GetMovementSpeed();
    float movementMultiplier = 0.0f;
    if (movementSpeed >= fCombatRangedGunMovementSpeedThreshold.uValue.f) {
        const float minMultiplier = fCombatRangedGunCooldownMovementSpeedMultMin.uValue.f;
        const float maxMultiplier = MapRangeClamped(movementSpeed, fCombatRangedGunMovementSpeedMin.uValue.f,
            fCombatRangedGunMovementSpeedMax.uValue.f, minMultiplier, fCombatRangedGunCooldownMovementSpeedMultMax.uValue.f);
        movementMultiplier = BSRandom::Float(minMultiplier, maxMultiplier);
    }

    const float variance = fCombatRangedGunCooldownTimeVarianceMult.uValue.f;
    return (BSRandom::Float(-variance, variance) + DAT_142c48d60 + movementMultiplier) * totalCooldown;
}
}   // namespace f4m_141240070

// @f4 0x141240290
// CombatAIFormulas::CalcRangedGunRecoil   combataiformulas_ranged.cpp:371
namespace f4m_1412402a0 {
// src: the shared symbol map (settings named by their keys in the game's data)
extern SettingT<GameSettingCollection> fAimModelRecoilMaxDegMultipleCrippledLimbMult;
extern SettingT<GameSettingCollection> fAimModelRecoilMaxDegSingleCrippledLimbMult;

class BGSAimModel {
public:
    uint8_t pad000[0x40];
    float fRecoilMaxDegPerShot;   // +0x40
    uint8_t pad044[4];
    float fRecoilHipMult;         // +0x48
};

class TESRace {
public:
    uint8_t pad000[0x1D8];
    uint32_t uiFlags;   // +0x1D8
};

class Actor {
public:
    bool IsInSittingSleepingState(bool includeTransitions);
    uint32_t GetWeaponState() const { return (uiActorState >> 14) & 0xF; }
    // True in weapon states 6 and 8.
    bool IsSighted() const { return ((GetWeaponState() - 6) & ~2u) == 0; }

    uint8_t pad000[0x134];
    uint32_t uiActorState;   // +0x134
    uint8_t pad138[0x2E0];
    TESRace* pRace;          // +0x418
};

class CombatFormulas {
public:
    static uint32_t GetNumCrippledAttackConditions(const Actor& actor);
};

class TESObjectWEAP {
public:
    struct InstanceData {
        bool IsAutomatic() const { return (uiFlags >> 15) & 1; }
        uint8_t pad000[0x88];
        BGSAimModel* pAimModel;   // +0x88
        uint8_t pad090[0x80];
        uint32_t uiFlags;         // +0x110
    };

    float GetShotsPerSecond(const InstanceData* instance) const;

    uint8_t pad000[0x198];
    InstanceData WeaponData;   // +0x198
};

template <class T>
class BGSObjectInstanceT {
public:
    BGSAimModel* GetAimModel() const { return pInstanceData ? pInstanceData->pAimModel : pObject->WeaponData.pAimModel; }
    bool IsAutomatic() const { return pInstanceData ? pInstanceData->IsAutomatic() : pObject->WeaponData.IsAutomatic(); }
    T* pObject;                            // +0x00
    typename T::InstanceData* pInstanceData;   // +0x08
};

class CombatAIFormulas {
public:
    static float CalcRangedGunRecoil(Actor* actor, const BGSObjectInstanceT<TESObjectWEAP>& weapon);
};

// src: the shared symbol map (name and signature)
float CombatAIFormulas::CalcRangedGunRecoil(Actor* actor, const BGSObjectInstanceT<TESObjectWEAP>& weapon)
{
    const BGSAimModel* pAimModel = weapon.GetAimModel();
    if (!pAimModel || actor->IsInSittingSleepingState(true))
        return 0.0f;

    float crippledMult;
    if ((uint8_t)(actor->pRace->uiFlags >> 19) & 1) {
        const uint32_t crippled = CombatFormulas::GetNumCrippledAttackConditions(*actor);
        if (crippled > 1)
            crippledMult = fAimModelRecoilMaxDegMultipleCrippledLimbMult.uValue.f;
        else if (crippled != 0)
            crippledMult = fAimModelRecoilMaxDegSingleCrippledLimbMult.uValue.f;
        else
            crippledMult = 1.0f;
    } else {
        crippledMult = 1.0f;
    }
    const float recoil = crippledMult * pAimModel->fRecoilMaxDegPerShot;

    const float stanceMult = actor->IsSighted() ? 1.0f : pAimModel->fRecoilHipMult;

    float rate = 1.0f;
    if (weapon.IsAutomatic())
        rate = weapon.pObject->GetShotsPerSecond(weapon.pInstanceData);

    return stanceMult * recoil * rate;
}
}   // namespace f4m_1412402a0

// @f4 0x141240600
// CombatAIFormulas::CalcRangedGunReloadBehindCoverChance   combataiformulas_ranged.cpp:431
namespace f4m_141240610 {
extern "C" float CombatAIFormulas_CalcModifiedDefensiveMultOffset();
extern "C" void CombatAIFormulas_Interpolate_4(float, float, float, float);

extern float DAT_14371e110;
extern float DAT_14371e128;
extern float DAT_14371e140;

void CombatAIFormulas_CalcRangedGunReloadBehindCoverChance()
{
    CombatAIFormulas_Interpolate_4(CombatAIFormulas_CalcModifiedDefensiveMultOffset(), DAT_14371e110, DAT_14371e128, DAT_14371e140);
}
}   // namespace f4m_141240610

// @f4 0x141240630
// CombatAIFormulas::CalcTimeUntilReload   combataiformulas_ranged.cpp:441
namespace f4m_141240640 {
class Actor_141240640;

// What the visit callback captures: the actor and the running minimum.
struct MinimumCaptures_141240640
{
    Actor_141240640** actor;
    float* minimum;
};

struct MinimumVisitor_141240640
{
    MinimumCaptures_141240640* captures;
};

extern float DAT_142c48d68;     // FLT_MAX

void AIProcess_ForEachEquippedItem(void* manager, char type, MinimumVisitor_141240640* visitor);

class Actor_141240640
{
public:
    char pad000[0x300];
    void* manager;              // 0x300
};

// The smallest value the visitor finds among the manager's type-0x2B entries (FLT_MAX when none).
float CombatAIFormulas_CalcTimeUntilReload(Actor_141240640* actor)
{
    float minimum = DAT_142c48d68;
    MinimumCaptures_141240640 captures = { &actor, &minimum };
    void* manager = actor->manager;
    MinimumVisitor_141240640 visitor = { &captures };
    AIProcess_ForEachEquippedItem(manager, 0x2B, &visitor);
    return minimum;
}
}   // namespace f4m_141240640

// @f4 0x141240690
// CombatAIFormulas::CalcTimeUntilReload   combataiformulas_ranged.cpp:461
namespace f4m_1412406a0 {
class Actor;
class BGSEquipIndex {
public:
  unsigned iIndex;
};
extern const float TESObjectWEAP_fDefaultFireSeconds;
class TESObjectWEAP {
public:
  struct RangedData {
    char projectileData[8];
    float chargeTime;
  };
  struct InstanceData {
    char equipment[0x98];
    RangedData *pRangedData;
    char targeting[0x28];
    float fSpeed;
    char handling[0xc];
    float fAttackDelaySec;
    char firing[0x34];
    unsigned uiFlags;
    char damage[0x1c];
    unsigned short usAmmoCapacity;
    bool HasFlag(unsigned bit) const { return ((uiFlags >> bit) & 1) != 0; }
  };
  char components[0x198];
  InstanceData WeaponData;
  float ChargeTime(const InstanceData *data) const {
    float result = TESObjectWEAP_fDefaultFireSeconds;
    if (data && data->pRangedData)
      return data->pRangedData->chargeTime;
    if (WeaponData.pRangedData)
      return WeaponData.pRangedData->chargeTime;
    return result;
  }
};
template <class T> class BGSObjectInstanceT {
public:
  T *pObject;
  typename T::InstanceData *spInstanceData;
  unsigned short Capacity() const {
    return spInstanceData ? spInstanceData->usAmmoCapacity
                          : pObject->WeaponData.usAmmoCapacity;
  }
  bool HasFlag(unsigned bit) const {
    return spInstanceData ? spInstanceData->HasFlag(bit)
                          : pObject->WeaponData.HasFlag(bit);
  }
};
typedef BGSObjectInstanceT<TESObjectWEAP> Weapon;
extern unsigned Actor_GetCurrentAmmoCount(const Actor *, BGSEquipIndex);
extern float CombatAIFormulas_CalcRangedGunRecoil(Actor *, const Weapon &);
extern float CombatAIFormulas_Interpolate_3(float, float, float, float, float, float, float);
extern float CombatAIFormulas_CalcRangedModifiedOffensiveMult(Actor &);
extern float CombatAIFormulas_Interpolate_2(float, float, float);
extern float TESObjectWEAP_GetShotsPerSecond(const TESObjectWEAP *,
                           const TESObjectWEAP::InstanceData *);
extern float CombatAIFormulas_Interpolate(float, float, float, float, float);
extern SettingT<GameSettingCollection> fCombatRangedGunAutomaticRecoilMax;
extern SettingT<GameSettingCollection> fCombatRangedGunAutomaticRecoilMid;
extern SettingT<GameSettingCollection> fCombatRangedGunAutomaticRecoilMin;
extern SettingT<GameSettingCollection> fCombatRangedGunBurstFireTimeMax;
extern SettingT<GameSettingCollection> fCombatRangedGunBurstFireTimeMid;
extern SettingT<GameSettingCollection> fCombatRangedGunBurstFireTimeMin;
extern SettingT<GameSettingCollection> fCombatRangedGunCooldownRecoilTimeMax;
extern SettingT<GameSettingCollection> fCombatRangedGunCooldownRecoilTimeMid;
extern SettingT<GameSettingCollection> fCombatRangedGunCooldownRecoilTimeMin;
extern SettingT<GameSettingCollection> fCombatRangedGunCooldownTimeMax;
extern SettingT<GameSettingCollection> fCombatRangedGunCooldownTimeMin;
extern SettingT<GameSettingCollection> fCombatRangedGunFireWaitRecoilTimeMax;
extern SettingT<GameSettingCollection> fCombatRangedGunFireWaitRecoilTimeMin;
extern SettingT<GameSettingCollection> fCombatRangedGunFireWaitTimeMax;
extern SettingT<GameSettingCollection> fCombatRangedGunFireWaitTimeMin;
extern SettingT<GameSettingCollection> fCombatRangedGunSemiAutoRecoilMax;
extern SettingT<GameSettingCollection> fCombatRangedGunSemiAutoRecoilMin;
extern SettingT<GameSettingCollection> fCombatRangedGunShotTime;
class CombatAIFormulas {
public:
  static float CalcTimeUntilReload(Actor *, const Weapon &, BGSEquipIndex);
};

// src: PC_PDB_2019 0x1412406a0
float CombatAIFormulas::CalcTimeUntilReload(Actor *apActor,
                                            const Weapon &arWeapon,
                                            BGSEquipIndex aEquipIndex) {
  float time = FLT_MAX;
  if (arWeapon.Capacity()) {
    unsigned rounds;
    if (arWeapon.HasFlag(3)) {
      unsigned available = Actor_GetCurrentAmmoCount(apActor, aEquipIndex);
      rounds = available < 1 ? available : 1;
    } else {
      rounds = Actor_GetCurrentAmmoCount(apActor, aEquipIndex);
    }
    float recoil = CombatAIFormulas_CalcRangedGunRecoil(apActor, arWeapon);
    if (arWeapon.HasFlag(15)) {
      float burst =
          CombatAIFormulas_Interpolate_3(recoil, fCombatRangedGunAutomaticRecoilMin.uValue.f,
                        fCombatRangedGunAutomaticRecoilMid.uValue.f,
                        fCombatRangedGunAutomaticRecoilMax.uValue.f,
                        fCombatRangedGunBurstFireTimeMax.uValue.f,
                        fCombatRangedGunBurstFireTimeMid.uValue.f,
                        fCombatRangedGunBurstFireTimeMin.uValue.f);
      float offense = CombatAIFormulas_CalcRangedModifiedOffensiveMult(*apActor);
      float cooldown =
          CombatAIFormulas_Interpolate_2(offense, fCombatRangedGunCooldownTimeMax.uValue.f,
                        fCombatRangedGunCooldownTimeMin.uValue.f) *
          0.25f;
      float recoilTime =
          CombatAIFormulas_Interpolate_3(recoil, fCombatRangedGunAutomaticRecoilMin.uValue.f,
                        fCombatRangedGunAutomaticRecoilMid.uValue.f,
                        fCombatRangedGunAutomaticRecoilMax.uValue.f,
                        fCombatRangedGunCooldownRecoilTimeMax.uValue.f,
                        fCombatRangedGunCooldownRecoilTimeMid.uValue.f,
                        fCombatRangedGunCooldownRecoilTimeMin.uValue.f);
      const TESObjectWEAP *object = arWeapon.pObject;
      float shots = TESObjectWEAP_GetShotsPerSecond(object, arWeapon.spInstanceData);
      float volleys = rounds / (shots * burst);
      float cycle = recoilTime + cooldown + burst;
      time = volleys * cycle;
    } else {
      const TESObjectWEAP *weapon = arWeapon.pObject;
      float chargeTime = weapon->ChargeTime(arWeapon.spInstanceData);
      float chargeSpeed = arWeapon.spInstanceData
                              ? arWeapon.spInstanceData->fSpeed
                              : weapon->WeaponData.fSpeed;
      float attackDelay, speed;
      if (arWeapon.spInstanceData) {
        attackDelay = arWeapon.spInstanceData->fAttackDelaySec;
        speed = arWeapon.spInstanceData->fSpeed;
      } else {
        attackDelay = weapon->WeaponData.fAttackDelaySec;
        speed = weapon->WeaponData.fSpeed;
      }
      chargeTime /= chargeSpeed;
      attackDelay /= speed;
      float shotTime = attackDelay > chargeTime ? attackDelay : chargeTime;
      shotTime = shotTime > fCombatRangedGunShotTime.uValue.f
                     ? shotTime
                     : fCombatRangedGunShotTime.uValue.f;
      float wait = CombatAIFormulas_Interpolate_2(CombatAIFormulas_CalcRangedModifiedOffensiveMult(*apActor),
                                 fCombatRangedGunFireWaitTimeMax.uValue.f,
                                 fCombatRangedGunFireWaitTimeMin.uValue.f);
      float recoilWait =
          CombatAIFormulas_Interpolate(recoil, fCombatRangedGunSemiAutoRecoilMin.uValue.f,
                        fCombatRangedGunSemiAutoRecoilMax.uValue.f,
                        fCombatRangedGunFireWaitRecoilTimeMin.uValue.f,
                        fCombatRangedGunFireWaitRecoilTimeMax.uValue.f);
      time = (recoilWait + (wait * 0.25f + shotTime)) * rounds;
    }
  }
  return time;
}
}   // namespace f4m_1412406a0

// @f4 0x1412409c0
// CombatAIFormulas::CalcRangedThrowChance   combataiformulas_ranged.cpp:517
namespace f4m_1412409d0 {
extern float DAT_14371e3c8;
extern float DAT_14371e3e0;

float LerpByFactor(float, float, float);
float CombatAIFormulas_CalcModifiedOffensiveMult();

float CombatAIFormulas_CalcRangedThrowChance()
{
    return LerpByFactor(CombatAIFormulas_CalcModifiedOffensiveMult(), DAT_14371e3c8, DAT_14371e3e0);
}
}   // namespace f4m_1412409d0

// @f4 0x1412409f0
// CombatAIFormulas::CalcRangedGrenadeThrowChance   combataiformulas_ranged.cpp:528
namespace f4m_141240a00 {
extern float DAT_14371e500;
extern float DAT_14371e518;

float LerpByFactor(float, float, float);
float CombatAIFormulas_CalcModifiedOffensiveMult();

float CombatAIFormulas_CalcRangedGrenadeThrowChance()
{
    return LerpByFactor(CombatAIFormulas_CalcModifiedOffensiveMult(), DAT_14371e500, DAT_14371e518);
}
}   // namespace f4m_141240a00

// @f4 0x141240a30
// <lambda_9030f98bb09a533333b9e55dbbdf36a7>::operator()   aiprocess.h:1380
namespace f4m_141240a40 {
struct Target;
void BSTArray_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int lambda_9030f98b_op_call(Target** slot)
{
    BSTArray_Add(*slot);
    return 1;
}
}   // namespace f4m_141240a40

// @f4 0x141240a60
// <lambda_a298c9eb3a6fdd2bab265fa3efd5e4f9>::operator()   aiprocess.h:1395
namespace f4m_141240a70 {
struct Target;
void BSTArray_Add_2(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int lambda_a298c9eb_op_call(Target** slot)
{
    BSTArray_Add_2(*slot);
    return 1;
}
}   // namespace f4m_141240a70

// @f4 0x141240a80
// ShouldUseBurstFire   combataiformulas_ranged.cpp:266
namespace f4m_141240a90 {
struct Target_141240a90
{
    char pad000[0xc0];
    uint32_t flags;             // 0xc0
    bool IsFlagSet() const { return (flags >> 12) & 1; }
};

struct Source_141240a90
{
    char pad000[0x200];
    void* defaultValue;         // 0x200
};

struct Provider_141240a90
{
    char pad000[0x68];
    void* value;                // 0x68
};

struct Holder_141240a90
{
    void* GetValue() const { Provider_141240a90* p = provider; if (p) return p->value; return source->defaultValue; }
    Source_141240a90* source;       // 0x00
    Provider_141240a90* provider;   // 0x08
};

Target_141240a90* TESObjectWEAP_GetProjectile(Source_141240a90* source, void* value, Provider_141240a90* provider);

bool ShouldUseBurstFire_f(Holder_141240a90* self, float amount)
{
    Target_141240a90* target = TESObjectWEAP_GetProjectile(self->source, self->GetValue(), self->provider);
    if (amount > 0.0f && (!target || !target->IsFlagSet()))
        return true;
    return false;
}
}   // namespace f4m_141240a90

// @f4 0x141240b70
// <lambda_8e161735183a4cf8c352129760de6f79>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_141240b80 {
// Object whose first word keys the handle it owns.
struct HandleOwner
{
    uint32_t key;   // +0x00
};

// Opaque entry of the global handle store.
struct HandleEntry;

// The store keeps its entry table 0x200 bytes into the global object.
extern HandleEntry* DAT_1438ccfd8;

void BSResource_Streamer_RescheduleEntry_2(void* table, void* entry, uint32_t key);

// Drops the handle held through the pointer to pointer when it is set.
bool lambda_8e161735_op_call(HandleOwner* owner, void** handle)
{
    void* entry = *handle;
    if (entry)
    {
        BSResource_Streamer_RescheduleEntry_2((char*)DAT_1438ccfd8 + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace f4m_141240b80

// @f4 0x141240bf0
// <lambda_30c6048be954a9a7d56319d05b765b89>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_141240c00 {
extern unsigned char* DAT_1438ccfd0;
void BSResource_Streamer_RescheduleEntry_3(void* apList, void* apObject, unsigned int auiValue);

bool lambda_30c6048b_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_3(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_141240c00

// @f4 0x141240c80
// <lambda_c1c1bb8736b61ccd70afd8c1a10e9070>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_141240c90 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_c1c1bb87_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_141240c90

// @f4 0x141240ca0
// <lambda_c1c1bb8736b61ccd70afd8c1a10e9070>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_141240cb0 {
extern void* DAT_1438ccfd8;
void BSResource_EntryDB_Force(void* owner, void* entry);

bool lambda_c1c1bb87(void* entry)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_141240cb0

// @f4 0x141240cf0
// <lambda_3f71f6aefa5345f2d2453f4df744ab1d>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_141240d00 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry141240d00 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager141240d00 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager141240d00* DAT_1438ccfd0;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, Entry141240d00* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool lambda_3f71f6ae_op_call(void* context, Entry141240d00** item)
{
    EntryManager141240d00* manager = DAT_1438ccfd0;
    Entry141240d00* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry_2(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_141240d00

// @f4 0x141240d40
// <lambda_3f71f6aefa5345f2d2453f4df744ab1d>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_141240d50 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_3f71f6ae(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_2(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_141240d50

// @f4 0x141240de0
// <lambda_a71126867821b7845f8a475f4a565f6b>::operator()   aiprocess.h:1441
namespace f4m_141240df0 {
struct EntryFilter141240df0 { const uint8_t* acceptedType; void** receiver; };
void BSTArray_Add(void* receiver, const void* const* entry);

int lambda_a7112686_op_call(const EntryFilter141240df0* self, const void* const* entry)
{
    const void* incoming = *entry;
    uint8_t expected = *self->acceptedType;
    uint8_t actual = static_cast<const uint8_t*>(incoming)[0x1a];
    if (actual == expected) {
        BSTArray_Add(*self->receiver, entry);
    }
    return 1;
}
}   // namespace f4m_141240df0

// @f4 0x141240e20
// <lambda_89926b15664c5b9bc0dd302477a05852>::operator()   aiprocess.h:1453
namespace f4m_141240e30 {
void BSTArray_Add_2(void* object);

// Releases the object reached through a double indirection and reports success.
uint32_t lambda_89926b15_op_call(void*** handle)
{
    BSTArray_Add_2(**handle);
    return 1;
}
}   // namespace f4m_141240e30

// @f4 0x141240ec0
// <lambda_92c3e4f267070be6bfce23123d1e8ef2>::operator()   aiprocess.h:1441
namespace f4m_141240ed0 {
struct Form_141240ed0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint16_t unk18;
    uint8_t formType;
};

struct Collector_141240ed0
{
    void* unk00;
};

void BSTArray_Add_2(void* collector, Form_141240ed0** form);

struct Functor_141240ed0
{
    const uint8_t* formType;
    Collector_141240ed0** collector;

    uint32_t operator()(Form_141240ed0** form) const
    {
        if ((*form)->formType == *formType)
            BSTArray_Add_2((*collector)->unk00, form);
        return 1;
    }
};

uint32_t lambda_92c3e4f2_op_call(Functor_141240ed0* self, Form_141240ed0** form)
{
    return (*self)(form);
}
}   // namespace f4m_141240ed0

// @f4 0x141240f20
// <lambda_0ace15a66bf5689397887321cb2b1a74>::operator()   aiprocess.h:1441
namespace f4m_141240f30 {
// src: reasoned name. Per-entry callback: for entries whose form has the wanted form type, computes a value through CombatAIFormulas_CalcTimeUntilReload_2 and
// keeps the smallest one seen; always continues.

struct TESForm
{
    char unk00[0x1a];
    uint8_t formType;   // 1a
};

struct FormEntry
{
    TESForm* form;          // 00
    char unk08[0x18 - 0x08];
    uint32_t value;         // 18
};

struct Evaluator;
float CombatAIFormulas_CalcTimeUntilReload_2(Evaluator* evaluator, FormEntry* entry, uint32_t value);

struct MinimumState
{
    Evaluator** evaluator;
    float* minimum;
};

enum ForEachResult
{
    kStop = 0,
    kContinue = 1
};

struct FormTypeMinimumFunctor
{
    const uint8_t* formType;
    MinimumState** state;

    ForEachResult operator()(FormEntry& entry);
};

ForEachResult FormTypeMinimumFunctor::operator()(FormEntry& entry)
{
    if (entry.form->formType == *formType) {
        MinimumState* s = *state;
        float value = CombatAIFormulas_CalcTimeUntilReload_2(*s->evaluator, &entry, entry.value);
        float current = *s->minimum;
        if (current >= value)
            current = value;
        *s->minimum = current;
    }
    return kContinue;
}
}   // namespace f4m_141240f30

// @f4 0x141241130
// AIProcess::ForEachEquippedWeapon<<lambda_c794d27392c70766537e8a53bf51a6e6> >   aiprocess.h:1452
namespace f4m_141241140 {
// Walks the equipped weapons of the process, calling back for the given list.
int AIProcess_ForEachEquippedItem(void* process, uint8_t listId, const void** callbackSlot);

// Visit the equipped weapons of one list, passing the caller's callback through.
int AIProcess_ForEachEquippedWeapon(void* process, const void* callback)
{
    const void* slot = callback;
    return AIProcess_ForEachEquippedItem(process, 0x2b, &slot);
}
}   // namespace f4m_141241140

// @f4 0x142ac22b0
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_142ac22c0 {
extern unsigned char DAT_1438cd038[];
void destroy_HandleEntries();
int atexit_f(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_HandleEntries() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_f(destroy_HandleEntries);
}
}   // namespace f4m_142ac22c0

// @f4 0x142ac22e0
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_142ac22f0 {
extern unsigned char BSPointerHandleManager_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_HandleManagerLock()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_142ac22f0

// @f4 0x142ac22f0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_142ac2300 {
void destroy_MaxKeyValue();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue()
{
    atexit_f(destroy_MaxKeyValue);
}
}   // namespace f4m_142ac2300

// @f4 0x142ac2300
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_142ac2310 {
void destroy_MaxKeyValue_2();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_2()
{
    atexit_f(destroy_MaxKeyValue_2);
}
}   // namespace f4m_142ac2310

// @f4 0x142ac2310
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimDB::DBT   bsresourcestreamer.h:162
namespace f4m_142ac2320 {
void destroy_MaxKeyValue_3();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_3()
{
    atexit_f(destroy_MaxKeyValue_3);
}
}   // namespace f4m_142ac2320

// @f4 0x142ac2320
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits>    bsresourcestreamer.h:162
namespace f4m_142ac2330 {
void destroy_MaxKeyValue_4();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_4()
{
    atexit_f(destroy_MaxKeyValue_4);
}
}   // namespace f4m_142ac2330

// @f4 0x142ac2330
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_142ac2340 {
extern float DEG_1_f;
extern float DAT_142c494e8;
extern float DEG_15_f;

void init_DEG_15()
{
	DEG_15_f = DAT_142c494e8 * DEG_1_f;
}
}   // namespace f4m_142ac2340

// @f4 0x142ac2350
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_142ac2360 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_142ac2360

// @f4 0x142ac2370
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142ac2380 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142ac2380

// @f4 0x142ac2380
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_142ac2390 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

float bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
    return 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_142ac2390

// @f4 0x142ac23a0
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_142ac23b0 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_142ac23b0

// @f4 0x142ac23c0
// AnimationSpeedInformationConstants::`dynamic initializer for 'fMaxDirectionAngleDifferenceToDetermineAlignedSC''   animationspeedinformation.h:148
namespace f4m_142ac23d0 {
extern float DEG_15_f;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_f;

void AnimationSpeedInformationConstants_init_fMaxDirectionAngleDifferenceToDetermineAlignedSC()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_f = DEG_15_f;
}
}   // namespace f4m_142ac23d0

// @f4 0x142ac23e0
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_142ac23f0 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_142ac23f0

// @f4 0x142ac2400
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_142ac2410 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_142ac2410

// @f4 0x142ac2420
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_142ac2430 {
extern float fBS2HkScaleSC_f;
extern float vBS2HkScaleSC_f;
extern float DAT_145adae04;
extern float DAT_145adae08;

void bhkConvert_init_vBS2HkScaleSC()
{
	vBS2HkScaleSC_f = fBS2HkScaleSC_f;
	DAT_145adae04 = fBS2HkScaleSC_f;
	DAT_145adae08 = fBS2HkScaleSC_f;
}
}   // namespace f4m_142ac2430

// @f4 0x142ac2450
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_142ac2460 {
extern float fHk2BSScaleSC;
extern float vHk2BSScaleSC_f;
extern float DAT_145adadf4;
extern float DAT_145adadf8;

void bhkConvert_init_vHk2BSScaleSC()
{
	vHk2BSScaleSC_f = fHk2BSScaleSC;
	DAT_145adadf4 = fHk2BSScaleSC;
	DAT_145adadf8 = fHk2BSScaleSC;
}
}   // namespace f4m_142ac2460

// @f4 0x142bee310
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142bee320 {
struct NiRefObj {
    virtual ~NiRefObj();
    virtual void DeleteThis();
    long refCount;
};

struct NiPtrElem {
    NiRefObj* ptr;
    uint64_t unk08;
};

extern "C" extern NiPtrElem DAT_1458cd038[];

// src: reasoned name (atexit NiPointer array destructor)
void DestroyNiPtrArray_142bee320() {
    int i = 0x1fffff;
    NiPtrElem* p = DAT_1458cd038;
    for (; i >= 0; --i) {
        --p;
        NiRefObj* obj = p->ptr;
        if (obj && ((_InterlockedExchangeAdd(&obj->refCount, -1) - 1) & 0x3ff) == 0) {
            obj->DeleteThis();
        }
    }
}
}   // namespace f4m_142bee320

// @f4 0x142bee370
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142bee380 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue()
{
}
}   // namespace f4m_142bee380

// @f4 0x142bee380
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142bee390 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_2()
{
}
}   // namespace f4m_142bee390

// @f4 0x142bee390
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimD
namespace f4m_142bee3a0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_3()
{
}
}   // namespace f4m_142bee3a0

// @f4 0x142bee3a0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTr
namespace f4m_142bee3b0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_4()
{
}
}   // namespace f4m_142bee3b0
