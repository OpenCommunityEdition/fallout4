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

// @f4 0x142aabeb0
// `dynamic initializer for 'bIronSightsZoomEnable''   playercharacter_combat.cpp:79
namespace f4m_142aabec0 {
// src: PC_PDB_2019 0x142aabec0: bIronSightsZoomEnable. One definition, two functions: its dynamic initializer 0x142aabec0 and its atexit
// destructor 0x142be3b00.
SettingT<INISettingCollection> bIronSightsZoomEnable("bIronSightsZoomEnable:Combat", true);
}   // namespace f4m_142aabec0

// @f4 0x142aabf10
// `dynamic initializer for 'bShowGunTarget''   playercharacter_combat.cpp:81
namespace f4m_142aabf20 {
// src: PC_PDB_2019 0x142aabf20: bShowGunTarget. One definition, two functions: its dynamic initializer 0x142aabf20 and its atexit
// destructor 0x142be3b40.
SettingT<INISettingCollection> bShowGunTarget("bShowGunTarget:General", false);
}   // namespace f4m_142aabf20

// @f4 0x142aac150
// `dynamic initializer for 'fMagnetismFalloffBorderHeight''   playercharacter_combat.cpp:1454
namespace f4m_142aac160 {
// src: PC_PDB_2019 0x142aac160: fMagnetismFalloffBorderHeight. One definition, two functions: its dynamic initializer 0x142aac160 and its atexit
// destructor 0x142be3c80.
SettingT<INISettingCollection> fMagnetismFalloffBorderHeight("fMagnetismFalloffBorderHeight:Combat", 50.0f);
}   // namespace f4m_142aac160

// @f4 0x142aac1c0
// `dynamic initializer for 'fMagnetismFalloffBorderMaxMult''   playercharacter_combat.cpp:1460
namespace f4m_142aac1d0 {
// src: PC_PDB_2019 0x142aac1d0: fMagnetismFalloffBorderMaxMult. One definition, two functions: its dynamic initializer 0x142aac1d0 and its atexit
// destructor 0x142be3cc0.
SettingT<INISettingCollection> fMagnetismFalloffBorderMaxMult("fMagnetismFalloffBorderMaxMult:Combat", 15.0f);
}   // namespace f4m_142aac1d0

// @f4 0x142aac230
// `dynamic initializer for 'fMagnetismFalloffBorderMaxRange''   playercharacter_combat.cpp:1459
namespace f4m_142aac240 {
// src: PC_PDB_2019 0x142aac240: fMagnetismFalloffBorderMaxRange. One definition, two functions: its dynamic initializer 0x142aac240 and its atexit
// destructor 0x142be3d00.
SettingT<INISettingCollection> fMagnetismFalloffBorderMaxRange("fMagnetismFalloffBorderMaxRange:Combat", 6000.0f);
}   // namespace f4m_142aac240

// @f4 0x142aac2a0
// `dynamic initializer for 'fMagnetismFalloffBorderMinMult''   playercharacter_combat.cpp:1458
namespace f4m_142aac2b0 {
// src: PC_PDB_2019 0x142aac2b0: fMagnetismFalloffBorderMinMult. One definition, two functions: its dynamic initializer 0x142aac2b0 and its atexit
// destructor 0x142be3d40.
SettingT<INISettingCollection> fMagnetismFalloffBorderMinMult("fMagnetismFalloffBorderMinMult:Combat", 0.05f);
}   // namespace f4m_142aac2b0

// @f4 0x142aac540
// `dynamic initializer for 'fMagnetismInputRotationTargetMoveYaw''   playercharacter_combat.cpp:1482
namespace f4m_142aac550 {
// src: PC_PDB_2019 0x142aac550: fMagnetismInputRotationTargetMoveYaw. One definition, two functions: its dynamic initializer 0x142aac550 and its atexit
// destructor 0x142be3ec0.
SettingT<INISettingCollection> fMagnetismInputRotationTargetMoveYaw("fMagnetismInputRotationTargetMoveYaw:Combat", 0.4f);
}   // namespace f4m_142aac550

// @f4 0x142be3af0
// `dynamic atexit destructor for 'bIronSightsZoomEnable''
namespace f4m_142be3b00 {
// src: PC_PDB_2019 0x142aabec0: bIronSightsZoomEnable. One definition, two functions: its dynamic initializer 0x142aabec0 and its atexit
// destructor 0x142be3b00.
SettingT<INISettingCollection> bIronSightsZoomEnable("bIronSightsZoomEnable:Combat", true);
}   // namespace f4m_142be3b00

// @f4 0x142be3b30
// `dynamic atexit destructor for 'bShowGunTarget''
namespace f4m_142be3b40 {
// src: PC_PDB_2019 0x142aabf20: bShowGunTarget. One definition, two functions: its dynamic initializer 0x142aabf20 and its atexit
// destructor 0x142be3b40.
SettingT<INISettingCollection> bShowGunTarget("bShowGunTarget:General", false);
}   // namespace f4m_142be3b40

// @f4 0x142be3b70
// `dynamic atexit destructor for 'fDialogueMagnetismFalloffBorder''
namespace f4m_142be3b80 {
// src: PC_PDB_2019 0x142aabfa0: fDialogueMagnetismFalloffBorder. One definition, two functions: its dynamic initializer 0x142aabfa0 and its atexit
// destructor 0x142be3b80.
SettingT<INISettingCollection> fDialogueMagnetismFalloffBorder("fDialogueMagnetismFalloffBorder:Dialogue", 135.0f);
}   // namespace f4m_142be3b80

// @f4 0x142be3bb0
// `dynamic atexit destructor for 'fDialogueMagnetismInputMovementLimit''
namespace f4m_142be3bc0 {
// src: PC_PDB_2019 0x142aac010: fDialogueMagnetismInputMovementLimit. One definition, two functions: its dynamic initializer 0x142aac010 and its atexit
// destructor 0x142be3bc0.
SettingT<INISettingCollection> fDialogueMagnetismInputMovementLimit("fDialogueMagnetismInputMovementLimit:Dialogue", 0.5f);
}   // namespace f4m_142be3bc0

// @f4 0x142be3bf0
// `dynamic atexit destructor for 'fDialogueMagnetismInputRotationLimit''
namespace f4m_142be3c00 {
// src: PC_PDB_2019 0x142aac080: fDialogueMagnetismInputRotationLimit. One definition, two functions: its dynamic initializer 0x142aac080 and its atexit
// destructor 0x142be3c00.
SettingT<INISettingCollection> fDialogueMagnetismInputRotationLimit("fDialogueMagnetismInputRotationLimit:Dialogue", 0.5f);
}   // namespace f4m_142be3c00

// @f4 0x142be3c30
// `dynamic atexit destructor for 'fIronSightsZoomDefault''
namespace f4m_142be3c40 {
// src: PC_PDB_2019 0x142aac0f0: fIronSightsZoomDefault. One definition, two functions: its dynamic initializer 0x142aac0f0 and its atexit
// destructor 0x142be3c40.
SettingT<INISettingCollection> fIronSightsZoomDefault("fIronSightsZoomDefault:Combat", 50.0f);
}   // namespace f4m_142be3c40

// @f4 0x142be3c70
// `dynamic atexit destructor for 'fMagnetismFalloffBorderHeight''
namespace f4m_142be3c80 {
// src: PC_PDB_2019 0x142aac160: fMagnetismFalloffBorderHeight. One definition, two functions: its dynamic initializer 0x142aac160 and its atexit
// destructor 0x142be3c80.
SettingT<INISettingCollection> fMagnetismFalloffBorderHeight("fMagnetismFalloffBorderHeight:Combat", 50.0f);
}   // namespace f4m_142be3c80

// @f4 0x142be3cb0
// `dynamic atexit destructor for 'fMagnetismFalloffBorderMaxMult''
namespace f4m_142be3cc0 {
// src: PC_PDB_2019 0x142aac1d0: fMagnetismFalloffBorderMaxMult. One definition, two functions: its dynamic initializer 0x142aac1d0 and its atexit
// destructor 0x142be3cc0.
SettingT<INISettingCollection> fMagnetismFalloffBorderMaxMult("fMagnetismFalloffBorderMaxMult:Combat", 15.0f);
}   // namespace f4m_142be3cc0

// @f4 0x142be3cf0
// `dynamic atexit destructor for 'fMagnetismFalloffBorderMaxRange''
namespace f4m_142be3d00 {
// src: PC_PDB_2019 0x142aac240: fMagnetismFalloffBorderMaxRange. One definition, two functions: its dynamic initializer 0x142aac240 and its atexit
// destructor 0x142be3d00.
SettingT<INISettingCollection> fMagnetismFalloffBorderMaxRange("fMagnetismFalloffBorderMaxRange:Combat", 6000.0f);
}   // namespace f4m_142be3d00

// @f4 0x142be3d30
// `dynamic atexit destructor for 'fMagnetismFalloffBorderMinMult''
namespace f4m_142be3d40 {
// src: PC_PDB_2019 0x142aac2b0: fMagnetismFalloffBorderMinMult. One definition, two functions: its dynamic initializer 0x142aac2b0 and its atexit
// destructor 0x142be3d40.
SettingT<INISettingCollection> fMagnetismFalloffBorderMinMult("fMagnetismFalloffBorderMinMult:Combat", 0.05f);
}   // namespace f4m_142be3d40

// @f4 0x142be3d70
// `dynamic atexit destructor for 'fMagnetismFalloffBorderMinRange''
namespace f4m_142be3d80 {
// src: PC_PDB_2019 0x142aac320: fMagnetismFalloffBorderMinRange. One definition, two functions: its dynamic initializer 0x142aac320 and its atexit
// destructor 0x142be3d80.
SettingT<INISettingCollection> fMagnetismFalloffBorderMinRange("fMagnetismFalloffBorderMinRange:Combat", 0.01f);
}   // namespace f4m_142be3d80

// @f4 0x142be3db0
// `dynamic atexit destructor for 'fMagnetismFalloffBorderWidth''
namespace f4m_142be3dc0 {
// src: PC_PDB_2019 0x142aac390: fMagnetismFalloffBorderWidth. One definition, two functions: its dynamic initializer 0x142aac390 and its atexit
// destructor 0x142be3dc0.
SettingT<INISettingCollection> fMagnetismFalloffBorderWidth("fMagnetismFalloffBorderWidth:Combat", 100.0f);
}   // namespace f4m_142be3dc0

// @f4 0x142be3df0
// `dynamic atexit destructor for 'fMagnetismFalloffExponent''
namespace f4m_142be3e00 {
// src: PC_PDB_2019 0x142aac400: fMagnetismFalloffExponent. One definition, two functions: its dynamic initializer 0x142aac400 and its atexit
// destructor 0x142be3e00.
SettingT<INISettingCollection> fMagnetismFalloffExponent("fMagnetismFalloffExponent:Combat", 0.7f);
}   // namespace f4m_142be3e00

// @f4 0x142be3e30
// `dynamic atexit destructor for 'fMagnetismInputMovementLimit''
namespace f4m_142be3e40 {
// src: PC_PDB_2019 0x142aac470: fMagnetismInputMovementLimit. One definition, two functions: its dynamic initializer 0x142aac470 and its atexit
// destructor 0x142be3e40.
SettingT<INISettingCollection> fMagnetismInputMovementLimit("fMagnetismInputMovementLimit:Combat", 0.45f);
}   // namespace f4m_142be3e40

// @f4 0x142be3e70
// `dynamic atexit destructor for 'fMagnetismInputRotationPitchLimit''
namespace f4m_142be3e80 {
// src: PC_PDB_2019 0x142aac4e0: fMagnetismInputRotationPitchLimit. One definition, two functions: its dynamic initializer 0x142aac4e0 and its atexit
// destructor 0x142be3e80.
SettingT<INISettingCollection> fMagnetismInputRotationPitchLimit("fMagnetismInputRotationPitchLimit:Combat", 0.3f);
}   // namespace f4m_142be3e80

// @f4 0x142be3eb0
// `dynamic atexit destructor for 'fMagnetismInputRotationTargetMoveYaw''
namespace f4m_142be3ec0 {
// src: PC_PDB_2019 0x142aac550: fMagnetismInputRotationTargetMoveYaw. One definition, two functions: its dynamic initializer 0x142aac550 and its atexit
// destructor 0x142be3ec0.
SettingT<INISettingCollection> fMagnetismInputRotationTargetMoveYaw("fMagnetismInputRotationTargetMoveYaw:Combat", 0.4f);
}   // namespace f4m_142be3ec0

// @f4 0x142be3ef0
// `dynamic atexit destructor for 'fMagnetismInputRotationTargetMoveYawLimit''
namespace f4m_142be3f00 {
// src: PC_PDB_2019 0x142aac5c0: fMagnetismInputRotationTargetMoveYawLimit. One definition, two functions: its dynamic initializer 0x142aac5c0 and its atexit
// destructor 0x142be3f00.
SettingT<INISettingCollection> fMagnetismInputRotationTargetMoveYawLimit("fMagnetismInputRotationTargetMoveYawLimit:Combat", 0.1f);
}   // namespace f4m_142be3f00

// @f4 0x142be3f30
// `dynamic atexit destructor for 'fMagnetismInputRotationYawLimit''
namespace f4m_142be3f40 {
// src: PC_PDB_2019 0x142aac630: fMagnetismInputRotationYawLimit. One definition, two functions: its dynamic initializer 0x142aac630 and its atexit
// destructor 0x142be3f40.
SettingT<INISettingCollection> fMagnetismInputRotationYawLimit("fMagnetismInputRotationYawLimit:Combat", 0.6f);
}   // namespace f4m_142be3f40

// @f4 0x142be3f70
// `dynamic atexit destructor for 'fMagnetismMaxActorDistance''
namespace f4m_142be3f80 {
// src: PC_PDB_2019 0x142aac6a0: fMagnetismMaxActorDistance. One definition, two functions: its dynamic initializer 0x142aac6a0 and its atexit
// destructor 0x142be3f80.
SettingT<INISettingCollection> fMagnetismMaxActorDistance("fMagnetismMaxActorDistance:Combat", 6000.0f);
}   // namespace f4m_142be3f80

// @f4 0x142be3fb0
// `dynamic atexit destructor for 'fMagnetismMeleeMovementLimit''
namespace f4m_142be3fc0 {
// src: PC_PDB_2019 0x142aac710: fMagnetismMeleeMovementLimit. One definition, two functions: its dynamic initializer 0x142aac710 and its atexit
// destructor 0x142be3fc0.
SettingT<INISettingCollection> fMagnetismMeleeMovementLimit("fMagnetismMeleeMovementLimit:Combat", 0.45f);
}   // namespace f4m_142be3fc0

// @f4 0x142be3ff0
// `dynamic atexit destructor for 'fMagnetismMeleeRotationPitchLimit''
namespace f4m_142be4000 {
// src: PC_PDB_2019 0x142aac780: fMagnetismMeleeRotationPitchLimit. One definition, two functions: its dynamic initializer 0x142aac780 and its atexit
// destructor 0x142be4000.
SettingT<INISettingCollection> fMagnetismMeleeRotationPitchLimit("fMagnetismMeleeRotationPitchLimit:Combat", 0.3f);
}   // namespace f4m_142be4000

// @f4 0x142be4030
// `dynamic atexit destructor for 'fMagnetismMeleeRotationYawLimit''
namespace f4m_142be4040 {
// src: PC_PDB_2019 0x142aac7f0: fMagnetismMeleeRotationYawLimit. One definition, two functions: its dynamic initializer 0x142aac7f0 and its atexit
// destructor 0x142be4040.
SettingT<INISettingCollection> fMagnetismMeleeRotationYawLimit("fMagnetismMeleeRotationYawLimit:Combat", 0.6f);
}   // namespace f4m_142be4040

// @f4 0x142be4070
// `dynamic atexit destructor for 'fMagnetismMinActorWidth''
namespace f4m_142be4080 {
// src: PC_PDB_2019 0x142aac860: fMagnetismMinActorWidth. One definition, two functions: its dynamic initializer 0x142aac860 and its atexit
// destructor 0x142be4080.
SettingT<INISettingCollection> fMagnetismMinActorWidth("fMagnetismMinActorWidth:Combat", 60.0f);
}   // namespace f4m_142be4080

// @f4 0x142be40b0
// `dynamic atexit destructor for 'fMagnetismObjHeadingMult''
namespace f4m_142be40c0 {
// src: PC_PDB_2019 0x142aac8d0: fMagnetismObjHeadingMult. One definition, two functions: its dynamic initializer 0x142aac8d0 and its atexit
// destructor 0x142be40c0.
SettingT<INISettingCollection> fMagnetismObjHeadingMult("fMagnetismObjHeadingMult:Combat", 0.3f);
}   // namespace f4m_142be40c0

// @f4 0x142be40f0
// `dynamic atexit destructor for 'fMagnetismObjLookingMult''
namespace f4m_142be4100 {
// src: PC_PDB_2019 0x142aac940: fMagnetismObjLookingMult. One definition, two functions: its dynamic initializer 0x142aac940 and its atexit
// destructor 0x142be4100.
SettingT<INISettingCollection> fMagnetismObjLookingMult("fMagnetismObjLookingMult:Combat", 0.0f);
}   // namespace f4m_142be4100

// @f4 0x142be4130
// `dynamic atexit destructor for 'fMagnetismSightsFalloffBorderWidth''
namespace f4m_142be4140 {
// src: PC_PDB_2019 0x142aac9b0: fMagnetismSightsFalloffBorderWidth. One definition, two functions: its dynamic initializer 0x142aac9b0 and its atexit
// destructor 0x142be4140.
SettingT<INISettingCollection> fMagnetismSightsFalloffBorderWidth("fMagnetismSightsFalloffBorderWidth:Combat", 100.0f);
}   // namespace f4m_142be4140

// @f4 0x142be4170
// `dynamic atexit destructor for 'fMagnetismSightsInputRotationTargetMoveYaw''
namespace f4m_142be4180 {
// src: PC_PDB_2019 0x142aaca20: fMagnetismSightsInputRotationTargetMoveYaw. One definition, two functions: its dynamic initializer 0x142aaca20 and its atexit
// destructor 0x142be4180.
SettingT<INISettingCollection> fMagnetismSightsInputRotationTargetMoveYaw("fMagnetismSightsInputRotationTargetMoveYaw:Combat", 0.4f);
}   // namespace f4m_142be4180

// @f4 0x142be41b0
// `dynamic atexit destructor for 'fMagnetismSightsMovementLimit''
namespace f4m_142be41c0 {
// src: PC_PDB_2019 0x142aaca90: fMagnetismSightsMovementLimit. One definition, two functions: its dynamic initializer 0x142aaca90 and its atexit
// destructor 0x142be41c0.
SettingT<INISettingCollection> fMagnetismSightsMovementLimit("fMagnetismSightsMovementLimit:Combat", 0.45f);
}   // namespace f4m_142be41c0

// @f4 0x142be41f0
// `dynamic atexit destructor for 'fMagnetismSightsRotationPitchLimit''
namespace f4m_142be4200 {
// src: PC_PDB_2019 0x142aacb00: fMagnetismSightsRotationPitchLimit. One definition, two functions: its dynamic initializer 0x142aacb00 and its atexit
// destructor 0x142be4200.
SettingT<INISettingCollection> fMagnetismSightsRotationPitchLimit("fMagnetismSightsRotationPitchLimit:Combat", 0.45f);
}   // namespace f4m_142be4200

// @f4 0x142be4230
// `dynamic atexit destructor for 'fMagnetismSightsRotationYawLimit''
namespace f4m_142be4240 {
// src: PC_PDB_2019 0x142aacb70: fMagnetismSightsRotationYawLimit. One definition, two functions: its dynamic initializer 0x142aacb70 and its atexit
// destructor 0x142be4240.
SettingT<INISettingCollection> fMagnetismSightsRotationYawLimit("fMagnetismSightsRotationYawLimit:Combat", 0.6f);
}   // namespace f4m_142be4240

// @f4 0x142be4270
// `dynamic atexit destructor for 'fMagnetismStrafeMinDistance''
namespace f4m_142be4280 {
// src: PC_PDB_2019 0x142aacbe0: fMagnetismStrafeMinDistance. One definition, two functions: its dynamic initializer 0x142aacbe0 and its atexit
// destructor 0x142be4280.
SettingT<INISettingCollection> fMagnetismStrafeMinDistance("fMagnetismStrafeMinDistance:Combat", 200.0f);
}   // namespace f4m_142be4280

// @f4 0x142be42b0
// `dynamic atexit destructor for 'fMagnetismTargetScoreAngleWeight''
namespace f4m_142be42c0 {
// src: PC_PDB_2019 0x142aacc50: fMagnetismTargetScoreAngleWeight. One definition, two functions: its dynamic initializer 0x142aacc50 and its atexit
// destructor 0x142be42c0.
SettingT<INISettingCollection> fMagnetismTargetScoreAngleWeight("fMagnetismTargetScoreAngleWeight:Combat", 6000.0f);
}   // namespace f4m_142be42c0

// @f4 0x142be42f0
// `dynamic atexit destructor for 'fMagnetismTargetSpeedMax''
namespace f4m_142be4300 {
// src: PC_PDB_2019 0x142aaccc0: fMagnetismTargetSpeedMax. One definition, two functions: its dynamic initializer 0x142aaccc0 and its atexit
// destructor 0x142be4300.
SettingT<INISettingCollection> fMagnetismTargetSpeedMax("fMagnetismTargetSpeedMax:Combat", 300.0f);
}   // namespace f4m_142be4300

// @f4 0x142be4330
// `dynamic atexit destructor for 'fMagnetismZeroInputFalloffSec''
namespace f4m_142be4340 {
// src: PC_PDB_2019 0x142aacd30: fMagnetismZeroInputFalloffSec. One definition, two functions: its dynamic initializer 0x142aacd30 and its atexit
// destructor 0x142be4340.
SettingT<INISettingCollection> fMagnetismZeroInputFalloffSec("fMagnetismZeroInputFalloffSec:Combat", 0.33f);
}   // namespace f4m_142be4340

// @f4 0x142be4370
// `dynamic atexit destructor for 'fPlayerBulletAutoAimControllerOffset''
namespace f4m_142be4380 {
// src: PC_PDB_2019 0x142aacde0: fPlayerBulletAutoAimControllerOffset. One definition, two functions: its dynamic initializer 0x142aacde0 and its atexit
// destructor 0x142be4380.
SettingT<INISettingCollection> fPlayerBulletAutoAimControllerOffset("fPlayerBulletAutoAimControllerOffset:General", 200.0f);
}   // namespace f4m_142be4380

// @f4 0x142be43b0
// `dynamic atexit destructor for 'fTeammateAutoAimScreenMult''
namespace f4m_142be43c0 {
// src: PC_PDB_2019 0x142aace90: fTeammateAutoAimScreenMult. One definition, two functions: its dynamic initializer 0x142aace90 and its atexit
// destructor 0x142be43c0.
SettingT<INISettingCollection> fTeammateAutoAimScreenMult("fTeammateAutoAimScreenMult:Combat", 4.0f);
}   // namespace f4m_142be43c0
