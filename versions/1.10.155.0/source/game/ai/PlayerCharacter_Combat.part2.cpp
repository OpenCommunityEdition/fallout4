#include "f4_common.h"
#include "BSFixedString.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <intrin.h>
#include "Setting.h"

// @f4 0x140efb9c0
// PlayerCharacter::DrawWeaponMagicHands   playercharacter_combat.cpp:1941
namespace f4m_140efb9d0 {
class BGSAction;

struct BSFixedString_FUN_141b41ca0 : public BSFixedString
{
    __declspec(noalias) BSFixedString_FUN_141b41ca0();
    ~BSFixedString_FUN_141b41ca0() { BSFixedString_dtor(); }
    void BSFixedString_dtor();
    bool operator==(const BSFixedString& arRHS) const { return pData == arRHS.pData; }
};

class TESObjectREFR;
class ActionInput
{
public:
    enum ACTIONPRIORITY
    {
        ACTIONPRIORITY_QUEUE = 1
    };

    struct Data
    {
        Data() : fValue(0.0f) {}
        float fValue;
    };

    virtual ~ActionInput();

protected:
    ActionInput(ACTIONPRIORITY aePriority, TESObjectREFR* apRef, BGSAction* apAction, TESObjectREFR* apTarget, Data aData);

public:
    char pad08[0x20];
};

class ActionOutput
{
public:
    ActionOutput() : uiResult(0), pSequence(0), pAnimSequence(0), iSequenceIndex(0), uiUnk30(0) {}

    BSFixedString_FUN_141b41ca0 strAnimEvent;   // 0x00
    BSFixedString_FUN_141b41ca0 strTargetEvent; // 0x08
    unsigned int uiResult;                      // 0x10
    void* pSequence;                            // 0x18
    void* pAnimSequence;                        // 0x20
    int iSequenceIndex;                         // 0x28
    int iPad2C;
    unsigned int uiUnk30;                       // 0x30
};

class BGSActionData : public ActionInput, public ActionOutput
{
public:
    BGSActionData(ACTIONPRIORITY aePriority, TESObjectREFR* apRef, BGSAction* apAction, TESObjectREFR* apTarget = 0, Data aData = Data())
        : ActionInput(aePriority, apRef, apAction, apTarget, aData)
    {
    }
    virtual ~BGSActionData() {}
};

class TESActionData : public BGSActionData
{
public:
    TESActionData(ACTIONPRIORITY aePriority, TESObjectREFR* apRef, BGSAction* apAction, TESObjectREFR* apTarget = 0, Data aData = Data())
        : BGSActionData(aePriority, apRef, apAction, apTarget, aData)
    {
    }
    virtual ~TESActionData() {}
    virtual bool DoIt();
};

class BGSDefaultObjectManager
{
public:
    char pad0[0x1e0];
    BGSAction* pDrawAction;      // 0x1e0
    BGSAction* pSheatheAction;   // 0x1e8
};

template <class T>
struct BSTSingletonImplicit
{
    __declspec(noalias) static T& QInstance();
};

extern BSFixedString FixedStrings_strWeaponDrawnSyncState;
extern BSFixedString FixedStrings_strUnequip;
extern float DAT_143795ca8;

class IAnimationGraphManagerHolder
{
public:
    bool IAnimationGraphManagerHolder_SetGraphVariable(const BSFixedString& arVariable, int aiValue);
    void* pVtbl;
};

class ActorState
{
public:
    virtual void Slot00();
    virtual void Slot01(); virtual void Slot02(); virtual void Slot03(); virtual void Slot04();
    virtual void Slot05(); virtual void Slot06(); virtual void Slot07(); virtual void Slot08();
    virtual void Slot09(); virtual void Slot10(); virtual void Slot11(); virtual void Slot12();
    virtual void Slot13(); virtual void Slot14(); virtual void Slot15(); virtual void Slot16();
    virtual void Slot17(); virtual void Slot18(); virtual void Slot19(); virtual void Slot20();
    virtual void Slot21(); virtual void Slot22(); virtual void Slot23(); virtual void Slot24();
    virtual void Slot25(); virtual void Slot26(); virtual void Slot27(); virtual void Slot28();
    virtual void Slot29(); virtual void Slot30(); virtual void Slot31(); virtual void Slot32();
    virtual void Slot33();
    virtual bool SetWeaponState(unsigned int aeState);   // 0x110

    unsigned int GetWeaponState() const { return (uiFlags2 >> 1) & 7; }

    unsigned int uiFlags1;   // 0x08
    unsigned int uiFlags2;   // 0x0c
};

class TESObjectREFR
{
public:
    virtual ~TESObjectREFR();

    char pad08[0x40];
    IAnimationGraphManagerHolder kGraphHolder;   // 0x48
    char pad50[0xd8];
};

class Actor : public TESObjectREFR
{
public:
    void ForceUpdateCachedMovementType();

    ActorState kState;                           // 0x128
    char pad138[0xb88];
    float fWeaponTimer;                          // 0xcc0
};

class PlayerCharacter : public Actor
{
public:
    virtual void DrawWeaponMagicHands(bool abDraw);
    void YieldRequest(bool abYield);
};

// src: PC_PDB_2019 0x140efb9d0
void PlayerCharacter::DrawWeaponMagicHands(bool abDraw)
{
    unsigned int estate = kState.GetWeaponState();
    bool bresult = false;
    if (abDraw)
    {
        if (estate == 2 || estate == 3)
            return;
        TESActionData actionData(ActionInput::ACTIONPRIORITY_QUEUE, this, BSTSingletonImplicit<BGSDefaultObjectManager>::QInstance().pDrawAction);
        kGraphHolder.IAnimationGraphManagerHolder_SetGraphVariable(FixedStrings_strWeaponDrawnSyncState, 1);
        bresult = actionData.DoIt();
        kGraphHolder.IAnimationGraphManagerHolder_SetGraphVariable(FixedStrings_strWeaponDrawnSyncState, 0);
        if (bresult)
        {
            kState.SetWeaponState(kState.GetWeaponState() == 3 ? 3 : 2);
            if (kState.GetWeaponState() == 2)
                fWeaponTimer = DAT_143795ca8;
            YieldRequest(false);
        }
    }
    else
    {
        if (estate == 5 || estate == 0)
            return;
        TESActionData actionData(ActionInput::ACTIONPRIORITY_QUEUE, this, BSTSingletonImplicit<BGSDefaultObjectManager>::QInstance().pSheatheAction);
        bresult = actionData.DoIt();
        if (bresult && actionData.strAnimEvent == FixedStrings_strUnequip)
        {
            kState.SetWeaponState(kState.GetWeaponState() == 0 ? 0 : 5);
            if (kState.GetWeaponState() == 5)
                fWeaponTimer = DAT_143795ca8;
            YieldRequest(true);
        }
    }
    if (bresult)
        ForceUpdateCachedMovementType();
}
}   // namespace f4m_140efb9d0

// @f4 0x140efbec0
// PlayerCharacter::FindActorsToDisplayOnTheHUD   playercharacter_combat.cpp:374
namespace f4m_140efbed0 {
class NiPoint3
{
public:
    float x;
    float y;
    float z;

    NiPoint3() {}
    NiPoint3(const NiPoint3& arOther) : x(arOther.x), y(arOther.y), z(arOther.z) {}
};

class Actor
{
public:
    const NiPoint3& GetLocationOnActor() const;
};

namespace HUDMarkerUtils
{
    float GetHostileEnemyMaxDistance();
}

struct ActorHandleArray
{
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void Clear()
    {
        if (allocator.data != 0)
            base.size = 0;
    }
};

struct ProcessLists
{
    uint64_t f00, f08, f10, f18, f20, f28, f30, f38;
    uint64_t f40, f48, f50, f58, f60, f68, f70, f78;
    uint64_t f80, f88, f90, f98;
    void* highActorHandles;
};

struct ContextBlock64
{
    uint64_t q0, q1, q2, q3, q4, q5, q6, q7;
};

struct ContextBlock256
{
    ContextBlock64 b0, b1, b2, b3;
};

struct FindHUDActorsFunctor;

extern __declspec(thread) uint32_t etMemContextS;
extern Actor* pPlayer_f;
extern ProcessLists* DAT_1458cee98;
extern "C" void BSTArray_ForEach(void* apArray, FindHUDActorsFunctor&& arLambda);

struct MemoryContextGuard
{
    uint32_t uiPreviousContext;

    explicit MemoryContextGuard(uint32_t auiContext)
        : uiPreviousContext(etMemContextS)
    {
        etMemContextS = auiContext;
    }

    ~MemoryContextGuard()
    {
        etMemContextS = uiPreviousContext;
    }
};

struct FindHUDActorsFunctor
{
    FindHUDActorsFunctor(const NiPoint3* apPlayerPos, const float* apfCompassDistSquare, class PlayerCharacter* apPlayer)
        : pPlayerPos(apPlayerPos), pfCompassDistSquare(apfCompassDistSquare), pPlayer(apPlayer)
    {
    }

    const NiPoint3* pPlayerPos;
    const float* pfCompassDistSquare;
    class PlayerCharacter* pPlayer;
};

class PlayerCharacter
{
public:
    void FindActorsToDisplayOnTheHUD();

private:
    ContextBlock256 actorBlock0;
    ContextBlock256 actorBlock1;
    ContextBlock256 actorBlock2;
    ContextBlock256 actorBlock3;
    ContextBlock256 actorBlock4;
    ContextBlock256 actorBlock5;
    uint64_t actorTail0, actorTail1, actorTail2, actorTail3, actorTail4;
    BSSpinLock ActorToDisplayOnHUDLock;
    ContextBlock256 midBlock0;
    ContextBlock256 midBlock1;
    ContextBlock256 midBlock2;
    ContextBlock256 midBlock3;
    ContextBlock256 midBlock4;
    ContextBlock256 midBlock5;
    ContextBlock64 midTail0;
    uint64_t midTail1, midTail2;
    ActorHandleArray ActorsToDisplayOnTheHUDArray;
};

// src: PC_PDB_2019 0x140efbed0
void PlayerCharacter::FindActorsToDisplayOnTheHUD()
{
    MemoryContextGuard contextGuard(0x66);
    BSAutoLock<BSSpinLock> hudLock(ActorToDisplayOnHUDLock);

    ActorsToDisplayOnTheHUDArray.Clear();

    NiPoint3 PlayerPos(pPlayer_f->GetLocationOnActor());
    float fcompassDistSquare = HUDMarkerUtils::GetHostileEnemyMaxDistance();
    fcompassDistSquare *= fcompassDistSquare;

    ProcessLists* pLists = DAT_1458cee98;
    BSTArray_ForEach(pLists->highActorHandles, FindHUDActorsFunctor(&PlayerPos, &fcompassDistSquare, this));
}
}   // namespace f4m_140efbed0

// @f4 0x140efd1a0
// PlayerCharacter::UpdateHomingTargetActor   playercharacter_combat.cpp:757
namespace f4m_140efd1b0 {
class BSHandleRefObject {
public:
  virtual ~BSHandleRefObject();
  virtual void DeleteThis();
  long refCount;
  void Release() {
    if (!(_InterlockedDecrement(&refCount) & 0x3ff))
      DeleteThis();
  }
};
class TESForm {
public:
  virtual ~TESForm();
  void *sourceFiles;
  unsigned flags;
  unsigned formID;
  char formState[8];
};
class Actor;
class TESObjectREFR;
template <unsigned IndexBits, unsigned AgeBits> class BSUntypedPointerHandle {
public:
  unsigned value;
};
template <class T, class Handle> class BSPointerHandle : public Handle {
public:
  explicit BSPointerHandle(unsigned bits = 0) { value = bits; }
  BSPointerHandle(const BSPointerHandle &h) { value = h.value; }
  BSPointerHandle &operator=(const BSPointerHandle &h) {
    value = h.value;
    return *this;
  }
};
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> ActorHandle;
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> RefHandle;

struct RefMethods;
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  bool IsDead(bool flag);
  RefHandle GetHandle();
};
class TESAmmo;
class WeaponInstance;
class BGSEquipIndex;
class Actor : public TESObjectREFR {
public:
  TESAmmo *GetCurrentAmmo(BGSEquipIndex) const;
  WeaponInstance Actor_GetCurrentWeapon(BGSEquipIndex) const;
};

template <class T> class NiPointer {
public:
  T *ptr;
  NiPointer() : ptr(0) {}
  ~NiPointer() {
    if (ptr)
      ptr->Release();
  }
  void Set(T *value) {
    T *old = ptr;
    if (old != value) {
      if (value)
        _InterlockedIncrement(&value->refCount);
      ptr = value;
      if (old)
        old->Release();
    }
  }
};
struct HandleEntry {
  unsigned state;
  BSHandleRefObject *object;
};
extern HandleEntry BSPointerHandleManager_HandleEntries[];
class HandleManager;
template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static bool GetSmartPointer(
      const BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &handle,
      NiPointer<T> &out) {
    if (handle.value) {
      unsigned index = handle.value & 0x1fffff;
      unsigned age = handle.value & 0x3e00000;
      HandleEntry &entry = BSPointerHandleManager_HandleEntries[index];
      out.Set(static_cast<T *>(entry.object));
      if (!(entry.state & 0x4000000) || (entry.state & 0x3e00000) != age ||
          (static_cast<unsigned>(out.ptr->refCount) >> 11) != index) {
        out.Set(0);
      }
    } else
      out.Set(0);
    return out.ptr != 0;
  }
  static bool
  GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &handle,
                  NiPointer<T> &out) {
    if (handle.value) {
      unsigned index = handle.value & 0x1fffff;
      unsigned age = handle.value & 0x3e00000;
      HandleEntry &entry = BSPointerHandleManager_HandleEntries[index];
      out.Set(static_cast<T *>(entry.object));
      if (!(entry.state & 0x4000000) || (entry.state & 0x3e00000) != age ||
          (static_cast<unsigned>(out.ptr->refCount) >> 11) != index) {
        handle.value = 0;
        out.Set(0);
      }
    } else
      out.Set(0);
    return out.ptr != 0;
  }
};
typedef BSPointerHandleManagerInterface<Actor, HandleManager> ActorManager;

extern RefHandle BSUntypedPointerHandle_hNull;
struct RefMethods {
  void *other[192];
  bool (*isDead)(TESObjectREFR *, bool);
};
inline bool TESObjectREFR::IsDead(bool flag) {
  return (*reinterpret_cast<RefMethods **>(this))->isDead(this, flag);
}

struct InstanceData {
  virtual ~InstanceData();
  long count;
};
class BGSProjectile;
class TESObjectWEAP {
public:
  BGSProjectile *TESObjectWEAP_GetProjectile(const TESAmmo *, const InstanceData *) const;
};
class BGSEquipIndex {
public:
  unsigned index;
};
extern BGSEquipIndex BGSEquipIndex_DEFAULT;
class WeaponInstance {
public:
  TESObjectWEAP *object;
  InstanceData *data;
  ~WeaponInstance() {
    InstanceData *old = data;
    if (old && !_InterlockedDecrement(&old->count))
      delete old;
  }
};

class TESAmmo;

class BGSProjectile {
public:
  char form[0xc0];
  unsigned flags;
  bool isHoming() const { return ((flags >> 13) & 1) != 0; }
};
extern BGSProjectile *TESObjectWEAP_GetProjectile(const TESObjectWEAP *, const TESAmmo *,
                                    const InstanceData *);
struct VATS {
  char state[0x40];
  unsigned mode;
};
extern VATS *DAT_1458e2a30;
extern float DAT_145b5b6d0, DAT_143726858;
extern void UIUtils_PlayMenuSound(const char *);
class PlayerCharacter : public Actor {
public:
  char control[0x134 - sizeof(Actor)];
  unsigned gunStateFlags;
  char targeting[0xc58 - 0x138];
  ActorHandle hAutoAimActor;
  char targets[12];
  RefHandle hHomingTarget;
  float fHomingTargetTimer;
  bool aiming() const {
    return ((gunStateFlags >> 14) & 15) == 6 ||
           ((gunStateFlags >> 14) & 15) == 8;
  }
  void UpdateHomingTargetActor();
};
// src: PC_PDB_2019 0x140efd1b0
void PlayerCharacter::UpdateHomingTargetActor() {
  WeaponInstance weapon = Actor_GetCurrentWeapon(BGSEquipIndex_DEFAULT);
  bool homing;
  if (weapon.object) {
    InstanceData *data = weapon.data;
    TESAmmo *ammo = GetCurrentAmmo(BGSEquipIndex_DEFAULT);
    BGSProjectile *projectile = TESObjectWEAP_GetProjectile(weapon.object, ammo, data);
    homing = projectile && projectile->isHoming();
  } else
    homing = false;
  NiPointer<Actor> spautoAimActor;
  ActorManager::GetSmartPointer(static_cast<const ActorHandle &>(hAutoAimActor),
                                spautoAimActor);
  if (homing && !DAT_1458e2a30->mode) {

    if (spautoAimActor.ptr &&
        hHomingTarget.value != spautoAimActor.ptr->GetHandle().value &&
        aiming()) {
      fHomingTargetTimer = 0;
      hHomingTarget.value = spautoAimActor.ptr->GetHandle().value;
      UIUtils_PlayMenuSound("UIVATSTargetLock");
    } else if (hHomingTarget.value != BSUntypedPointerHandle_hNull.value) {
      if (aiming() && hHomingTarget.value == hAutoAimActor.value)
        fHomingTargetTimer = 0;
      else
        fHomingTargetTimer += DAT_145b5b6d0;
      NiPointer<TESObjectREFR> sphomingTarget;
      BSPointerHandleManagerInterface<
          TESObjectREFR, HandleManager>::GetSmartPointer(hHomingTarget,
                                                         sphomingTarget);
      if (!(DAT_143726858 >= fHomingTargetTimer) || !sphomingTarget.ptr ||
          sphomingTarget.ptr->IsDead(false)) {
        hHomingTarget = BSUntypedPointerHandle_hNull;
        fHomingTargetTimer = 0;
        UIUtils_PlayMenuSound("UIVATSTargetLost");
      }
    }
  } else
    hHomingTarget = BSUntypedPointerHandle_hNull;
}
}   // namespace f4m_140efd1b0
