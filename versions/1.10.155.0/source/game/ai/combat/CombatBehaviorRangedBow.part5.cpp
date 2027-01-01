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
