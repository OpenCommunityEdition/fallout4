#include "f4_common.h"
#include "BSFixedString.h"
#include "BSTArray.h"
#include "TESForm.h"
#include <stdint.h>
#include "NiRefObject.h"
#include "MemoryManager.h"
#include <intrin.h>
#include <new>
#include <atomic>
#include <windows.h>
#include <emmintrin.h>

// @f4 0x141188340
// <lambda_3763db3ea44bebb6b5a5ba80abe5d030>::<lambda_3763db3ea44bebb6b5a5ba80abe5d030>   bsmodeldb.h:365
namespace f4m_141188350 {
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* lambda_3763db3e_ctor(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}
}   // namespace f4m_141188350

// @f4 0x141188360
// <lambda_3763db3ea44bebb6b5a5ba80abe5d030>::operator()   bsmodeldb.h:365
namespace f4m_141188370 {
extern "C" void BSTSmartPointerPrivate_IfHelperDummy();

struct HolderStub
{
    void **current;
    void **slot;

    // src: reasoned name - picks the handler by whether the current entry and the new one are set, and stores the new
    // entry into the slot when the two picks agree.
    bool lambda_3763db3e_op_call(void **item);
};

bool HolderStub::lambda_3763db3e_op_call(void **item)
{
    void *existing = (*this->current == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;
    void *incoming = (*item == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;

    if (incoming == existing)
        *this->slot = item;

    return *this->slot == 0;
}
}   // namespace f4m_141188370

// @f4 0x1411883a0
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::<lambda_3917b636d00e7b1a4c4f23c1c804481b>   bsqueuedresourcecollection.h:216
namespace f4m_1411883b0 {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* lambda_3917b636_ctor(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}
}   // namespace f4m_1411883b0

// @f4 0x1411883b0
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1411883c0 {
extern unsigned char* DAT_1458cd0a0;
void BSResource_Streamer_RescheduleEntry(void* apList, void* apObject, unsigned int auiValue);

bool lambda_3917b636_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_1411883c0

// @f4 0x141188400
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_141188410 {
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
}   // namespace f4m_141188410

// @f4 0x141188450
// CombatBehaviorContextBow::CombatBehaviorContextBow   combatbehaviorrangedbow.cpp:59
namespace f4m_141188460 {
struct Object
{
	unsigned __int64 u0;
	unsigned int u8;
};
void CombatStaticBlackboard_ctor(Object* apThis);

Object* CombatBehaviorContextBow_ctor(Object* apThis)
{
	CombatStaticBlackboard_ctor(apThis);
	apThis->u0 = 0;
	apThis->u8 = 0xffffffff;
	return apThis;
}
}   // namespace f4m_141188460

// @f4 0x141188480
// CombatBehaviorContextBow::CombatBehaviorContextBow   combatbehaviorrangedbow.cpp:65
namespace f4m_141188490 {
class NiAVObject;
class BGSEquipSlot;
class BGSEquipIndex {
public:
  unsigned index;
  BGSEquipIndex() : index(~0u) {}
};
class BSHandleRefObject : public NiRefObject {
public:
  void release() {
    if (!(_InterlockedDecrement(reinterpret_cast<long *>(&m_uiRefCount)) & 0x3ff))
      DeleteThis();
  }
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  BGSEquipIndex GetEquipIndex(const BGSEquipSlot *) const;
};
class Actor : public TESObjectREFR {
public:
  NiAVObject *GetFireNode(BGSEquipIndex) const;
};

class CombatState;
class CombatController {
public:
  char behaviorState[0x48];
  CombatState *pCombatState;
  char steering[0x18];
  unsigned hAttacker, hTarget;
  char actorState[0x108];
  Actor *spCachedAttacker, *spCachedTarget;
};
struct CombatBehaviorController {
  char state[0x68];
  CombatController *pCombatController;
};
struct CombatBehaviorThread {
  char executionState[0x158];
  CombatBehaviorController *pController;
};
extern __declspec(thread) CombatBehaviorThread *CombatBehaviorController_pCurrentThread;
template <class T> class NiPointer {
public:
  T *ptr;
  NiPointer() : ptr(0) {}
  ~NiPointer() {
    if (ptr)
      ptr->release();
  }
  void Set(T *value) {
    T *old = ptr;
    if (old != value) {
      if (value)
        value->IncRefCount();
      ptr = value;
      if (old)
        old->release();
    }
  }
};
template <unsigned IndexBits, unsigned AgeBits> class BSUntypedPointerHandle {
public:
  unsigned value;
};
template <class T, class Handle> class BSPointerHandle : public Handle {
public:
  explicit BSPointerHandle(unsigned bits = 0) throw() { this->value = bits; }
  BSPointerHandle(const BSPointerHandle &h) throw() { this->value = h.value; }
};
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> ActorHandle;
struct HandleEntry {
  unsigned state;
  BSHandleRefObject *object;
};
extern HandleEntry BSPointerHandleManager_HandleEntries[];
class HandleManager;
template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &handle,
                              NiPointer<T> &out) throw() {
    if (handle.value) {
      unsigned index = handle.value & 0x1fffff;
      unsigned age = handle.value & 0x3e00000;
      HandleEntry &entry = BSPointerHandleManager_HandleEntries[index];
      out.Set(static_cast<T *>(entry.object));
      if (!(entry.state & 0x4000000) || (entry.state & 0x3e00000) != age ||
          (static_cast<unsigned>(out.ptr->m_uiRefCount) >> 11) != index) {
        out.Set(0);
      }
    } else
      out.Set(0);
    return out.ptr != 0;
  }
};
typedef BSPointerHandleManagerInterface<Actor, HandleManager> ActorManager;
extern const ActorHandle BSUntypedPointerHandle_hNull;
struct ActorSource {
  Actor *direct;
  ActorHandle handle;
  ActorSource(Actor *ptr, ActorHandle h) throw() : direct(ptr), handle(ptr ? BSUntypedPointerHandle_hNull : h) {}
};
struct ActorRef {
  NiPointer<Actor> held;
  Actor *actor;
  ~ActorRef() throw() {}
  explicit ActorRef(const ActorSource &source) throw() {
    if (source.handle.value) {
      ActorManager::GetSmartPointer(source.handle, held);
      actor = held.ptr;
    } else {
      actor = source.direct;
    }
  }
};

extern float AITimer_fTimer;
extern const float DAT_14371e380;
class TESAmmo;
class BGSProjectile;
class TBO_InstanceData {
public:
  virtual ~TBO_InstanceData();
  long refs;
};
class BGSObjectInstance {
public:
  TESForm *pObject;
  TBO_InstanceData *spInstanceData;
  BGSObjectInstance(const BGSObjectInstance &);
};
class CombatInventoryItem {
public:
  struct Methods {
    void *slots[6];
    float (*GetMaxRange)(const CombatInventoryItem *);
  } *methods;
  unsigned referenceCount, itemID;
  BGSObjectInstance Item;
  float fScore;
  unsigned Flags;
  const BGSEquipSlot *Slot;
};
class CombatInventoryItemRanged : public CombatInventoryItem {
public:
  TESAmmo *QAmmo() const;
};
class CombatAimController : public NiRefObject {
public:
  enum PRIORITY { kBowPriority = 4 };
  char targetingState[0x20];
  unsigned uiOwnerID, Flags;
  void SetOwnerID(const BGSObjectInstance &item, BGSEquipIndex equip) {
    uiOwnerID = (item.pObject ? item.pObject->iFormID << 8 : 0) | equip.index;
  }
  struct Timer {
    float fStartTime, fTargetTime;
    bool Expired() const { return AITimer_fTimer - fStartTime >= fTargetTime; }
  } UpdateTimer;
};
class CombatProjectileAimController : public CombatAimController {
public:
  char projectileData[0x74];
  float fAimVariance;
  char fireNodeState[0x18];
  CombatProjectileAimController(CombatController *, BGSProjectile *, const BGSObjectInstance &,
                                NiAVObject *, float, PRIORITY);
  void *operator new(size_t, void *memory) { return memory; }
  void operator delete(void *, void *) {}
  struct Methods {
    void *preceding[13];
    void (*Update)(CombatProjectileAimController *);
  };
  void release() { DecRefCount(); }
  void Update() { (*reinterpret_cast<Methods **>(this))->Update(this); }
  bool CanUpdate() const {
    return (static_cast<unsigned char>(~static_cast<unsigned char>(Flags >> 1)) & 1) != 0;
  }
};
class TESObjectWEAP : public TESForm {
public:
  struct InstanceData : TBO_InstanceData {};
  BGSProjectile *GetProjectile(const TESAmmo *, const InstanceData *) const;
};
class CombatBehaviorContextBow;
class CombatBehaviorContextBase;
template <class Context, class Base> class CombatBehaviorStaticBlackboardBase {};
template <class B> class CombatStaticBlackboard {
public:
  CombatStaticBlackboard();
};
template <class Context>
class CombatBehaviorContext
    : public CombatStaticBlackboard<
          CombatBehaviorStaticBlackboardBase<Context, CombatBehaviorContextBase>> {};
class CombatBehaviorContextBow : public CombatBehaviorContext<CombatBehaviorContextBow> {
public:
  NiPointer<CombatProjectileAimController> spAimController;
  BGSEquipIndex EquipIndex;
  CombatBehaviorContextBow(const CombatInventoryItem *) throw();
};

// src: PC_PDB_2019 0x141188490
CombatBehaviorContextBow::CombatBehaviorContextBow(const CombatInventoryItem *apEquippedItem) throw() {

  CombatController *combat = CombatBehaviorController_pCurrentThread->pController->pCombatController;
  ActorRef spattacker(ActorSource(combat->spCachedAttacker, ActorHandle(combat->hAttacker)));

  BGSObjectInstance item(apEquippedItem->Item);
  TBO_InstanceData *retainedData = item.spInstanceData;
  if (retainedData && !_InterlockedDecrement(&retainedData->refs))
    delete retainedData;
  Actor *attacker = spattacker.actor;
  TESObjectWEAP::InstanceData *instanceData =
      static_cast<TESObjectWEAP::InstanceData *>(item.spInstanceData);
  EquipIndex = attacker->GetEquipIndex(apEquippedItem->Slot);
  TESAmmo *ammo = static_cast<const CombatInventoryItemRanged *>(apEquippedItem)->QAmmo();
  BGSProjectile *projectile =
      static_cast<TESObjectWEAP *>(item.pObject)->GetProjectile(ammo, instanceData);
  if (ammo && projectile) {
    void *memory = MemoryManager::Instance().Allocate(sizeof(CombatProjectileAimController), 0, false);
    CombatProjectileAimController *controller;
    if (memory) {
      CombatController *owner = CombatBehaviorController_pCurrentThread->pController->pCombatController;
      BGSEquipIndex index = EquipIndex;
      float range = apEquippedItem->methods->GetMaxRange(apEquippedItem);
      NiAVObject *fireNode = attacker->GetFireNode(index);
      controller = new (memory) CombatProjectileAimController(owner, projectile, item, fireNode, range,
                                                              CombatAimController::kBowPriority);
    } else
      controller = 0;
    spAimController.Set(controller);
    CombatProjectileAimController *aim = spAimController.ptr;
    aim->SetOwnerID(item, EquipIndex);
    spAimController.ptr->fAimVariance = DAT_14371e380;
    if (spAimController.ptr->UpdateTimer.Expired() && spAimController.ptr->CanUpdate())
      spAimController.ptr->Update();
  }
}
}   // namespace f4m_141188490

// @f4 0x1411889a0
// CombatBehaviorContextBow::ReleaseBow   combatbehaviorrangedbow.cpp:115
namespace f4m_1411889b0 {
// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>, BSPointerHandle)
template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle() {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arHandle) : uiBits(arHandle.uiBits) {}

    unsigned int uiBits;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    Handle kHandle;
};

// A reference-counted object that can be reached through a handle (the low 10 bits of the count are references).
// src: PC_PDB_2019 (BSHandleRefObject)
class BSHandleRefObject : public NiRefObject
{
public:
    void DecRefCount()
    {
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount)) & 0x3ff) == 0)
            DeleteThis();
    }
};

// src: Gamebryo (NiPointer)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

class HandleManager;
class Actor;

// src: PC_PDB_2019 (BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    __declspec(noalias) static bool GetSmartPointer(const BSPointerHandle<T>& arHandle, NiPointer<T>& arSmartPointer) throw();
};

// src: PC_PDB_2019 (Actor: its BSHandleRefObject at 0x20)
class Actor
{
public:
    void DecRefCount() { kHandleRefObject.DecRefCount(); }

    char cFormData[0x20];
    BSHandleRefObject kHandleRefObject;   // 0x20
};

extern const BSPointerHandle<Actor> BSUntypedPointerHandle_hNull;   // the invalid actor handle

// A combat actor given either directly or by its handle (the handle only when there is no pointer).
struct CombatTargetPtrProxy
{
    CombatTargetPtrProxy(Actor* apActor, BSPointerHandle<Actor> ahActor) : pActor(apActor), hActor(apActor ? BSUntypedPointerHandle_hNull : ahActor) {}

    Actor* pActor;
    BSPointerHandle<Actor> hActor;
};

// The actor of a proxy, held for the scope.
class CombatTargetPtr
{
public:
    explicit CombatTargetPtr(const CombatTargetPtrProxy& arProxy)
    {
        if (arProxy.hActor.kHandle.uiBits)
        {
            BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(arProxy.hActor, spActor);
            pActor = spActor;
        }
        else
            pActor = arProxy.pActor;
    }
    Actor* operator->() const { return pActor; }

    NiPointer<Actor> spActor;
    Actor* pActor;
};

// src: PC_PDB_2019 (CombatController: the attacker handle at 0x68, the cached attacker at 0x178)
class CombatController
{
public:
    CombatTargetPtrProxy GetAttacker() const { return CombatTargetPtrProxy(pCachedAttacker, hAttacker); }

    char cControllerData[0x68];
    BSPointerHandle<Actor> hAttacker;       // 0x68
    char cControllerData2[0x178 - 0x6c];
    Actor* pCachedAttacker;                 // 0x178
};

// src: PC_PDB_2019 (the behavior tree's current context; its controller at 0x68)
struct CombatBehaviorTreeContext
{
    char cData[0x68];
    CombatController* pController;          // 0x68
};

// src: PC_PDB_2019 (CombatBehaviorThread: the tree context at 0x158)
struct CombatBehaviorThread
{
    char cData[0x158];
    CombatBehaviorTreeContext* pContext;    // 0x158
};

extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;   // the thread's current combat behavior thread

// src: PC_PDB_2019 (BGSEquipIndex)
struct BGSEquipIndex
{
    unsigned int uiIndex;
};

namespace ActionInput
{
    // The data an action input carries (here the equip slot it acts with).  src: PC_PDB_2019 (ActionInput::Data)
    struct Data
    {
        Data(const BGSEquipIndex& aIndex) : kEquipIndex(aIndex) {}

        BGSEquipIndex kEquipIndex;
    };
}

// src: PC_PDB_2019 (CombatAnimation::Execute)
class CombatAnimation
{
public:
    enum ANIM
    {
        ANIM_RELEASE_BOW = 10
    };

    __declspec(noalias) static bool Execute(Actor* apActor, ANIM aeAnim, ActionInput::Data aData) throw();
};

// src: PC_PDB_2019 (CombatProjectileAimController::StartFiring)
class CombatProjectileAimController
{
public:
    void StartFiring() throw();
};

// src: PC_PDB_2019 (CombatBehaviorContextBow, 16 bytes)
class CombatBehaviorContextBow
{
public:
    bool ReleaseBow();

    NiPointer<CombatProjectileAimController> spAimController;   // 0x00
    BGSEquipIndex EquipIndex;                                   // 0x08
};

// Plays the attacker's bow release and, when it plays, starts the aim controller firing.
// src: PC_PDB_2019 0x1411889b0
bool CombatBehaviorContextBow::ReleaseBow()
{
    CombatTargetPtr spattacker(CombatBehaviorController_pCurrentThread->pContext->pController->GetAttacker());
    const bool bReleased = CombatAnimation::Execute(spattacker.pActor, CombatAnimation::ANIM_RELEASE_BOW, EquipIndex);
    if (bReleased && spAimController)
        spAimController->StartFiring();
    return bReleased;
}
}   // namespace f4m_1411889b0

// @f4 0x141188aa0
// CombatBehaviorContextBow::LowerBow   combatbehaviorrangedbow.cpp:126
namespace f4m_141188ab0 {
// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>, BSPointerHandle)
template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle() {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arHandle) : uiBits(arHandle.uiBits) {}

    unsigned int uiBits;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    Handle kHandle;
};

// A reference-counted object that can be reached through a handle (the low 10 bits of the count are references).
// src: PC_PDB_2019 (BSHandleRefObject)
class BSHandleRefObject : public NiRefObject
{
public:
    void DecRefCount()
    {
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount)) & 0x3ff) == 0)
            DeleteThis();
    }
};

// src: Gamebryo (NiPointer)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

class HandleManager;
class Actor;

// src: PC_PDB_2019 (BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    __declspec(noalias) static bool GetSmartPointer(const BSPointerHandle<T>& arHandle, NiPointer<T>& arSmartPointer) throw();
};

// src: PC_PDB_2019 (BGSEquipIndex)
class BGSEquipIndex
{
public:
    unsigned int uiIndex;
};

// src: PC_PDB_2019 (ATTACK_STATE_ENUM; the bow states assumed)
enum ATTACK_STATE_ENUM
{
    ATTACK_STATE_BOW_ATTACHED = 8,
    ATTACK_STATE_BOW_DRAWN = 9,
    ATTACK_STATE_BOW_RELEASING = 10
};

// src: PC_PDB_2019 (Actor: its BSHandleRefObject at 0x20)
class Actor
{
public:
    __declspec(noalias) ATTACK_STATE_ENUM GetAttackState(BGSEquipIndex aEquipIndex) const throw();
    void DecRefCount() { kHandleRefObject.DecRefCount(); }

    char cFormData[0x20];
    BSHandleRefObject kHandleRefObject;   // 0x20
};

extern const BSPointerHandle<Actor> BSUntypedPointerHandle_hNull;   // the invalid actor handle

// A combat actor given either directly or by its handle (the handle only when there is no pointer).
struct CombatTargetPtrProxy
{
    CombatTargetPtrProxy(Actor* apActor, BSPointerHandle<Actor> ahActor) : pActor(apActor), hActor(apActor ? BSUntypedPointerHandle_hNull : ahActor) {}

    Actor* pActor;
    BSPointerHandle<Actor> hActor;
};

// The actor of a proxy, held for the scope.
class CombatTargetPtr
{
public:
    explicit CombatTargetPtr(const CombatTargetPtrProxy& arProxy)
    {
        if (arProxy.hActor.kHandle.uiBits)
        {
            BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(arProxy.hActor, spActor);
            pActor = spActor;
        }
        else
            pActor = arProxy.pActor;
    }
    Actor* operator->() const { return pActor; }

    NiPointer<Actor> spActor;
    Actor* pActor;
};

// src: PC_PDB_2019 (CombatController: the attacker handle at 0x68, the cached attacker at 0x178)
class CombatController
{
public:
    CombatTargetPtrProxy GetAttacker() const { return CombatTargetPtrProxy(pCachedAttacker, hAttacker); }

    char cControllerData[0x68];
    BSPointerHandle<Actor> hAttacker;       // 0x68
    char cControllerData2[0x178 - 0x6c];
    Actor* pCachedAttacker;                 // 0x178
};

// src: PC_PDB_2019 (the behavior tree's current context; its controller at 0x68)
struct CombatBehaviorTreeContext
{
    char cData[0x68];
    CombatController* pController;          // 0x68
};

// src: PC_PDB_2019 (CombatBehaviorThread: the tree context at 0x158)
struct CombatBehaviorThread
{
    char cData[0x158];
    CombatBehaviorTreeContext* pContext;    // 0x158
};

extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;   // the thread's current combat behavior thread



namespace ActionInput
{
    // The data an action input carries (here the equip slot it acts with).  src: PC_PDB_2019 (ActionInput::Data)
    struct Data
    {
        Data(const BGSEquipIndex& aIndex) : kEquipIndex(aIndex) {}

        BGSEquipIndex kEquipIndex;
    };
}

// src: PC_PDB_2019 (CombatAnimation::Execute)
class CombatAnimation
{
public:
    enum ANIM
    {
        ANIM_LOWER_BOW = 11
    };

    __declspec(noalias) static bool Execute(Actor* apActor, ANIM aeAnim, ActionInput::Data aData) throw();
};

// src: PC_PDB_2019 (CombatProjectileAimController: its flags at 0x34)
class CombatProjectileAimController
{
public:
    // Stops drawing and firing.
    void StopFiring() { uiFlags &= ~0x140u; }

    char cData[0x34];
    unsigned int uiFlags;   // 0x34
};

// src: PC_PDB_2019 (CombatBehaviorContextBow, 16 bytes)
class CombatBehaviorContextBow
{
public:
    void LowerBow();

    NiPointer<CombatProjectileAimController> spAimController;   // 0x00
    BGSEquipIndex EquipIndex;                                   // 0x08
};

// Stops the aim controller drawing and firing, and lowers the attacker's bow while it is drawn.
// src: PC_PDB_2019 0x141188ab0
void CombatBehaviorContextBow::LowerBow()
{
    if (spAimController)
        spAimController->StopFiring();
    CombatTargetPtr spattacker(CombatBehaviorController_pCurrentThread->pContext->pController->GetAttacker());
    if (spattacker.pActor)
    {
        const ATTACK_STATE_ENUM eState = spattacker->GetAttackState(EquipIndex);
        if (eState >= ATTACK_STATE_BOW_ATTACHED && eState <= ATTACK_STATE_BOW_RELEASING)
            CombatAnimation::Execute(spattacker.pActor, CombatAnimation::ANIM_LOWER_BOW, EquipIndex);
    }
}
}   // namespace f4m_141188ab0

// @f4 0x141188be0
// CombatBehaviorContextBow::SaveGame   combatbehaviorrangedbow.cpp:156
namespace f4m_141188bf0 {
// CombatBehaviorContextBow_SaveGame: saves the record: the base part, the member at +8, then registers the object
// at +0 with the stream.

struct SaveStream
{
    void CombatObjectT_Save(void* a_object);
};

struct SavedMember
{
    void BGSEquipIndex_SaveGame(SaveStream* a_stream);
};

struct SavedRecord
{
    void CombatBehaviorContextBow_SaveGame(SaveStream* a_stream);
    void CombatStaticBlackboard_SaveGame(SaveStream* a_stream);

    void* object;
    SavedMember member;
};

void SavedRecord::CombatBehaviorContextBow_SaveGame(SaveStream* a_stream)
{
    CombatStaticBlackboard_SaveGame(a_stream);
    member.BGSEquipIndex_SaveGame(a_stream);
    a_stream->CombatObjectT_Save(object);
}
}   // namespace f4m_141188bf0

// @f4 0x141188c20
// CombatBehaviorContextBow::LoadGame   combatbehaviorrangedbow.cpp:167
namespace f4m_141188c30 {
// Reference-counted object: the count at +8, deletion through the second virtual; DecRefCount returns the new count.
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();

	void IncRefCount() { _InterlockedIncrement(&m_refCount); }

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0) {
			DeleteThis();
		}
		return count;
	}

	volatile long m_refCount;  // 08
};

template <class T>
class NiPointer
{
public:
	NiPointer& operator=(T* a_object)
	{
		T* old = m_object;
		if (old != a_object) {
			if (a_object) {
				a_object->IncRefCount();
			}
			m_object = a_object;
			if (old) {
				old->DecRefCount();
			}
		}
		return *this;
	}

	T* m_object;
};

class BGSLoadGameBuffer;

// src: symbol map (the callee's real name and signature)
void LoadFourByteField(unsigned int& a_field, BGSLoadGameBuffer* a_buffer);
NiRefObject* CombatObjectT_Load(BGSLoadGameBuffer* a_buffer);

class LoadedObject_141188c30;

void CombatStaticBlackboard_LoadGame(LoadedObject_141188c30* a_object, BGSLoadGameBuffer* a_buffer);

// Loads the first part through CombatStaticBlackboard_LoadGame, then the four-byte field at +8 and the object pointer at +0.
class LoadedObject_141188c30
{
public:
	void CombatBehaviorContextBow_LoadGame(BGSLoadGameBuffer* a_buffer);

	NiPointer<NiRefObject> m_object;  // 00
	unsigned int           m_value;   // 08
};

void LoadedObject_141188c30::CombatBehaviorContextBow_LoadGame(BGSLoadGameBuffer* a_buffer)
{
	CombatStaticBlackboard_LoadGame(this, a_buffer);
	LoadFourByteField(m_value, a_buffer);
	m_object = CombatObjectT_Load(a_buffer);
}
}   // namespace f4m_141188c30

// @f4 0x1411891c0
// CombatBehaviorBowAttack::SaveGame   combatbehaviorrangedbow.cpp:250
namespace f4m_1411891d0 {
void AITimer_SaveGame(void* apThis);
void AITimeStamp_SaveGame(void* apThis, void* apArg);

void CombatBehaviorBowAttack_SaveGame(char* apThis, void* apArg)
{
	AITimer_SaveGame(apThis);
	AITimeStamp_SaveGame(apThis + 8, apArg);
}
}   // namespace f4m_1411891d0

// @f4 0x141189200
// CombatBehaviorBowAttack::LoadGame   combatbehaviorrangedbow.cpp:260
namespace f4m_141189210 {
void AITimer_LoadGame(void* apThis);
void AITimeStamp_LoadGame(void* apThis, void* apArg);

void CombatBehaviorBowAttack_LoadGame(char* apThis, void* apArg)
{
	AITimer_LoadGame(apThis);
	AITimeStamp_LoadGame(apThis + 8, apArg);
}
}   // namespace f4m_141189210

// @f4 0x141189240
// CombatBehaviorTreeBow::Initialize   combatbehaviorrangedbow.cpp:41
namespace f4m_141189250 {
struct BehaviorTree;
struct MemoryManager;
struct FixedString { const char* text; };
struct TreeNode {
    const void* dispatch;
    FixedString name;
    TreeNode* parent;
    TreeNode** children;
    uint32_t count, capacity;
};
struct TreeBranch : BSTArrayHeapAllocator, BSTArrayBase {
    void Release();
};
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator*);
void BSTArrayBase_dtor(BSTArrayBase*);
inline void TreeBranch::Release() {
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager*, int32_t*);
void* MemoryManager_Allocate(MemoryManager*, size_t, uint32_t, bool);
void CombatBehaviorTreeNode_ctor(TreeNode*);
TreeBranch* CombatBehaviorTree_AddNode(TreeBranch*, const char*, TreeNode*);
TreeBranch* CombatBehaviorTree_TreeBuilder_op_convert(TreeBranch*, TreeBranch*);
TreeBranch* CombatBehaviorTree_TreeBuilder_op_at(TreeBranch*, TreeBranch*);
TreeNode* CombatBehaviorTree_TreeBuilder_GetNode(TreeBranch*);
void CombatBehaviorTreeNode_AddChild(TreeNode*, TreeNode*);
void CombatBehaviorTree_CreateTree(BehaviorTree*, TreeNode*);
FixedString* BSFixedString_ctor(FixedString*, const char*);
void BSFixedString_op_assign(FixedString*, const FixedString*);
void BSFixedString_dtor(FixedString*);
int FormatTextBuffer(char*, size_t, const char*, ...);

template<class T>
inline T* AllocateNode() {
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    return static_cast<T*>(MemoryManager_Allocate(&DAT_1438cc980, sizeof(T), 0, false));
}


class Actor;
class EquipContext;
struct InventoryItem;
struct Attacker {};
struct ChanceExpression { float (*evaluate)(const Actor*); Attacker attacker; };
struct RandomExpression { bool (*test)(float); ChanceExpression input; };
struct RandomNode : TreeNode { RandomExpression chance; bool enabled; };
struct IdleNode : TreeNode { float duration; };
struct ContextNode : TreeNode { const InventoryItem* (*item)(EquipContext*); };
bool RandomBoolChance(float chance);
const InventoryItem* CombatBehaviorEquipContext_QEquippedItem(EquipContext*);
float CombatAIFormulas_CalcRangedBowAttackChance(const Actor*);
extern const char DAT_142d0b948;
extern const char DAT_142d74168;
extern const char DAT_142d0de88;
extern const char DAT_142d0acd8;
extern const char DAT_142d0ac18;
extern const char DAT_142d740a8;

void CombatBehaviorTreeBow_Initialize(BehaviorTree* tree)
{
    IdleNode* idle;
    if (IdleNode* storage = AllocateNode<IdleNode>()) {
        CombatBehaviorTreeNode_ctor(storage);
        storage->dispatch = &DAT_142d0b948;
        storage->duration = 0.25f;
        idle = storage;
    } else {
        idle = 0;
    }
    TreeNode* attack;
    if (TreeNode* storage = AllocateNode<TreeNode>()) {
        CombatBehaviorTreeNode_ctor(storage);
        storage->dispatch = &DAT_142d74168;
        attack = storage;
    } else {
        attack = 0;
    }
    ChanceExpression chance;
    chance.evaluate = CombatAIFormulas_CalcRangedBowAttackChance;
    RandomExpression condition = { RandomBoolChance, chance };
    RandomNode* random;
    if (RandomNode* storage = AllocateNode<RandomNode>()) {
        CombatBehaviorTreeNode_ctor(storage);
        storage->dispatch = &DAT_142d0de88;
        storage->chance = condition;
        storage->enabled = true;
        random = storage;
    } else {
        random = 0;
    }
    char label[260];
    FormatTextBuffer(label, sizeof(label), "RandomNode - %s", "Bow Attack");
    FixedString labelText;
    BSFixedString_op_assign(&random->name, BSFixedString_ctor(&labelText, label));
    BSFixedString_dtor(&labelText);
    CombatBehaviorTreeNode_AddChild(random, attack);
    TreeBranch attackBranch;
    CombatBehaviorTree_AddNode(&attackBranch, "Bow Attack", attack);
    TreeNode* selector;
    if (TreeNode* storage = AllocateNode<TreeNode>()) {
        CombatBehaviorTreeNode_ctor(storage);
        storage->dispatch = &DAT_142d0acd8;
        selector = storage;
    } else {
        selector = 0;
    }
    TreeNode* repeat;
    if (TreeNode* storage = AllocateNode<TreeNode>()) {
        CombatBehaviorTreeNode_ctor(storage);
        storage->dispatch = &DAT_142d0ac18;
        repeat = storage;
    } else {
        repeat = 0;
    }
    ContextNode* context;
    if (ContextNode* storage = AllocateNode<ContextNode>()) {
        CombatBehaviorTreeNode_ctor(storage);
        storage->dispatch = &DAT_142d740a8;
        storage->item = CombatBehaviorEquipContext_QEquippedItem;
        context = storage;
    } else {
        context = 0;
    }
    TreeBranch idleBranch;
    TreeBranch* children = CombatBehaviorTree_TreeBuilder_op_convert(&attackBranch, CombatBehaviorTree_AddNode(&idleBranch, "Bow Attack Idle", idle));
    TreeBranch selectorBranch;
    children = CombatBehaviorTree_TreeBuilder_op_at(CombatBehaviorTree_AddNode(&selectorBranch, "Bow Attack Selector", selector), children);
    TreeBranch repeatBranch;
    children = CombatBehaviorTree_TreeBuilder_op_at(CombatBehaviorTree_AddNode(&repeatBranch, "Bow Attack Repeat", repeat), children);
    TreeBranch contextBranch;
    children = CombatBehaviorTree_TreeBuilder_op_at(CombatBehaviorTree_AddNode(&contextBranch, "Bow Context", context), children);
    CombatBehaviorTree_CreateTree(tree, CombatBehaviorTree_TreeBuilder_GetNode(children));
    contextBranch.Release();
    repeatBranch.Release();
    selectorBranch.Release();
    attackBranch.Release();
    idleBranch.Release();
}
}   // namespace f4m_141189250

// @f4 0x141189690
// <lambda_5a2f74577501139dadb45153ac860baa>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1411896a0 {
extern unsigned char* DAT_1438ccfd8;
void BSResource_Streamer_RescheduleEntry_2(void* apList, void* apObject, unsigned int auiValue);

bool lambda_5a2f7457_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_2(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_1411896a0

// @f4 0x141189710
// <lambda_9bf9851bd5d0de03589ccc0ee1af1321>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_141189720 {
extern unsigned char* DAT_1438ccfd0;
void BSResource_Streamer_RescheduleEntry_3(void* apList, void* apObject, unsigned int auiValue);

bool lambda_9bf9851b_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_3(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_141189720

// @f4 0x141189790
// <lambda_aec62c08ecc5d0f2d3dc0b638275573c>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1411897a0 {
extern unsigned char* DAT_1458cd0a0;
void BSResource_Streamer_RescheduleEntry(void* apList, void* apObject, unsigned int auiValue);

bool lambda_aec62c08_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_1411897a0

// @f4 0x141189820
// <lambda_479bae0f2aecc438b7517092f66d4a2b>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_141189830 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_479bae0f_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_141189830

// @f4 0x141189840
// <lambda_479bae0f2aecc438b7517092f66d4a2b>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_141189850 {
// The engine-wide object the registration is sent to.
extern void* DAT_1438ccfd8;

void BSResource_EntryDB_Force(void* registry, void* item);

// Registers the caller's object with the engine-wide registry and reports success.
bool lambda_479bae0f(void* item)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_141189850

// @f4 0x141189890
// <lambda_66ab848d79fa7e40d688181161b24fd6>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1411898a0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_66ab848d_op_call(void* context, ManagedObject* const& object)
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
}   // namespace f4m_1411898a0

// @f4 0x1411898e0
// <lambda_66ab848d79fa7e40d688181161b24fd6>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1411898f0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_66ab848d(ManagedObject* const& object)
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
}   // namespace f4m_1411898f0

// @f4 0x141189940
// <lambda_32e2ed4111996510fa1f4657a1e8d059>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_141189950 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_32e2ed41_op_call(void* context, ManagedObject* const& object)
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
}   // namespace f4m_141189950

// @f4 0x141189990
// <lambda_32e2ed4111996510fa1f4657a1e8d059>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1411899a0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_32e2ed41(ManagedObject* const& object)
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
}   // namespace f4m_1411899a0

// @f4 0x1411899f0
// CombatBehaviorStack::Allocate<CombatBehaviorBowAttack>   combatbehaviorstack.inl:74
namespace f4m_141189a00 {
struct ScrapBuffer;

struct BufferSlot {
    ScrapBuffer* buffer;
    uint32_t offset;
};

struct NearestEntry {
    __forceinline NearestEntry() : x(-3.402823466e+38f), y(-3.402823466e+38f), z(-3.402823466e+38f) {}

    float x;
    float y;
    float z;
};

struct ScrapBuffer {
    BufferSlot CombatBehaviorStack_Allocate();
    void CombatBehaviorStack_CheckBuffer(uint32_t size);

    char* data;
    uint32_t capacity;
    uint32_t size;
};

// Appends a point at -FLT_MAX and returns where it was placed.
BufferSlot ScrapBuffer::CombatBehaviorStack_Allocate() {
    uint32_t newSize = size + sizeof(NearestEntry);
    CombatBehaviorStack_CheckBuffer(newSize);
    BufferSlot slot;
    slot.buffer = this;
    slot.offset = size;
    size = newSize;
    new (data + slot.offset) NearestEntry();
    return slot;
}
}   // namespace f4m_141189a00

// @f4 0x141189a50
// CombatBehaviorStack::Allocate<CombatBehaviorContextBow>   combatbehaviorstack.inl:74
namespace f4m_141189a60 {
uint64_t BSTSingletonImplicit_QInstance();
uint64_t CombatBehaviorStack_CheckBuffer(uint64_t, uint32_t);
uint64_t CombatStaticBlackboard_ctor(uint64_t);

uint64_t CombatBehaviorStack_Allocate_2(uint64_t arg1, uint64_t arg2)
{
    const uint64_t callResult1 = BSTSingletonImplicit_QInstance();
    const uint32_t value2 = *reinterpret_cast<const uint32_t*>(callResult1 + 0x18);
    const uint32_t value3 = *reinterpret_cast<const uint32_t*>(arg1 + 0xc);
    CombatBehaviorStack_CheckBuffer(arg1, (((((value2 + 3) & 0xfffffffcu) + 16) & 0xfffffffcu) + value3));
    const uint32_t value5 = *reinterpret_cast<const uint32_t*>(arg1 + 0xc);
    *reinterpret_cast<uint32_t*>(arg1 + 0xc) = (((((value2 + 3) & 0xfffffffcu) + 16) & 0xfffffffcu) + value3);
    *reinterpret_cast<uint64_t*>(arg2) = arg1;
    *reinterpret_cast<uint32_t*>(arg2 + 0x8) = value5;
    const uint64_t value9 = *reinterpret_cast<const uint64_t*>(arg1);
    if ((static_cast<uint64_t>(value5) + value9) == 0) {
        return arg2;
    }
    CombatStaticBlackboard_ctor((static_cast<uint64_t>(value5) + value9));
    *reinterpret_cast<uint64_t*>((static_cast<uint64_t>(value5) + value9)) = 0;
    *reinterpret_cast<uint32_t*>((static_cast<uint64_t>(value5) + value9) + 0x8) = 0xffffffffu;
    return arg2;
}
}   // namespace f4m_141189a60

// @f4 0x141189ad0
// CombatBehaviorStack::Allocate<CombatBehaviorContextBow,CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorEquipContext,NiPointer<CombatInventoryItem> const & (__cdecl CombatBehaviorEquipC   combatbehaviorstack.inl:86
namespace f4m_141189ae0 {
struct Info {
    uint8_t pad0[0x18];
    uint32_t size;
};

struct Entry {
    uint64_t a;
    uint32_t offset;
    uint32_t pad;
};

struct Table {
    uint8_t* base;
    uint64_t pad8;
    uint32_t flags;
    uint32_t pad14;
    Entry* ptr;
};

struct ThreadData {
    uint8_t pad0[0x128];
    Table* table;
    volatile uint64_t index;
};

extern __declspec(thread) ThreadData* CombatBehaviorController_pCurrentThread;

struct Ret {
    void* buf;
    uint32_t offset;
};

struct Callback {
    void** (*fn)(void*);
};

struct Buffer {
    uint8_t* data;
    uint32_t pad8;
    uint32_t used;

    Ret CombatBehaviorStack_Allocate_3(Callback* cb);
};

Info* BSTSingletonImplicit_QInstance(Buffer* b) throw();
void CombatBehaviorStack_CheckBuffer(Buffer* b, uint32_t size) throw();
void CombatBehaviorContextBow_ctor_2(void* p, void* val) throw();

static inline uint32_t Align4(uint32_t v)
{
    return (v + 3) & 0xfffffffc;
}

Ret Buffer::CombatBehaviorStack_Allocate_3(Callback* cb)
{
    Info* info = BSTSingletonImplicit_QInstance(this);
    uint32_t newUsed = Align4(Align4(info->size) + 0x10) + this->used;
    CombatBehaviorStack_CheckBuffer(this, newUsed);
    uint32_t oldUsed = this->used;
    this->used = newUsed;
    Ret r;
    r.buf = this;
    r.offset = oldUsed;
    uint8_t* ptr = this->data + oldUsed;
    if (ptr) {
        ThreadData* td = CombatBehaviorController_pCurrentThread;
        Table* table = td->table;
        uint32_t idx = (uint32_t)td->index;
        Entry* entries = (table->flags & 0x80000000) ? (Entry*)&table->ptr : table->ptr;
        void* item = table->base + entries[idx].offset;
        void** res = cb->fn(item);
        CombatBehaviorContextBow_ctor_2(ptr, *res);
    }
    return r;
}
}   // namespace f4m_141189ae0

// @f4 0x141189b90
// CombatBehaviorTree::CreateContext<CombatBehaviorContextBow,CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorEquipContext,NiPointer<CombatInventoryItem> const & (__cdecl CombatBehaviorEq   combatbehaviortree.inl:195
namespace f4m_141189ba0 {
struct Node {
    void* vtable;
    uint8_t field_08[0x20];
    uint64_t field_28;
};

extern char DAT_1438cc980;
extern int DAT_1438cce00;
extern char DAT_142d740a8;

extern void* MemoryManager_Allocate(void* heap, size_t size, int alignment, bool flag);
extern void MemoryManager_UpdateInitState(void* heap, void* state);
extern void CombatBehaviorTreeNode_ctor(Node* node);

// Allocates and constructs a node holding a copy of the source value.
Node* CombatBehaviorTree_CreateContext(uint64_t* source)
{
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    Node* node = static_cast<Node*>(MemoryManager_Allocate(&DAT_1438cc980, 0x30, 0, false));
    if (node != 0) {
        CombatBehaviorTreeNode_ctor(node);
        node->vtable = &DAT_142d740a8;
        node->field_28 = *source;
        return node;
    }
    return 0;
}
}   // namespace f4m_141189ba0

// @f4 0x141189c10
// CombatBehaviorTree::CreateObject<CombatBehaviorBowAttack>   combatbehaviortree.inl:100
namespace f4m_141189c20 {
extern int DAT_1438cce00;   // MemoryManager singleton init state
extern char DAT_1438cc980;  // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state) throw();
void* MemoryManager_Allocate(void* manager, size_t size, uint32_t alignment, bool aligned) throw();
void* CombatBehaviorTreeNode_ctor(void* node) throw();  // CombatBehaviorTreeNode::CombatBehaviorTreeNode()

// src: RTTI. Fields are set up by its out-of-line constructor.
class __declspec(novtable) CombatBehaviorTreeNode {
public:
    CombatBehaviorTreeNode() { CombatBehaviorTreeNode_ctor(this); }
    virtual ~CombatBehaviorTreeNode();

    static void* operator new(size_t size)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        return MemoryManager_Allocate(&DAT_1438cc980, size, 0, false);
    }
    static void operator delete(void* block);

    const char* name;              // 08 (BSFixedString)
    CombatBehaviorTreeNode* parent; // 10
    void* children;                 // 18
    uint32_t childCount;            // 20
};

// src: RTTI
template <class Behavior>
class __declspec(novtable) CombatBehaviorTreeNodeObjectBase : public CombatBehaviorTreeNode {
};

class CombatBehaviorBowAttack;

// src: RTTI
template <class Behavior>
class CombatBehaviorTreeNodeObject : public CombatBehaviorTreeNodeObjectBase<Behavior> {
public:
    virtual ~CombatBehaviorTreeNodeObject();

    static CombatBehaviorTreeNode* Create();
};

// src: reasoned name (allocates a new tree node running the behavior)
template <class Behavior>
CombatBehaviorTreeNode* CombatBehaviorTreeNodeObject<Behavior>::Create()
{
    return new CombatBehaviorTreeNodeObject<Behavior>();
}

template CombatBehaviorTreeNode* CombatBehaviorTreeNodeObject<CombatBehaviorBowAttack>::Create();
}   // namespace f4m_141189c20

// @f4 0x141189c90
// CombatBehaviorStack::Deallocate<CombatBehaviorContextBow>   combatbehaviorstack.inl:138
namespace f4m_141189ca0 {
extern "C" void* BSTSingletonImplicit_QInstance(void* self);
extern "C" void CombatBehaviorContextBow_dtor(void* ptr);

extern "C" void CombatBehaviorStack_Deallocate(void* self)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    void* info = BSTSingletonImplicit_QInstance(self);
    uint32_t size = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(info) + 0x18);
    uint32_t aligned = (size + 3) & 0xFFFFFFFC;
    uint32_t total = aligned + 0x10;
    uint32_t offset = *reinterpret_cast<uint32_t*>(p + 0xC) - total;
    CombatBehaviorContextBow_dtor(reinterpret_cast<uint8_t*>(*reinterpret_cast<void**>(p)) + offset);
    *reinterpret_cast<uint32_t*>(p + 0xC) -= (total + 3) & 0xFFFFFFFC;
}
}   // namespace f4m_141189ca0

// @f4 0x141189d60
// CombatBehaviorStack::GetObjectSize<CombatBehaviorContextBow>   combatbehaviorstack.h:97
namespace f4m_141189d70 {
struct Result0;

struct Result0
{
	char pad00[0x18];
	unsigned int u18;
};

Result0* BSTSingletonImplicit_QInstance();

unsigned int CombatBehaviorStack_GetObjectSize()
{
	Result0* r0 = BSTSingletonImplicit_QInstance();
	return ((r0->u18 + 3) & 0xfffffffc) + 0x10;
}
}   // namespace f4m_141189d70

// @f4 0x141189d80
// CombatBehaviorStackUtilities::GetObjectSize<CombatBehaviorContextBow>   combatbehaviorstack.h:50
namespace f4m_141189d90 {
struct Result0;

struct Result0
{
	char pad00[0x18];
	unsigned int u18;
};

Result0* BSTSingletonImplicit_QInstance();

unsigned int CombatBehaviorStackUtilities_GetObjectSize()
{
	Result0* r0 = BSTSingletonImplicit_QInstance();
	return ((r0->u18 + 3) & 0xfffffffc) + 0x10;
}
}   // namespace f4m_141189d90

// @f4 0x141189db0
// CombatBehaviorContext<CombatBehaviorContextBow>::CombatBehaviorContext<CombatBehaviorContextBow>
namespace f4m_141189dc0 {
void CombatStaticBlackboard_ctor(void* apThis);

void* CombatBehaviorContext_ctor(void* apThis)
{
	CombatStaticBlackboard_ctor(apThis);
	return apThis;
}
}   // namespace f4m_141189dc0

// @f4 0x141189dd0
// CombatBehaviorStaticBlackboard<CombatBehaviorContextBow,CombatBehaviorContextBase>::CombatBehaviorStaticBlackboard<CombatBehaviorContextBow,CombatBehaviorContextBase>
namespace f4m_141189de0 {
void CombatStaticBlackboard_ctor(void* apThis);

void* CombatBehaviorStaticBlackboard_ctor(void* apThis)
{
	CombatStaticBlackboard_ctor(apThis);
	return apThis;
}
}   // namespace f4m_141189de0

// @f4 0x141189df0
// CombatBehaviorTreeCreateContextNode1<CombatBehaviorContextBow,CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorEquipContext,NiPointer<CombatInventoryItem> const & (__cdecl CombatBehavio   combatbehaviortreenode.h:351
namespace f4m_141189e00 {
// Base constructor, declared by address like the rest of the engine's unmodelled functions.
extern "C" void CombatBehaviorTreeNode_ctor(void* self, void* arg);

// vftable of CombatBehaviorTreeCreateContextNode1<CombatBehaviorContextBow, ...> (src: RTTI symbol).
extern "C" char DAT_142d740a8;

// CombatBehaviorTreeCreateContextNode1 instance layout (src: RTTI / this function's stores).
struct ContextNode {
    void* vfptr;      // +0x00
    int unk08;        // +0x08
    int unk0C;        // +0x0c
    int unk10;        // +0x10
    int unk14;        // +0x14
    int unk18;        // +0x18
    int unk1C;        // +0x1c
    int unk20;        // +0x20
    int unk24;        // +0x24
    void* context;    // +0x28
};

// Constructor: runs the base constructor, installs the derived vftable and copies the context pointer.
ContextNode* CombatBehaviorTreeCreateContextNode1_ctor(ContextNode* self, void** arg) {
    CombatBehaviorTreeNode_ctor(self, arg);
    self->vfptr = &DAT_142d740a8;
    self->context = *arg;
    return self;
}
}   // namespace f4m_141189e00

// @f4 0x141189e30
// CombatBehaviorTreeCreateContextNode<CombatBehaviorContextBow>::CombatBehaviorTreeCreateContextNode<CombatBehaviorContextBow>
namespace f4m_141189e40 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142d74048[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* CombatBehaviorTreeCreateContextNode_ctor();
};
// Base class constructor.
void CombatBehaviorTreeNode_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::CombatBehaviorTreeCreateContextNode_ctor()
{
    CombatBehaviorTreeNode_ctor(this);
    vftable = DAT_142d74048;
    return this;
}
}   // namespace f4m_141189e40

// @f4 0x141189e60
// CombatBehaviorTreeNodeObject<CombatBehaviorBowAttack>::CombatBehaviorTreeNodeObject<CombatBehaviorBowAttack>
namespace f4m_141189e70 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142d74168[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* CombatBehaviorTreeNodeObject_ctor();
};
// Base class constructor.
void CombatBehaviorTreeNode_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::CombatBehaviorTreeNodeObject_ctor()
{
    CombatBehaviorTreeNode_ctor(this);
    vftable = DAT_142d74168;
    return this;
}
}   // namespace f4m_141189e70

// @f4 0x141189e90
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorBowAttack>::CombatBehaviorTreeNodeObjectBase<CombatBehaviorBowAttack>
namespace f4m_141189ea0 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142d74108[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* CombatBehaviorTreeNodeObjectBase_ctor();
};
// Base class constructor.
void CombatBehaviorTreeNode_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::CombatBehaviorTreeNodeObjectBase_ctor()
{
    CombatBehaviorTreeNode_ctor(this);
    vftable = DAT_142d74108;
    return this;
}
}   // namespace f4m_141189ea0

// @f4 0x141189ec0
// CombatStaticBlackboard<CombatBehaviorStaticBlackboardBase<CombatBehaviorContextBow,CombatBehaviorContextBase> >::CombatStaticBlackboard<CombatBehaviorStaticBlackboardBase<CombatBehaviorContextBow,Comb   combatblackboard.inl:580
namespace f4m_141189ed0 {
struct QueryResult {
    void** entries;
    uint64_t unk08;
    uint32_t count;
    uint32_t unk14;
    uint32_t byteCount;
};

struct QueryItem {
    virtual void fn0() {}
    virtual void fn1() {}
    virtual void fn2() {}
    virtual void apply(void* base) {}
    uint64_t unk08;
    uint32_t offset;
};

struct Target {
    uint64_t unk00;
    uint64_t unk08;
    uint8_t buffer;
};

QueryResult* BSTSingletonImplicit_QInstance(Target* self);


Target* CombatStaticBlackboard_ctor(Target* self)
{
    QueryResult* result = BSTSingletonImplicit_QInstance(self);
    if (result->count != 0) {
        memset(&self->buffer, 0, result->byteCount);
        for (uint32_t i = 0; i < result->count; ++i) {
            QueryItem* item = static_cast<QueryItem*>(result->entries[i]);
            item->apply(reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(self) + item->offset));
        }
    }
    return self;
}
}   // namespace f4m_141189ed0

// @f4 0x141189f40
// CombatStaticBlackboardMemberArray<CombatBehaviorStaticBlackboardBase<CombatBehaviorContextBow,CombatBehaviorContextBase> >::CombatStaticBlackboardMemberArray<CombatBehaviorStaticBlackboardBase<CombatB
namespace f4m_141189f50 {
// The allocator and the count are built by their own constructors, which the
// shared headers do not declare yet: they are called by placeholder.
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* self);
void BSTArrayBase_ctor(BSTArrayBase* self);

// A record's dynamic array: the heap allocator first, its count at 0x10.
struct RecordArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase count;
};

// Builds the allocator and the count of the array inside a record.
RecordArray* CombatStaticBlackboardMemberArray_ctor(RecordArray* self)
{
    BSTArrayHeapAllocator_ctor(&self->allocator);
    BSTArrayBase_ctor(&self->count);
    return self;
}
}   // namespace f4m_141189f50

// @f4 0x141189f80
// CombatBehaviorTreeBow::CombatBehaviorTreeBow   combatbehaviorrangedbow.cpp:35
namespace f4m_141189f90 {
// The behavior tree object constructed here; only its vtable pointer is touched directly.  src: RTTI
struct CombatBehaviorTreeBow {
    const void* const* vtable;
};

// vtable of CombatBehaviorTreeBow (src: RTTI)
extern const void* const DAT_142d73fd0[];
// tree name "Bow"
extern const char DAT_142c6be74[];

// CombatBehaviorTree base constructor (tree name).
void CombatBehaviorTree_ctor(void* tree, const char* name);

// src: RTTI + STRING "Bow": constructor of CombatBehaviorTreeBow
CombatBehaviorTreeBow* ConstructCombatBehaviorTreeBow(CombatBehaviorTreeBow* tree)
{
    CombatBehaviorTree_ctor(tree, DAT_142c6be74);
    tree->vtable = DAT_142d73fd0;
    return tree;
}
}   // namespace f4m_141189f90

// @f4 0x141189fc0
// CombatBehaviorContext<CombatBehaviorContextBow>::~CombatBehaviorContext<CombatBehaviorContextBow>
namespace f4m_141189fd0 {
// Array of pointers: the heap block and the element count, in the order the engine lays them out.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// An object called through a virtual slot with its address inside the owner.
struct ChildLink {
    virtual void Slot0() = 0;
    virtual void Slot1() = 0;
    virtual void Slot2() = 0;
    virtual void Slot3() = 0;
    virtual void Slot4(void* target) = 0;

    uint64_t field_8;
    uint32_t offset;
};

PointerArray* BSTSingletonImplicit_QInstance(void* object);

void CombatBehaviorContext_dtor(void* object) {
    PointerArray* children = BSTSingletonImplicit_QInstance(object);
    if (children->base.size != 0) {
        for (uint32_t index = 0; index < children->base.size; ++index) {
            ChildLink* child = static_cast<ChildLink**>(children->allocator.data)[index];
            child->Slot4(static_cast<char*>(object) + child->offset);
        }
    }
}
}   // namespace f4m_141189fd0

// @f4 0x14118a020
// CombatBehaviorStaticBlackboard<CombatBehaviorContextBow,CombatBehaviorContextBase>::~CombatBehaviorStaticBlackboard<CombatBehaviorContextBow,CombatBehaviorContextBase>
namespace f4m_14118a030 {
// Array of pointers: the heap block and the element count, in the order the engine lays them out.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// An object called through a virtual slot with its address inside the owner.
struct ChildLink {
    virtual void Slot0() = 0;
    virtual void Slot1() = 0;
    virtual void Slot2() = 0;
    virtual void Slot3() = 0;
    virtual void Slot4(void* target) = 0;

    uint64_t field_8;
    uint32_t offset;
};

PointerArray* BSTSingletonImplicit_QInstance(void* object);

void CombatBehaviorStaticBlackboard_dtor(void* object) {
    PointerArray* children = BSTSingletonImplicit_QInstance(object);
    if (children->base.size != 0) {
        for (uint32_t index = 0; index < children->base.size; ++index) {
            ChildLink* child = static_cast<ChildLink**>(children->allocator.data)[index];
            child->Slot4(static_cast<char*>(object) + child->offset);
        }
    }
}
}   // namespace f4m_14118a030

// @f4 0x14118a0c0
// CombatStaticBlackboard<CombatBehaviorStaticBlackboardBase<CombatBehaviorContextBow,CombatBehaviorContextBase> >::~CombatStaticBlackboard<CombatBehaviorStaticBlackboardBase<CombatBehaviorContextBow,Com   combatblackboard.inl:601
namespace f4m_14118a0d0 {
// Array of pointers: the heap block and the element count, in the order the engine lays them out.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// An object called through a virtual slot with its address inside the owner.
struct ChildLink {
    virtual void Slot0() = 0;
    virtual void Slot1() = 0;
    virtual void Slot2() = 0;
    virtual void Slot3() = 0;
    virtual void Slot4(void* target) = 0;

    uint64_t field_8;
    uint32_t offset;
};

PointerArray* BSTSingletonImplicit_QInstance(void* object);

void CombatStaticBlackboard_dtor(void* object) {
    PointerArray* children = BSTSingletonImplicit_QInstance(object);
    if (children->base.size != 0) {
        for (uint32_t index = 0; index < children->base.size; ++index) {
            ChildLink* child = static_cast<ChildLink**>(children->allocator.data)[index];
            child->Slot4(static_cast<char*>(object) + child->offset);
        }
    }
}
}   // namespace f4m_14118a0d0

// @f4 0x14118a120
// CombatStaticBlackboardMemberArray<CombatBehaviorStaticBlackboardBase<CombatBehaviorContextBow,CombatBehaviorContextBase> >::~CombatStaticBlackboardMemberArray<CombatBehaviorStaticBlackboardBase<Combat
namespace f4m_14118a130 {
// The same machine code as BSTArray<BGSProcedureBase::ParameterArray::Parameter,BSTArrayHeapAllocator>::~BSTArray<BGSProcedureBase::ParameterArray::Parameter,BSTArrayHeapAllocator>(void) (0x140010ad0); the declarations below are named after that copy's types.

struct BGSProcedureBase_ParameterArray_Parameter;  // BGSProcedureBase::ParameterArray::Parameter
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BGSProcedureBase::ParameterArray::Parameter, BSTArrayHeapAllocator>
struct BGSProcedureBase_ParameterArray_ParameterArray : BSTArrayHeapAllocator, BSTArrayBase {
    void CombatStaticBlackboardMemberArray_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BGSProcedureBase_ParameterArray_ParameterArray::CombatStaticBlackboardMemberArray_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_14118a130

// @f4 0x14118a1e0
// CombatBehaviorTreeCreateContextNode1<CombatBehaviorContextBow,CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorEquipContext,NiPointer<CombatInventoryItem> const & (__cdecl CombatBehavio
namespace f4m_14118a1f0 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatBehaviorContextBow;

class CombatBehaviorEquipContext;

class CombatInventoryItem;

template <class T> class CombatBehaviorExpression;

template <class T0, class T1> class CombatBehaviorMemberFunc;

template <class T0, class T1> class CombatBehaviorTreeCreateContextNode1;

template <class T> class NiPointer;

void CombatBehaviorTreeNode_dtor(CombatBehaviorTreeCreateContextNode1<CombatBehaviorContextBow, CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorEquipContext, const NiPointer<CombatInventoryItem>& (CombatBehaviorEquipContext::*)() const>>>* object);  // CombatBehaviorTreeCreateContextNode1<CombatBehaviorContextBow, CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorEquipContext, const NiPointer<CombatInventoryItem>& (CombatBehaviorEquipContext::*)() const>>>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeCreateContextNode1<CombatBehaviorContextBow, CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorEquipContext, const NiPointer<CombatInventoryItem>& (CombatBehaviorEquipContext::*)() const>>>'s vtable, .?AV?$CombatBehaviorTreeCreateContextNode1@VCombatBehaviorContextBow@@V?$CombatBehaviorExpression@V?$CombatBehaviorMemberFunc@VCombatBehaviorEquipContext@@P81@EBAAEBV?$NiPointer@VCombatInventoryItem@@@@XZ@@@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeCreateContextNode1<CombatBehaviorContextBow, CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorEquipContext, const NiPointer<CombatInventoryItem>& (CombatBehaviorEquipContext::*)() const>>>* object, unsigned int flags)
{
    CombatBehaviorTreeNode_dtor(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_14118a1f0

// @f4 0x14118a240
// CombatBehaviorTreeCreateContextNode<CombatBehaviorContextBow>::`scalar deleting destructor'
namespace f4m_14118a250 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatBehaviorContextBow;

template <class T> class CombatBehaviorTreeCreateContextNode;

void CombatBehaviorTreeNode_dtor(CombatBehaviorTreeCreateContextNode<CombatBehaviorContextBow>* object);  // CombatBehaviorTreeCreateContextNode<CombatBehaviorContextBow>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeCreateContextNode<CombatBehaviorContextBow>'s vtable, .?AV?$CombatBehaviorTreeCreateContextNode@VCombatBehaviorContextBow@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeCreateContextNode<CombatBehaviorContextBow>* object, unsigned int flags)
{
    CombatBehaviorTreeNode_dtor(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_14118a250

// @f4 0x14118a2a0
// CombatBehaviorTreeNodeObject<CombatBehaviorBowAttack>::`scalar deleting destructor'
namespace f4m_14118a2b0 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatBehaviorBowAttack;

template <class T> class CombatBehaviorTreeNodeObject;

void CombatBehaviorTreeNode_dtor(CombatBehaviorTreeNodeObject<CombatBehaviorBowAttack>* object);  // CombatBehaviorTreeNodeObject<CombatBehaviorBowAttack>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeNodeObject<CombatBehaviorBowAttack>'s vtable, .?AV?$CombatBehaviorTreeNodeObject@VCombatBehaviorBowAttack@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeNodeObject<CombatBehaviorBowAttack>* object, unsigned int flags)
{
    CombatBehaviorTreeNode_dtor(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_14118a2b0

// @f4 0x14118a300
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorBowAttack>::`scalar deleting destructor'
namespace f4m_14118a310 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatBehaviorBowAttack;

template <class T> class CombatBehaviorTreeNodeObjectBase;

void CombatBehaviorTreeNode_dtor(CombatBehaviorTreeNodeObjectBase<CombatBehaviorBowAttack>* object);  // CombatBehaviorTreeNodeObjectBase<CombatBehaviorBowAttack>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorBowAttack>'s vtable, .?AV?$CombatBehaviorTreeNodeObjectBase@VCombatBehaviorBowAttack@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeNodeObjectBase<CombatBehaviorBowAttack>* object, unsigned int flags)
{
    CombatBehaviorTreeNode_dtor(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_14118a310

// @f4 0x14118a360
// CombatBehaviorContextBow::`scalar deleting destructor'
namespace f4m_14118a370 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void CombatBehaviorContextBow_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatBehaviorContextBow_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    CombatBehaviorContextBow_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_14118a370

// @f4 0x14118a3c0
// CombatBehaviorContext<CombatBehaviorContextBow>::Abort   combatbehaviorcontext.inl:23
namespace f4m_14118a3d0 {
// Per-thread state with a pending mode and its parent's state.  src: reasoned name
struct ThreadState {
    char unknown000[0x148];
    int32_t mode;
    char unknown14c[4];
    uint32_t flags;
    char unknown154[0xc];
    ThreadState* parent;

    bool IsPending() const { return (flags >> 3) & 1; }
};

extern __declspec(thread) ThreadState* CombatBehaviorController_pCurrentThread;

// src: reasoned name
struct Worker {
    char unknown000[1];

    void CombatBehaviorContext_Abort();
    void CombatBehaviorContext_Fail();
};

// Drops the thread's pending mode unless its parent is in the same mode, then carries on.
void Worker::CombatBehaviorContext_Abort()
{
    ThreadState* state = CombatBehaviorController_pCurrentThread;
    if (state->mode == 2 && state->IsPending() && (!state->parent || state->parent->mode != 2)) {
        state->mode = 0;
        state->flags &= ~8u;
    }
    CombatBehaviorContext_Fail();
}
}   // namespace f4m_14118a3d0

// @f4 0x14118a430
// CombatBehaviorTreeCreateContextNode<CombatBehaviorContextBow>::Abort   combatbehaviortreenode.inl:287
namespace f4m_14118a440 {
// A combat behavior thread: its object stack and the offset of the current frame.
struct BehaviorThread14118a440 {
    char* stack;           // 000
    char pad008[0x118];
    uint32_t frameOffset;  // 120
};
// Run the node's behavior object (CombatBehaviorGroundAttack) in the given frame.
void CombatBehaviorContext_Abort(void* object);

// Stand-in for CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>.
struct BehaviorTreeNode14118a440 {
    void CombatBehaviorTreeCreateContextNode_Abort(BehaviorThread14118a440* thread);
};

// src: RTTI - CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>, virtual function slot 4:
// forward to the behavior object in the thread's current frame.
void BehaviorTreeNode14118a440::CombatBehaviorTreeCreateContextNode_Abort(BehaviorThread14118a440* thread)
{
    CombatBehaviorContext_Abort(thread->stack + thread->frameOffset);
}
}   // namespace f4m_14118a440

// @f4 0x14118a440
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorBowAttack>::Abort   combatbehaviortreenode.inl:48
namespace f4m_14118a450 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatBehaviorBowAttack;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

// src: reasoned name. The behavior-tree thread this OS thread is running, in .tls (offset 0x8f0).
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

void CombatBehaviorThread_Ascend(CombatBehaviorThread* thread);  // makes the current node's parent the current node

// src: RTTI (slot 5 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorBowAttack>'s vtable) and a reasoned name: the node is done, so the running behavior
// thread goes back to its parent node.
void ReturnToParent(CombatBehaviorTreeNodeObjectBase<CombatBehaviorBowAttack>* node)
{
    CombatBehaviorThread_Ascend(CombatBehaviorController_pCurrentThread);
}
}   // namespace f4m_14118a450

// @f4 0x14118a470
// CombatBehaviorStaticBlackboardBase<CombatBehaviorContextBow,CombatBehaviorContextBase>::AllocateBuffer   combatblackboard.inl:697
namespace f4m_14118a480 {
struct Obj {
    char m_pad_0[0x10];
    char m_arr[1];
};

extern "C" void memset_f(void*, int, int);
void CombatBehaviorStaticBlackboardBase_AllocateBuffer(Obj* self, int a) { memset_f(self->m_arr, 0, a); }
}   // namespace f4m_14118a480

// @f4 0x14118a480
// CombatBehaviorStaticBlackboardBase<CombatBehaviorContextBow,CombatBehaviorContextBase>::DeallocateBuffer   combatblackboard.inl:706
namespace f4m_14118a490 {
// Does nothing (an empty override or callback).
void CombatBehaviorStaticBlackboardBase_DeallocateBuffer()
{
}
}   // namespace f4m_14118a490

// @f4 0x14118a490
// CombatBehaviorContext<CombatBehaviorContextBow>::Enter   combatbehaviorcontext.h:54
namespace f4m_14118a4a0 {
// Does nothing (an empty override or callback).
void CombatBehaviorContext_Enter()
{
}
}   // namespace f4m_14118a4a0

// @f4 0x14118a4a0
// CombatBehaviorTreeCreateContextNode1<CombatBehaviorContextBow,CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorEquipContext,NiPointer<CombatInventoryItem> const & (__cdecl CombatBehavio   combatbehaviortreenode.inl:379
namespace f4m_14118a4b0 {
struct Source_14118a4b0
{
    uint64_t unk00;                      
    uint64_t unk08;                      
    uint64_t unk10;                      
    uint64_t unk18;                      
    uint64_t unk20;                      
    uint64_t unk28;                      
};

struct IndexPair_14118a4b0
{
    uint32_t first;                      
    uint32_t second;                     
};

struct Context_14118a4b0;

struct Object_14118a4b0
{
    Context_14118a4b0* owner;            
    IndexPair_14118a4b0 index;           
};

struct Local_14118a4b0
{
    uint64_t unk00;                      
    IndexPair_14118a4b0 pair;            
};

struct Context_14118a4b0
{
    uint8_t* buffer;                     
    uint32_t unk08;                      
    uint32_t offset;                     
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
    uint64_t unkd0;                      
    uint64_t unkd8;                      
    uint64_t unke0;                      
    uint64_t unke8;                      
    uint64_t unkf0;                      
    uint64_t unkf8;                      
    uint64_t unk100;                     
    uint64_t unk108;                     
    uint64_t unk110;                     
    uint32_t count;                      
    uint32_t unk11c;                     
    uint64_t unk120;                     
    Context_14118a4b0* self;             
    IndexPair_14118a4b0 index;           
    uint64_t unk138;                     
    uint64_t unk140;                     
    uint32_t flag;                       
};

void CombatBehaviorStack_Allocate_3(Context_14118a4b0* context, void* out, uint64_t* source);
void CombatBehaviorStack_CheckBuffer(void*,uint32_t);
void CombatBehaviorThread_Descend(Context_14118a4b0* context, int unused);

void CombatBehaviorTreeCreateContextNode1_Enter(Source_14118a4b0* source, Context_14118a4b0* context)
{
    Local_14118a4b0 local;
    CombatBehaviorStack_Allocate_3(context, &local, &source->unk28);

    uint32_t newOffset = context->offset + 0x10;
    CombatBehaviorStack_CheckBuffer((void*)context, newOffset);
    uint32_t oldOffset = (&context->offset)[0];
    context->offset = newOffset;

    Object_14118a4b0* pair = (Object_14118a4b0*)((&context->buffer)[0] + oldOffset);
    pair->owner = context->self;
    pair->index = context->index;

    uint32_t count = context->count;
    context->self = context;
    local.pair.first = count - 1;
    context->index = local.pair;

    if (context->flag != 1)
        CombatBehaviorThread_Descend(context, 0);
}
}   // namespace f4m_14118a4b0

// @f4 0x14118a5f0
// CombatBehaviorTreeNodeObject<CombatBehaviorBowAttack>::Enter   combatbehaviortreenode.inl:95
namespace f4m_14118a600 {
inline void* operator new(size_t, void* where) throw() { return where; }
inline void operator delete(void*, void*) throw() {}

// A combat behavior's working memory: a byte stack of per-node data.  src: modding community (Buffout 4 PDB)
class CombatBehaviorStack {
public:
    // CombatBehaviorStack::CheckBuffer  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorStack_CheckBuffer(uint32_t newSize);

    // Pushes a new T (its size rounded up to 4 bytes).  src: reasoned
    template <class T>
    T* Allocate()
    {
        uint32_t newSize = size + ((sizeof(T) + 3) & ~3u);
        CombatBehaviorStack_CheckBuffer(newSize);
        uint32_t offset = size;
        size = newSize;
        return new (buffer + offset) T;
    }

    uint8_t* buffer;
    uint32_t capacity;
    uint32_t size;
};

// One running behavior tree.  src: RTTI
class CombatBehaviorThread {
public:
    CombatBehaviorStack stack;
    uint8_t pad010[0x110];
    // Stack offset of the current node's object.  src: reasoned
    uint32_t objectOffset;

    template <class T>
    T* GetObject() { return reinterpret_cast<T*>(stack.buffer + objectOffset); }
};

// class key unknown (no RTTI)
class CombatBehaviorBowAttack {
public:
    // The data it keeps on the behavior stack (12 bytes).  src: reasoned
    struct Context {
        // src: reasoned (the values the game stores, in its order)
        Context()
        {
            value00 = -3.402823466e+38f;
            value04 = -3.402823466e+38f;
            value08 = -3.402823466e+38f;
        }

        float value00;
        float value04;
        float value08;
    };

    // CombatBehaviorBowAttack::Enter  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorBowAttack_Enter();
};

// A behavior tree node that runs a T.  src: RTTI
template <class T>
class CombatBehaviorTreeNodeObject {
public:
    void Enter(CombatBehaviorThread* thread);
};

// Pushes T's data and enters the current T.  src: modding community (Buffout 4 PDB)
template <>
void CombatBehaviorTreeNodeObject<CombatBehaviorBowAttack>::Enter(CombatBehaviorThread* thread)
{
    thread->stack.Allocate<CombatBehaviorBowAttack::Context>();
    thread->GetObject<CombatBehaviorBowAttack>()->CombatBehaviorBowAttack_Enter();
}
}   // namespace f4m_14118a600

// @f4 0x14118a650
// CombatBehaviorTreeCreateContextNode<CombatBehaviorContextBow>::EnterContext   combatbehaviortreenode.inl:332
namespace f4m_14118a660 {
// src: PDB 1.10.155 - CombatBehaviorThread and its nested stack/context types
struct CombatBehaviorThread;

struct ObjectPtr
{
    CombatBehaviorThread* pThread; // 0x0
    uint32_t uiStackIndex;         // 0x8
};

struct CombatBehaviorStack
{
    uint8_t* pBuffer;      // 0x0
    uint32_t uiBufferSize; // 0x8
    uint32_t uiSize;       // 0xc
};

struct CombatBehaviorThread
{
    CombatBehaviorStack stack;    // 0x000
    char stackFrameArray[0x108];  // 0x010
    uint32_t frameCount;          // 0x118
    uint32_t uiStackPosition;     // 0x11c
    char pad120[8];               // 0x120
    ObjectPtr contextPtr;         // 0x128
    char pad138[0x10];            // 0x138
    uint32_t eStatus;             // 0x148
};

extern "C" void CombatBehaviorStack_CheckBuffer(CombatBehaviorStack* stack, uint32_t size);     // CheckBuffer
extern "C" void CombatBehaviorThread_Descend(CombatBehaviorThread* thread, int childIndex);  // Descend

// CombatBehaviorTreeCreateContextNode<CombatBehaviorContextBow>::EnterContext  // src: PDB 1.10.155
extern "C" void CombatBehaviorTreeCreateContextNode_EnterContext(void* /*this*/, CombatBehaviorThread* apThread)
{
    uint32_t newSize = apThread->stack.uiSize + 16;
    CombatBehaviorStack_CheckBuffer(&apThread->stack, newSize);

    uint32_t oldSize = apThread->stack.uiSize;
    apThread->stack.uiSize = newSize;
    std::atomic_signal_fence(std::memory_order_seq_cst);
    ObjectPtr* dest = reinterpret_cast<ObjectPtr*>(reinterpret_cast<char*>(apThread->stack.pBuffer) + oldSize);
    std::atomic_signal_fence(std::memory_order_seq_cst);
    dest->pThread = apThread->contextPtr.pThread;
    *reinterpret_cast<uint64_t*>(&dest->uiStackIndex) = *reinterpret_cast<uint64_t*>(&apThread->contextPtr.uiStackIndex);

    uint32_t frameIndex = apThread->frameCount - 1;
    ObjectPtr newContext;
    newContext.pThread = apThread;
    newContext.uiStackIndex = frameIndex;
    apThread->contextPtr = newContext;

    if (apThread->eStatus != 1)
        CombatBehaviorThread_Descend(apThread, 0);
}
}   // namespace f4m_14118a660

// @f4 0x14118a6e0
// CombatBehaviorTreeCreateContextNode<CombatBehaviorContextBow>::Exit   combatbehaviortreenode.inl:297
namespace f4m_14118a6f0 {
class CombatBehaviorContextBase;
class CombatBehaviorTreeNode;
template <class T, class Base> class CombatBehaviorStaticBlackboardBase;

class CombatBehaviorContextBow
{
public:
    ~CombatBehaviorContextBow();
};

template <class T>
class CombatStaticBlackboardMemberArray
{
public:
    char pad00[0x18];
    uint32_t uiSize;            // 0x18
};

template <class T>
class BSTSingletonImplicit
{
public:
    static T& QInstance();
};

template <class A, class B>
struct BSTTuple
{
    A first;
    B second;
};

class CombatBehaviorStack
{
public:
    template <class T>
    void Pop(T& arValue)
    {
        const T* p = (const T*)(pBuffer + (uint32_t)(uiSize - sizeof(T)));
        arValue = *p;
        uiSize -= sizeof(T);
    }

    template <class T>
    void Deallocate()
    {
        uint32_t size = ((BSTSingletonImplicit<CombatStaticBlackboardMemberArray<CombatBehaviorStaticBlackboardBase<T, CombatBehaviorContextBase> > >::QInstance().uiSize + 3) & ~3u) + 16;
        ((T*)(pBuffer + (uiSize - size)))->~T();
        uiSize -= (size + 3) & ~3u;
    }

    unsigned char* pBuffer;     // 0x00
    uint32_t uiBufferSize;      // 0x08
    uint32_t uiSize;            // 0x0c
};

// BSTSmallArray<BSTTuple<const CombatBehaviorTreeNode*, unsigned int>, 16>
struct StackFrameArray_14118a6f0
{
    typedef BSTTuple<const CombatBehaviorTreeNode*, unsigned int> Frame;

    Frame* GetData() const { return (uiCapacity & 0x80000000) ? (Frame*)&pHeap : pHeap; }

    uint32_t uiCapacity;        // 0x00 (flag 0x80000000: local storage)
    uint32_t pad04;
    Frame* pHeap;               // 0x08 (or the first local element)
};

class CombatBehaviorThread
{
public:
    class ObjectPtr
    {
    public:
        template <class T>
        T* Get() const
        {
            return (T*)(pThread->Stack.pBuffer + pThread->StackFrameArray.GetData()[uiFrame].second);
        }

        CombatBehaviorThread* pThread;  // 0x00
        uint32_t uiFrame;               // 0x08
    };

    CombatBehaviorStack Stack;                  // 0x000
    StackFrameArray_14118a6f0 StackFrameArray;  // 0x010
    char pad020[0x128 - 0x20];
    ObjectPtr ContextPtr;                       // 0x128
};

class CombatBehaviorTreeCreateContextNodeBase
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    char pad08[0x28 - 0x8];
};

template <class Context>
class CombatBehaviorTreeCreateContextNode : public CombatBehaviorTreeCreateContextNodeBase
{
public:
    virtual void Exit(CombatBehaviorThread* apThread) const;
};

// src: PC_PDB_2019 0x14118a6f0
template <>
void CombatBehaviorTreeCreateContextNode<CombatBehaviorContextBow>::Exit(CombatBehaviorThread* apThread) const
{
    CombatBehaviorThread::ObjectPtr contextPtr;
    apThread->Stack.Pop(contextPtr);
    apThread->Stack.Deallocate<CombatBehaviorContextBow>();
    apThread->ContextPtr = contextPtr;
}
}   // namespace f4m_14118a6f0

// @f4 0x14118a760
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorBowAttack>::Exit   combatbehaviortreenode.inl:25
namespace f4m_14118a770 {
class CombatBehaviorBowAttack;
extern void CombatBehaviorContextBow_LowerBow(CombatBehaviorBowAttack*);

struct CombatBehaviorStack {
    unsigned char* pBuffer;
    unsigned uiBufferSize;
    unsigned uiSize;
};

struct BehaviorFrame {
    const void* node;
    unsigned stackOffset;
    unsigned state;
};

struct BehaviorFrames {
    CombatBehaviorStack stack;
    unsigned capacity;
    union {
        BehaviorFrame* heap;
        BehaviorFrame local[1];
    };
};

struct BehaviorCursor {
    BehaviorFrames* frames;
    unsigned index;
    unsigned depth;
};

struct CombatBehaviorThread {
    CombatBehaviorStack stack;
    unsigned char executionState[0x118];
    BehaviorCursor current;
    BehaviorCursor GetCurrent() const { return current; }
};

extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

class CombatBehaviorTreeNode {
public:
    virtual void Exit(CombatBehaviorThread*) const = 0;
    const char* Name;
    CombatBehaviorTreeNode* pParent;
    CombatBehaviorTreeNode** pChildArray;
    unsigned uiChildCount;
};

class CombatBehaviorBowAttack {
    unsigned char state[12];
};

template <class T>
class CombatBehaviorTreeNodeObjectBase : public CombatBehaviorTreeNode {
public:
    virtual void Exit(CombatBehaviorThread* apThread) const;
};

template <>
// src: PC_PDB_2019 0x14118a770
void CombatBehaviorTreeNodeObjectBase<CombatBehaviorBowAttack>::Exit(CombatBehaviorThread* apThread) const {
    BehaviorCursor current = CombatBehaviorController_pCurrentThread->GetCurrent();
    BehaviorFrames* frames = current.frames;
    BehaviorFrame* entries = (frames->capacity & 0x80000000u) ? frames->local : frames->heap;
    CombatBehaviorContextBow_LowerBow(reinterpret_cast<CombatBehaviorBowAttack*>(frames->stack.pBuffer + entries[current.index].stackOffset));
    apThread->stack.uiSize -= sizeof(CombatBehaviorBowAttack);
}
}   // namespace f4m_14118a770

// @f4 0x14118a7c0
// CombatBehaviorContext<CombatBehaviorContextBow>::Fail   combatbehaviorcontext.inl:35
namespace f4m_14118a7d0 {
struct ScrapStackEntry_14118a7d0
{
    void* data;            // 00
    unsigned int offset;   // 08
    unsigned int pad0C;    // 0C
};

struct ScrapStackEntryArray_14118a7d0
{
    unsigned int capacity;        // 00, high bit set while the entries are stored locally
    unsigned int pad04;           // 04
    union
    {
        ScrapStackEntry_14118a7d0* heap;
        ScrapStackEntry_14118a7d0 local[16];
    } storage;                    // 08
    unsigned int size;            // 108

    ScrapStackEntry_14118a7d0* GetData() { return (capacity & 0x80000000) ? storage.local : storage.heap; }
    ScrapStackEntry_14118a7d0& operator[](unsigned int i) { return GetData()[i]; }
};

struct ScrapStack_14118a7d0
{
    char* base;                   // 000
    unsigned long long unk08;     // 008
    ScrapStackEntryArray_14118a7d0 entries; // 010
};

__declspec(thread) extern ScrapStack_14118a7d0* CombatBehaviorController_pCurrentThread;

void CombatBehaviorThread_SetFailed(ScrapStack_14118a7d0* stack, bool flag);
void CombatBehaviorThread_Ascend(ScrapStack_14118a7d0* stack);
void CombatBehaviorThread_Abort(ScrapStack_14118a7d0* stack);

void CombatBehaviorContext_Fail(void* address)
{
    ScrapStack_14118a7d0* stack = CombatBehaviorController_pCurrentThread;
    unsigned int index = stack->entries.size - 1;
    if (stack->base + stack->entries[index].offset == address)
    {
        CombatBehaviorThread_SetFailed(stack, true);
        CombatBehaviorThread_Ascend(stack);
    }
    else
    {
        CombatBehaviorThread_Abort(stack);
    }
}
}   // namespace f4m_14118a7d0

// @f4 0x14118a830
// CombatStaticBlackboardMemberArray<CombatBehaviorStaticBlackboardBase<CombatBehaviorContextBow,CombatBehaviorContextBase> >::FindMember   combatblackboard.inl:568
namespace f4m_14118a840 {
struct Entry;

struct EntryArray
{
    BSTArrayHeapAllocator storage;
    BSTArrayBase base;
};

bool FindCombatBlackboardMember(Entry* entry, void* key);

Entry* CombatStaticBlackboardMemberArray_FindMember(EntryArray* array, void* key)
{
    uint32_t found = 0xFFFFFFFF;
    uint32_t count = array->base.size;
    for (uint32_t i = 0; i < count && found == 0xFFFFFFFF; ++i) {
        Entry** entries = static_cast<Entry**>(array->storage.data);
        if (FindCombatBlackboardMember(entries[i], key)) {
            found = i;
        }
    }
    return found != 0xFFFFFFFF ? static_cast<Entry**>(array->storage.data)[found] : 0;
}
}   // namespace f4m_14118a840

// @f4 0x14118a8f0
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorBowAttack>::GetClassType   combatbehaviortreenode.h:92
namespace f4m_14118a900 {
extern int DAT_145ad9dd8;
extern unsigned char DAT_145ad9dd0[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void GetClassType_2_destroy_type();

void* CombatBehaviorTreeNodeObjectBase_GetClassType()
{
    if ((DAT_145ad9dd8 & 1) == 0)
    {
        DAT_145ad9dd8 = DAT_145ad9dd8 | 1;
        BSFixedString_ctor(DAT_145ad9dd0, "CombatBehaviorTreeNodeObject");
        atexit_f(GetClassType_2_destroy_type);
    }
    return DAT_145ad9dd0;
}
}   // namespace f4m_14118a900

// @f4 0x14118a9f0
// CombatBehaviorStaticBlackboardBase<CombatBehaviorContextBow,CombatBehaviorContextBase>::GetMemberSize   combatblackboard.inl:733
namespace f4m_14118aa00 {
struct Data14118aa00 {
    char pad00[0x18];
    uint32_t value;  // 18
};
// The object's data block.
Data14118aa00* BSTSingletonImplicit_QInstance(void* object);

// The 32-bit value at +0x18 of the object's data block.
uint32_t CombatBehaviorStaticBlackboardBase_GetMemberSize(void* object)
{
    return BSTSingletonImplicit_QInstance(object)->value;
}
}   // namespace f4m_14118aa00

// @f4 0x14118aa10
// CombatBehaviorContext<CombatBehaviorContextBow>::GetObjectExtraSize   combatbehaviorcontext.inl:67
namespace f4m_14118aa20 {
struct Result0;

struct Result0
{
	char pad00[0x18];
	unsigned int u18;
};

Result0* BSTSingletonImplicit_QInstance();

unsigned int CombatBehaviorContext_GetObjectExtraSize()
{
	Result0* r0 = BSTSingletonImplicit_QInstance();
	return (r0->u18 + 3) & 0xfffffffc;
}
}   // namespace f4m_14118aa20

// @f4 0x14118aa30
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorBowAttack>::GetType   combatbehaviortreenode.h:91
namespace f4m_14118aa40 {
extern int DAT_145ad9dd8;
extern unsigned char DAT_145ad9dd0[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void GetClassType_2_destroy_type();

void* CombatBehaviorTreeNodeObjectBase_GetType()
{
    if ((DAT_145ad9dd8 & 1) == 0)
    {
        DAT_145ad9dd8 = DAT_145ad9dd8 | 1;
        BSFixedString_ctor(DAT_145ad9dd0, "CombatBehaviorTreeNodeObject");
        atexit_f(GetClassType_2_destroy_type);
    }
    return DAT_145ad9dd0;
}
}   // namespace f4m_14118aa40

// @f4 0x14118abb0
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorBowAttack>::LoadGame   combatbehaviortreenode.inl:70
namespace f4m_14118abc0 {
struct Arg1;
struct Blob1;
struct Blob2;

struct Arg1
{
	unsigned __int64 u0;
	char pad08[0x4];
	unsigned int uc;
	char pad10[0x110];
	unsigned int u120;
};

struct Blob1
{
	unsigned int u0;
	unsigned int u4;
	unsigned int u8;
};

struct Member8_Blob2
{
	char data[0x8];
};

struct Blob2
{
	char pad00[0x8];
	Member8_Blob2 k8;
};

void CombatBehaviorStack_CheckBuffer(Arg1*, unsigned int);
void AITimer_LoadGame(Blob2*, unsigned __int64);
void AITimeStamp_LoadGame(void*, unsigned __int64);

void CombatBehaviorTreeNodeObjectBase_LoadGame(void*, Arg1* apArg1, unsigned __int64 auiArg2)
{
	unsigned int v0 = apArg1->uc + 0xc;
	CombatBehaviorStack_CheckBuffer(apArg1, v0);
	unsigned int v1 = apArg1->uc;
	apArg1->uc = v0;
	Blob1* v2 = (Blob1*)((char*)apArg1->u0 + (unsigned __int64)v1);
	if (v2)
	{
	v2->u0 = 0xff7fffff;
	v2->u4 = 0xff7fffff;
	v2->u8 = 0xff7fffff;
	}
	Blob2* v3 = (Blob2*)((char*)apArg1->u0 + (unsigned __int64)apArg1->u120);
	AITimer_LoadGame(v3, auiArg2);
	AITimeStamp_LoadGame(&v3->k8, auiArg2);
}
}   // namespace f4m_14118abc0

// @f4 0x14118ac30
// CombatStaticBlackboard<CombatBehaviorStaticBlackboardBase<CombatBehaviorContextBow,CombatBehaviorContextBase> >::LoadGame   combatblackboard.inl:644
namespace f4m_14118ac40 {
// addr: 0x140886780
// src: reasoned name

extern "C" {
void* BSTSingletonImplicit_QInstance(void*);
uint32_t BGSLoadGameBuffer_LoadVariableSizedValue(void*);
void BSFixedString_ctor_2(void*);
void BGSLoadGameBuffer_LoadStringA(void*, void*);
bool FindCombatBlackboardMember(void*, void*);
void BSFixedString_dtor(void*);
}

static inline bool cmpslot(void** data, uint64_t off, void* local) { return FindCombatBlackboardMember(*(void**)((char*)data+off), local); }
struct ShapeList140886780 {
    void** data;
    char pad[8];
    uint32_t count;
};

struct ShapeOwner140886780 {
    char pad[0x24];
    uint32_t value;
};

struct Context140886780 {
    void CombatStaticBlackboard_LoadGame(void* arg2);
};

void Context140886780::CombatStaticBlackboard_LoadGame(void* arg2)
{
    void* arg1 = this;
    uint64_t local;
    ShapeList140886780* list = (ShapeList140886780*)BSTSingletonImplicit_QInstance(arg1);
    uint32_t num = BGSLoadGameBuffer_LoadVariableSizedValue(arg2);
    if (num == 0) return;

    uint64_t count = num;
    do {
        BSFixedString_ctor_2(&local);
        BGSLoadGameBuffer_LoadStringA(arg2, &local);

        uint32_t n = list->count;
        uint32_t index = 0xffffffff;
        for (uint32_t i = 0; i < n && index == 0xffffffff; ++i) {
            if (cmpslot(list->data, (uint64_t)i*8, &local))
                index = i;
        }

        void* item;
        if (index != 0xffffffff)
            item = *(void**)((char*)list->data + (uint64_t)index*8);
        else
            item = nullptr;

        uint32_t newVal = BGSLoadGameBuffer_LoadVariableSizedValue(arg2);
        uint32_t oldVal = ((ShapeOwner140886780*)arg2)->value;
        if (item) {
            void** vt = *(void***)item;
            uintptr_t off = *(uint32_t*)((char*)item + 0x10) + (uintptr_t)arg1;
            ((void(*)(void*, void*, uintptr_t))vt[7])(item, arg2, off);
        }
        uint32_t total = oldVal + newVal;
        if (((ShapeOwner140886780*)arg2)->value < total)
            ((ShapeOwner140886780*)arg2)->value = total;

        BSFixedString_dtor(&local);
    } while (--count != 0);
}
}   // namespace f4m_14118ac40

// @f4 0x14118ad60
// BSTSingletonImplicit<CombatStaticBlackboardMemberArray<CombatBehaviorStaticBlackboardBase<CombatBehaviorContextBow,CombatBehaviorContextBase> > >::QInstance   bstsingleton.h:412
namespace f4m_14118ad70 {
extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
extern void BSTArrayBase_ctor(BSTArrayBase* base);
extern "C" int atexit_f(void (*function)());
void QInstance_10_destroy_instance();

// BSTArray<T> with the heap allocator.  src: shared header layout
struct SingletonArray_14118ad70 {
    SingletonArray_14118ad70() { BSTArrayHeapAllocator_ctor(&allocator); BSTArrayBase_ctor(&base); }
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// one-time initialization state: 0 = not started, 1 = in progress, 2 = done; shared between threads.  src: reasoned
extern volatile long DAT_145ad9da0;
extern uint32_t DAT_145ad9dc8;
extern SingletonArray_14118ad70 DAT_145ad9da8;

// src: reasoned name (thread-safe accessor of a function-static BSTArray singleton)
SingletonArray_14118ad70* GetSingletonArray_14118ad70()
{
    long state = DAT_145ad9da0;
    if (state != 2) {
        state = _InterlockedCompareExchange(&DAT_145ad9da0, 1, 0);
        if (state == 1) {
            uint32_t spins = 0;
            do {
                Sleep(spins < 10000 ? (++spins, 0) : 1);
                state = DAT_145ad9da0;
            } while (state == 1);
        }
    }
    if (!(DAT_145ad9dc8 & 1)) {
        DAT_145ad9dc8 |= 1;
        DAT_145ad9da8.SingletonArray_14118ad70::SingletonArray_14118ad70();
        atexit_f(QInstance_10_destroy_instance);
    }
    if (state == 0) {
        _mm_mfence();
        DAT_145ad9da0 = 2;
    }
    return &DAT_145ad9da8;
}
}   // namespace f4m_14118ad70

// @f4 0x14118ae50
// CombatBehaviorTreeCreateContextNode<CombatBehaviorContextBow>::SaveGame   combatbehaviortreenode.inl:357
namespace f4m_14118ae60 {
uint64_t CombatStaticBlackboard_SaveGame(uint64_t, uint64_t);
uint64_t BGSEquipIndex_SaveGame(uint64_t, uint64_t);
uint64_t CombatObjectT_Save(uint64_t, uint64_t);

uint64_t CombatBehaviorTreeCreateContextNode_SaveGame(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg2 + 0x120);
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg2);
    CombatStaticBlackboard_SaveGame((static_cast<uint64_t>(value1) + value2), arg3);
    BGSEquipIndex_SaveGame((static_cast<uint64_t>(value1) + value2) + 0x8, arg3);
    const uint64_t value5 = *reinterpret_cast<const uint64_t*>((static_cast<uint64_t>(value1) + value2));
    return CombatObjectT_Save(arg3, value5);
}
}   // namespace f4m_14118ae60

// @f4 0x14118aea0
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorBowAttack>::SaveGame   combatbehaviortreenode.inl:59
namespace f4m_14118aeb0 {
// src: RTTI (class key)
class BGSSaveGameBuffer {
};

// A save buffer for one form.  src: RTTI
class BGSSaveFormBuffer : public BGSSaveGameBuffer {
};

// src: RTTI (class key)
class BGSLoadGameBuffer;

// class key unknown (no RTTI)
class AITimeStamp {
public:
    // AITimeStamp::SaveGame  // src: modding community (Buffout 4 PDB)
    void AITimeStamp_SaveGame(BGSSaveGameBuffer* buffer);

    uint8_t data[0x8];  // src: reasoned (the gap to the next field)
};

// class key unknown (no RTTI)
class AITimer {
public:
    // AITimer::SaveGame  // src: modding community (Buffout 4 PDB)
    void AITimer_SaveGame(BGSSaveGameBuffer* buffer);

    uint8_t data[0x8];  // src: reasoned (the gap to the next field)
};

// A combat behavior's working memory: a byte stack of per-node data.  src: modding community (Buffout 4 PDB)
class CombatBehaviorStack {
public:
    uint8_t* buffer;
    uint32_t capacity;
    uint32_t size;
};

// One running behavior tree.  src: RTTI
class CombatBehaviorThread {
public:
    CombatBehaviorStack stack;
    uint8_t pad010[0x110];
    // Stack offset of the current node's object.  src: reasoned
    uint32_t objectOffset;

    template <class T>
    T* GetObject() { return reinterpret_cast<T*>(stack.buffer + objectOffset); }
};

// class key unknown (no RTTI)
class CombatBehaviorBowAttack {
public:
    AITimer aiTimer00;
    AITimeStamp aiTimeStamp08;
};

// The part of a behavior tree node that knows T.  src: RTTI
template <class T>
class CombatBehaviorTreeNodeObjectBase {
public:
    void SaveGame(CombatBehaviorThread* thread, BGSSaveFormBuffer* buffer);
};

// Saves the current CombatBehaviorBowAttack's state.  src: modding community (Buffout 4 PDB)
template <>
void CombatBehaviorTreeNodeObjectBase<CombatBehaviorBowAttack>::SaveGame(CombatBehaviorThread* thread, BGSSaveFormBuffer* buffer)
{
    CombatBehaviorBowAttack* object = thread->GetObject<CombatBehaviorBowAttack>();
    object->aiTimer00.AITimer_SaveGame(buffer);
    object->aiTimeStamp08.AITimeStamp_SaveGame(buffer);
}
}   // namespace f4m_14118aeb0

// @f4 0x14118aee0
// CombatStaticBlackboard<CombatBehaviorStaticBlackboardBase<CombatBehaviorContextBow,CombatBehaviorContextBase> >::SaveGame   combatblackboard.inl:623
namespace f4m_14118aef0 {
struct Stream {
    uint8_t field_00[0x14];
    uint32_t position;
};

struct Entry;

struct EntryVtable {
    void* slots_00[6];
    void (*write)(Entry* entry, Stream* stream, uintptr_t base);
};

struct Entry {
    EntryVtable* vtable;
    uint8_t field_08[8];
    uint32_t offset;
};

struct EntryList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    Entry** begin() { return static_cast<Entry**>(allocator.data); }
};

struct Owner;

EntryList* BSTSingletonImplicit_QInstance(Owner* owner);
void* BSFixedString_QString(void* object);
void BGSSaveGameBuffer_SaveString(Stream* stream, void* value, int flag);
uint32_t BGSSaveGameBuffer_StartVariableSizedValue(Stream* stream);
void BGSSaveGameBuffer_SaveVariableSizedValue(Stream* stream, uint32_t count);
void BGSSaveGameBuffer_SaveVariableSizedValue_2(Stream* stream, uint32_t size, uint32_t mark);

// Writes every entry of the owner's list to a stream, bracketed by its element count.
void CombatStaticBlackboard_SaveGame(Owner* owner, Stream* stream)
{
    EntryList* list = BSTSingletonImplicit_QInstance(owner);
    BGSSaveGameBuffer_SaveVariableSizedValue(stream, list->base.size);
    for (uint32_t index = 0; index < list->base.size; ++index) {
        Entry* entry = list->begin()[index];
        BGSSaveGameBuffer_SaveString(stream, BSFixedString_QString(&entry->field_08), 0);
        uint32_t mark = BGSSaveGameBuffer_StartVariableSizedValue(stream);
        uint32_t start = stream->position;
        entry->vtable->write(entry, stream, entry->offset + reinterpret_cast<uintptr_t>(owner));
        BGSSaveGameBuffer_SaveVariableSizedValue_2(stream, stream->position - start, mark);
    }
}
}   // namespace f4m_14118aef0

// @f4 0x14118afb0
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorBowAttack>::Update   combatbehaviortreenode.inl:38
namespace f4m_14118afc0 {
// A combat behavior thread: its object stack and the offset of the current frame.
struct BehaviorThread14118afc0 {
    char* stack;           // 000
    char pad008[0x118];
    uint32_t frameOffset;  // 120
};
// Run the node's behavior object (CombatBehaviorGroundAttack) in the given frame.
void CombatBehaviorBowAttack_Update(void* object);

// Stand-in for CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>.
struct BehaviorTreeNode14118afc0 {
    void CombatBehaviorTreeNodeObjectBase_Update(BehaviorThread14118afc0* thread);
};

// src: RTTI - CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>, virtual function slot 4:
// forward to the behavior object in the thread's current frame.
void BehaviorTreeNode14118afc0::CombatBehaviorTreeNodeObjectBase_Update(BehaviorThread14118afc0* thread)
{
    CombatBehaviorBowAttack_Update(thread->stack + thread->frameOffset);
}
}   // namespace f4m_14118afc0

// @f4 0x14118afc0
// CombatBehaviorTreeCreateContextNode<CombatBehaviorContextBow>::UpdateContext   combatbehaviortreenode.inl:271
namespace f4m_14118afd0 {
extern __declspec(thread) void* volatile CombatBehaviorController_pCurrentThread;
void CreateContextNode_Bow_SyncThreadSlot() { CombatBehaviorController_pCurrentThread = CombatBehaviorController_pCurrentThread; }
}   // namespace f4m_14118afd0

// @f4 0x14118aff0
// CombatBehaviorTreeCreateContextNode<CombatBehaviorContextBow>::Validate   combatbehaviortreenode.inl:319
namespace f4m_14118b000 {
// CombatBehaviorTreeCreateContextNode_Validate: whether the given object's 32-bit value at +0x20 is 1 (this object is not used).
// src: reasoned (name unknown)
struct Other_14118b000 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint32_t value;  // 20
};

struct Object_14118b000 {
    uint64_t unk00;  // 00

    bool CombatBehaviorTreeCreateContextNode_Validate(const Other_14118b000* a_other);
};

bool Object_14118b000::CombatBehaviorTreeCreateContextNode_Validate(const Other_14118b000* a_other)
{
    return a_other->value == 1;
}
}   // namespace f4m_14118b000

// @f4 0x14118b000
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorBowAttack>::Validate   combatbehaviortreenode.h:89
namespace f4m_14118b010 {
class CombatBehaviorBowAttack;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

bool CombatBehaviorAction_Validate(CombatBehaviorThread* thread);  // whether the thread's state (+0x20) is 0

// src: RTTI (slot 8 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorBowAttack>'s vtable); the function's name is not known. It answers whether the thread's state (+0x20) is 0.
bool CombatBehaviorTreeNodeObjectBase_Validate(CombatBehaviorTreeNodeObjectBase<CombatBehaviorBowAttack>* node, CombatBehaviorThread* thread)
{
    return CombatBehaviorAction_Validate(thread);
}
}   // namespace f4m_14118b010

// @f4 0x142abee70
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_142abee80 {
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
}   // namespace f4m_142abee80

// @f4 0x142abeea0
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_142abeeb0 {
extern unsigned char BSPointerHandleManager_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_HandleManagerLock()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_142abeeb0

// @f4 0x142abeeb0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_142abeec0 {
void atexit_f(void (*)());
void destroy_MaxKeyValue();

void init_MaxKeyValue()
{
    atexit_f(destroy_MaxKeyValue);
}
}   // namespace f4m_142abeec0

// @f4 0x142abeec0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_142abeed0 {
void atexit_f(void (*)());
void destroy_MaxKeyValue_2();

void init_MaxKeyValue_2()
{
    atexit_f(destroy_MaxKeyValue_2);
}
}   // namespace f4m_142abeed0

// @f4 0x142abeed0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits>    bsresourcestreamer.h:162
namespace f4m_142abeee0 {
void atexit_f(void (*)());
void destroy_MaxKeyValue_3();

void init_MaxKeyValue_3()
{
    atexit_f(destroy_MaxKeyValue_3);
}
}   // namespace f4m_142abeee0

// @f4 0x142abeee0
// `dynamic initializer for 'BowTree''   combatbehaviorrangedbow.cpp:55
namespace f4m_142abeef0 {
// The global behavior tree object built here; only its vtable pointer is touched directly.  src: RTTI
struct CombatBehaviorTreeBow {
    const void* const* vtable;
};

// the global tree instance
extern CombatBehaviorTreeBow BowTree_f;
// vtable of CombatBehaviorTreeBow (src: RTTI)
extern const void* const DAT_142d73fd0[];
// tree name "Bow"
extern const char DAT_142c6be74[];

// CombatBehaviorTree base constructor (tree name).
void CombatBehaviorTree_ctor(void* tree, const char* name);
// destroys the global tree at exit
extern void destroy_BowTree();
int atexit_f(void (*func)());

// src: RTTI + STRING "Bow": dynamic initializer of the global CombatBehaviorTreeBow
void InitCombatBehaviorTreeBow()
{
    CombatBehaviorTree_ctor(&BowTree_f, DAT_142c6be74);
    BowTree_f.vtable = DAT_142d73fd0;
    atexit_f(destroy_BowTree);
}
}   // namespace f4m_142abeef0

// @f4 0x142abef20
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_142abef30 {
extern float DEG_1_f;
extern float DEG_15_f;

// Derives one global setting from another at startup.
void init_DEG_15()
{
    DEG_15_f = DEG_1_f * 15.0f;
}
}   // namespace f4m_142abef30

// @f4 0x142abef40
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_142abef50 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_142abef50

// @f4 0x142abef60
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142abef70 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142abef70

// @f4 0x142abef70
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_142abef80 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

// Derives one global setting from another at startup.
void bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_142abef80

// @f4 0x142abef90
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_142abefa0 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_142abefa0

// @f4 0x142abefb0
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_142abefc0 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_142abefc0

// @f4 0x142abefd0
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_142abefe0 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_142abefe0

// @f4 0x142abeff0
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_142abf000 {
extern float fBS2HkScaleSC_f;
extern float vBS2HkScaleSC_f;
extern float DAT_145ad9d94;
extern float DAT_145ad9d98;

void bhkConvert_init_vBS2HkScaleSC()
{
	vBS2HkScaleSC_f = fBS2HkScaleSC_f;
	DAT_145ad9d94 = fBS2HkScaleSC_f;
	DAT_145ad9d98 = fBS2HkScaleSC_f;
}
}   // namespace f4m_142abf000

// @f4 0x142abf020
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_142abf030 {
extern float fHk2BSScaleSC;
extern float vHk2BSScaleSC_f;
extern float DAT_145ad9d84;
extern float DAT_145ad9d88;

void bhkConvert_init_vHk2BSScaleSC()
{
	vHk2BSScaleSC_f = fHk2BSScaleSC;
	DAT_145ad9d84 = fHk2BSScaleSC;
	DAT_145ad9d88 = fHk2BSScaleSC;
}
}   // namespace f4m_142abf030

// @f4 0x142bece50
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142bece60 {
// A handle-referenced object: the low 10 bits of refCount are the reference count; slot 1 deletes it.
struct HandleRefObject {
    virtual void Slot0();
    virtual void DeleteThis();
    long refCount;  // 08
};

// One entry of the global handle table.
struct HandleEntry {
    HandleRefObject* object;  // 00
    uint64_t data;            // 08
};

// The handle table: 0x200000 entries ending at 0x1458cd038.
extern HandleEntry DAT_1438cd038[0x200000];

// At exit: release every entry of the handle table, last to first.
void destroy_HandleEntries()
{
    int32_t i = 0x200000 - 1;
    HandleEntry* entry = DAT_1438cd038 + 0x200000;
    for (; i >= 0; --i)
    {
        --entry;
        HandleRefObject* object = entry->object;
        if (object != NULL && (_InterlockedDecrement(&object->refCount) & 0x3ff) == 0)
        {
            object->DeleteThis();
        }
    }
}
}   // namespace f4m_142bece60

// @f4 0x142beceb0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142becec0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue()
{
}
}   // namespace f4m_142becec0

// @f4 0x142becec0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142beced0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_2()
{
}
}   // namespace f4m_142beced0

// @f4 0x142beced0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTr
namespace f4m_142becee0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_3()
{
}
}   // namespace f4m_142becee0

// @f4 0x142becee0
// `dynamic atexit destructor for 'BowTree''
namespace f4m_142becef0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BowTree_f;
void CombatBehaviorTree_dtor(void *object);

void destroy_BowTree_2() { CombatBehaviorTree_dtor(&BowTree_f); }
}   // namespace f4m_142becef0

// @f4 0x142becef0
// `BSTSingletonImplicit<CombatStaticBlackboardMemberArray<CombatBehaviorStaticBlackboardBase<CombatBehaviorContextBow,CombatBehaviorContextBase> > >::QInstance'::`10'::`dynamic atexit destructor for 'in
namespace f4m_142becf00 {
// A global array: the heap block, then the count.  src: modding community (BSTArray layout)
struct GlobalArray {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;
};

extern GlobalArray DAT_145ad9da8;
void BSTArray_DestructItems(GlobalArray* array, uint32_t first, uint32_t count);
// The array halves' destructors.  src: BSTArray.h note
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Exit: destroys the elements, frees the block and tears the array down.
void QInstance_10_destroy_instance()
{
    if (DAT_145ad9da8.heap.data) {
        BSTArray_DestructItems(&DAT_145ad9da8, 0, DAT_145ad9da8.base.size);
        DAT_145ad9da8.heap.Deallocate();
        DAT_145ad9da8.base.size = 0;
    }
    BSTArrayBase_dtor(&DAT_145ad9da8.base);
    BSTArrayHeapAllocator_dtor(&DAT_145ad9da8.heap);
}
}   // namespace f4m_142becf00

// @f4 0x142becf50
// `CombatBehaviorTreeNodeObjectBase<CombatBehaviorBowAttack>::GetClassType'::`2'::`dynamic atexit destructor for 'type''
namespace f4m_142becf60 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145ad9dd0;
void BSFixedString_dtor(void *object);

void GetClassType_2_destroy_type() { BSFixedString_dtor(&DAT_145ad9dd0); }
}   // namespace f4m_142becf60
