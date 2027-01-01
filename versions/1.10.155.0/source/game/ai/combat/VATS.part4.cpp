#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "TESForm.h"
#include "NiRefObject.h"
#include <xmmintrin.h>
#include <immintrin.h>
#include "BSFixedString.h"
#include "BSScrapArray.h"
#include <atomic>
#include "NiPoint3.h"
#include "BSSimpleList.h"
#include <math.h>

// @f4 0x140fe3660
// VATS::GetTargetPos   vats.cpp:2497
namespace f4m_140fe3670 {
extern float NiPoint3_INFINITY_POINT3;
extern float DAT_1438487e4;
extern float DAT_1438487e8;

struct Object2_140fe3670 {
    float x;
    float y;
    float z;
};

struct Reference_140fe3670 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    void* source;
};

struct Effect_140fe3670 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    uint64_t unkb8;
    uint64_t unkc0;
    uint64_t unkc8;
    __m128 offset;
};

struct Object_140fe3670 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    Reference_140fe3670* reference;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    Effect_140fe3670* effect;
};

Object2_140fe3670* BGSCameraShot_GetTargetPos(void* source, Object2_140fe3670* temp);
extern "C" float Actor_GetEyeLevel(Effect_140fe3670* effect);

void VATS_GetTargetPos(Object_140fe3670* object, Object2_140fe3670* out)
{
    Reference_140fe3670* reference = object->reference;
    out->x = NiPoint3_INFINITY_POINT3;
    out->y = DAT_1438487e4;
    out->z = DAT_1438487e8;

    if (reference->source != 0) {
        Object2_140fe3670 temp;
        Object2_140fe3670* result = BGSCameraShot_GetTargetPos(reference->source, &temp);
        *out = *result;
    }

    if (NiPoint3_INFINITY_POINT3 != out->x || DAT_1438487e4 != out->y || DAT_1438487e8 != out->z)
        return;

    if (object->effect != 0) {
        float offsetDelta = Actor_GetEyeLevel(object->effect);
        Effect_140fe3670* effect = object->effect;
        __m128 addend;
        addend.m128_f32[0] = 0.0f;
        addend.m128_f32[1] = 0.0f;
        addend.m128_f32[2] = offsetDelta;
        __m128 sum = _mm_add_ps(effect->offset, addend);
        out->x = sum.m128_f32[0];
        out->y = sum.m128_f32[1];
        out->z = sum.m128_f32[2];
    }
}
}   // namespace f4m_140fe3670

// @f4 0x140fe39e0
// VATS::SetMagicTimeSlowdown   vats.cpp:2574
namespace f4m_140fe39f0 {
class BSTimer
{
public:
    void SetGlobalTimeMultiplier(float afMult, bool abReset);
};

extern BSTimer appTimer;

struct VATS
{
    uint8_t padding[0x84];
    float magicTimeSlowdown;
    float magicPlayerSlowdown;

    void SetMagicTimeSlowdown(float afTimeMult, float afPlayerMult);
};

extern float DAT_142c48d60;

// src: PC_PDB_2019 0x140fe39f0
void VATS::SetMagicTimeSlowdown(float afTimeMult, float afPlayerMult)
{
    if (afTimeMult > 0.0f)
    {
        appTimer.SetGlobalTimeMultiplier(afTimeMult, false);
        magicTimeSlowdown = afTimeMult;
        magicPlayerSlowdown = afPlayerMult;
        return;
    }

    if (magicTimeSlowdown > 0.0f)
    {
        appTimer.SetGlobalTimeMultiplier(DAT_142c48d60, false);
        magicTimeSlowdown = afTimeMult;
        magicPlayerSlowdown = afPlayerMult;
        return;
    }

    magicTimeSlowdown = afTimeMult;
    magicPlayerSlowdown = afPlayerMult;
}
}   // namespace f4m_140fe39f0

// @f4 0x140fe5920
// VATS::ProcessEvent   vats.cpp:4083
#pragma push_macro("GetActorValues")
#pragma push_macro("HandleEntryPoint")
#pragma push_macro("PlayMenuSound")
#pragma push_macro("RandomFloat0To1")
#pragma push_macro("ReleaseVATSCommand")
namespace f4m_140fe5930 {
#define GetActorValues BSTSingletonImplicit_QInstance
#define ReleaseVATSCommand BSTSmartPointerIntrusiveRefCount_Release
#define PlayMenuSound UIUtils_PlayMenuSound
#define RandomFloat0To1 BSRandom_Float0To1
#define HandleEntryPoint BGSEntryPoint_HandleEntryPoint

class TBO_InstanceData {
public:
  virtual ~TBO_InstanceData() throw();
  long refs;
};
class BGSObjectInstance {
public:
  TESForm *pObject;
  TBO_InstanceData *spInstanceData;
  ~BGSObjectInstance() throw() {
    TBO_InstanceData *p = spInstanceData;
    if (p && !_InterlockedDecrement(&p->refs))
      delete p;
  }
  BGSObjectInstance &operator=(const BGSObjectInstance &) throw();
};
class TESObjectWEAP;
template <class T> class BGSObjectInstanceT : public BGSObjectInstance {
public:
  ~BGSObjectInstanceT() throw() {}
};
class BGSEquipIndex {
public:
  unsigned uiIndex;
};
class BSHandleRefObject : public NiRefObject {
public:
  void DecRefCount() {
    if (!(_InterlockedDecrement(reinterpret_cast<long *>(&m_uiRefCount)) &
          0x3ff))
      DeleteThis();
  }
};
class ActorValueInfo;
class ActorValueOwner {
public:
  virtual ~ActorValueOwner();
  virtual float GetActorValue(const ActorValueInfo &) const throw();
  virtual float GetPermanentActorValue(const ActorValueInfo &) const throw();
  virtual float GetBaseActorValue(const ActorValueInfo &) const;
  virtual void SetBaseActorValue(const ActorValueInfo &, float);
  virtual void ModBaseActorValue(const ActorValueInfo &, float);
  virtual void ModActorValue(unsigned, const ActorValueInfo &, float);
  virtual float GetModifier(unsigned, const ActorValueInfo &) const;
  virtual void RestoreActorValue(const ActorValueInfo &, float) throw();
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  char eventAndGraphInterfaces[0x28];
  ActorValueOwner values;
};
class Actor : public TESObjectREFR {
public:
  BGSObjectInstanceT<TESObjectWEAP> GetCurrentWeapon(BGSEquipIndex) const
      throw();
  BGSObjectInstanceT<TESObjectWEAP> GetUnarmedWeapon() const throw();
};
class ActorValue {
public:
  ActorValueInfo *health, *actionPoints;
};
extern ActorValue &GetActorValues() throw();
extern Actor *pPlayer;
extern Actor *TESObjectREFR_pPlayerRefr;
extern BGSEquipIndex BGSEquipIndex_DEFAULT;
extern bool HandleEntryPoint(int, Actor *, ...) throw();
extern float RandomFloat0To1() throw();
extern void IncreaseCriticalCharge_f(float, bool) throw();

extern void PlayMenuSound(const char *) throw();
extern void SpendCriticalCharge_f() throw();
extern void IncreaseCriticalCharge_2() throw();
extern const unsigned BSUntypedPointerHandle_hNull;
template <class T> class NiPointer {
public:
  NiPointer() throw() : m_pObject(0) {}
  explicit NiPointer(T *object) : m_pObject(object) {
    if (object)
      object->IncRefCount();
  }
  NiPointer(const NiPointer &rhs) : m_pObject(rhs.m_pObject) {
    if (m_pObject)
      m_pObject->IncRefCount();
  }
  ~NiPointer() throw() {
    if (m_pObject)
      m_pObject->DecRefCount();
  }
  NiPointer &operator=(T *apObject) {
    T *pOld = m_pObject;
    if (pOld != apObject) {
      if (apObject)
        apObject->IncRefCount();
      m_pObject = apObject;
      if (pOld)
        pOld->DecRefCount();
    }
    return *this;
  }
  operator T *() const { return m_pObject; }
  T *m_pObject;
};

template <int I, int J> class BSUntypedPointerHandle {
public:
  BSUntypedPointerHandle() : iBits(BSUntypedPointerHandle_hNull) {}
  BSUntypedPointerHandle(const BSUntypedPointerHandle &aRhs)
      : iBits(aRhs.iBits) {}
  unsigned int iBits;
};
template <class T, class Handle> class BSPointerHandle : public Handle {};
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>
    ObjectRefHandle;

template <class Handle> class BSPointerHandleManager {
public:
  struct Entry {
    unsigned int iHandleEntryBits;
    NiPointer<BSHandleRefObject> spPointer;
  };
};
class HandleManager
    : public BSPointerHandleManager<BSUntypedPointerHandle<21, 5>> {};
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5>>::Entry
    BSPointerHandleManager_HandleEntries[];

template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static bool
  GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &aHandle,
                  NiPointer<T> &spSmartPointerOut) throw();
  static bool GetSmartPointer(
      const BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &aHandle,
      NiPointer<T> &spSmartPointerOut) throw();
};
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(
    BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &aHandle,
    NiPointer<T> &spSmartPointerOut) throw() {
  const unsigned int iBits = aHandle.iBits;
  if (iBits) {
    const unsigned int iIndex = iBits & 0x1fffff;
    const unsigned int iAge = iBits & 0x3e00000;
    BSPointerHandleManager<BSUntypedPointerHandle<21, 5>>::Entry &rEntry =
        BSPointerHandleManager_HandleEntries[iIndex];
    spSmartPointerOut = static_cast<T *>(rEntry.spPointer.m_pObject);
    if (!(rEntry.iHandleEntryBits & 0x4000000) ||
        (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        (spSmartPointerOut.m_pObject->m_uiRefCount >> 11) != iIndex) {
      aHandle.iBits = 0;
      spSmartPointerOut = 0;
    }
  } else {
    spSmartPointerOut = 0;
  }
  return spSmartPointerOut.m_pObject != 0;
}
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(
    const BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &aHandle,
    NiPointer<T> &spSmartPointerOut) throw() {
  const unsigned int iBits = aHandle.iBits;
  if (iBits) {
    const unsigned int iIndex = iBits & 0x1fffff;
    const unsigned int iAge = iBits & 0x3e00000;
    BSPointerHandleManager<BSUntypedPointerHandle<21, 5>>::Entry &rEntry =
        BSPointerHandleManager_HandleEntries[iIndex];
    spSmartPointerOut = static_cast<T *>(rEntry.spPointer.m_pObject);
    if (!(rEntry.iHandleEntryBits & 0x4000000) ||
        (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        (spSmartPointerOut.m_pObject->m_uiRefCount >> 11) != iIndex) {
      spSmartPointerOut = 0;
    }
  } else {
    spSmartPointerOut = 0;
  }
  return spSmartPointerOut.m_pObject != 0;
}
typedef BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>
    RefrHandles;

class VATSCommand {
public:
  long uiRefCount;
  unsigned eAction;
  ObjectRefHandle hTarget;
  char limbAndHitData[0x121 - 12];
  bool bStranger : 1, bParalyzingPalm : 1, bLeftHandCast : 1,
      bExecuteAction : 1, bActionExecuteSuccess : 1,
      bNextShotCausesCritical : 1, bSpendCriticalCharge : 1,
      bAttackChanceHit : 1;
  bool bShotFired : 1, bCriticalAttack : 1, bSyncedAnim : 1, bAttemptChain : 1,
      bAllowWarp : 1, bMeleeSneakAttack : 1;
};
extern void ReleaseVATSCommand(VATSCommand *) throw();
struct CommandPtr {
  VATSCommand *ptr;
  CommandPtr() throw() : ptr(0) {}
  ~CommandPtr() throw() { ReleaseVATSCommand(ptr); }
  void Set(VATSCommand *next) throw() {
    VATSCommand *old = ptr;
    if (old != next) {
      ptr = next;
      if (next)
        _InterlockedIncrement(&next->uiRefCount);
      ReleaseVATSCommand(old);
    }
  }
  VATSCommand *operator->() const { return ptr; }
};
struct TESDeathEvent {
  TESObjectREFR *actorDying;
  Actor *actorKiller;
  bool dead;
};
enum BSEventNotifyControl { Continue };
template <class T> class BSTEventSource;
template <class T> class BSTEventSink {
public:
  virtual ~BSTEventSink();
  virtual BSEventNotifyControl ProcessEvent(const T &, BSTEventSource<T> *) = 0;
};
class WeaponFiredEvent;
class ProjectileBeginUpdateEvent;
class TESHitEvent;
class VATS : public BSTEventSink<WeaponFiredEvent>,
             public BSTEventSink<ProjectileBeginUpdateEvent>,
             public BSTEventSink<TESHitEvent>,
             public BSTEventSink<TESDeathEvent> {
public:
  void *singletonStorage;
  struct CommandArray : BSTArrayHeapAllocator, BSTArrayBase {
  } CommandsA;
  char cameraAndTarget[0x98 - 0x40];
  Actor *spVATSAttacker;
  char otherCommands[0xcb - 0xa0];
  bool bFirstAttackFired;
  char shutdownState[4];
  BSSpinLock kSpinLock;
  virtual BSEventNotifyControl
  ProcessEvent(const TESDeathEvent &, BSTEventSource<TESDeathEvent> *) throw();
};
// src: PC_PDB_2019 0x140fe5930
BSEventNotifyControl
VATS::ProcessEvent(const TESDeathEvent &arEvent,
                   BSTEventSource<TESDeathEvent> *) throw() {
  CommandPtr command;
  if (!arEvent.dead) {
    bool current;
    {
      BSAutoLock<BSSpinLock> lock(kSpinLock);
      if (CommandsA.size) {
        VATSCommand *first = *static_cast<VATSCommand **>(CommandsA.data);
        command.Set(first);
      }
      current = command.ptr != 0;
    }

    if (current) {
      NiPointer<TESObjectREFR> sptarget;
      RefrHandles::GetSmartPointer(command->hTarget, sptarget);
      if (sptarget && sptarget == arEvent.actorDying &&
          arEvent.actorKiller == spVATSAttacker) {
        if (command->bStranger)
          PlayMenuSound("MUSMysteriousStrangerB");
        if (spVATSAttacker == TESObjectREFR_pPlayerRefr && command->bSyncedAnim &&
            !command->bShotFired) {
          if (command->bCriticalAttack && command->bSpendCriticalCharge)
            SpendCriticalCharge_f();
          else if (!command->bCriticalAttack && command->bAttackChanceHit &&
                   command->bActionExecuteSuccess)
            IncreaseCriticalCharge_2();
          command->bShotFired = true;
          bFirstAttackFired = true;
        }
        float fawardAPChance = 0;
        Actor *player = pPlayer;
        BGSObjectInstanceT<TESObjectWEAP> weapon =
            player->GetCurrentWeapon(BGSEquipIndex_DEFAULT);
        if (!weapon.pObject)
          static_cast<BGSObjectInstance &>(weapon) = player->GetUnarmedWeapon();
        HandleEntryPoint(107, pPlayer, &weapon, &pPlayer,
                         &fawardAPChance);
        const float chance = fawardAPChance;
        if (chance > 0 && RandomFloat0To1() <= chance) {
          ActorValueOwner &owner = pPlayer->values;
          ActorValueInfo *current = GetActorValues().actionPoints;
          ActorValueInfo *permanent = GetActorValues().actionPoints;
          ActorValueInfo *restore = GetActorValues().actionPoints;
          owner.RestoreActorValue(*restore,
                                  owner.GetPermanentActorValue(*permanent) -
                                      owner.GetActorValue(*current));

          float ffillCriticalCharge = 0;
          HandleEntryPoint(139, pPlayer, &ffillCriticalCharge);
          if (ffillCriticalCharge > 0)
            IncreaseCriticalCharge_f(0, true);
        }
      }
    }
  }

  return Continue;
}
}   // namespace f4m_140fe5930
#pragma pop_macro("GetActorValues")
#pragma pop_macro("HandleEntryPoint")
#pragma pop_macro("PlayMenuSound")
#pragma pop_macro("RandomFloat0To1")
#pragma pop_macro("ReleaseVATSCommand")

// @f4 0x140fe6830
// VATS::DoVATSRangedKillCamera   vats.cpp:3019
namespace f4m_140fe6840 {
extern const __m128 DirectX_g_XMInfinity;
struct NiPoint3A {
  __m128 value;
  float Distance(const NiPoint3A &other) const {
    __m128 d = _mm_sub_ps(value, other.value), prod = _mm_mul_ps(d, d);
    __m128 zx = _mm_shuffle_ps(prod, prod, 0x66);
    prod = _mm_add_ss(prod, zx);
    zx = _mm_shuffle_ps(zx, zx, 0x55);
    __m128 sum = _mm_add_ss(prod, zx);
    __m128 len = _mm_sqrt_ps(_mm_shuffle_ps(sum, sum, 0));
    __m128 inf = DirectX_g_XMInfinity;
    return _mm_cvtss_f32(_mm_and_ps(_mm_cmpneq_ps(inf, len), len));
  }
};
class TESObjectREFR {
public:
  char referenceState[0xd0];
  NiPoint3A position;
};
class TESRace {
public:
  char raceData[0x1ac];
  unsigned eSize;
};
class Actor : public TESObjectREFR {
public:
  char actorData[0x338];
  TESRace *pRace;
};
class TESObjectWEAP {
public:
  char weaponData[0x2cf];
  signed char eType;
};
class BGSEquipIndex {
public:
  unsigned index;
};
extern BGSEquipIndex BGSEquipIndex_INVALID;
extern float DAT_1437b3378, DAT_1437b3300, DAT_1437b3318, DAT_1437b3330,
    DAT_1437b3348, DAT_1437b3360;
extern bool Actor_ShouldAttackKillActor(Actor *self, class Actor *apTarget);
extern unsigned short Actor_GetLevel(Actor const *self);
extern float Actor_GetHealthPercentage(Actor const *self);
extern bool BGSLocation_IsBoss(class TESObjectREFR const &arRef);
extern bool Actor_IsSneaking(Actor const *self);
extern int Actor_RequestDetectionLevel(Actor *self, class Actor *apTarget, int aePriority);
extern bool Actor_IsInCombatWithActor(Actor const *self, class Actor *apActor);
extern bool Actor_IsAttacking(Actor const *self, class BGSEquipIndex aEquipIndex);
extern float CombatFormulas_GetRandomBetween(float afMin, float afMax);
static inline bool Healthy(Actor *actor, float threshold) {
  return Actor_GetHealthPercentage(actor) * 100.f >= threshold;
}
class VATS {
protected:
  bool DoVATSRangedKillCamera(Actor *, Actor *, TESObjectWEAP *);
};
// src: PC_PDB_2019 0x140fe6840
bool VATS::DoVATSRangedKillCamera(Actor *apAttacker, Actor *apTarget,
                                  TESObjectWEAP *apWeapon) {
  if (!apAttacker || !apTarget)
    return false;
  float distance = apAttacker->position.Distance(apTarget->position);
  if (distance < DAT_1437b3378 && !Actor_ShouldAttackKillActor(apTarget, apAttacker) &&
      Actor_GetLevel(apAttacker) >= Actor_GetLevel(apTarget) &&
      Healthy(apAttacker, DAT_1437b3300) &&
      !(apTarget->pRace && apTarget->pRace->eSize >= 2 &&
        apTarget->pRace->eSize <= 3) &&
      !BGSLocation_IsBoss(*apTarget)) {
    int type = apWeapon ? apWeapon->eType : 0;
    bool sneak = Actor_IsSneaking(apAttacker) && type == 7 &&
                 Actor_RequestDetectionLevel(apTarget, apAttacker, 3) <= 0;
    bool attacking = Actor_IsInCombatWithActor(apTarget, apAttacker) &&
                     Actor_IsAttacking(apTarget, BGSEquipIndex_INVALID);
    float bonus = sneak ? DAT_1437b3318 : (!attacking ? DAT_1437b3330 : 0.f);
    float multiplier = DAT_1437b3348;
    if (Actor_GetLevel(apTarget) < Actor_GetLevel(apAttacker) * multiplier)
      bonus += DAT_1437b3330;
    float roll = CombatFormulas_GetRandomBetween(0.f, 100.f);
    float percent = distance / (DAT_1437b3378 * .01f);
    if (roll > (DAT_1437b3360 > percent ? DAT_1437b3360 : percent) - bonus)
      return false;
  }
  return true;
}
}   // namespace f4m_140fe6840

// @f4 0x140fe7440
// `anonymous namespace'::GetTimesForClipFromEventOnActor   vats.cpp:236
namespace f4m_140fe7450 {
extern float DAT_142c48d68;

void BSTArrayBase_ctor(BSTArrayBase* self) throw();
void BSTArrayBase_dtor(BSTArrayBase* self) throw();

class BSStringPool { public: struct Entry; };

template <class T>
struct NiPointer
{
    T* m_pObject;
};

template <class T>
class BSTSmartPointer
{
public:
    BSTSmartPointer() throw() : ptr(0) {}
    ~BSTSmartPointer() throw()
    {
        if (ptr)
            ptr->DecRef();
    }
    T* operator->() const { return ptr; }
    T& operator*() const { return *ptr; }
    T* ptr;
};

class BSAnimationGraphManager
{
public:
    virtual void* DeleteThis(unsigned int flags) throw();
    void DecRef() throw()
    {
        if (_InterlockedDecrement(&refCount) == 0)
            DeleteThis(1);
    }
    volatile long refCount;
};

class IAnimationGraphManagerHolder
{
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual bool GetAnimationGraphManager(BSTSmartPointer<BSAnimationGraphManager>& out) const throw();
};

class Actor
{
public:
    uint8_t unk00[0x48];
    IAnimationGraphManagerHolder animationGraphHolder;
};

namespace AnimationSystemUtils
{
    struct UtilsClipData
    {
        ~UtilsClipData() throw();
        uint8_t unk00[0x20];
    };
}

template <class T>
class BSScrapArray
{
public:
    BSScrapArray() throw()
    {
        alloc.heap = 0;
        alloc.data = 0;
        alloc.capacity = 0;
        BSTArrayBase_ctor(&base);
    }
    ~BSScrapArray() throw()
    {
        T* items = (T*)alloc.data;
        if (items)
        {
            uint32_t count = base.size;
            if (count)
            {
                for (uint64_t i = count; i != 0; --i)
                {
                    items->~T();
                    ++items;
                }
            }
            alloc.Deallocate();
            base.size = 0;
        }
        BSTArrayBase_dtor(&base);
    }

    BSScrapArrayAllocator alloc;
    BSTArrayBase base;
};

namespace AnimationSystemUtils
{
    bool GetClipInfo(const BSAnimationGraphManager& manager, int clipIndex, BSScrapArray<UtilsClipData>& clipData) throw();
    bool GetTimesForClipDataFromEvent(const BSScrapArray<UtilsClipData>& clipData, const BSFixedString& eventName,
                                      float& eventTime, float& currentTime, bool unk) throw();
}

namespace {

// src: PC_PDB_2019 0x140fe7450
bool GetTimesForClipFromEventOnActor(const NiPointer<Actor>& arActor, const BSFixedString& arEventName,
                                     float& arEventTimeSec, float& arCurrentClipTimeSec) throw()
{
    float feventTime = 3.402823466e+38f;
    float fcurrentTime = 3.402823466e+38f;
    BSTSmartPointer<BSAnimationGraphManager> spgraphManager;
    if (arActor.m_pObject->animationGraphHolder.GetAnimationGraphManager(spgraphManager))
    {
        BSScrapArray<AnimationSystemUtils::UtilsClipData> rclipDataA;
        if (AnimationSystemUtils::GetClipInfo(*spgraphManager, -1, rclipDataA)
            && AnimationSystemUtils::GetTimesForClipDataFromEvent(rclipDataA, arEventName, feventTime, fcurrentTime, true))
        {
            arEventTimeSec = feventTime;
            arCurrentClipTimeSec = fcurrentTime;
        }
    }
    return feventTime != DAT_142c48d68;
}

}
}   // namespace f4m_140fe7450

// @f4 0x140fe7590
// `anonymous namespace'::GetTimeUntilImpactFrameSec   vats.cpp:265
namespace f4m_140fe75a0 {
struct vc0 {
    virtual void s0();
    virtual unsigned char s1();
};

extern float DAT_142c48d68;
extern unsigned char DAT_143726af8[];
extern unsigned char FixedStrings_strHitFrame[];

unsigned char GetTimesForClipFromEventOnActor_f(__int64, __int64, __int64, __int64);
__int64 BSFixedString_ctor(__int64, __int64);
int BSFixedString_dtor(__int64);

unsigned char GetTimeUntilImpactFrameSec_f(__int64 a0, __int64 a1, __int64 a2, unsigned char a3, unsigned char a4)
{
    unsigned char ret_p2;
    struct { __int64 q[1]; } lframe;
    float v1006;
    __int64 v1001;
    __int64 v1009;
    __int64 v1010;
    __int64 v_lh2;
    __int64 v1011;
    __int64 v1012;
    __int64 v1017;
    __int64 v1026;
    __int64 v1027;
    __int64 v1043;
    int v1048;
    __int64 v1057;
    unsigned int v1058;
    __int64 v1060;
    float v1073;
    __int64 v1074;
    __int64 v1075;

    {
      char v_lh3;
      __int64 t4;
      int t6;
      __int64 t14;
      unsigned int t16;
      v1006 = (float)(DAT_142c48d68);
      std::atomic_signal_fence(std::memory_order_seq_cst);
      ((float*)a2)[0] = 3.402823466e+38f;
      if ((unsigned char)(a3) != (bool)0) {
          v1001 = (__int64)(*(__int64*)((char*)((__int64)(a1))));
          v1009 = (unsigned int)((unsigned int)0);
          v1010 = (__int64)(((unsigned char)(&*(unsigned char*)((char*)(v1001) + 26))[0] == (unsigned char)65) ? v1001 : v1009);
          v_lh2 = (__int64)(v1010);
          if (v1010 != (__int64)0) {
              t4 = (__int64)((__int64)&*(int*)((char*)(v1010) + 40));
              t6 = (int)_InterlockedIncrement((long*)(t4));
              v1011 = (__int64)((__int64)"KillActor");
              v1012 = (__int64)((__int64)&lframe);
              v1017 = (__int64)BSFixedString_ctor((__int64)(v1012), (__int64)(v1011));
              v1026 = (__int64)((__int64)&v_lh3);
              v1027 = (__int64)((__int64)&v_lh2);
              GetTimesForClipFromEventOnActor_f((__int64)(v1027), (__int64)(v1017), (__int64)(a2), (__int64)(v1026));
              v1043 = (__int64)((__int64)&lframe);
              v1048 = (int)BSFixedString_dtor((__int64)(v1043));
              v1057 = (__int64)(v1010 + (__int64)32);
              v1058 = (unsigned int)((int)(-1));
              t14 = (__int64)((__int64)&*(int*)((char*)(v1057) + 8));
              v1001 = (unsigned int)_InterlockedDecrement((long*)(t14));
              t16 = (unsigned int)((unsigned int)(v1001) & (unsigned int)1023);
              if (t16 == (unsigned int)0) {
                  v1060 = (__int64)(*(__int64*)((char*)(v1057)));
                  v1001 = (unsigned char)((vc0*)(v1057))->s1();
              }
              if (v1006 != (float)((float*)a2)[0]) { ret_p2 = (unsigned char)1; {
                return ret_p2;
              } }
          }
      }
      if ((unsigned char)(a4) != (unsigned char)0) {
          v1073 = (float)(*(float*)DAT_143726af8);
          ((float*)a2)[0] = (float)(v1073);
      } else {
          v1074 = (__int64)((__int64)&v_lh3);
          v1075 = (__int64)((__int64)FixedStrings_strHitFrame);
          v1001 = (unsigned char)GetTimesForClipFromEventOnActor_f((__int64)(a0), (__int64)(v1075), (__int64)(a2), (__int64)(v1074));
      }
    }
    ret_p2 = (unsigned char)(v1006 != (float)((float*)a2)[0]);
    
    return ret_p2;
}
}   // namespace f4m_140fe75a0

// @f4 0x140fe7680
// `anonymous namespace'::IncreaseCriticalCharge   vats.cpp:296
namespace f4m_140fe7690 {
// void `anonymous namespace'::IncreaseCriticalCharge(float afCritAdjust, bool abFillBar)
// src: PC_PDB_2019 0x140fe7690
class Actor;

class BGSEntryPoint
{
public:
    enum ENTRY_POINT { kModCriticalChargeOnSneakHit_140fe7690 = 0x89 };
    static bool HandleEntryPoint(ENTRY_POINT aeEntryPoint, Actor* apPerkOwner, ...);
};

namespace BSRandom { float Float0To1(); }

class Actor
{
public:
    char pad00[0xd48];
};

class PlayerCharacter : public Actor
{
public:
    void SetVATSCriticalCharge(float afCharge);
    void SetVATSCriticalCount(unsigned int auiCount);
    float fVATSCriticalCharge;         // +0xd48
    unsigned int uiVATSCriticalCount;  // +0xd4c
    unsigned int uiMaxVATSCriticalCount; // +0xd50
};

extern PlayerCharacter* pPlayer; // PlayerCharacter::GetSingleton()
extern const float DAT_14372fae8;     // 1.0f

void IncreaseCriticalCharge_f(float afCritAdjust, bool abFillBar)
{
    float fCharge = afCritAdjust + pPlayer->fVATSCriticalCharge;
    if (fCharge >= DAT_14372fae8)
    {
        unsigned int uiCount = pPlayer->uiVATSCriticalCount;
        unsigned int uiMax = pPlayer->uiMaxVATSCriticalCount;
        if (uiMax && uiCount < uiMax)
        {
            while (fCharge > DAT_14372fae8 && uiCount < uiMax)
            {
                ++uiCount;
                fCharge -= DAT_14372fae8;
                float fextraCritChance = 0.0f;
                BGSEntryPoint::HandleEntryPoint(BGSEntryPoint::kModCriticalChargeOnSneakHit_140fe7690, pPlayer, &fextraCritChance);
                const float fChance = fextraCritChance;
                if (!(BSRandom::Float0To1() > fChance))
                    fCharge += DAT_14372fae8;
            }
            if (abFillBar && fCharge >= DAT_14372fae8)
                ++uiCount;
            pPlayer->SetVATSCriticalCount(uiMax < uiCount ? uiMax : uiCount);
        }
    }
    if (abFillBar)
        fCharge = DAT_14372fae8;
    pPlayer->SetVATSCriticalCharge(DAT_14372fae8 < fCharge ? DAT_14372fae8 : fCharge);
}
}   // namespace f4m_140fe7690

// @f4 0x140fe7980
// `anonymous namespace'::SpendCriticalCharge   vats.cpp:354
namespace f4m_140fe7990 {
struct GameState_140fe7990
{
    uint8_t unk00[0xd48];             
    float unkD48;                     
    uint32_t unkD4C;                  
    uint32_t unkD50;                  
};

extern float DAT_14372fae8;
extern GameState_140fe7990* pPlayer;

void PlayerCharacter_SetVATSCriticalCharge(GameState_140fe7990* state, float value);
void PlayerCharacter_SetVATSCriticalCount(GameState_140fe7990* state, uint32_t index);
void BGSEntryPoint_HandleEntryPoint(uint32_t code, GameState_140fe7990* state, float* out);
float BSRandom_Float0To1();

void SpendCriticalCharge_f()
{
    GameState_140fe7990* state = pPlayer;
    if (state->unkD48 >= DAT_14372fae8)
        PlayerCharacter_SetVATSCriticalCharge(pPlayer, 0.0f);
    else
    {
        uint32_t index = pPlayer->unkD4C;
        if (index != 0)
            PlayerCharacter_SetVATSCriticalCount(pPlayer, index - 1);
    }

    float valueSlot = 0.0f;
    BGSEntryPoint_HandleEntryPoint(0x8a, pPlayer, &valueSlot);
    float value = valueSlot;
    if (BSRandom_Float0To1() > value)
        return;

    float acc = DAT_14372fae8 + pPlayer->unkD48;
    if (acc >= DAT_14372fae8)
    {
        uint32_t index = pPlayer->unkD4C;
        uint32_t limit = pPlayer->unkD50;
        if (limit != 0 && index < limit)
        {
            while (acc > DAT_14372fae8)
            {
                if (limit <= index)
                    break;
                ++index;
                acc -= DAT_14372fae8;
                float sampleSlot = 0.0f;
                BGSEntryPoint_HandleEntryPoint(0x89, pPlayer, &sampleSlot);
                float sample = sampleSlot;
                if (BSRandom_Float0To1() > sample)
                {
                }
                else
                    acc += DAT_14372fae8;
            }
            if (limit < index)
                index = limit;
            PlayerCharacter_SetVATSCriticalCount(pPlayer, index);
        }
    }

    float result = DAT_14372fae8;
    if (result >= acc)
        result = acc;
    PlayerCharacter_SetVATSCriticalCharge(pPlayer, result);
}
}   // namespace f4m_140fe7990

// @f4 0x140fe8180
// VATSUtils::HandleDeferredPath   vats.cpp:1475
namespace f4m_140fe8190 {
struct Point3
{
	float x;
	float y;
	float z;
};

class NiPoint3A
{
public:
	float x;
	float y;
	float z;
	float w;
};
struct BSPathingSolution
{
	float ComputeTotalPathLength() const;
	bool FindPointOnPath(float afT, float afLength, bool abFlag, float& arfDistance, NiPoint3A& arPoint, float afScale) const;
	uint32_t refCount;
	char unk04[0xA0 - 0x04];
	uint32_t pointCount;
	uint32_t GetCount() const { return pointCount; }
};


struct CurveHandle
{
	BSPathingSolution* ptr;
};

struct PathSource
{
	char unk00[0x58];
	Point3 position;
};

extern float VATSUtils_fPathGenerationTimer;
extern float DAT_1437b30a8;
extern float VATSUtils_fDesiredWarpRadius;
extern const float NiPoint3_INFINITY_POINT3;
extern const float DAT_1438487e4;
extern const float DAT_1438487e8;
extern const float DAT_142c48d68;
extern const float DAT_142c48d60;
extern PathSource* DAT_145ad70e8;
extern char VATSUtils_DeferredPathHelper;
extern bool VATSUtils_bWaitingForPath;
extern float VATSUtils_DeferredPathLoc;
extern float DAT_145ad70fc;
extern float DAT_145ad7100;
extern int DAT_1438cce00;
extern char DAT_1438cc980;

bool BGSDeferredPathHelper_CheckAndReturnDeferredPath(void* owner, CurveHandle* curve);
void BSPathingSolution_dtor(BSPathingSolution* curve);
void MemoryManager_UpdateInitState(void* heap, void* initState);
void MemoryManager_Deallocate(void* heap, void* memory, bool aligned);

namespace VATSUtils
{
	bool HandleDeferredPath(float afTimeDelta);
}

// src: PC_PDB_2019 0x140fe8190 (Game/AI/Combat/VATS.cpp)
bool VATSUtils::HandleDeferredPath(float afTimeDelta)
{
	VATSUtils_fPathGenerationTimer += afTimeDelta;
	bool waiting = DAT_1437b30a8 > VATSUtils_fPathGenerationTimer;
	float x = NiPoint3_INFINITY_POINT3;
	float y = DAT_1438487e4;
	float z = DAT_1438487e8;
	CurveHandle spsolution;
	spsolution.ptr = 0;
	if (DAT_145ad70e8)
	{
		x = DAT_145ad70e8->position.x;
		y = DAT_145ad70e8->position.y;
		z = DAT_145ad70e8->position.z;
	}
	bool found = BGSDeferredPathHelper_CheckAndReturnDeferredPath(&VATSUtils_DeferredPathHelper, &spsolution);
	if (!found)
		VATSUtils_bWaitingForPath = true;
	if (found || !waiting)
		VATSUtils_bWaitingForPath = false;
	BSPathingSolution* curve = spsolution.ptr;
	if (curve && waiting)
	{
		if (VATSUtils_fDesiredWarpRadius != DAT_142c48d68)
		{
			if (curve->ComputeTotalPathLength() > VATSUtils_fDesiredWarpRadius)
			{
				float funused;
				NiPoint3A newPos;

				if (spsolution.ptr->FindPointOnPath((float)(spsolution.ptr->GetCount() - 1), VATSUtils_fDesiredWarpRadius, false, funused, newPos, DAT_142c48d60))

				{
					VATSUtils_DeferredPathLoc = newPos.x;
					DAT_145ad70fc = newPos.y;
					DAT_145ad7100 = newPos.z;
				}
			}
		}
		else if (x != NiPoint3_INFINITY_POINT3 || y != DAT_1438487e4 || z != DAT_1438487e8)
		{
			VATSUtils_DeferredPathLoc = x;
			DAT_145ad70fc = y;
			DAT_145ad7100 = z;
		}
	}
	curve = spsolution.ptr;
	bool result = !VATSUtils_bWaitingForPath;
	if (curve && _InterlockedDecrement((long*)&curve->refCount) == 0)
	{
		BSPathingSolution_dtor(curve);
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, curve, false);
	}
	return result;
}
}   // namespace f4m_140fe8190

// @f4 0x140fe84b0
// VATSUtils::MoveToPathPosition   vats.cpp:1551
namespace f4m_140fe84c0 {
extern "C" {
    extern const NiPoint3 NiPoint3_INFINITY_POINT3;
    extern const float VATSUtils_fDesiredWarpRadius;
    extern NiPoint3 VATSUtils_DeferredPathLoc;
}

class Actor;
class TESObjectREFR;

template <class T>
class NiPointer {
public:
    T* m_pObject;
};

class Actor {
public:
    void SetHeading(TESObjectREFR* target);
    bool SettleActorAtLocation();
};

namespace VATSUtils {
    void ApplyPathStraightLine(NiPointer<Actor> const& attacker,
                               NiPointer<TESObjectREFR> const& target,
                               float value);
    void MoveToPathPosition(NiPointer<Actor> const& aspVATSAttacker,
                            NiPointer<TESObjectREFR> const& aspTargetRef);
}

typedef void (*PathCheckFn)(Actor*, NiPoint3*, unsigned char);
typedef void (*FinishFn)(Actor*, unsigned char);

// src: PC_PDB_2019 0x140fe84c0
void VATSUtils::MoveToPathPosition(
    NiPointer<Actor> const& aspVATSAttacker,
    NiPointer<TESObjectREFR> const& aspTargetRef)
{
    if (VATSUtils_DeferredPathLoc.x == NiPoint3_INFINITY_POINT3.x &&
        VATSUtils_DeferredPathLoc.y == NiPoint3_INFINITY_POINT3.y &&
        VATSUtils_DeferredPathLoc.z == NiPoint3_INFINITY_POINT3.z)
    {
        ApplyPathStraightLine(aspVATSAttacker, aspTargetRef, VATSUtils_fDesiredWarpRadius);
    }
    else
    {
        if (aspVATSAttacker.m_pObject && aspTargetRef.m_pObject)
        {
            ((PathCheckFn)(*(void***)aspVATSAttacker.m_pObject)[0x650 / 8])(
                aspVATSAttacker.m_pObject, &VATSUtils_DeferredPathLoc, 1);
            aspVATSAttacker.m_pObject->SetHeading(aspTargetRef.m_pObject);
            aspVATSAttacker.m_pObject->SettleActorAtLocation();
        }

        VATSUtils_DeferredPathLoc = NiPoint3_INFINITY_POINT3;
    }

    ((FinishFn)(*(void***)aspVATSAttacker.m_pObject)[0x280 / 8])(
        aspVATSAttacker.m_pObject, 1);
}
}   // namespace f4m_140fe84c0

// @f4 0x140feb290
// `anonymous namespace'::IdentifyNearestCombatantFunctor::operator()   vats.cpp:3763
namespace f4m_140feb2a0 {
class HandleManager;

// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t m_handle;
};

// src: PC_PDB_2019 (BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    Handle m_handle;
};

// src: RTTI (BSHandleRefObject; its NiRefObject base, which owns the virtual functions and the count, is folded in)
// src: modding-community layout (DeleteThis in virtual slot 1, the count at 08)
class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    // src: reasoned name (adds one reference)
    void IncRefCount()
    {
        _InterlockedIncrement(&m_uiRefCount);
    }

    // src: reasoned name (drops one reference, as DecRefCount does on the engine's other counted classes;
    // the low 10 bits of the count hold the references)
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3ff) == 0)
            DeleteThis();
    }

    long m_uiRefCount;          // 08
};

class TESObjectCELL;

// src: RTTI (TESObjectREFR: TESForm at 0, BSHandleRefObject at 20, then the base sub-objects listed below)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    // src: RTTI (further base sub-objects, each one virtual table pointer)
    void* activeGraphIfInactiveEventSink;   // 30  BSTEventSink<BSActiveGraphIfInactiveEvent>
    void* animationGraphEventSink;          // 38  BSTEventSink<BSAnimationGraphEvent>
    void* inventoryListEventSink;           // 40  BSTEventSink<BGSInventoryListEvent::Event>
    void* animationGraphManagerHolder;      // 48  IAnimationGraphManagerHolder
    void* keywordFormBase;                  // 50  IKeywordFormBase
    void* actorValueOwner;                  // 58  ActorValueOwner
    // src: RTTI (BSTEventSource<ActorValueEvents::ActorValueChangedEvent> base sub-object, 60 to b8)
    uint64_t unk60;                         // 60
    uint64_t unk68;                         // 68
    uint64_t unk70;                         // 70
    uint64_t unk78;                         // 78
    uint64_t unk80;                         // 80
    uint64_t unk88;                         // 88
    uint64_t unk90;                         // 90
    uint64_t unk98;                         // 98
    uint64_t unka0;                         // a0
    uint64_t unka8;                         // a8
    uint64_t unkb0;                         // b0
    // src: modding-community layout (the parent cell, then a 16-byte rotation and a 16-byte position)
    TESObjectCELL* parentCell;              // b8
    NiPoint3 angle;                         // c0
    float unkcc;                            // cc
    NiPoint3 location;                      // d0
};

// src: RTTI (Actor: its TESObjectREFR base is at 0; its own members are not used here)
class Actor : public TESObjectREFR
{
};

// src: PC_PDB_2019 (NiPointer<Actor>)
// Holds the pointer only: the reference a lookup adds is dropped by the caller.
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

// src: PC_PDB_2019 (BSPointerHandleManagerInterface<Actor,HandleManager>)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // src: PC_PDB_2019 0x140023870
    static bool GetSmartPointer(const BSPointerHandle<T>& handle, NiPointer<T>& pointer);
};

// src: PC_PDB_2019 (BSTArray<T,BSTArrayHeapAllocator>: the heap block at 00, then the count at 10)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    uint32_t GetSize() const { return size; }
    T& operator[](uint32_t auiIndex) const { return static_cast<T*>(data)[auiIndex]; }
};

// src: PC_PDB_2019 (CombatMember, 0x18 bytes; only the member's handle is used here)
class CombatMember
{
public:
    BSPointerHandle<Actor> hActor;              // 00
    uint32_t unk04;                             // 04
    uint64_t unk08;                             // 08
    uint64_t unk10;                             // 10
};

class CombatTarget;

// src: PC_PDB_2019 (CombatGroup; only the members up to MemberArray are used here)
class CombatGroup
{
public:
    uint32_t uiGroupID;                         // 00
    uint32_t uiGroupNum;                        // 04
    BSTArray<CombatTarget> TargetArray;         // 08
    BSTArray<CombatMember> MemberArray;         // 20
};

// src: PC_PDB_2019 (BSContainer::ForEachResult)
namespace BSContainer
{
    enum ForEachResult
    {
        FER_STOP = 0,
        FER_CONTINUE = 1
    };
}

// src: reasoned name (the player character)
extern "C" Actor* pPlayer;

namespace
{
    // src: PC_PDB_2019 (`anonymous namespace'::IdentifyNearestCombatantFunctor)
    // src: reasoned layout (the nearest actor found so far, held counted, and its squared distance to the player)
    struct IdentifyNearestCombatantFunctor
    {
        BSContainer::ForEachResult operator()(CombatGroup* apGroup);

        Actor* pNearest;                        // 00
        float fNearestDistanceSq;               // 08
    };
}

// src: PC_PDB_2019 0x140feb2a0
BSContainer::ForEachResult IdentifyNearestCombatantFunctor::operator()(CombatGroup* apGroup)
{
    for (uint32_t i = 0; i < apGroup->MemberArray.GetSize(); ++i)
    {
        // Look the member up; members that no longer resolve are skipped.
        BSPointerHandle<Actor> hActor = apGroup->MemberArray[i].hActor;
        // Q14: the looked-up pointer lives in a block of its own; declared directly in the loop body, its
        // clearing moves after the handle copy.
        {
            NiPointer<Actor> spactor;
            BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(hActor, spactor);
            if (spactor)
            {
                // Squared distance from the player to this member.
                __m128 vDelta = _mm_sub_ps(_mm_load_ps(&pPlayer->location.x),
                                           _mm_load_ps(&spactor->location.x));
                // Q14: the difference is also kept as four floats; without that copy the frame shrinks and the
                // squaring is scheduled differently.
                __declspec(align(16)) float afDelta[4];
                _mm_store_ps(afDelta, vDelta);
                __m128 vDistanceSq = _mm_mul_ss(vDelta, vDelta);
                __m128 vY = _mm_shuffle_ps(vDelta, vDelta, 0x55);
                vDelta = _mm_shuffle_ps(vDelta, vDelta, 0xaa);
                vY = _mm_mul_ss(vY, vY);
                vDelta = _mm_mul_ss(vDelta, vDelta);
                vDistanceSq = _mm_add_ss(vDistanceSq, vY);
                vDistanceSq = _mm_add_ss(vDistanceSq, vDelta);

                // Keep the nearest member seen so far: hold the new one, drop the old one.
                if (_mm_cvtss_f32(vDistanceSq) < fNearestDistanceSq)
                {
                    // Q14: stored from the vector; a float local assigned here makes the old pointer load move
                    // ahead of this store.
                    _mm_store_ss(&fNearestDistanceSq, vDistanceSq);
                    Actor* pOld = pNearest;
                    if (pOld != spactor)
                    {
                        spactor->IncRefCount();
                        pNearest = spactor;
                        if (pOld)
                            pOld->DecRefCount();
                    }
                }

                // Drop the reference the lookup added.
                spactor->DecRefCount();
            }
        }
    }
    return BSContainer::FER_CONTINUE;
}
}   // namespace f4m_140feb2a0

// @f4 0x140fee840
// VATSCameraContext::UpdateCurrentCameraAction   vats.cpp:542
namespace f4m_140fee850 {
// src: PC_PDB_2019 0x140fee850

enum ATTACK_STATE_ENUM {
    ATTACK_STATE_NONE = 0,
    ATTACK_STATE_SWING = 3
};

namespace ActionPoints {
    enum Action {
        kAction_None = 0
    };
}

extern bool ActionPoints_IsAttackAction(ActionPoints::Action aeAction);
extern bool ActionPoints_IsMeleeAttackAction(ActionPoints::Action aeAction);
extern bool DAT_1437b3168;
extern int32_t DAT_143726990;

struct __declspec(align(16)) NiPoint3A : public NiPoint3 {
    float w;

    NiPoint3A operator-(const NiPoint3A& arOther) const {
        NiPoint3A result;
        _mm_store_ps(&result.x, _mm_sub_ps(_mm_load_ps(&x), _mm_load_ps(&arOther.x)));
        return result;
    }

    float Length() const {
        return sqrtf(x * x + y * y + z * z);
    }
};

struct BSHandleRefObject {
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    void DecRefCount() {
        if (((_InterlockedExchangeAdd(&uiRefCount, -1) - 1) & 0x3ff) == 0) {
            DeleteThis();
        }
    }

    long uiRefCount;
};

class TESObjectREFR {
public:
    virtual void vf000(); virtual void vf008(); virtual void vf010(); virtual void vf018();
    virtual void vf020(); virtual void vf028(); virtual void vf030(); virtual void vf038();
    virtual void vf040(); virtual void vf048(); virtual void vf050(); virtual void vf058();
    virtual void vf060(); virtual void vf068(); virtual void vf070(); virtual void vf078();
    virtual void vf080(); virtual void vf088(); virtual void vf090(); virtual void vf098();
    virtual void vf0a0(); virtual void vf0a8(); virtual void vf0b0(); virtual void vf0b8();
    virtual void vf0c0(); virtual void vf0c8(); virtual void vf0d0(); virtual void vf0d8();
    virtual void vf0e0(); virtual void vf0e8(); virtual void vf0f0(); virtual void vf0f8();
    virtual void vf100(); virtual void vf108(); virtual void vf110(); virtual void vf118();
    virtual void vf120(); virtual void vf128(); virtual void vf130(); virtual void vf138();
    virtual void vf140(); virtual void vf148(); virtual void vf150(); virtual void vf158();
    virtual void vf160(); virtual void vf168(); virtual void vf170(); virtual void vf178();
    virtual void vf180(); virtual void vf188(); virtual void vf190(); virtual void vf198();
    virtual void vf1a0(); virtual void vf1a8(); virtual void vf1b0(); virtual void vf1b8();
    virtual void vf1c0(); virtual void vf1c8(); virtual void vf1d0(); virtual void vf1d8();
    virtual void vf1e0(); virtual void vf1e8(); virtual void vf1f0(); virtual void vf1f8();
    virtual void vf200(); virtual void vf208(); virtual void vf210(); virtual void vf218();
    virtual void vf220(); virtual void vf228(); virtual void vf230(); virtual void vf238();
    virtual void vf240(); virtual void vf248(); virtual void vf250(); virtual void vf258();
    virtual void vf260(); virtual void vf268(); virtual void vf270(); virtual void vf278();
    virtual void vf280(); virtual void vf288(); virtual void vf290(); virtual void vf298();
    virtual void vf2a0(); virtual void vf2a8(); virtual void vf2b0(); virtual void vf2b8();
    virtual void vf2c0(); virtual void vf2c8(); virtual void vf2d0(); virtual void vf2d8();
    virtual void vf2e0(); virtual void vf2e8(); virtual void vf2f0(); virtual void vf2f8();
    virtual void vf300(); virtual void vf308(); virtual void vf310(); virtual void vf318();
    virtual void vf320(); virtual void vf328(); virtual void vf330(); virtual void vf338();
    virtual void vf340(); virtual void vf348(); virtual void vf350(); virtual void vf358();
    virtual void vf360(); virtual void vf368(); virtual void vf370(); virtual void vf378();
    virtual void vf380(); virtual void vf388(); virtual void vf390(); virtual void vf398();
    virtual void vf3a0(); virtual void vf3a8(); virtual void vf3b0(); virtual void vf3b8();
    virtual void vf3c0(); virtual void vf3c8(); virtual void vf3d0(); virtual void vf3d8();
    virtual void vf3e0(); virtual void vf3e8(); virtual void vf3f0(); virtual void vf3f8();
    virtual void vf400(); virtual void vf408(); virtual void vf410(); virtual void vf418();
    virtual void vf420(); virtual void vf428(); virtual void vf430(); virtual void vf438();
    virtual void vf440(); virtual void vf448(); virtual void vf450(); virtual void vf458();
    virtual void vf460(); virtual void vf468(); virtual void vf470(); virtual void vf478();
    virtual void vf480(); virtual void vf488(); virtual void vf490(); virtual void vf498();
    virtual NiPoint3 GetBoundHalfExtents() const;
    virtual void vf4a8(); virtual void vf4b0(); virtual void vf4b8();
    virtual void vf4c0(); virtual void vf4c8(); virtual void vf4d0(); virtual void vf4d8();
    virtual void vf4e0(); virtual void vf4e8(); virtual void vf4f0(); virtual void vf4f8();
    virtual void vf500(); virtual void vf508(); virtual void vf510(); virtual void vf518();
    virtual void vf520(); virtual void vf528(); virtual void vf530(); virtual void vf538();
    virtual void vf540(); virtual void vf548(); virtual void vf550(); virtual void vf558();
    virtual void vf560(); virtual void vf568(); virtual void vf570(); virtual void vf578();
    virtual void vf580(); virtual void vf588(); virtual void vf590(); virtual void vf598();
    virtual void vf5a0(); virtual void vf5a8(); virtual void vf5b0(); virtual void vf5b8();
    virtual void vf5c0(); virtual void vf5c8(); virtual void vf5d0(); virtual void vf5d8();
    virtual void vf5e0(); virtual void vf5e8(); virtual void vf5f0(); virtual void vf5f8();
    virtual bool IsDead(bool abNotEssential) const;

    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    BSHandleRefObject handleRef;
    uint64_t unk30; uint64_t unk38; uint64_t unk40; uint64_t unk48;
    uint64_t unk50; uint64_t unk58; uint64_t unk60; uint64_t unk68;
    uint64_t unk70; uint64_t unk78; uint64_t unk80; uint64_t unk88;
    uint64_t unk90; uint64_t unk98; uint64_t unka0; uint64_t unka8;
    uint64_t unkb0; uint64_t unkb8; uint64_t unkc0; uint64_t unkc8;
    NiPoint3A position;
};

class Projectile : public TESObjectREFR {
};

template <class T>
class NiPointer {
public:
    NiPointer() : m_pObject(0) {}
    void Release() {
        if (m_pObject) {
            m_pObject->handleRef.DecRefCount();
        }
    }

    T* m_pObject;
};

struct HandleEntry {
    uint32_t uiFlags;
    BSHandleRefObject* pObject;
};

extern HandleEntry BSPointerHandleManager_HandleEntries[];

struct SmartPtr_14000ac90 {
    SmartPtr_14000ac90() : m_pObject(0) {}
    void Release() {
        if (m_pObject) {
            m_pObject->handleRef.DecRefCount();
        }
    }
    void Assign(TESObjectREFR* apNew) {
        TESObjectREFR* old = m_pObject;
        if (old != apNew) {
            if (apNew) {
                _InterlockedIncrement(&apNew->handleRef.uiRefCount);
            }
            m_pObject = apNew;
            if (old) {
                old->handleRef.DecRefCount();
            }
        }
    }

    TESObjectREFR* m_pObject;
};

inline bool ResolveHandle_14000ac90(const unsigned int* apHandle, SmartPtr_14000ac90& arOut) {
    const unsigned int handle = *apHandle;
    if (handle == 0) {
        arOut.Assign(0);
        return false;
    }
    const unsigned int index = handle & 0x1fffff;
    const unsigned int age = handle & 0x3e00000;
    HandleEntry& entry = BSPointerHandleManager_HandleEntries[index];
    TESObjectREFR* obj = entry.pObject
        ? reinterpret_cast<TESObjectREFR*>(reinterpret_cast<char*>(entry.pObject) - 0x20)
        : 0;
    arOut.Assign(obj);
    if ((entry.uiFlags & 0x3e00000) == age && (entry.uiFlags & 0x4000000) != 0) {
        return arOut.m_pObject != 0;
    }
    arOut.Assign(0);
    return false;
}

class BGSCameraPath;
class ImageSpaceModifierInstanceForm;
class ImageSpaceModifierInstanceRB;

class BGSCameraShot {
public:
    enum CAM_ACTION {
        kAction_Shoot = 0,
        kAction_Fly = 1,
        kAction_Hit = 2
    };

    uint64_t unk00; uint64_t unk08; uint64_t unk10; uint64_t unk18;
    uint64_t unk20; uint64_t unk28; uint64_t unk30; uint64_t unk38;
    uint64_t unk40; uint64_t unk48; uint64_t unk50; uint64_t unk58;
    CAM_ACTION eAction;
};

class VATSCommand {
public:
    uint32_t uiRefCount;
    ActionPoints::Action eAction;
    unsigned int hTarget;
    int32_t eLimb;
    void* spAimAtObj;
    uint64_t unk18;
    uint64_t hitData[28];
    void* pMeleeImpactEffect;
    float fActionPointCost;
    float fMinActionTime;
    float fActionExecuteDelay;
    float fFakeShotFrequency;
    float fDamageMult;
    unsigned int uiLoadedAmmoCount;
    unsigned char ucFireShots;
    bool bStranger : 1;
    bool bParalyzingPalm : 1;
    bool bLeftHandCast : 1;
    bool bExecuteAction : 1;
    bool bActionExecuteSuccess : 1;
    bool bNextShotCausesCritical : 1;
    bool bSpendCriticalCharge : 1;
    bool bAttackChanceHit : 1;
    bool bShotFired : 1;
    bool bCriticalAttack : 1;
    bool bSyncedAnim : 1;
    bool bAttemptChain : 1;
    bool bAllowWarp : 1;
    bool bMeleeSneakAttack : 1;
};

class VATSCameraContext {
public:
    void UpdateCurrentCameraAction(
        const VATSCommand& arCommand,
        ATTACK_STATE_ENUM aeAttackerState,
        const NiPointer<Projectile>& aspFirstProjectile,
        const NiPointer<Projectile>& aspLastProjectile);

    BGSCameraPath* pForceCameraPath;
    BGSCameraPath* pCameraPath;
    BSSimpleList<BGSCameraShot*>* pCameraList;
    BGSCameraShot* pCamera;
    ImageSpaceModifierInstanceForm* pImagespaceMod;
    ImageSpaceModifierInstanceRB* pTransitionImagespaceMod;
    BGSCameraShot::CAM_ACTION eCameraAction;
    VATSCommand* spCameraCommand;
    VATSCommand* spPreviousCommand;
    float fCameraTimer;
    float fCameraMinTimer;
    float fDynamicCamCutTime;
    float fDynamicCamShotTimer;
    float fDynamicCamActionTime;
    float fDynamicCamIntroTime;
    float fDynamicCamOutroTime;
    float fNextHitFrameSec;
    bool bAdvanceCameraShot;
    bool bHasFollowCamera;
    bool bHasHitCamera;
    bool bDynamicCameraTimes;
    bool bCalculateHitFrame;
    bool bForce1stPerson;
    bool bCameraPathFinished;
    NiPoint3 DollyStartingPos;
    float fDollyStartTime;
    float fDollyPercentage;
    float fDollyTime;
    bool bDollyToNewPos;
    bool bPlayCameraZoomSounds;
};

void VATSCameraContext::UpdateCurrentCameraAction(
    const VATSCommand& arCommand,
    ATTACK_STATE_ENUM aeAttackerState,
    const NiPointer<Projectile>& aspFirstProjectile,
    const NiPointer<Projectile>& aspLastProjectile) {
    SmartPtr_14000ac90 spref;
    ResolveHandle_14000ac90(&arCommand.hTarget, spref);

    if (ActionPoints_IsMeleeAttackAction(arCommand.eAction)) {
        if (eCameraAction == BGSCameraShot::kAction_Shoot) {
            if (aeAttackerState >= ATTACK_STATE_SWING || (spref.m_pObject && spref.m_pObject->IsDead(false))) {
                eCameraAction = BGSCameraShot::kAction_Hit;
            }
            if (eCameraAction == BGSCameraShot::kAction_Hit && fCameraMinTimer == 0.0f) {
                bAdvanceCameraShot = true;
            }
        }
    } else if (DAT_1437b3168 && ActionPoints_IsAttackAction(arCommand.eAction) && arCommand.bShotFired && arCommand.ucFireShots == 0) {
        eCameraAction = BGSCameraShot::kAction_Hit;
    } else if (bDynamicCameraTimes) {
        if (aspFirstProjectile.m_pObject && bHasFollowCamera) {
            eCameraAction = BGSCameraShot::kAction_Fly;
        } else if (!arCommand.bShotFired) {
            eCameraAction = BGSCameraShot::kAction_Shoot;
        } else if (bHasHitCamera) {
            eCameraAction = BGSCameraShot::kAction_Hit;
        }
    } else {
        if (aspFirstProjectile.m_pObject && eCameraAction == BGSCameraShot::kAction_Shoot) {
            eCameraAction = BGSCameraShot::kAction_Fly;
        }
        if (!aspFirstProjectile.m_pObject && !aspLastProjectile.m_pObject) {
            if (eCameraAction == BGSCameraShot::kAction_Fly) {
                eCameraAction = BGSCameraShot::kAction_Hit;
            }
        } else if (!aspFirstProjectile.m_pObject) {
            eCameraAction = BGSCameraShot::kAction_Hit;
        } else if (aspLastProjectile.m_pObject && (!pCamera || pCamera->eAction == BGSCameraShot::kAction_Hit)) {
            eCameraAction = BGSCameraShot::kAction_Hit;
        } else if (spref.m_pObject) {
            int32_t hitDist1 = DAT_143726990;
            float dist1 = (spref.m_pObject->position - aspFirstProjectile.m_pObject->position).Length();
            if (dist1 < static_cast<float>(hitDist1) + spref.m_pObject->GetBoundHalfExtents().y) {
                eCameraAction = BGSCameraShot::kAction_Hit;
            } else if (aspLastProjectile.m_pObject) {
                int32_t hitDist2 = DAT_143726990;
                float dist2 = (spref.m_pObject->position - aspLastProjectile.m_pObject->position).Length();
                if (dist2 < static_cast<float>(hitDist2) + spref.m_pObject->GetBoundHalfExtents().y) {
                    eCameraAction = BGSCameraShot::kAction_Hit;
                }
            }
        }
    }

    spref.Release();
}
}   // namespace f4m_140fee850
