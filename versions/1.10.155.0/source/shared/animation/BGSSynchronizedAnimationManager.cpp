#include "f4_common.h"
#include <new>
#include <intrin.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "BSFixedString.h"
#include <atomic>
#include <stdint.h>
#include "TESObjectREFR.h"
#include "TESForm.h"
#include "NiRefObject.h"
#include "BSScrapArray.h"
#include "NiPoint3.h"
#include <xmmintrin.h>
#include <stdlib.h>
#include "MemoryManager.h"
#include <string.h>
#include <emmintrin.h>
#include <type_traits>

// @f4 0x14080be90
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_14080bea0 {
class RegistryItem;

// src: reasoned name. A singleton whose table at +0x200 receives registrations.
struct RegistryHost {
    char unk000[0x200];
    char table[1];  // 200
};

// src: reasoned name. A functor carrying the id under which items are registered.
struct RegistryKey {
    uint32_t id;  // 00
};

extern RegistryHost* DAT_1458cd0a0;  // the host singleton

void BSResource_Streamer_RescheduleEntry(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool lambda_3917b636_op_call(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        BSResource_Streamer_RescheduleEntry(DAT_1458cd0a0->table, entry, key->id);
    }
    return false;
}
}   // namespace f4m_14080bea0

// @f4 0x14080bee0
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_14080bef0 {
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
}   // namespace f4m_14080bef0

// @f4 0x14080dc50
// BGSSynchronizedAnimationInstance::Revert   bgssynchronizedanimationmanager.cpp:1211
namespace f4m_14080dc60 {
class AIProcess;
class Actor;

class TESForm {
public:
  virtual ~TESForm();
  void *sourceFiles;
  unsigned int formFlags;
  unsigned int formID;
  unsigned short inGameFormFlags;
  unsigned char formType;
};
class BSHandleRefObject {
public:
  virtual ~BSHandleRefObject();
  virtual void DeleteThis() throw();
  void IncRefCount() throw() { _InterlockedIncrement(&uiRefCount); }
  void DecRefCount() throw() {
    if ((_InterlockedDecrement(&uiRefCount) & 0x3ff) == 0)
      DeleteThis();
  }
  volatile long uiRefCount;
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {};
class Actor : public TESObjectREFR {
public:
  char actorData[0x300 - 0x30];
  AIProcess *currentProcess;
};

template <class T> class NiPointer {
public:
  NiPointer() throw() : m_pObject(0) {}
  ~NiPointer() throw() {
    if (m_pObject)
      m_pObject->DecRefCount();
  }
  NiPointer &operator=(T *apObject) throw() {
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
  T *operator->() const throw() { return m_pObject; }
  operator T *() const throw() { return m_pObject; }
  T *m_pObject;
};

template <unsigned IndexBits, unsigned AgeBits> class BSUntypedPointerHandle {
public:
  unsigned int iBits;
};
template <class T, class Handle> class BSPointerHandle : public Handle {};
template <class Handle> class BSPointerHandleManager {
public:
  struct Entry {
    unsigned int iHandleEntryBits;
    NiPointer<BSHandleRefObject> spPointer;
  };
};
class HandleManager : public BSPointerHandleManager<BSUntypedPointerHandle<21, 5> > {};
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry BSPointerHandleManager_HandleEntries[];

template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > &aHandle,
                              NiPointer<T> &spSmartPointerOut) throw();
};
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(
    BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > &aHandle, NiPointer<T> &spSmartPointerOut) throw() {
  const unsigned int iBits = aHandle.iBits;
  if (iBits) {
    const unsigned int iIndex = iBits & 0x1fffff;
    const unsigned int iAge = iBits & 0x3e00000;
    BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry &rEntry = BSPointerHandleManager_HandleEntries[iIndex];
    spSmartPointerOut = static_cast<T *>(rEntry.spPointer.m_pObject);
    if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        (spSmartPointerOut.m_pObject->uiRefCount >> 11) != iIndex) {
      aHandle.iBits = 0;
      spSmartPointerOut = 0;
    }
  } else {
    spSmartPointerOut = 0;
  }
  return spSmartPointerOut.m_pObject != 0;
}


extern void AIProcess_ResetDeferredKillStatus(AIProcess *self) throw();
extern void BGSSynchronizedAnimationInstance_RevertActorForSyncAnim(void *self, Actor &arActor) throw();
extern void BSTSmallArrayHeapAllocatorCore_Deallocate(void *self) throw();

struct CharacterData {
  char pad[0x108];
  BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hRef;
  char pad10c[0x142 - 0x10c];
  bool bInScene;
  char pad143[0x150 - 0x143];
};

template <class T> struct SceneArray : BSTArrayHeapAllocator, BSTArrayBase {
  T *entries() const { return static_cast<T *>(data); }
  T *begin() const {
    if (!size)
      return 0;
    return entries();
  }
  T *end() const {
    if (!size)
      return 0;
    return entries() + size;
  }
};

struct HandleSmallArray {
  unsigned capacity;
  unsigned pad4;
  void *data;
  unsigned size;
  void Clear() throw() {
    void *items = (capacity & 0x80000000u) ? static_cast<void *>(&data) : data;
    if (items) {
      BSTSmallArrayHeapAllocatorCore_Deallocate(this);
      size = 0;
    }
  }
};

class BGSSynchronizedAnimationInstance {
public:
  void Revert();
  void RevertActorForSyncAnim(Actor &arActor) throw();

  void *vtable;
  void *refCount;
  SceneArray<CharacterData> CurSceneCharactersA;
  HandleSmallArray AllSceneCharactersA;
  char pad[0xa0 - 0x40];
  unsigned uiCurrentNumCharactersInScene;
};

// src: PC_PDB_2019 0x14080dc60
void BGSSynchronizedAnimationInstance::Revert() {
  CharacterData *current = CurSceneCharactersA.begin();
  CharacterData *end = CurSceneCharactersA.end();
  for (; current != end; ++current) {
    if (current->bInScene) {
      NiPointer<TESObjectREFR> spRef;
      BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(current->hRef, spRef);
      if (spRef) {
        Actor *pActor = spRef->formType == 0x41 ? static_cast<Actor *>(spRef.m_pObject) : 0;
        if (pActor) {
          if (pActor->currentProcess)
            AIProcess_ResetDeferredKillStatus(pActor->currentProcess);
          RevertActorForSyncAnim(*pActor);
        }
      }
    }
  }
  if (uiCurrentNumCharactersInScene) {
    unsigned long long n = uiCurrentNumCharactersInScene;
    do {
      if (uiCurrentNumCharactersInScene)
        --uiCurrentNumCharactersInScene;
      --n;
    } while (n);
  }
  AllSceneCharactersA.Clear();
}
}   // namespace f4m_14080dc60

// @f4 0x14080f960
// BGSSynchronizedAnimationInstance::RevertActorForSyncAnim   bgssynchronizedanimationmanager.cpp:645
namespace f4m_14080f970 {
class TESObjectREFR;
template <unsigned Bits, unsigned Age> class BSUntypedPointerHandle {
  public:
    unsigned uiHandle;
};
template <class T, class H> class BSPointerHandle {
  public:
    H handle;
    BSPointerHandle(const BSPointerHandle &rhs) : handle(rhs.handle) {}
    bool operator==(const BSPointerHandle &rhs) const { return handle.uiHandle == rhs.handle.uiHandle; }
};
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> ObjectRefHandle;
class BSReadWriteLock {
  public:
    unsigned writer, state;
    void LockForWrite() throw();
    void UnlockWrite();
};
template <class T> struct WritePolicy {
    static void Lock(T &lock) { lock.LockForWrite(); }
    static void Unlock(T &lock) { lock.UnlockWrite(); }
};
struct SourceArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear() throw() {
        if (data) {
            Deallocate();
            size = 0;
        }
    }
};
struct __declspec(align(16)) CharacterData {
    float transforms[4][16];
    BSFixedString sEventName;
    ObjectRefHandle hRefr;
    SourceArray DeltaTransformSourceA;
    BSFixedString AnimationName;
    float LastFrameZTranslation, LastFrameZDelta;
    unsigned uiStoredCollisionGroup, CharacterStateType;
    bool bMarkComputed, bLead, bAddedToScene, bRemovedEarly, bFlaggedForEarlyRemoval, bForcedTo3rdPerson;
};
struct SceneArray {
    CharacterData *data;
    unsigned capacity, allocatorState, size;
};
class Actor;
class BGSSynchronizedAnimationInstance {
  public:
    char ownership[16];
    SceneArray CurSceneCharactersA;
    char AllSceneCharactersA[24];
    BSReadWriteLock CharacterALock;
    void RevertActorForSyncAnim(Actor &) throw();
};
struct ChangeRegistrationForTransformDelta {
    BGSSynchronizedAnimationInstance *instance;
    Actor *actor;
    bool add;
};
namespace AnimationSystemUtils {
template <class F> struct VisithkbGraphFunctor {
    F &functor;
};
} // namespace AnimationSystemUtils
class BSAnimationGraphManager {
  public:
    virtual ~BSAnimationGraphManager() throw();
    long refCount;
    template <class F> void ForEachAnimationGraph(F &) throw();
};
struct ManagerPtr {
    BSAnimationGraphManager *ptr;
    ManagerPtr() throw() : ptr(0) {}
    ~ManagerPtr() throw() {
        BSAnimationGraphManager *manager = ptr;
        if (manager && _InterlockedDecrement(&manager->refCount) == 0)
            delete manager;
    }
};
class IAnimationGraphManagerHolder {
  public:
    virtual void vf00();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual bool GetAnimationGraphManagerImpl(ManagerPtr &) const throw();
    bool GetAnimationGraphManager(ManagerPtr &out) const throw() { return GetAnimationGraphManagerImpl(out); }
};
class hknpBSWorld;
class CFilter {
  public:
    unsigned uiFilter;
};
class bhkNPCollisionObject {
  public:
    struct VTable {
        void *baseMethods[48];
        void (*SetCollisionFilterInfo)(bhkNPCollisionObject *, unsigned) throw();
    };
    VTable *vtable;
    void SetFilter(unsigned filter) throw() { vtable->SetCollisionFilterInfo(this, filter); }
    CFilter GetCollisionFilterInfo() const throw();
};
class bhkCharacterController : public bhkNPCollisionObject {
  public:
    char controllerState[0x300 - sizeof(bhkNPCollisionObject)];
    unsigned iFlags, eWantState;
    bool HasFlag(unsigned bit) const { return (static_cast<unsigned char>(iFlags >> bit) & 1) != 0; }
    char movementState[0x334 - 0x308];
    float fPitchAngle, fRollAngle;
};
class TESRace {
  public:
    char raceForm[0x1a0];
    unsigned flags;
    bool HasFlag(unsigned bit) const { return (static_cast<unsigned char>(flags >> bit) & 1) != 0; }
};
class AIProcess {
  public:
    unsigned char QCodeWeaponCulled() const throw();
    void SetProcessingForceEquip(bool) throw();
};
class TESObjectREFR {
  public:
    struct VTable {
        void *baseMethods[90];
        bool (*IsPlayerRef)(TESObjectREFR *) throw();
    };
    VTable *vtable;
    char referenceBases[0x48 - 8];
    IAnimationGraphManagerHolder animHolder;
    bool IsPlayerRef() throw() { return vtable->IsPlayerRef(this); }
    ObjectRefHandle GetHandle() throw();
};
class Actor : public TESObjectREFR {
  public:
    char referenceState[0x134 - sizeof(TESObjectREFR)];
    unsigned actorFlags;
    char actorState[0x300 - 0x138];
    AIProcess *currentProcess;
    char raceState[0x418 - 0x308];
    TESRace *race;
    void SetRagdollInstant(bool) throw();
    bhkCharacterController *GetCharController() const throw();
};
class PlayerCamera {
  public:
    void StopTempForced3rdPerson() throw();
};
extern Actor *TESObjectREFR_pPlayerRefr;
extern Actor *pPlayer;
extern PlayerCamera *DAT_1458ceb28;
extern __declspec(thread) bool bhkAutoWorldMark_UseEmptyMarks;
extern void Actor_EndDeferredKill(Actor *, bool) throw();
extern hknpBSWorld *bhkNPCollisionObject_GetWorld(const bhkNPCollisionObject *) throw();
extern void hknpBSWorld_markForWrite(const hknpBSWorld *) throw();
extern void hknpBSWorld_unmarkForWrite(const hknpBSWorld *) throw();
extern void hknpBSWorld_unmarkForRead(const hknpBSWorld *) throw();
struct WorldLock {
    enum Mode { Read, Write, None };
    hknpBSWorld *world;
    Mode mode;
    WorldLock(hknpBSWorld *p) throw() : world(p), mode(Write) {
        if (!bhkAutoWorldMark_UseEmptyMarks) {
            if (world)
                hknpBSWorld_markForWrite(world);
        } else {
            world = 0;
            mode = None;
        }
    }
    ~WorldLock() throw() {
        if (world) {
            if (mode == Read)
                hknpBSWorld_unmarkForRead(world);
            else
                hknpBSWorld_unmarkForWrite(world);
        }
    }
};

// src: PC_PDB_2019 0x14080f970
void BGSSynchronizedAnimationInstance::RevertActorForSyncAnim(Actor &arActor) throw() {
    BSAutoLock<BSReadWriteLock, WritePolicy> guard(CharacterALock);
    CharacterData *character = 0;
    for (unsigned i = 0; i < CurSceneCharactersA.size; ++i) {
        character = &CurSceneCharactersA.data[i];
        if (arActor.GetHandle() == character->hRefr)
            break;
    }
    arActor.SetRagdollInstant(false);
    if (character && character->bAddedToScene) {
        character->bAddedToScene = false;
        Actor_EndDeferredKill(&arActor, false);
        ChangeRegistrationForTransformDelta unregisterMoveFunctor = {this, &arActor, false};
        AnimationSystemUtils::VisithkbGraphFunctor<ChangeRegistrationForTransformDelta> hkbgraphVisitor = {
            unregisterMoveFunctor};
        {
            ManagerPtr manager;
            if (arActor.animHolder.GetAnimationGraphManager(manager))
                manager.ptr->ForEachAnimationGraph(hkbgraphVisitor);
        }
        character->DeltaTransformSourceA.Clear();
        if (bhkCharacterController *controller = arActor.GetCharController()) {
            WorldLock lock(bhkNPCollisionObject_GetWorld(controller));
            CFilter cfilter = controller->GetCollisionFilterInfo();
            cfilter.uiFilter = (cfilter.uiFilter & 0xffff) | (character->uiStoredCollisionGroup << 16);
            controller->SetFilter(cfilter.uiFilter);
            controller->eWantState = arActor.IsPlayerRef() ? 6 : 0;
            if (TESRace *race = arActor.race) {
                if (race->HasFlag(3))
                    controller->iFlags |= 1u << 25;
                else
                    controller->iFlags &= ~(1u << 25);
                if (race->HasFlag(4))
                    controller->iFlags |= 1u << 26;
                else
                    controller->iFlags &= ~(1u << 26);
            }
            if (!controller->HasFlag(25))
                controller->fPitchAngle = 0;
            if (!controller->HasFlag(26))
                controller->fRollAngle = 0;
        }
        if (&arActor == TESObjectREFR_pPlayerRefr) {
            if (character->bForcedTo3rdPerson)
                DAT_1458ceb28->StopTempForced3rdPerson();
            AIProcess *process = pPlayer->currentProcess;
            if (process && (process->QCodeWeaponCulled() & 2))
                process->SetProcessingForceEquip(true);
        }
        arActor.actorFlags &= ~(1u << 21);
    }
}
}   // namespace f4m_14080f970

// @f4 0x14080fc50
// BGSSynchronizedAnimationInstance::PrepareActorForSyncAnim   bgssynchronizedanimationmanager.cpp:632
namespace f4m_14080fc60 {
class DispatchInterface14080fc60_41 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual uint64_t Invoke(uint64_t) = 0;
};
class DispatchInterface14080fc60_6f {
public:

    virtual uint64_t Invoke(uint32_t) = 0;
};
uint64_t BSAnimationGraphManager_ForEachAnimationGraph(uint64_t, uint64_t);

void BGSSynchronizedAnimationInstance_PrepareActorForSyncAnim(uint64_t arg1, uint64_t arg2)
{
    struct LocalHelperState1 {
        uint64_t value1;
        uint64_t value2;
        uint8_t value3;
    };
    LocalHelperState1 localState1;
    uint64_t localState2;
    uint64_t localState3;
    *reinterpret_cast<uint32_t*>(arg2 + 0x43c) = (*reinterpret_cast<const uint32_t*>(arg2 + 0x43c) | 0x800000);
    localState1.value1 = arg1;
    localState1.value2 = arg2;
    localState3 = reinterpret_cast<uintptr_t>(&localState1);
    localState1.value3 = 1;
    localState2 = 0;
    const uint64_t callResult651 = reinterpret_cast<DispatchInterface14080fc60_41*>(arg2 + 0x48)->Invoke(reinterpret_cast<uintptr_t>(&localState2));
    if (!(static_cast<uint8_t>(callResult651) == 0)) {
        const uint64_t value721 = localState2;
        BSAnimationGraphManager_ForEachAnimationGraph(value721, reinterpret_cast<uintptr_t>(&localState3));
    }
    const uint64_t value871 = localState2;
    if (!(value871 == 0)) {
        const uint32_t atomicValue971 = static_cast<uint32_t>(reinterpret_cast<std::atomic<uint32_t>*>(value871 + 0x8)->fetch_sub(1) - 1);
        if (!(atomicValue971 != 0)) {
            const uint64_t value1031 = *reinterpret_cast<const uint64_t*>(value871);
            reinterpret_cast<DispatchInterface14080fc60_6f*>(value871)->Invoke(1);
        }
    }
    *reinterpret_cast<uint32_t*>(arg2 + 0x134) = (*reinterpret_cast<const uint32_t*>(arg2 + 0x134) | 0x200000);
}
}   // namespace f4m_14080fc60

// @f4 0x14080ff60
// BGSSynchronizedAnimationInstance::FlagActorForEarlyExit   bgssynchronizedanimationmanager.cpp:2279
namespace f4m_14080ff70 {
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle {
public:
    uint32_t m_uiHandle;
};

// A handle to a reference of a given class.
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {
public:
    template <class U>
    bool operator==(const BSPointerHandle<U, Handle>& akOther) const { return this->m_uiHandle == akOther.m_uiHandle; }
};

class TESObjectREFR {
public:
    BSPointerHandle<TESObjectREFR> GetHandle();
};

class Actor : public TESObjectREFR {
};

template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    T* begin()
    {
        T* pResult = 0;
        if (size) {
            pResult = static_cast<T*>(data);
        }
        return pResult;
    }
    T* end()
    {
        T* pResult = 0;
        if (size) {
            pResult = static_cast<T*>(data) + size;
        }
        return pResult;
    }
};

// A set of actors playing one synchronized animation.
class BGSSynchronizedAnimationInstance {
public:
    // One actor taking part.
    struct ActorSyncInfo {
        char unk000[0x108];
        BSPointerHandle<Actor> hActor;
        char unk10C[0x38];
        bool bEarlyExit;
        char unk145[0xB];
    };

    void FlagActorForEarlyExit(Actor& arActor);

    uint64_t unk00;
    uint64_t unk08;
    BSTArray<ActorSyncInfo> m_Actors;
};

// src: PC_PDB_2019 0x14080ff70
void BGSSynchronizedAnimationInstance::FlagActorForEarlyExit(Actor& arActor)
{
    ActorSyncInfo* pIter = m_Actors.begin();
    ActorSyncInfo* pEnd = m_Actors.end();
    for (; pIter != pEnd; ++pIter) {
        if (arActor.GetHandle() == pIter->hActor) {
            pIter->bEarlyExit = true;
            break;
        }
    }
}
}   // namespace f4m_14080ff70

// @f4 0x14080fff0
// BGSSynchronizedAnimationInstance::IsActorFlaggedforEarlyExit   bgssynchronizedanimationmanager.cpp:2292
namespace f4m_140810000 {
// addr: 0x140810000
// src: reasoned from disassembly, names from PC_PDB_2019 0x140810000
// BGSSynchronizedAnimationInstance::IsActorFlaggedforEarlyExit(arActor)

class TESObjectREFR_140810000;

struct ActorHandle_140810000 {
    uint32_t handle;
};

ActorHandle_140810000* TESObjectREFR_GetHandle(TESObjectREFR_140810000* ref, ActorHandle_140810000* out);

// One synchronized actor record.
struct SyncActor_140810000 {
    char pad0[0x108];
    ActorHandle_140810000 actorHandle;
    char pad10c[0x144 - 0x10c];
    bool earlyExit;
    char pad145[0x150 - 0x145];
};

struct BGSSynchronizedAnimationInstance_140810000 {
    char pad0[0x10];
    SyncActor_140810000* actorsData;
    uint32_t actorsCapacity;
    char pad1c[4];
    uint32_t actorsSize;
};

// Finds the record of arActor and returns its early-exit flag; false if absent.
bool BGSSynchronizedAnimationInstance_IsActorFlaggedforEarlyExit(BGSSynchronizedAnimationInstance_140810000* self, TESObjectREFR_140810000* arActor)
{
    SyncActor_140810000* last = 0;
    SyncActor_140810000* it = 0;
    uint32_t count = self->actorsSize;
    if (count) {
        it = self->actorsData;
        last = it + count;
    }
    bool result = false;
    for (; it != last; ++it) {
        ActorHandle_140810000 handle;
        if (TESObjectREFR_GetHandle(arActor, &handle)->handle == it->actorHandle.handle) {
            result = it->earlyExit;
            break;
        }
    }
    return result;
}
}   // namespace f4m_140810000

// @f4 0x1408101f0
// BGSSynchronizedAnimationInstance::characterFailedSceneImpl   bgssynchronizedanimationmanager.cpp:942
namespace f4m_140810200 {
struct BSReadWriteLock_140810200
{
    void BSReadWriteLock_LockForRead() throw();     // LockForWrite
    void BSReadWriteLock_UnlockRead() throw();     // UnlockWrite

    uint32_t writerThread;
    volatile uint32_t lockCount;
};

struct BSAutoWriteLock_140810200
{
    explicit BSAutoWriteLock_140810200(BSReadWriteLock_140810200* lock) throw() : lock(lock) { lock->BSReadWriteLock_LockForRead(); }
    ~BSAutoWriteLock_140810200() throw()
    {
        if (lock)
            lock->BSReadWriteLock_UnlockRead();
    }

    BSReadWriteLock_140810200* lock;
};

struct Entry_140810200
{
    char pad00[0x108];
    uint32_t key;                     // 0x108
    char pad10c[0x150 - 0x10c];
};

struct State_140810200
{
    char pad00[0x40];
    uint32_t flag;                    // 0x40
};

void Actor_SetAttackState(void* a, uint32_t b, int c) throw();
void VATS_QuitVATSPlayback(void* a, int b, int c, int d) throw();

extern uint32_t hPlayer;
extern State_140810200* DAT_1458e2a30;
extern uint32_t BGSEquipIndex_DEFAULT;
extern void* pPlayer;

struct Owner_140810200
{
    char pad00[0x10];
    Entry_140810200* entries;         // 0x10
    char pad18[8];
    uint32_t count;                   // 0x20
    char pad24[0x40 - 0x24];
    BSReadWriteLock_140810200 lock;   // 0x40

    Entry_140810200* begin() const { return count == 0 ? 0 : entries; }
    Entry_140810200* end() const { return count == 0 ? 0 : entries + count; }
    void BGSSynchronizedAnimationInstance_characterFailedSceneImpl();
};

void Owner_140810200::BGSSynchronizedAnimationInstance_characterFailedSceneImpl()
{
    BSAutoWriteLock_140810200 guard(&lock);
    Entry_140810200* it = begin();
    Entry_140810200* last = end();
    for (; it != last; ++it)
    {
        if (it->key == hPlayer && DAT_1458e2a30->flag != 0)
        {
            Actor_SetAttackState(pPlayer, BGSEquipIndex_DEFAULT, 0);
            VATS_QuitVATSPlayback(DAT_1458e2a30, 0, 0, 0);
            break;
        }
    }
}
}   // namespace f4m_140810200

// @f4 0x140810ee0
// BGSSynchronizedAnimationManager::InspectAction   bgssynchronizedanimationmanager.cpp:2170
namespace f4m_140810ef0 {
// src: PC_PDB_2019 0x140810ef0
class BSFixedString {
public:
    BSFixedString() throw();
    BSFixedString& operator=(const BSFixedString& o) throw();
    ~BSFixedString() throw();
    unsigned int QLength() const throw();
    const char* pData;
};
struct VATS_x { char pad[0x40]; int f40; };
extern VATS_x* DAT_1458e2a30;           // src: reasoned
extern TESObjectREFR* TESObjectREFR_pPlayerRefr;    // src: reasoned
bool GetMatchingSyncEvent(const TESObjectREFR* a, const BSFixedString& b, const TESObjectREFR* c, BSFixedString& out) throw();
class ActionInput_x {
public:
    void* pad0;
    TESObjectREFR* akSource;
    TESObjectREFR* akTarget;
    char pad1[0x28 - 0x18];
    BSFixedString name28;
    BSFixedString name30;
};
class BGSActionData : public ActionInput_x {
public:
    bool BGSSynchronizedAnimationManager_InspectAction();
};
bool BGSSynchronizedAnimationManager_InspectAction(void* self, BGSActionData* arData)
{
    bool ok = true;
    TESObjectREFR* t = arData->akTarget;
    if (t) {
        TESObjectREFR* ref = t->cFormType == 0x41 ? t : 0;
        if (ref) {
            if (!arData->name30.QLength()) {
                if (arData->name28.QLength()) {
                    if ((DAT_1458e2a30 && DAT_1458e2a30->f40 == 0) || arData->akTarget != TESObjectREFR_pPlayerRefr) {
                        BSFixedString eventFoundName;
                        if (GetMatchingSyncEvent(arData->akSource, arData->name28, arData->akTarget, eventFoundName)) {
                            if (!eventFoundName.QLength())
                                ok = false;
                        }
                        arData->name30 = eventFoundName;
                    }
                }
            }
        }
    }
    return ok;
}
}   // namespace f4m_140810ef0

// @f4 0x1408113c0
// BGSSynchronizedAnimationManager::PostEvaluateAction   bgssynchronizedanimationmanager.cpp:2131
namespace f4m_1408113d0 {
// src: RTTI
class BSHandleRefObject : public NiRefObject
{
public:
    bool HasReferences() const
    {
        const unsigned int refCountMask = 0x3ff;
        return (GetRefCount() & refCountMask) != 0;
    }
};

// src: modding community
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
};

// src: PC_PDB_2019, handle types in the CreateHandle signature
template <unsigned int IndexBits, unsigned int AgeShift>
class BSUntypedPointerHandle
{
public:
    unsigned int iHandle;
};

template <class T, class Handle>
class BSPointerHandle : public Handle
{
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& other) : Handle(other) {}
};

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;

extern unsigned int BSUntypedPointerHandle_hNull;

class HandleManager;

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static ObjectRefHandle CreateHandle(T* reference);

    static ObjectRefHandle GetHandle(T* reference)
    {
        ObjectRefHandle handle;
        if (reference && !reference->HasReferences())
        {
            handle.iHandle = BSUntypedPointerHandle_hNull;
        }
        else
        {
            ObjectRefHandle created = CreateHandle(reference);
            handle.iHandle = created.iHandle;
        }
        return handle;
    }
};

// src: PC_PDB_2019 0x14080ce90 and 0x14080fe60
class BGSSynchronizedAnimationInstance
{
public:
    // Q14: These entry points receive an indirect handle copy. Keep the search copy across calls.
    bool BGSSynchronizedAnimationInstance_ContainsCharacterRefr(const ObjectRefHandle& character, bool includeTarget);
    void BGSSynchronizedAnimationInstance_SwitchPlayerPerspective(const ObjectRefHandle& character);
};

// src: PC_PDB_2019, CurrentSynchAnimA element type
struct BSTSmartPointerIntrusiveRefCount;

template <class T, class RefCountPolicy>
class BSTSmartPointer
{
public:
    T* operator->() const { return pointer; }

private:
    T* pointer;
};

// src: RTTI for ActionInput, reasoned name for the acting reference
class ActionInput
{
public:
    virtual ~ActionInput();

    TESObjectREFR* source;
};

// src: PC_PDB_2019, first base of BGSActionData
class BGSActionData : public ActionInput
{
};

// src: PC_PDB_2019, iterator type and array bases
template <class T>
class BSTArrayIterator
{
public:
    BSTArrayIterator() {}
    explicit BSTArrayIterator(T* item) : item(item) {}
    bool operator!=(const BSTArrayIterator& other) const { return item != other.item; }
    void operator++() { ++item; }
    T& operator*() const { return *item; }

    T* item;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    typedef BSTArrayIterator<T> iterator;

    iterator begin()
    {
        return iterator(size == 0 ? 0 : static_cast<T*>(data));
    }

    iterator end()
    {
        return iterator(size == 0 ? 0 : static_cast<T*>(data) + size);
    }
};

// src: PC_PDB_2019, manager bases
class AnimationDataSetupEvent;
class AnimationDataCleanupEvent;

template <class Event>
class BSTEventSink
{
public:
    virtual ~BSTEventSink();
};

class BSTSingletonSDMOpStaticBuffer;

template <class T, class SingletonPolicy>
class BSTSingletonSDM
{
    bool initialized;
};

// src: PC_PDB_2019, manager layout
class BGSSynchronizedAnimationManager :
    public BSTEventSink<AnimationDataSetupEvent>,
    public BSTEventSink<AnimationDataCleanupEvent>,
    public BSTSingletonSDM<BGSSynchronizedAnimationManager, BSTSingletonSDMOpStaticBuffer>
{
public:
    void PostEvaluateAction(BGSActionData& arData, bool aTargetEventSucceeded);

private:
    typedef BSTArray<BSTSmartPointer<BGSSynchronizedAnimationInstance, BSTSmartPointerIntrusiveRefCount>,
        BSTArrayHeapAllocator> AnimationArray;
    AnimationArray CurrentSynchAnimA;
};

// src: PC_PDB_2019 0x1408113d0
void BGSSynchronizedAnimationManager::PostEvaluateAction(BGSActionData& arData, bool aTargetEventSucceeded)
{
    if (!aTargetEventSucceeded)
    {
        ObjectRefHandle href =
            BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetHandle(arData.source);
        AnimationArray::iterator animation = CurrentSynchAnimA.begin(), end = CurrentSynchAnimA.end();
        if (animation != end)
        {
            ObjectRefHandle character(href);
            do
            {
                if ((*animation)->BGSSynchronizedAnimationInstance_ContainsCharacterRefr(character, false))
                {
                    // Q14: Refresh the argument copy for SwitchPlayerPerspective.
                    (*animation)->BGSSynchronizedAnimationInstance_SwitchPlayerPerspective(character = href);
                    break;
                }
                ++animation;
            } while (animation != end);
        }
    }
}
}   // namespace f4m_1408113d0

// @f4 0x140811860
// BGSSynchronizedAnimationManager::IsReferenceInSynchronizedScene   bgssynchronizedanimationmanager.cpp:2242
namespace f4m_140811870 {
struct TableLock {
    void BSReadWriteLock_LockForRead();
    void BSReadWriteLock_UnlockRead();
};

struct TableLockGuard {
    TableLockGuard(TableLock* l) : lock(l) { lock->BSReadWriteLock_LockForRead(); }
    void Release()
    {
        if (lock)
            lock->BSReadWriteLock_UnlockRead();
    }
    TableLock* lock;
};

struct Child {
};

struct Key {
    Key(uint32_t v) : value(v) {}
    uint32_t value;
};

bool BGSSynchronizedAnimationInstance_ContainsCharacterRefr(Child* child, const Key& key, bool flag);

template <class T>
struct PtrArray : BSTArrayHeapAllocator, BSTArrayBase
{
    struct iterator
    {
        T** ptr;
        iterator(T** p) : ptr(p) {}
        T* operator*() const { return *ptr; }
        iterator& operator++() { ++ptr; return *this; }
        bool operator!=(const iterator& other) const { return ptr != other.ptr; }
    };

    iterator begin() { return iterator(size == 0 ? 0 : static_cast<T**>(data)); }
    iterator end() { return iterator(size == 0 ? 0 : static_cast<T**>(data) + size); }
};

class Owner {
public:
    bool BGSSynchronizedAnimationManager_IsReferenceInSynchronizedScene(const uint32_t* wanted);

    uint8_t unk00[0x18];
    PtrArray<Child> children;
    TableLock lock;
};

bool Owner::BGSSynchronizedAnimationManager_IsReferenceInSynchronizedScene(const uint32_t* wanted)
{
    TableLockGuard guard(&lock);
    bool found = false;
    PtrArray<Child>::iterator it = children.begin();
    PtrArray<Child>::iterator last = children.end();
    for (; it != last; ++it) {
        Key key(*wanted);
        found = BGSSynchronizedAnimationInstance_ContainsCharacterRefr(*it, key, false);
        if (found)
            break;
    }
    guard.Release();
    return found;
}
}   // namespace f4m_140811870

// @f4 0x140811af0
// BGSSynchronizedAnimationManager::AreReferencesInSameScene   bgssynchronizedanimationmanager.cpp:2340
namespace f4m_140811b00 {
void BSTArrayBase_ctor(BSTArrayBase* base);
void BSTArrayBase_dtor(BSTArrayBase* base);

struct IDScrapArray
{
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;

    uint32_t* GetData() const { return static_cast<uint32_t*>(allocator.data); }
};

struct LinkedIDSource
{
    void BGSSynchronizedAnimationManager_FindSceneCharacters(const uint32_t& key, IDScrapArray& results);
    bool BGSSynchronizedAnimationManager_AreReferencesInSameScene(const uint32_t& key, const uint32_t& value);
};

bool LinkedIDSource::BGSSynchronizedAnimationManager_AreReferencesInSameScene(const uint32_t& key, const uint32_t& value)
{
    IDScrapArray results;
    results.allocator.heap = 0;
    results.allocator.data = 0;
    results.allocator.capacity = 0;
    BSTArrayBase_ctor(&results.base);
    uint32_t id = key;
    BGSSynchronizedAnimationManager_FindSceneCharacters(id, results);
    uint32_t index = 0xFFFFFFFF;
    uint32_t count = results.base.size;
    for (uint32_t i = 0; i < count && index == 0xFFFFFFFF; ++i)
    {
        if (results.GetData()[i] == value)
            index = i;
    }
    bool found = index != 0xFFFFFFFF;
    if (results.allocator.data)
    {
        results.allocator.Deallocate();
        results.base.size = 0;
    }
    BSTArrayBase_dtor(&results.base);
    return found;
}
}   // namespace f4m_140811b00

// @f4 0x140812320
// BGSSynchronizedAnimationManager::Revert   bgssynchronizedanimationmanager.cpp:2521
namespace f4m_140812330 {
struct BSReadWriteLock {
    uint64_t unk00;
    uint64_t unk08;
};

void BSReadWriteLock_LockForRead(BSReadWriteLock* lock) throw();
void BSReadWriteLock_UnlockRead(BSReadWriteLock* lock) throw();

struct BSReadLocker {
    BSReadLocker(BSReadWriteLock* lock) : lock(lock)
    {
        BSReadWriteLock_LockForRead(lock);
    }
    ~BSReadLocker()
    {
        if (lock) {
            BSReadWriteLock_UnlockRead(lock);
        }
    }
    BSReadWriteLock* lock;
};

class BGSSynchronizedAnimationInstance {
public:
    void Revert() throw();
};

template <class T>
struct BSTArrayIterator_140812330 {
    T* pCurr;
};

template <class T, class Allocator>
class BSTArray_140812330 : public Allocator, public BSTArrayBase
{
public:
    T* begin() { T* r = 0; if (size) r = (T*)data; return r; }
    T* end() { T* r = 0; if (size) r = (T*)data + size; return r; }
};

class BGSSynchronizedAnimationManager {
public:
    void Revert();
    void ProcessesScenes() throw();

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    BSTArray_140812330<BGSSynchronizedAnimationInstance*, BSTArrayHeapAllocator> CurrentSynchAnimA;
    BSReadWriteLock SynchAnimALock;
    int AtomicSyncLock;
    uint32_t unk3C;
    uint64_t InternalsLock;
};

// src: PC_PDB_2019 0x140812330
void BGSSynchronizedAnimationManager::Revert()
{
    {
        BSReadLocker locker(&SynchAnimALock);
        BSTArrayIterator_140812330<BGSSynchronizedAnimationInstance*> it = { CurrentSynchAnimA.begin() };
        BGSSynchronizedAnimationInstance** last = CurrentSynchAnimA.end();
        for (; it.pCurr != last; ++it.pCurr)
            (*it.pCurr)->Revert();
    }
    ProcessesScenes();
}
}   // namespace f4m_140812330

// @f4 0x1408123a0
// BGSSynchronizedAnimationManager::SceneEventData::SceneEventData   bgssynchronizedanimationmanager.cpp:2644
namespace f4m_1408123b0 {
void BSFixedString_ctor(BSFixedString* result, const BSFixedString& source);

class NiPoint4
{
public:
    __m128 m_pt;
};

class NiMatrix3
{
public:
    NiPoint4 m_pEntry[3];
};

class NiTransform
{
public:
    NiMatrix3 m_Rotate;
    NiPoint3 m_Translate;
    float m_fScale;
};

namespace BGSSynchronizedAnimationManager
{
struct SceneEventData
{
    SceneEventData(const NiTransform& arOffset, unsigned int auiLinkCRC, const BSFixedString& arBehaviorGraphName);

    NiTransform Offset;
    unsigned int uiLinkCRC;
    BSFixedString BehaviorGraphName;
};

// src: PC_PDB_2019 0x1408123b0
SceneEventData::SceneEventData(const NiTransform& arOffset, unsigned int auiLinkCRC, const BSFixedString& arBehaviorGraphName)
{
    __m128 value = _mm_load_ps((const float*)&arOffset.m_Rotate.m_pEntry[0]);
    _mm_store_ps((float*)&Offset.m_Rotate.m_pEntry[0], value);
    value = _mm_load_ps((const float*)&arOffset.m_Rotate.m_pEntry[1]);
    _mm_store_ps((float*)&Offset.m_Rotate.m_pEntry[1], value);
    value = _mm_load_ps((const float*)&arOffset.m_Rotate.m_pEntry[2]);
    _mm_store_ps((float*)&Offset.m_Rotate.m_pEntry[2], value);
    Offset.m_fScale = 1.0f;
    value = _mm_load_ps((const float*)&arOffset.m_Translate);
    _mm_store_ps((float*)&Offset.m_Translate, value);
    uiLinkCRC = auiLinkCRC;
    BSFixedString_ctor(&BehaviorGraphName, arBehaviorGraphName);
}
}
}   // namespace f4m_1408123b0

// @f4 0x1408123f0
// BGSSynchronizedAnimationManager::SceneEventData::SceneEventData   bgssynchronizedanimationmanager.cpp:2647
namespace f4m_140812400 {
class BSFixedString
{
public:
    BSFixedString();
    BSFixedString(const BSFixedString&);
    ~BSFixedString();

private:
    const char* data;
};

class NiMatrix3
{
public:
    NiMatrix3(const NiMatrix3& other)
    {
        _mm_store_ps(rows[0].m128_f32, _mm_load_ps(other.rows[0].m128_f32));
        _mm_store_ps(rows[1].m128_f32, _mm_load_ps(other.rows[1].m128_f32));
        _mm_store_ps(rows[2].m128_f32, _mm_load_ps(other.rows[2].m128_f32));
    }

    __m128 rows[3];
};

class NiTransform
{
public:
    NiTransform(const NiTransform& other) : rotation(other.rotation), scale(1.0f)
    {
        // Translation and scale share the last SIMD lane group.
        _mm_store_ps(&translation.x, _mm_load_ps(&other.translation.x));
    }

    NiMatrix3 rotation;
    NiPoint3 translation;
    float scale;
};

extern const NiTransform NiTransform_IDENTITY; // NiTransform::IDENTITY.

class BGSSynchronizedAnimationManager
{
public:
    struct SceneEventData
    {
        SceneEventData();

        NiTransform transform;
        unsigned int eventFlags;
        BSFixedString eventName;
    };
};

// src: PDB 1.10.155
BGSSynchronizedAnimationManager::SceneEventData::SceneEventData()
    : transform(NiTransform_IDENTITY), eventFlags(0), eventName()
{}
}   // namespace f4m_140812400

// @f4 0x140812780
// BGSSynchronizedAnimationManager::ClearAllSyncAnimData   bgssynchronizedanimationmanager.cpp:2579
namespace f4m_140812790 {
struct Slot_140812790 {
    void* key;
    void* value;
    Slot_140812790* next;
};

void BSTScatterTableKernel_NoOpFunctor(Slot_140812790* slot, void** value);
void BSTScatterTableKernel_NoOpFunctor_2(Slot_140812790* slot, void** value);

extern uint32_t DAT_14374bb7c;
extern uint32_t DAT_14374bb80;
extern uint32_t DAT_14374bb84;
extern Slot_140812790* DAT_14374bb98;
struct Table_140812790 {
    uint32_t unk00;
    uint32_t count;
    uint32_t limit;
    uint32_t unk0c;
    uint64_t unk10;
    uint64_t unk18;
    Slot_140812790* slots;
};

extern Table_140812790 DAT_14374bba8;

void BGSSynchronizedAnimationManager_ClearAllSyncAnimData()
{
    Slot_140812790* slot = DAT_14374bb98;
    if (slot != nullptr)
    {
        uint32_t remaining = DAT_14374bb7c;
        while (remaining--)
        {
            if (slot->next != nullptr)
            {
                BSTScatterTableKernel_NoOpFunctor(slot, &slot->value);
                slot->next = nullptr;
            }
            ++slot;
        }
    }
    else
    {
        DAT_14374bb7c = 0;
    }
    DAT_14374bb80 = DAT_14374bb7c;
    DAT_14374bb84 = DAT_14374bb7c;

    slot = DAT_14374bba8.slots;
    if (slot != nullptr)
    {
        uint32_t remaining = DAT_14374bba8.count;
        while (remaining--)
        {
            if (slot->next != nullptr)
            {
                BSTScatterTableKernel_NoOpFunctor_2(slot, &slot->value);
                slot->next = nullptr;
            }
            ++slot;
        }
    }
    else
    {
        DAT_14374bba8.count = 0;
        DAT_14374bba8.limit = 0;
    }
    DAT_14374bba8.limit = DAT_14374bba8.count;
    DAT_14374bba8.unk0c = DAT_14374bba8.count;
}
}   // namespace f4m_140812790

// @f4 0x140812890
// BGSSynchronizedAnimationManager::ProcessEvent   bgssynchronizedanimationmanager.cpp:2587
namespace f4m_1408128a0 {
struct AnimationKey {
    const char* name;
    uint32_t hash;
};

struct AnimationMap;

struct AnimationRegistry {
    char base[0x100];
    char animationMap[8];
};

struct SynchronizedAnimationManager {
    char base[0x38];
    uint32_t pendingCount;
};

extern AnimationRegistry* DAT_1438ccfd0;
extern void BSResource_ID_ctor(AnimationKey*, const char*);
extern void BSResource_EntryDBBase_DirectoryForEachStream(void*, uint32_t, AnimationKey**);

int BGSSynchronizedAnimationManager_ProcessEvent(SynchronizedAnimationManager* manager)
{
    AnimationKey key;
    BSResource_ID_ctor(&key, "Meshes\\AnimTextData\\SyncAnimData\\");

    AnimationKey value;
    BSResource_ID_ctor(&value, "DirList.txt");

    manager->pendingCount = 0;
    AnimationKey* entry = &value;
    BSResource_EntryDBBase_DirectoryForEachStream(DAT_1438ccfd0->animationMap, key.hash, &entry);
    return 0;
}
}   // namespace f4m_1408128a0

// @f4 0x140812900
// BGSSynchronizedAnimationManager::ProcessEvent   bgssynchronizedanimationmanager.cpp:2631
namespace f4m_140812910 {
// BGSSynchronizedAnimationManager_ProcessEvent_2: 20 bytes.
// Adjustor forwarder on BGSSynchronizedAnimationManager (src: RTTI): the
// incoming pointer addresses a subobject 8 bytes into the object, so it is
// stepped back to the object start before the call. Always returns 0.

struct BGSSynchronizedAnimationManager;

void BGSSynchronizedAnimationManager_ClearAllSyncAnimData(BGSSynchronizedAnimationManager* object);

int BGSSynchronizedAnimationManager_ProcessEvent_2(BGSSynchronizedAnimationManager* object)
{
    BGSSynchronizedAnimationManager_ClearAllSyncAnimData(reinterpret_cast<BGSSynchronizedAnimationManager*>(reinterpret_cast<char*>(object) - 8));
    return 0;
}
}   // namespace f4m_140812910

// @f4 0x140812990
// SynchronizedAnimationSingleton::KillSDM   bgssynchronizedanimationmanager.cpp:2658
namespace f4m_1408129a0 {
struct LazyStatic;
struct LazyResult;

// src: reasoned name. Any object with a virtual destructor in vtable slot 0.
struct VirtualDestructible {
    virtual ~VirtualDestructible();
};

extern LazyResult* DAT_145a588f0;  // the cached result
extern void* ISynchronizedAnimationSingleton_pInstance;        // a pointer cleared with it

// src: reasoned name (one instance of a lazy-static teardown, the partner of the initializer that fills
// DAT_145a588f0). Clears the companion pointer, then destroys the cached result (without freeing it) and forgets it.
void SynchronizedAnimationSingleton_KillSDM()
{
    LazyResult* result = DAT_145a588f0;
    ISynchronizedAnimationSingleton_pInstance = 0;
    if (result) {
        reinterpret_cast<VirtualDestructible*>(result)->~VirtualDestructible();
        DAT_145a588f0 = 0;
    }
}
}   // namespace f4m_1408129a0

// @f4 0x1408129d0
// SynchronizedAnimationSingleton::SynchronizedAnimationCallbackImpl   bgssynchronizedanimationmanager.cpp:2667
namespace f4m_1408129e0 {
// Does nothing (an empty override or callback).
void SynchronizedAnimationSingleton_SynchronizedAnimationCallbackImpl()
{
}
}   // namespace f4m_1408129e0

// @f4 0x1408129e0
// <lambda_501a4118747af68bacf2e946c4b307ca>::<lambda_501a4118747af68bacf2e946c4b307ca>   aiprocess.h:1380
namespace f4m_1408129f0 {
// Handle wrapping one pointer.
struct PointerHandle
{
    void* pointer;

    PointerHandle* lambda_501a4118_ctor(void* value);
};

// Constructor: stores the wrapped pointer.
PointerHandle* PointerHandle::lambda_501a4118_ctor(void* value)
{
    pointer = value;
    return this;
}
}   // namespace f4m_1408129f0

// @f4 0x1408129f0
// <lambda_501a4118747af68bacf2e946c4b307ca>::operator()   aiprocess.h:1380
namespace f4m_140812a00 {
class VisitedItem;

void BSTArray_Add(VisitedItem* item);  // handles one item

// src: reasoned name (one instance of a visitor template). Hands the item to its handler and asks for the next.
uint32_t lambda_501a4118_op_call(VisitedItem* const& item)
{
    BSTArray_Add(item);
    return 1;
}
}   // namespace f4m_140812a00

// @f4 0x140812a20
// <lambda_f6b294cdd0da4911cee52943d6fb1b8a>::operator()   aiprocess.h:1395
namespace f4m_140812a30 {
class VisitedItem;

void BSTArray_Add_2(VisitedItem* item);  // handles one item

// src: reasoned name (one instance of a visitor template). Hands the item to its handler and asks for the next.
uint32_t lambda_f6b294cd_op_call(VisitedItem* const& item)
{
    BSTArray_Add_2(item);
    return 1;
}
}   // namespace f4m_140812a30

// @f4 0x140812c30
// <lambda_8caff1fb56577dba281c95d2caef1189>::operator()   bgssynchronizedanimationmanager.cpp:189
namespace f4m_140812c40 {
class VisitedItem;

void BSTObjectArena_Add(VisitedItem* item);  // handles one item

// src: reasoned name (one instance of a visitor template). Hands the item to its handler and asks for the next.
uint32_t lambda_8caff1fb_op_call(VisitedItem* const& item)
{
    BSTObjectArena_Add(item);
    return 1;
}
}   // namespace f4m_140812c40

// @f4 0x140812c60
// <lambda_47fb4189e6356270d068892e8bc35559>::operator()   bgssynchronizedanimationmanager.cpp:196
namespace f4m_140812c70 {
// src: reasoned name
struct Member {
    char unknown000[1];
};

struct Owner {
    char unknown000[0x40];
    Member member;
};

struct Item {
    char unknown000[0x10];
    char data[1];
};

void BSTScatterTableBase_SetAtImpl(Member* member, Item* item, char* data);

// Hands each item and its data to the owner's member; always continues.
int lambda_47fb4189_op_call(Owner* const* owner, Item* item)
{
    BSTScatterTableBase_SetAtImpl(&(*owner)->member, item, item->data);
    return 1;
}
}   // namespace f4m_140812c70

// @f4 0x140813440
// ReadSyncAnimData   bgssynchronizedanimationmanager.cpp:441
namespace f4m_140813450 {
class BSResourceNiBinaryStream {
public:
    virtual ~BSResourceNiBinaryStream();
    virtual operator bool() const;
    unsigned int GetLine(char* buffer, unsigned int capacity, int delimiter);
};

namespace BSStringUtilities {
char* Rstrip(char* string);
}

class SyncData;
SyncData* ReadSyncAnimDataForSubgraph(BSResourceNiBinaryStream& stream, unsigned int version,
                                     bool hasSubgraphs);

// src: PC_PDB_2019 0x140813450
SyncData* ReadSyncAnimData(BSResourceNiBinaryStream& stream)
{
    SyncData* result = nullptr;
    if (stream) {
        char line[1024];
        stream.GetLine(line, sizeof(line), '\n');
        BSStringUtilities::Rstrip(line);
        const unsigned short version = static_cast<unsigned short>(atoi(line + 1));
        unsigned int subgraphCount = 1;
        if (version > 1) {
            stream.GetLine(line, sizeof(line), '\n');
            BSStringUtilities::Rstrip(line);
            subgraphCount = static_cast<unsigned int>(_strtoui64(line, nullptr, 10));
        }

        for (unsigned int i = 0; i != subgraphCount; ++i)
            result = ReadSyncAnimDataForSubgraph(stream, version, version > 1);
    }
    return result;
}
}   // namespace f4m_140813450

// @f4 0x140813be0
// GetSynchronizedEventData   bgssynchronizedanimationmanager.cpp:551
namespace f4m_140813bf0 {
// GetSynchronizedEventData (0x140813bf0): looks up the scene event data a synchronized animation graph gives an event.

namespace BSCRC32
{
    void GenerateCRC(unsigned int& uiCRC, unsigned __int64 uiData, unsigned int uiSeed);
    void GenerateCRC(unsigned int& uiCRC, unsigned int uiData, unsigned int uiSeed);
}

namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

template <class T1, class T2>
struct BSTTuple
{
    T1 first;
    T2 second;
};

struct BSTScatterTableDefaultKVStorage
{
};

template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
    unsigned int operator()(const Key& kKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, (unsigned __int64)kKey, 0);
        return uiHash;
    }
};

struct SubgraphIdentifier
{
    unsigned __int64 ulIdentifier;
};

template <>
struct BSTScatterTableDefaultHashPolicy<SubgraphIdentifier>
{
    unsigned int operator()(const SubgraphIdentifier& akKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, akKey.ulIdentifier, 0);
        return uiHash;
    }
};

inline bool operator==(const SubgraphIdentifier& arLhs, const SubgraphIdentifier& arRhs) { return arLhs.ulIdentifier == arRhs.ulIdentifier; }

template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
    Key kKey;
    Value kValue;
    BSTScatterTableEntry* pNext;
};

template <class Entry>
struct BSTScatterTableHeapAllocator
{
};

template <class Key, class Value, class Storage, class HashPolicy, class Allocator, unsigned int N>
struct BSTScatterTableTraits
{
    typedef Key key_type;
    typedef Value value_type;
    typedef BSTScatterTableEntry<Key, Value, Storage> entry_type;
    typedef HashPolicy hash_policy;
};

// src: modding community (layout)
template <class Traits>
class BSTScatterTableBase
{
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::value_type value_type;
    typedef typename Traits::entry_type entry_type;

    bool QContainsKey(const key_type& kKey) const { return QContainsKeyImpl(kKey); }
    template <class V>
    bool GetValue(const key_type& kKey, V& rValue) const { return GetValueImpl(kKey, typename Traits::hash_policy()(kKey), rValue); }
    entry_type* GetEntry(const key_type& kKey) const { return FindImpl(kKey); }

    class const_iterator
    {
    public:
        const_iterator(entry_type* apData, unsigned int auiCapacity) : pEntry(0), pEnd(0)
        {
            if (apData)
            {
                pEnd = apData + auiCapacity;
                pEntry = apData;
                while (!Done())
                    ++pEntry;
            }
        }
        // The end position.
        explicit const_iterator(entry_type* apEntry) : pEntry(apEntry), pEnd(apEntry) {}
        bool Done() const { return pEntry >= pEnd || pEntry->pNext; }
        const_iterator& operator++()
        {
            do
            {
                ++pEntry;
            } while (pEntry < pEnd && !pEntry->pNext);
            return *this;
        }
        bool operator!=(const const_iterator& rhs) const { return pEntry != rhs.pEntry; }
        entry_type& operator*() const { return *pEntry; }
        entry_type* operator->() const { return pEntry; }
        entry_type* pEntry;
        entry_type* pEnd;
    };
    const_iterator begin() const { return const_iterator(pEntries, uiCapacity); }
    const_iterator end() const { return const_iterator(pEntries ? pEntries + uiCapacity : 0); }
    unsigned int QSize() const { return uiCapacity - uiFree; }

protected:
    template <class> friend class BSTScatterTableKernel;

    entry_type* FindImpl(const key_type& kKey, unsigned int uiHash) const
    {
        entry_type* pFound = 0;
        if (pEntries)
        {
            entry_type* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
            if (pEntry && pEntry->pNext)
            {
                do
                {
                    if (pEntry->kKey == kKey)
                    {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                    if (!pEntry)
                        break;
                } while (pEntry != pSentinel);
            }
        }
        return pFound;
    }

    bool QContainsKeyImpl(const key_type& kKey) const;

    // Visit every value until the functor stops.
    template <class F>
    void ForEachImpl(F& aFunctor) const
    {
        const_iterator it = begin();
        const_iterator itEnd = end();
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        for (; it != itEnd && eResult == BSContainer::kContinue; ++it)
            eResult = aFunctor(it->kKey, it->kValue);
    }

    template <class V>
    bool GetValueImpl(const key_type& kKey, unsigned int uiHash, V& rValue) const
    {
        entry_type* pEntry = FindImpl(kKey, uiHash);
        bool bFound = pEntry ? true : false;
        if (bFound)
            rValue = pEntry->kValue;
        return bFound;
    }

private:
    void Rehash();

protected:
    unsigned int uiPad00;
    unsigned int uiCapacity;
    unsigned int uiFree;
    unsigned int uiGood;
    entry_type* pSentinel;
    unsigned __int64 uiAllocatorPad;
    entry_type* pEntries;
};

template <class Traits>
inline bool BSTScatterTableBase<Traits>::QContainsKeyImpl(const key_type& kKey) const
{
    unsigned int uiHash = typename Traits::hash_policy()(kKey);
    entry_type* pFound = 0;
    if (pEntries)
    {
        entry_type* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
        if (pEntry && pEntry->pNext)
        {
            do
            {
                if (pEntry->kKey == kKey)
                {
                    pFound = pEntry;
                    break;
                }
                pEntry = pEntry->pNext;
                if (!pEntry)
                    break;
            } while (pEntry != pSentinel);
        }
    }
    return pFound ? true : false;
}


template <class Traits>
class BSTScatterTableKernel : public BSTScatterTableBase<Traits>
{
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::value_type value_type;
    typedef typename Traits::entry_type entry_type;

    struct NoOpPreviousValueFunctor
    {
    };

    entry_type* GetNewEntry(entry_type* apEntries);

    template <class F>
    bool SetAt(entry_type* apEntries, unsigned int auiHash, const key_type& akKey, const value_type& akValue, F& arFunctor);

    // Hands the removed value to the caller.
    struct AlwaysMatchExtractValueFunctor
    {
        explicit AlwaysMatchExtractValueFunctor(value_type* apValue) : pValue(apValue) {}

        value_type* pValue;
    };

    template <class F>
    bool ConditionalRemoveAt(entry_type* apEntries, unsigned int auiHash, const key_type& akKey, F& arFunctor);

    __forceinline void RemoveAtData(const key_type& akKey, unsigned __int64 aulData, value_type& arValue)
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, aulData, 0);
        AlwaysMatchExtractValueFunctor kFunctor(&arValue);
        ConditionalRemoveAt(this->pEntries, uiHash, akKey, kFunctor);
    }

    __forceinline void RemoveAtHash(const key_type& akKey, unsigned int auiHash, value_type& arValue)
    {
        AlwaysMatchExtractValueFunctor kFunctor(&arValue);
        ConditionalRemoveAt(this->pEntries, auiHash, akKey, kFunctor);
    }

    __forceinline value_type RemoveAndGet(const key_type& akKey)
    {
        unsigned int uiHash = typename Traits::hash_policy()(akKey);
        value_type kValue;
        AlwaysMatchExtractValueFunctor kFunctor(&kValue);
        ConditionalRemoveAt(this->pEntries, uiHash, akKey, kFunctor);
        return kValue;
    }

    __forceinline void RemoveAt(const key_type& akKey, value_type& arValue)
    {
        unsigned int uiHash = typename Traits::hash_policy()(akKey);
        AlwaysMatchExtractValueFunctor kFunctor(&arValue);
        ConditionalRemoveAt(this->pEntries, uiHash, akKey, kFunctor);
    }

    __forceinline void SetAt(const key_type& akKey, const value_type& akValue)
    {
        unsigned int uiHash = typename Traits::hash_policy()(akKey);
        NoOpPreviousValueFunctor kFunctor;
        while (!SetAt(this->pEntries, uiHash, akKey, akValue, kFunctor))
            this->Rehash();
    }
};


// Stores the value under the key; false when the table must grow first.
template <class Traits>
template <class F>
bool BSTScatterTableKernel<Traits>::SetAt(entry_type* apEntries, unsigned int auiHash, const key_type& akKey, const value_type& akValue, F& arFunctor)
{
    if (!apEntries)
        return false;
    entry_type* pBucket = &apEntries[auiHash & (this->uiCapacity - 1)];
    if (!pBucket->pNext)
    {
        pBucket->kKey = akKey;
        pBucket->kValue = akValue;
        pBucket->pNext = this->pSentinel;
        --this->uiFree;
        return true;
    }
    entry_type* pEntry = pBucket;
    do
    {
        if (pEntry->kKey == akKey)
        {
            pEntry->kValue = akValue;
            return true;
        }
        pEntry = pEntry->pNext;
    } while (pEntry != this->pSentinel);

    entry_type* pFree = GetNewEntry(apEntries);
    if (!pFree)
        return false;
    entry_type* pHome = &apEntries[typename Traits::hash_policy()(pBucket->kKey) & (this->uiCapacity - 1)];
    if (pBucket == pHome)
    {
        pFree->kKey = akKey;
        pFree->kValue = akValue;
        pFree->pNext = pBucket->pNext;
        pBucket->pNext = pFree;
    }
    else
    {
        entry_type* pPrev = pHome;
        while (pPrev->pNext != pBucket)
            pPrev = pPrev->pNext;
        memcpy_s(pFree, sizeof(entry_type), pBucket, sizeof(entry_type));
        pPrev->pNext = pFree;
        pBucket->pNext = this->pSentinel;
        pBucket->kKey = akKey;
        pBucket->kValue = akValue;
    }
    return true;
}

template <class Key, class Value>
class BSTHashMap : public BSTScatterTableDefaultHashPolicy<Key>, public BSTScatterTableDefaultKVStorage,
                   public BSTScatterTableKernel<BSTScatterTableTraits<Key, Value, BSTScatterTableDefaultKVStorage,
                                                                      BSTScatterTableDefaultHashPolicy<Key>,
                                                                      BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >,
                                                                      8> >
{
};

class NiTransform
{
public:
    float m[16];
};

namespace BGSSynchronizedAnimationManager
{
    struct SceneEventData
    {
        NiTransform Offset;                 // 00
        unsigned int uiLinkCRC;             // 40
        BSFixedString BehaviorGraphName;    // 48
    };
}

// The scene event data of one synchronized graph, by event name.
class SceneEventDataMap
{
public:
    bool BSTScatterTableBase_GetAtImpl(const BSFixedString& akKey, BGSSynchronizedAnimationManager::SceneEventData& arValue) const;   // GetAtImpl
};

// What a synchronized graph knows about its scene.
struct SynchronizedGraphData
{
    char cPad00[0x40];
    SceneEventDataMap kSceneEvents;     // 40
};

// the synchronized graphs, by subgraph
extern BSTHashMap<SubgraphIdentifier, SynchronizedGraphData*> SyncAnimData_f;

// src: PC_PDB_2019 0x140813bf0
bool GetSynchronizedEventData(const SubgraphIdentifier& arGraphIdentifier, const BSFixedString& arEventName, BGSSynchronizedAnimationManager::SceneEventData& arSceneData)
{
    const SubgraphIdentifier* const& rpId = &arGraphIdentifier;
    SynchronizedGraphData* pData;
    return SyncAnimData_f.GetValue(*rpId, pData) && pData && pData->kSceneEvents.BSTScatterTableBase_GetAtImpl(arEventName, arSceneData);
}
}   // namespace f4m_140813bf0

// @f4 0x140813cb0
// IsSyncEvent   bgssynchronizedanimationmanager.cpp:560
namespace f4m_140813cc0 {
struct Entry
{
	void* key;
	void* value;
	Entry* next;
};

struct ScatterTable
{
	char pad00[0xc];
	unsigned int capacity;
	char pad10[0x8];
	Entry* sentinel;
	char pad20[0x8];
	Entry* entries;
};

extern ScatterTable SyncAnimData_f;
void BSCRC32_GenerateCRC(unsigned int*, void*, unsigned int);
bool SyncData_ContainsEvent(void*, void*);

struct Iter
{
	Entry* entry;
	bool operator!=(const Iter& aOther) const { return entry != aOther.entry; }
	Entry* operator->() const { return entry; }
};

inline Iter End()
{
	Iter it = { 0 };
	return it;
}

inline Iter Find(ScatterTable& aTable, void* const& arKey)
{
	unsigned int hash;
	BSCRC32_GenerateCRC(&hash, arKey, 0);
	Entry* result = 0;
	if (aTable.entries)
	{
		Entry* e = &aTable.entries[hash & (aTable.capacity - 1)];
		if (e && e->next)
		{
			do
			{
				if (e->key == arKey)
				{
					result = e;
					break;
				}
				e = e->next;
			} while (e && e != aTable.sentinel);
		}
	}
	Iter it = { result };
	return it;
}

inline bool Get(ScatterTable& aTable, void* const& arKey, void*& arOut)
{
	Iter it = Find(aTable, arKey);
	const bool found = it != End();
	if (found)
		arOut = it->value;
	return found;
}

bool IsSyncEvent_f(void** apThis, void* apArg1)
{
	void* v;
	return Get(SyncAnimData_f, *apThis, v) && SyncData_ContainsEvent(v, apArg1);
}
}   // namespace f4m_140813cc0

// @f4 0x140813fc0
// <lambda_78923bfcb84659ab74c5bdcd6db12aea>::operator()   bgssynchronizedanimationmanager.cpp:2154
namespace f4m_140813fd0 {
struct Object_140813fd0
{
    char pad00[8];
    volatile long refCount;     // 0x08
    char pad0c[0x94];
    int count;                  // 0xa0
};

extern BSTArrayHeapAllocator DeferredSceneRemovalA_f;
extern BSTArrayBase DAT_145a588c8;

void BGSSynchronizedAnimationInstance_MoveActorsPostPhysics(Object_140813fd0* object);

int lambda_78923bfc_op_call(void* unused, Object_140813fd0** slot, bool* empty)
{
    *empty = (*slot)->count == 0;
    if (!*empty)
    {
        BGSSynchronizedAnimationInstance_MoveActorsPostPhysics(*slot);
        return 1;
    }
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&DeferredSceneRemovalA_f);
    uint32_t capacity = DeferredSceneRemovalA_f.capacity;
    uint32_t index = DAT_145a588c8.AddUninitialized(functor, capacity, 8);
    if (index != 0xffffffff)
    {
        Object_140813fd0** entry = (Object_140813fd0**)DeferredSceneRemovalA_f.data + index;
        if (entry)
        {
            *entry = *slot;
            if (*slot)
                _InterlockedIncrement(&(*slot)->refCount);
        }
    }
    return 1;
}
}   // namespace f4m_140813fd0

// @f4 0x1408140b0
// <lambda_418f8121b9e3ba54bdd06f2aa8d9c66c>::operator()   bgssynchronizedanimationmanager.cpp:2442
namespace f4m_1408140c0 {
// A reference-counted object that keeps a pending count at +0xa0.
struct CountedObject1408140c0 {
    void* vtable;
    long refCount;
    char pad0C[0xa0 - 0x0c];
    uint32_t pendingCount;
};

// A counted pointer to such an object; copying it takes a reference.
struct ObjectPointer1408140c0 {
    ObjectPointer1408140c0(const ObjectPointer1408140c0& other) : object(other.object)
    {
        if (other.object)
            _InterlockedIncrement(&other.object->refCount);
    }

    CountedObject1408140c0* object;
};

struct ObjectArray1408140c0 : BSTArrayHeapAllocator, BSTArrayBase {
};

extern ObjectArray1408140c0 DeferredSceneRemovalA_f;

bool BGSSynchronizedAnimationInstance_ContainsCharacterRefr(CountedObject1408140c0* object, const uint32_t& key, int flags);
void BGSSynchronizedAnimationInstance_RevertActorForSyncAnim(CountedObject1408140c0* object, void* other);
bool BGSSynchronizedAnimationInstance_IsActorFlaggedforEarlyExit(CountedObject1408140c0* object, void* other);

// The state a visitor carries: a key to look up and a second object to link.
struct ObjectVisitor1408140c0 {
    const uint32_t* key;
    void** other;

    int lambda_418f8121_op_call(ObjectPointer1408140c0& pointer, bool& added);
};

// Visits one object: if it accepts the key, lowers its pending count, links the second object to it and,
// unless it already holds that object, appends it to the global list and reports it as added.
int ObjectVisitor1408140c0::lambda_418f8121_op_call(ObjectPointer1408140c0& pointer, bool& added)
{
    added = false;
    if (pointer.object) {
        uint32_t lookupKey = *key;
        if (BGSSynchronizedAnimationInstance_ContainsCharacterRefr(pointer.object, lookupKey, 0)) {
            if (pointer.object->pendingCount)
                --pointer.object->pendingCount;
            if (*other)
                BGSSynchronizedAnimationInstance_RevertActorForSyncAnim(pointer.object, *other);
            if (!*other || !BGSSynchronizedAnimationInstance_IsActorFlaggedforEarlyExit(pointer.object, *other)) {
                BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&DeferredSceneRemovalA_f);
                uint32_t index = DeferredSceneRemovalA_f.AddUninitialized(functor, DeferredSceneRemovalA_f.capacity, sizeof(ObjectPointer1408140c0));
                if (index != 0xFFFFFFFF)
                    new (static_cast<ObjectPointer1408140c0*>(DeferredSceneRemovalA_f.data) + index) ObjectPointer1408140c0(pointer);
                added = true;
            }
        }
    }
    return 1;
}
}   // namespace f4m_1408140c0

// @f4 0x1408141e0
// <lambda_f37ef498b60c9f59a7cd2b5e5cbe2830>::operator()   bgssynchronizedanimationmanager.cpp:2549
namespace f4m_1408141f0 {
struct Object;
struct Type1_8;
struct Arg1;
struct Type3_0;
struct Type4_0;

struct Object
{
	Type3_0* p0;
	Type1_8* p8;
};

struct Type1_8
{
	int u0;
};

struct Member10_Arg1
{
	char data[0x40];
};

struct Arg1
{
	char pad00[0x10];
	Member10_Arg1 k10;
	unsigned int u50;
};

struct Type3_0
{
	Type4_0* p0;
};

struct Type4_0
{
	unsigned int a0[1];
};

void BSCRC32_GenerateCRC_2(Type4_0*, void*, unsigned int, unsigned int);

unsigned int lambda_f37ef498_op_call(Object* apThis, Arg1* apArg1)
{
	apThis->p0->p0->a0[apThis->p8->u0] = apArg1->u50;
	++apThis->p8->u0;
	Type4_0* v0 = &apThis->p0->p0[apThis->p8->u0];
	apThis->p8->u0 = (unsigned int)apThis->p8->u0 + 1;
	BSCRC32_GenerateCRC_2(v0, &apArg1->k10, 0x40, 0);
	return 1;
}
}   // namespace f4m_1408141f0

// @f4 0x140814250
// <lambda_7be37b06b730c4df678259e30bcaad25>::operator()   bgssynchronizedanimationmanager.cpp:2597
namespace f4m_140814260 {
struct IdPair
{
    uint32_t low;  // +0x0
    uint32_t high; // +0x4
};

struct Holder
{
    IdPair* id; // +0x0
};

struct StreamVTable
{
    void (*reserved0)(void*);
    void (*reserved1)(void*);
    void (*release)(void*);
};

struct StreamObject
{
    StreamVTable* vtable; // +0x0
    uint32_t reserved;    // +0x8
    volatile long flags;  // +0xc
};

struct SyncOwner
{
    StreamObject* data; // +0x0
};

void ReadSyncAnimData_f(void*);
void BSResourceNiBinaryStream_ctor(void*, void*, uint8_t, uint8_t);
void BSResourceNiBinaryStream_dtor(void*);

int lambda_7be37b06_op_call(Holder* holder, IdPair* id, SyncOwner* owner)
{
    struct { __int64 q[6]; } lframe;
    uint8_t resolvedSyncFile = 1;

    IdPair* otherId = holder->id;
    uint32_t lowB = id->low;
    uint32_t highB = id->high;
    uint32_t highA = otherId->high;
    uint64_t shiftedB = (uint64_t)highB << 32;
    SyncOwner* savedOwner = owner;
    uint64_t idB = shiftedB | lowB;
    uint32_t lowA = otherId->low;
    uint64_t shiftedA = (uint64_t)highA << 32;
    uint64_t idA = shiftedA | lowA;
    if (idB != idA)
    {
        BSResourceNiBinaryStream_ctor(&lframe, savedOwner, resolvedSyncFile, resolvedSyncFile);
        ReadSyncAnimData_f(&lframe);
        StreamObject* syncData = savedOwner->data;
        long oldFlags;
        long newFlags;
        do
        {
            oldFlags = syncData->flags;
            newFlags = oldFlags & (long)0xfffffff1;
        } while (_InterlockedCompareExchange(&syncData->flags, newFlags, oldFlags) != oldFlags);
        syncData->vtable->release(syncData);
        BSResourceNiBinaryStream_dtor(&lframe);
    }
    return 1;
}
}   // namespace f4m_140814260

// @f4 0x1408142f0
// <lambda_45a9deeb2154983dcf8f4802fca11f2f>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140814300 {
class RegistryItem;

// src: reasoned name. A singleton whose table at +0x200 receives registrations.
struct RegistryHost {
    char unk000[0x200];
    char table[1];  // 200
};

// src: reasoned name. A functor carrying the id under which items are registered.
struct RegistryKey {
    uint32_t id;  // 00
};

extern RegistryHost* DAT_1438ccfd8;  // the host singleton

void BSResource_Streamer_RescheduleEntry_2(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool lambda_45a9deeb_op_call(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        BSResource_Streamer_RescheduleEntry_2(DAT_1438ccfd8->table, entry, key->id);
    }
    return false;
}
}   // namespace f4m_140814300

// @f4 0x140814370
// <lambda_0bb2ccd43975b46a4a9626bf23043fdf>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140814380 {
class RegistryItem;

// src: reasoned name. A singleton whose table at +0x200 receives registrations.
struct RegistryHost {
    char unk000[0x200];
    char table[1];  // 200
};

// src: reasoned name. A functor carrying the id under which items are registered.
struct RegistryKey {
    uint32_t id;  // 00
};

extern RegistryHost* DAT_1438ccfd0;  // the host singleton

void BSResource_Streamer_RescheduleEntry_3(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool lambda_0bb2ccd4_op_call(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        BSResource_Streamer_RescheduleEntry_3(DAT_1438ccfd0->table, entry, key->id);
    }
    return false;
}
}   // namespace f4m_140814380

// @f4 0x140814400
// <lambda_5ed2a7770baefcfe02d5e24ddbb19bba>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140814410 {
extern void* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* context, void* entry);

bool lambda_5ed2a777_op_call(void*, void* entry)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_140814410

// @f4 0x140814420
// <lambda_5ed2a7770baefcfe02d5e24ddbb19bba>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140814430 {
extern void* DAT_1438ccfd8;

void BSResource_EntryDB_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool lambda_5ed2a777(void* const& item)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_140814430

// @f4 0x140814470
// <lambda_85f37cfc6058f8955b00df87e2da2def>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140814480 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry140814480 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager140814480 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager140814480* DAT_1438ccfd0;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, Entry140814480* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool lambda_85f37cfc_op_call(void* context, Entry140814480** item)
{
    EntryManager140814480* manager = DAT_1438ccfd0;
    Entry140814480* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry_2(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_140814480

// @f4 0x1408144c0
// <lambda_85f37cfc6058f8955b00df87e2da2def>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1408144d0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_85f37cfc(ManagedObject* const& object)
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
}   // namespace f4m_1408144d0

// @f4 0x1408145a0
// <lambda_977fa0c947d3e4f2881e2a3e6897f051>::operator()   aiprocess.h:1441
namespace f4m_1408145b0 {
// The form type byte lives at +0x1a.  src: modding community (TESForm::formType)
struct Form {
    char unknown000[0x1a];
    uint8_t formType;
};

struct Target;

// A callback's captured state: the wanted type and where the result goes.  src: reasoned name
struct TypeMatcher {
    const uint8_t* type;
    Target** target;
};

void BSTArray_Add(Target* target, Form** slot);

// Passes the form to the target when it has the wanted type; always continues.
int lambda_977fa0c9_op_call(TypeMatcher* matcher, Form** slot)
{
    if ((*slot)->formType == *matcher->type)
        BSTArray_Add(*matcher->target, slot);
    return 1;
}
}   // namespace f4m_1408145b0

// @f4 0x1408145e0
// <lambda_8736ed3ca8335f4913b831fa1c1333cd>::operator()   aiprocess.h:1453
namespace f4m_1408145f0 {
class VisitedItem;

void BSTArray_Add_2(VisitedItem* item);  // handles one item

// src: reasoned name (one instance of a visitor template). Hands the item its holder points at to the handler and
// asks for the next.
uint32_t lambda_8736ed3c_op_call(VisitedItem* const* const& holder)
{
    BSTArray_Add_2(*holder);
    return 1;
}
}   // namespace f4m_1408145f0

// @f4 0x140814620
// <lambda_17f6302a466c51c763ae8a8784b5a74f>::operator()   aiprocess.h:1441
namespace f4m_140814630 {
// The form type byte lives at +0x1a.  src: modding community (TESForm::formType)
struct Form {
    char unknown000[0x1a];
    uint8_t formType;
};

struct Target;

// A callback's captured state: the wanted type and where the result goes.  src: reasoned name
struct TypeMatcher {
    const uint8_t* type;
    Target*** target;
};

void BSTArray_Add_2(Target* target, Form** slot);

// Passes the form to the target when it has the wanted type; always continues.
int lambda_17f6302a_op_call(TypeMatcher* matcher, Form** slot)
{
    if ((*slot)->formType == *matcher->type)
        BSTArray_Add_2(**matcher->target, slot);
    return 1;
}
}   // namespace f4m_140814630

// @f4 0x140814650
// AddUnique<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,BSTSmallArrayHeapAllocator<8> >   bstarrayalg.h:351
namespace f4m_140814660 {
// A small array of 32-bit values: two kept inline (flag bit 31 of the first word), more on the heap.
struct SmallValueArray_140814660
{
	unsigned int m_capacityAndFlags;
	unsigned int m_pad04;
	union
	{
		unsigned int* m_heap;
		unsigned int m_inline[2];
	};
	unsigned int m_size;

	unsigned int Find(const unsigned int& a_value)
	{
		unsigned int size = m_size;
		unsigned int index = 0xFFFFFFFF;
		for (unsigned int i = 0; i < size && index == 0xFFFFFFFF; ++i)
		{
			unsigned int* items = (m_capacityAndFlags & 0x80000000) ? m_inline : m_heap;
			if (items[i] == a_value)
				index = i;
		}
		return index;
	}

	unsigned int BSTArray_Add_3(const unsigned int& a_value);
	unsigned int AddUnique_f(const unsigned int& a_value);
};

// Returns the index of the value, appending it first when the array does not hold it yet.
unsigned int SmallValueArray_140814660::AddUnique_f(const unsigned int& a_value)
{
	unsigned int index = Find(a_value);
	if (index == 0xFFFFFFFF)
		index = BSTArray_Add_3(a_value);
	return index;
}
}   // namespace f4m_140814660

// @f4 0x1408146c0
// BSCRC32::CRC<SubgraphIdentifier>   bscrc32.h:107
namespace f4m_1408146d0 {
extern "C" {
void BSCRC32_GenerateCRC(uint32_t* out, uint64_t value, uint32_t seed);
}

// BSCRC32_CRC: hash a 64-bit value with the supplied seed.
uint32_t BSCRC32_CRC(uint64_t* value, uint32_t seed)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *value, seed);
    return hash;
}
}   // namespace f4m_1408146d0

// @f4 0x1408146e0
// BSCRC32::CRC<SubgraphIdentifier>   bscrc32.h:96
namespace f4m_1408146f0 {
struct Key;
struct Context;

// A 32-bit handle.  src: reasoned name
struct Handle {
    uint32_t value;
};

void BSCRC32_GenerateCRC(Handle* handle, Key* key, int flags);

// Returns the handle for the key.
uint32_t BSCRC32_CRC_2(Key** key, int flags, Context* context)
{
    Handle handle;
    BSCRC32_GenerateCRC(&handle, *key, flags);
    return handle.value;
}
}   // namespace f4m_1408146f0

// @f4 0x140814740
// BSTArray<BSTSmartPointer<BGSSynchronizedAnimationInstance,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>::ConditionalRemove<<lambda_418f8121b9e3ba54bdd06f2aa8d9c66c> >   bstarray.h:614
namespace f4m_140814750 {
// src: RTTI. The instance is destroyed when its last intrusive reference is released.
class BGSSynchronizedAnimationInstance {
public:
    virtual ~BGSSynchronizedAnimationInstance();

    volatile long refCount;
};

// src: PC_PDB_2019 0x14081ae10
struct BSTSmartPointerIntrusiveRefCount {
    template <class T>
    static void Release(T* object)
    {
        if (object && _InterlockedDecrement(&object->refCount) == 0) {
            delete object;
        }
    }
};

// src: PC_PDB_2019 0x14081ae10
template <class T, class RefCountPolicy>
class BSTSmartPointer {
public:
    ~BSTSmartPointer() { RefCountPolicy::Release(object); }

private:
    T* object;
};

// src: PC_PDB_2019 0x14081af00
template <class T>
class BSTArrayIterator {
public:
    template <class Array>
    BSTArrayIterator(Array& array, uint32_t index)
    {
        if (array.size == 0) {
            element = nullptr;
        } else {
            element = static_cast<T*>(array.data) + index;
        }
    }
    ~BSTArrayIterator() {}

    T& operator*() const { return *element; }
    bool operator!=(const BSTArrayIterator& other) const { return element != other.element; }
    BSTArrayIterator& operator++()
    {
        ++element;
        return *this;
    }

private:
    T* element;
};

namespace BSContainer {
// src: PC_PDB_2019 and the predicate's continuation test.
enum ForEachResult { kStop, kContinue };
}

// src: PC_PDB_2019 0x140814750
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    void Remove(uint32_t index, uint32_t count);

    template <class Functor>
    void ConditionalRemove(const Functor& aFunctor, bool abRemoveFast);

private:
    typedef BSTArrayIterator<T> Iterator;

    T* Elements() { return static_cast<T*>(this->data); }
};

typedef BSTSmartPointer<BGSSynchronizedAnimationInstance, BSTSmartPointerIntrusiveRefCount> AnimationInstancePtr;
class RemoveAnimationPredicate;  // src: PC_PDB_2019 0x1408140c0

BSContainer::ForEachResult lambda_418f8121_op_call(const RemoveAnimationPredicate& predicate,
                                        const AnimationInstancePtr& instance, bool& shouldDelete);

// src: PC_PDB_2019 0x140814750
template <>
template <>
void BSTArray<AnimationInstancePtr, BSTArrayHeapAllocator>::ConditionalRemove(
    const RemoveAnimationPredicate& aFunctor, bool abRemoveFast)
{
    Iterator&& curr = Iterator(*this, 0);
    BSContainer::ForEachResult result = BSContainer::kContinue;
    while (curr != Iterator(*this, size) && result == BSContainer::kContinue) {
        bool bshouldDelete = false;
        result = lambda_418f8121_op_call(aFunctor, *curr, bshouldDelete);
        if (bshouldDelete) {
            if (abRemoveFast) {
                AnimationInstancePtr* elements = Elements();
                const uint32_t index = static_cast<uint32_t>(&*curr - elements);
                const uint32_t remaining = size - index - 1;
                const uint32_t moveCount = remaining < 1 ? remaining : 1;
                elements[index].~AnimationInstancePtr();
                MoveItems(Elements(), index, size - moveCount, moveCount, sizeof(AnimationInstancePtr));
                --size;
                const Iterator& next = Iterator(*this, index);
                curr = next;
            } else {
                const uint32_t index = static_cast<uint32_t>(&*curr - Elements());
                Remove(index, 1);
                const Iterator& next = Iterator(*this, index);
                curr = next;
            }
        } else {
            ++curr;
        }
    }
}
}   // namespace f4m_140814750

// @f4 0x140814e00
// BSResource::EntryDBBase<BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTraits> > >::DirectoryForEachStream<<lambda_7be37b06b730c4df678259e30bcaad25> >   bsresourceentrydb.h:1029
namespace f4m_140814e10 {
struct FileID_140814e10
{
    FileID_140814e10* BSResource_FileID_ctor(uint32_t first, uint32_t second);

    uint32_t low;                        
    uint32_t high;                       
};

struct EntryID_140814e10
{
    EntryID_140814e10()
    {
        fileId.low = 0;
        fileId.high = 0;
        type = 0;
    }
    explicit EntryID_140814e10(uint32_t entryType)
    {
        fileId.BSResource_FileID_ctor(0, 0);
        type = entryType;
    }

    FileID_140814e10 fileId;             
    uint32_t type;                       
};

struct StreamObject_140814e10
{
    virtual ~StreamObject_140814e10();
    virtual void unk08();
    virtual void unk10();

    uint32_t unk08Value;                 
    long refCountAndFlags;               

    void ClearFlag()
    {
        for (;;)
        {
            long oldValue = refCountAndFlags;
            long newValue = oldValue & 0xFFFFFFF1;
            if (_InterlockedCompareExchange(&refCountAndFlags, newValue, oldValue) == oldValue)
                break;
        }
        unk10();
    }

    void DecRef()
    {
        long current = refCountAndFlags;
        long expected;
        long nextValue;
        do
        {
            expected = current;
            nextValue = expected - 0x1000;
            current = _InterlockedCompareExchange(&refCountAndFlags, nextValue, expected);
        } while (current != expected);
        if ((nextValue & 0xFFFFF000) == 0)
            delete this;
    }
};

struct BinaryStream_140814e10
{
    uint64_t unk00;                      
    uint64_t unk08;                      
    uint64_t unk10;                      
    uint64_t unk18;                      
    uint64_t unk20;                      
    uint64_t unk28;                      
    uint64_t unk30;                      
};

struct Database_140814e10
{
    void BSResource_SDirectory2_Goto(const EntryID_140814e10* id);
    bool BSResource_SDirectory2_Next(EntryID_140814e10* id, StreamObject_140814e10** stream);
    void SDirectory2_HandlePolicy_ReleaseReader();
};

void BSResource_SDirectory2_GetReader(Database_140814e10** database);
void BSResourceNiBinaryStream_ctor(BinaryStream_140814e10* stream, StreamObject_140814e10** source, bool flag1, bool flag2);
void* ReadSyncAnimData_f(BinaryStream_140814e10* stream);
void BSResourceNiBinaryStream_dtor(BinaryStream_140814e10* stream);

struct Query_140814e10;

uint32_t BSResource_EntryDBBase_DirectoryForEachStream(Query_140814e10* query, uint32_t type, FileID_140814e10** target)
{
    EntryID_140814e10 id;
    StreamObject_140814e10* stream = 0;
    Database_140814e10* database;
    BSResource_SDirectory2_GetReader(&database);

    uint32_t result = 1;
    EntryID_140814e10 start(type);
    database->BSResource_SDirectory2_Goto(&start);

    while (database->BSResource_SDirectory2_Next(&id, &stream) && id.type == type)
    {
        uint64_t currentId = ((uint64_t)id.fileId.high << 32) | id.fileId.low;
        uint64_t targetId = ((uint64_t)(*target)->high << 32) | (*target)->low;
        if (currentId != targetId)
        {
            BinaryStream_140814e10 fileStream;
            BSResourceNiBinaryStream_ctor(&fileStream, &stream, true, true);
            ReadSyncAnimData_f(&fileStream);
            stream->ClearFlag();
            BSResourceNiBinaryStream_dtor(&fileStream);
        }
        result = 0;
    }
    database->SDirectory2_HandlePolicy_ReleaseReader();
    if (stream)
        stream->DecRef();
    return result;
}
}   // namespace f4m_140814e10

// @f4 0x140814f60
// Find<BSTEventSink<BSTransformDeltaEvent> *,ArrayEqualFunctor<BSTEventSink<BSTransformDeltaEvent> *,BSTEventSink<BSTransformDeltaEvent> *>,BSTArrayHeapAllocator,BSTEventSink<BSTransformDeltaEvent> *>   bstarrayalg.h:197
namespace f4m_140814f70 {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray find, one instance of the template). Returns the index of the first item at or
// after start equal to item, or -1.
int32_t Find_f(const PointerArray* array, void* const& item, uint32_t start)
{
    int32_t index = -1;
    for (uint32_t i = start; i < array->size && index == -1; ++i) {
        if (static_cast<void* const*>(array->data)[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140814f70

// @f4 0x140814fb0
// Find<BSTEventSink<BSTransformDeltaEvent> *,BSTArrayHeapAllocator,BSTEventSink<BSTransformDeltaEvent> *>   bstarrayalg.h:220
namespace f4m_140814fc0 {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray find, one instance of the template). Returns the index of the first item equal to
// item, or -1.
int32_t Find_2(const PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (static_cast<void* const*>(array->data)[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140814fc0

// @f4 0x140815000
// Find<CharacterData,`anonymous namespace'::FindUniqueRefFunctor,BSTObjectArenaScrapAlignAlloc<16>,BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,32>   bstarrayalg.h:226
namespace f4m_140815010 {
// 0x150-byte record with its id at +0x108.  src: reasoned layout
struct Record140815010 {
    uint8_t unk000[0x108];
    uint32_t id;
    uint8_t unk10C[0x44];
};
// Segmented array: blocks of 32 elements, the next block's address stored right after the last slot.
// src: reasoned layout (block walk, cursors at +0x28/+0x30)
struct Block140815010 {
    Record140815010 items[32];
    Block140815010* next;
};

struct SegmentIterator140815010 {
    Record140815010* current;
    Block140815010* block;

    SegmentIterator140815010(Record140815010* position, Block140815010* owner) : current(position), block(owner) {}
    SegmentIterator140815010(const SegmentIterator140815010& other) : current(other.current), block(other.block) {}
};

struct SegmentedArray140815010 {
    void* unk00;
    Block140815010* readBlock;
    void* unk10;
    Block140815010* lastBlock;
    void* unk20;
    Record140815010* writeCursor;
    Record140815010* readCursor;

    inline Record140815010* Normalize(Record140815010* position) const
    {
        Block140815010* block = lastBlock;
        if (block && position >= block->items + 32) {
            if (block->next)
                position = (Record140815010*)block->next;
        }
        return position;
    }

    inline SegmentIterator140815010 Begin() const
    {
        return readCursor == writeCursor ? SegmentIterator140815010(Normalize(writeCursor), 0)
                                         : SegmentIterator140815010(readBlock ? readCursor : 0, readBlock);
    }
};

// src: reasoned name (index of the element matching *value in read order, -1 when absent)
int SegmentedRecordArray_IndexOfId_140815010(SegmentedArray140815010* array, const uint32_t* value)
{
    int index = 0;
    SegmentIterator140815010 it = array->Begin();
    Record140815010* end = array->Normalize(array->writeCursor);
    Record140815010* current = it.current;
    Block140815010* block = it.block;
    while (current != end) {
        if (current->id == *value)
            return index;
        ++current;
        ++index;
        if (current >= block->items + 32) {
            block = block->next;
            if (block)
                current = (Record140815010*)block;
        }
    }
    return -1;
}
}   // namespace f4m_140815010

// @f4 0x1408150d0
// Find<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,ArrayEqualFunctor<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21   bstarrayalg.h:197
namespace f4m_1408150e0 {
// src: REASONED returns the first index with a matching key, or UINT32_MAX when absent.
uint32_t FindDwordKeyAt0Stride4InlineOrHeapFromIndex_1408150e0(const uint32_t* fields, const uint32_t* key, uint32_t start) {
    uint32_t result = UINT32_MAX;
    for (uint32_t i = start; i < fields[4] && result == UINT32_MAX; ++i) {
        const uint32_t* data = (fields[0] & 0x80000000u) ? reinterpret_cast<const uint32_t*>(fields + 2) : *reinterpret_cast<const uint32_t* const*>(fields + 2);
        if (data[static_cast<size_t>(i) * 1 + 0] == *key) {
            result = i;
        }
    }
    return result;
}
}   // namespace f4m_1408150e0

// @f4 0x140815130
// Find<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,BSTSmallArrayHeapAllocator<8>,BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> > >   bstarrayalg.h:220
namespace f4m_140815140 {
struct SearchArray
{
    uint32_t flags;
    uint8_t unknown004[0x4];
    union
    {
        uint32_t* heapEntries;
        uint32_t localEntries[2];
    };
    uint32_t count;
};

int Find_3(SearchArray* object, const uint32_t& target)
{
    uint32_t count = object->count;
    int found = -1;
    for (uint32_t i = 0; i < count && found == -1; ++i)
    {
        uint32_t* entries;
        if (object->flags & 0x80000000u)
            entries = object->localEntries;
        else
            entries = object->heapEntries;
        if (entries[i] == target)
            found = (int)i;
    }
    return found;
}
}   // namespace f4m_140815140

// @f4 0x140815190
// BSTObjectArena<BSTTuple<BSFixedString,BGSSynchronizedAnimationManager::SceneEventData>,BSTObjectArenaHeapAlignAlloc<16>,32>::ForEach<<lambda_47fb4189e6356270d068892e8bc35559> >   bstobjectarena.h:401
namespace f4m_1408151a0 {
// addr: 0x1408151a0
// src: PC_PDB_2019 0x1408151a0
// src: reasoned layout from the arena and scatter table usage

namespace BSContainer {
enum ForEachResult_1408151a0 {
    kContinue = 0,
    kStop = 1
};
}

class BSFixedString_1408151a0 {
public:
    const char* data;
};

namespace BGSSynchronizedAnimationManager {
struct SceneEventData_1408151a0 {
    char _data[0x50];
};
}

template <class T1, class T2>
struct BSTTuple_1408151a0 {
    T1 first;
    char _pad08[8];
    T2 second;
};

struct BSTObjectArenaHeapAlignAlloc16_1408151a0 {
};

struct SceneEventFunctor_1408151a0;

template <class T, class Alloc, unsigned int N>
class BSTObjectArena_1408151a0 : public Alloc {
public:
    struct Page_1408151a0 {
        char data[0xC00];
        Page_1408151a0* next;
    };

    Page_1408151a0* pHead;        // 00
    Page_1408151a0** ppTail;      // 08
    Page_1408151a0* pCurr;        // 10
    Page_1408151a0* pAvail;       // 18
    char* pCurrAddPos;  // 20
    char* pCurrHeadPos; // 28
    unsigned int Size;  // 30
    unsigned int _pad34;

    BSContainer::ForEachResult_1408151a0 BSTObjectArena_ForEach(SceneEventFunctor_1408151a0& aFunctor) const;
};

bool BSTScatterTableKernel_SetAt(void* aTable, void* aEntry, unsigned int aHash, BSFixedString_1408151a0 const& aKey, BGSSynchronizedAnimationManager::SceneEventData_1408151a0& aValue, void* aPrev);
void BSTScatterTableBase_Rehash(void* aTable);

namespace BSCRC32 {
void GenerateCRC(unsigned int& aResult, unsigned __int64 aValue, unsigned int aSeed);
}

static inline unsigned int SceneEventHash(BSFixedString_1408151a0 const& aKey)
{
    unsigned int hash;
    BSCRC32::GenerateCRC(hash, (unsigned __int64)aKey.data, 0);
    return hash;
}

struct BSTScatterTableDefaultKVStorage_1408151a0 {
};

template <class Key>
struct BSTScatterTableDefaultHashPolicy_1408151a0 {
};

template <class Entry>
struct BSTScatterTableHeapAllocator_1408151a0 {
};

template <class Key, class Value, class Storage>
struct BSTScatterTableEntry_1408151a0 {
};

template <class Key, class Value, class Storage, class HashPolicy, class Allocator, unsigned int N>
struct BSTScatterTableTraits_1408151a0 {
};

template <class Traits>
class BSTScatterTableKernel_1408151a0 {
public:
    char _pad00[0x20];
    BSTScatterTableEntry_1408151a0<BSFixedString_1408151a0, BGSSynchronizedAnimationManager::SceneEventData_1408151a0&, BSTScatterTableDefaultKVStorage_1408151a0>* pEntries; // 20

    struct NoOpPreviousValueFunctor_1408151a0 {
    };

    template <class Prev>
    bool SetAt(BSTScatterTableEntry_1408151a0<BSFixedString_1408151a0, BGSSynchronizedAnimationManager::SceneEventData_1408151a0&, BSTScatterTableDefaultKVStorage_1408151a0>* aEntry, unsigned int aHash, BSFixedString_1408151a0 const& aKey, BGSSynchronizedAnimationManager::SceneEventData_1408151a0& aValue, Prev& aPrev)
    {
        return BSTScatterTableKernel_SetAt(this, aEntry, aHash, aKey, aValue, &aPrev);
    }
};

template <class Traits>
class BSTScatterTableBase_1408151a0 : public BSTScatterTableKernel_1408151a0<Traits> {
    void Rehash()
    {
        BSTScatterTableBase_Rehash(this);
    }
public:
    void Insert(BSFixedString_1408151a0 const& aKey, BGSSynchronizedAnimationManager::SceneEventData_1408151a0& aValue)
    {
        unsigned int hash = SceneEventHash(aKey);
        typename BSTScatterTableKernel_1408151a0<Traits>::NoOpPreviousValueFunctor_1408151a0 noOp;
        while (!this->template SetAt<typename BSTScatterTableKernel_1408151a0<Traits>::NoOpPreviousValueFunctor_1408151a0>(this->pEntries, hash, aKey, aValue, noOp)) {
            Rehash();
        }
    }
};

typedef BSTScatterTableTraits_1408151a0<
    BSFixedString_1408151a0,
    BGSSynchronizedAnimationManager::SceneEventData_1408151a0&,
    BSTScatterTableDefaultKVStorage_1408151a0,
    BSTScatterTableDefaultHashPolicy_1408151a0<BSFixedString_1408151a0>,
    BSTScatterTableHeapAllocator_1408151a0<
        BSTScatterTableEntry_1408151a0<BSFixedString_1408151a0, BGSSynchronizedAnimationManager::SceneEventData_1408151a0&, BSTScatterTableDefaultKVStorage_1408151a0>
    >,
    8
> SceneEventTraits;

typedef BSTScatterTableBase_1408151a0<SceneEventTraits> SceneEventTableBase;
typedef BSTScatterTableKernel_1408151a0<SceneEventTraits> SceneEventTableKernel;

typedef BSTObjectArena_1408151a0<
    BSTTuple_1408151a0<BSFixedString_1408151a0, BGSSynchronizedAnimationManager::SceneEventData_1408151a0>,
    BSTObjectArenaHeapAlignAlloc16_1408151a0,
    32
> SceneEventArena;

struct SceneEventFunctor_1408151a0 {
    void* pOwner;
    bool operator()(BSTTuple_1408151a0<BSFixedString_1408151a0, BGSSynchronizedAnimationManager::SceneEventData_1408151a0>& aTuple) const
    {
        ((SceneEventTableBase*)((char*)pOwner + 0x40))->Insert(aTuple.first, aTuple.second);
        return true;
    }
};

BSContainer::ForEachResult_1408151a0 SceneEventArena::BSTObjectArena_ForEach(SceneEventFunctor_1408151a0& aFunctor) const
{
    SceneEventArena::Page_1408151a0* page = pHead;
    unsigned int count = Size;
    char* pos = pCurrHeadPos;
    char* pageEnd = page->data + 0xC00;

    while (count != 0) {
        --count;
        BSTTuple_1408151a0<BSFixedString_1408151a0, BGSSynchronizedAnimationManager::SceneEventData_1408151a0>& tuple = *(BSTTuple_1408151a0<BSFixedString_1408151a0, BGSSynchronizedAnimationManager::SceneEventData_1408151a0>*)pos;
        if (!aFunctor(tuple)) {
            return (BSContainer::ForEachResult_1408151a0)0;
        }

        pos += 0x60;
        if (pos >= pageEnd) {
            page = page->next;
            if (page) {
                pos = (char*)page;
                pageEnd = page->data + 0xC00;
            }
        }
    }

    return (BSContainer::ForEachResult_1408151a0)1;
}
}   // namespace f4m_1408151a0

// @f4 0x1408152a0
// BSTObjectArena<BSTTuple<BSFixedString,BGSSynchronizedAnimationManager::SceneEventData>,BSTObjectArenaScrapAlignAlloc<16>,32>::ForEach<<lambda_8caff1fb56577dba281c95d2caef1189> >   bstobjectarena.h:401
namespace f4m_1408152b0 {
namespace BSContainer {
enum ForEachResult {
    kStop = 0,
    kContinue = 1
};
}

class BSFixedString {
public:
    BSFixedString();
    BSFixedString(BSFixedString const& src) throw();
    void* m_pData;
};

struct __declspec(align(16)) NiPoint4 {
    union {
        __m128 m_kValue;
        float m_afValues[4];
    };
};

struct __declspec(align(16)) NiTransform {
    NiPoint4 m_kRow0;
    NiPoint4 m_kRow1;
    NiPoint4 m_kRow2;
    NiPoint4 m_kRow3;

    NiTransform() throw() { m_kRow3.m_afValues[3] = 1.0f; }
    NiTransform(NiTransform const& src) throw()
    {
        _mm_store_ps(m_kRow0.m_afValues, _mm_load_ps(src.m_kRow0.m_afValues));
        _mm_store_ps(m_kRow1.m_afValues, _mm_load_ps(src.m_kRow1.m_afValues));
        _mm_store_ps(m_kRow2.m_afValues, _mm_load_ps(src.m_kRow2.m_afValues));
        m_kRow3.m_afValues[3] = 1.0f;
        _mm_store_ps(m_kRow3.m_afValues, _mm_load_ps(src.m_kRow3.m_afValues));
    }
};

class BGSSynchronizedAnimationManager {
public:
    struct __declspec(align(16)) SceneEventData {
        NiTransform m_kTransform;
        uint32_t m_uiUnk40;
        BSFixedString m_kName;
    };
};

template <class T1, class T2>
struct BSTTuple {
    T1 first;
    T2 second;
};

template <int N>
struct BSTObjectArenaScrapAlignAlloc {
    void* m_pAlloc;
};

template <int N>
struct BSTObjectArenaHeapAlignAlloc {
    void* m_pAlloc;
};

struct CopySceneEventsFunctor;

template <class T, class Alloc, int N>
class BSTObjectArena : public Alloc {
public:
    struct Page {
        T m_kItems[N];
        Page* m_pNext;
    };

    Page* pHead;
    Page** ppTail;
    Page* pCurr;
    Page* pAvail;
    char* pCurrAddPos;
    char* pCurrHeadPos;
    uint32_t Size;

private:
    void* Reserve();

    friend struct CopySceneEventsFunctor;
};

typedef BSTTuple<BSFixedString, BGSSynchronizedAnimationManager::SceneEventData> SceneEvent;
typedef BSTObjectArena<SceneEvent, BSTObjectArenaScrapAlignAlloc<16>, 32> SceneEventArena;
typedef BSTObjectArena<SceneEvent, BSTObjectArenaHeapAlignAlloc<16>, 32> SceneEventHeapArena;

struct CopySceneEventsFunctor {
    SceneEventHeapArena* m_pArena;

    BSContainer::ForEachResult operator()(SceneEvent const& item) const
    {
        SceneEvent* p = static_cast<SceneEvent*>(m_pArena->Reserve());
        if (p) {
            new (p) SceneEvent(item);
        }
        return BSContainer::kContinue;
    }
};

// src: PC_PDB_2019 0x1408152b0
BSContainer::ForEachResult BSTObjectArena_ForEach_2(SceneEventArena const* self, CopySceneEventsFunctor const& aFunctor)
{
    SceneEventArena::Page* page = self->pHead;
    uint32_t count = self->Size;
    SceneEvent* item = reinterpret_cast<SceneEvent*>(self->pCurrHeadPos);
    SceneEvent* end = page->m_kItems + 32;

    if (!count) {
        return BSContainer::kContinue;
    }

    while (count--) {
        if (aFunctor(*item) == BSContainer::kStop) {
            return BSContainer::kStop;
        }
        ++item;
        if (item >= end) {
            page = page->m_pNext;
            if (!page) {
                continue;
            }
            item = reinterpret_cast<SceneEvent*>(page);
            end = reinterpret_cast<SceneEvent*>(page->m_kItems + 32);
        }
    }

    return BSContainer::kContinue;
}
}   // namespace f4m_1408152b0

// @f4 0x140815370
// BSTObjectArena<BSTTuple<BSFixedString,BGSSynchronizedAnimationManager::SceneEventData>,BSTObjectArenaScrapAlignAlloc<16>,32>::ForEach<<lambda_f37ef498b60c9f59a7cd2b5e5cbe2830> >   bstobjectarena.h:401
namespace f4m_140815380 {
void BSCRC32_GenerateCRC_2(uint32_t& auiCRC, const void* apData, uint32_t auiSize, uint32_t auiSeed);

namespace BSContainer {
enum ForEachResult { kStop = 0, kContinue = 1 };
}

struct SceneEventData {
    uint64_t unk00;
    uint64_t data[8];
    uint32_t hashOrId;
    uint32_t unk4C;
    uint64_t unk50;
};

struct SceneEventEntry {
    uint64_t key;
    uint64_t pad08;
    uint64_t data[8];
    uint32_t hashOrId;
    uint32_t pad54;
    uint64_t pad58;
};

struct SceneEventFunctor {
    uint32_t*& outHashes;
    int32_t& outIndex;

    BSContainer::ForEachResult operator()(const SceneEventEntry& entry) const {
        outHashes[outIndex++] = entry.hashOrId;
        BSCRC32_GenerateCRC_2(outHashes[outIndex++], entry.data, 0x40, 0);
        return BSContainer::kContinue;
    }
};

struct SceneEventArena {
    struct Page {
        SceneEventEntry items[32];
        Page* pNext;
    };

    uint64_t allocatorBase;
    Page* pHead;
    Page** ppTail;
    Page* pCurr;
    Page* pAvail;
    char* pCurrAddPos;
    char* pCurrHeadPos;
    uint32_t Size;

    BSContainer::ForEachResult BSTObjectArena_ForEach_3(const SceneEventFunctor& aFunctor) const;
};

// src: PC_PDB_2019 0x140815380
BSContainer::ForEachResult SceneEventArena::BSTObjectArena_ForEach_3(const SceneEventFunctor& aFunctor) const {
    Page* pPage = pHead;
    const SceneEventEntry* pEntry = reinterpret_cast<const SceneEventEntry*>(pCurrHeadPos);
    const SceneEventEntry* pPageEnd = pPage->items + 32;
    uint32_t remaining = Size;

    while (remaining != 0) {
        --remaining;
        if (aFunctor(*pEntry) == BSContainer::kStop) {
            return BSContainer::kStop;
        }
        ++pEntry;
        if (pEntry >= pPageEnd) {
            pPage = pPage->pNext;
            if (pPage) {
                pEntry = pPage->items;
                pPageEnd = pPage->items + 32;
            }
        }
    }
    return BSContainer::kContinue;
}
}   // namespace f4m_140815380

// @f4 0x140815440
// BSAnimationGraphManager::ForEachAnimationGraph<AnimationSystemUtils::VisithkbGraphFunctor<ChangeRegistrationForTransformDelta> >   bsanimationgraphmanager.h:157
namespace f4m_140815450 {
// Under memory context 0x73 and the owner's lock: walks the owner's small
// array and hands each element whose object has the wanted exact type to the
// visitor, stopping once the visitor asks to stop.

extern __declspec(thread) uint32_t etMemContextS;
extern void* BShkbAnimationGraph_GraphTypeName;

void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void** BShkbAnimationGraph_GetGraphTypeImpl(void* element);
int ChangeRegistrationForTransformDelta_op_call(void* visitor, void* element);

struct ContextSave_FUN_140815450
{
    explicit ContextSave_FUN_140815450(uint32_t context) : old(etMemContextS) { etMemContextS = context; }
    void Restore() { etMemContextS = old; }
    uint32_t old;
};

struct LockGuard_FUN_140815450
{
    explicit LockGuard_FUN_140815450(BSSpinLock* l) : lock(l) { BSSpinLock_Lock(lock, 0); }
    void Release()
    {
        if (lock)
        {
            lock->Unlock();
        }
    }
    BSSpinLock* lock;
};

struct Owner_FUN_140815450
{
    char pad00[0x40];
    uint32_t arrayFlags;   // 40: high bit set = elements stored inline
    void* arrayData;       // 48: inline storage or heap pointer
    uint32_t arraySize;    // 50
    char pad54[0xc8 - 0x54];
    BSSpinLock lock;       // c8
};

void BSAnimationGraphManager_ForEachAnimationGraph(Owner_FUN_140815450* owner, void** visitor)
{
    ContextSave_FUN_140815450 save(0x73);
    LockGuard_FUN_140815450 guard(&owner->lock);
    int result = 1;
    for (uint32_t i = 0; i < owner->arraySize; ++i)
    {
        if (result != 1)
            break;
        void** data = (owner->arrayFlags & 0x80000000) ? (void**)&owner->arrayData : (void**)owner->arrayData;
        void** slot = &data[i];
        result = 1;
        if (*slot && *BShkbAnimationGraph_GetGraphTypeImpl(*slot) == BShkbAnimationGraph_GraphTypeName)
            result = ChangeRegistrationForTransformDelta_op_call(*visitor, *slot);
    }
    guard.Release();
    save.Restore();
}
}   // namespace f4m_140815450

// @f4 0x140815560
// IAnimationGraphManagerHolder::ForEachAnimationGraph<AnimationSystemUtils::VisithkbGraphFunctor<ChangeRegistrationForTransformDelta> >   ianimationgraphmanagerholder.h:98
namespace f4m_140815570 {
// IAnimationGraphManagerHolder_ForEachAnimationGraph: asks the object for a reference-counted result (its virtual function 4 fills a pointer); when it
// gives one, hands it with a_arg to BSAnimationGraphManager_ForEachAnimationGraph, then drops the reference (deleting the result at zero).
// src: reasoned (the shape of a smart pointer local; name unknown)

class Result_140815570 {
public:
    virtual ~Result_140815570();

    volatile long refCount;  // 08
};

void BSAnimationGraphManager_ForEachAnimationGraph(Result_140815570* a_result, void* a_arg);

class Object_140815570 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual bool Unk04(Result_140815570** a_result);  // 20

    void IAnimationGraphManagerHolder_ForEachAnimationGraph(void* a_arg);
};

void Object_140815570::IAnimationGraphManagerHolder_ForEachAnimationGraph(void* a_arg)
{
    Result_140815570* result = 0;
    if (Unk04(&result)) {
        BSAnimationGraphManager_ForEachAnimationGraph(result, a_arg);
    }
    Result_140815570* held = result;
    if (held && _InterlockedDecrement(&held->refCount) == 0) {
        delete held;
    }
}
}   // namespace f4m_140815570

// @f4 0x1408155b0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,SyncData *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<uns   bstscattertable.h:342
namespace f4m_1408155c0 {
struct TableEntry
{
	uint32_t key;
	void* value;
	TableEntry* next;
};

struct TableHeader
{
	uint32_t unk00;
	uint32_t capacity;
	uint64_t unk08;
	TableEntry* sentinel;
};

// Finds the entry for key in the bucket chain and copies its value out.
bool BSTScatterTableKernel_GetAt(TableHeader* table, TableEntry* entries, uint32_t hash, const uint32_t* key, void** value)
{
	TableEntry* found = NULL;
	if (entries)
	{
		TableEntry* entry = &entries[hash & (table->capacity - 1)];
		if (entry && entry->next)
		{
			do
			{
				if (entry->key == *key)
				{
					found = entry;
					break;
				}
				entry = entry->next;
			} while (entry && entry != table->sentinel);
		}
	}
	bool ok = found != NULL;
	if (ok)
		*value = found->value;
	return ok;
}
}   // namespace f4m_1408155c0

// @f4 0x140815620
// BSTScatterTableKernel<BSTScatterTableTraits<SubgraphIdentifier,SyncData *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<SubgraphIdentifier>,BSTScatterTableHeapAllocator<BSTScatterTa   bstscattertable.h:342
namespace f4m_140815630 {
struct Node {
    uint64_t key;
    uint64_t val;
    Node* next;
};

struct Map {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    Node* end;

    bool BSTScatterTableKernel_GetAt_2(Node* buckets, uint32_t hash, const uint64_t* key, uint64_t* outVal);
};

bool Map::BSTScatterTableKernel_GetAt_2(Node* buckets, uint32_t hash, const uint64_t* key, uint64_t* outVal) {
    Node* found = 0;
    if (buckets) {
        Node* nd = &buckets[(capacity - 1) & hash];
        if (nd && nd->next) {
            do {
                if (nd->key == *key) {
                    found = nd;
                    break;
                }
                nd = nd->next;
            } while (nd && nd != end);
        }
    }
    bool ok = (found != 0);
    if (ok) {
        *outVal = found->val;
    }
    return ok;
}
}   // namespace f4m_140815630

// @f4 0x140815690
// BSTScatterTableKernel<BSTScatterTableTraits<SubgraphIdentifier,SyncData *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<SubgraphIdentifier>,BSTScatterTableHeapAllocator<BSTScatterTa   bstscattertable.h:342
namespace f4m_1408156a0 {
struct HashEntry
{
    unsigned long long key;     // 00
    unsigned long long value;   // 08
    HashEntry* next;            // 10
};

struct HashTableHeader_1408156a0
{
    unsigned int pad00;         // 00
    unsigned int capacity;      // 04
    unsigned long long pad08;   // 08
    HashEntry* sentinel;        // 10
};

bool BSTScatterTableKernel_GetAt_3(HashTableHeader_1408156a0* table, HashEntry* entries, unsigned int hash, const unsigned long long* key)
{
    HashEntry* found = 0;
    if (entries) {
        HashEntry* entry = &entries[hash & (table->capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == *key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
                if (!entry) {
                    break;
                }
            } while (entry != table->sentinel);
        }
    }
    return found ? true : false;
}
}   // namespace f4m_1408156a0

// @f4 0x140815700
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,BGSSynchronizedAnimationManager::SceneEventData &,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTa   bstscattertable.h:342
namespace f4m_140815710 {
struct HashNode_140815710 {
    uint64_t key;
    uint64_t unk08;
    HashNode_140815710* next;
};

struct HashTable_140815710 {
    uint32_t unk00;
    uint32_t bucketMask;
    uint64_t unk08;
    HashNode_140815710* end;
    uint64_t unk18;
    HashNode_140815710* buckets;
};

void BGSSynchronizedAnimationManager_SceneEventData_op_assign(void* out, uint64_t value);

bool BSTScatterTableKernel_GetAt_4(HashTable_140815710* table, HashNode_140815710* buckets, uint32_t hash, uint64_t* key, void* out)
{
    HashNode_140815710* found = nullptr;
    if (buckets != nullptr)
    {
        uint64_t index = (uint64_t)(table->bucketMask - 1) & hash;
        HashNode_140815710* node = &buckets[index];
        if (node != nullptr && node->next != nullptr)
        {
            do
            {
                if (node->key == *key)
                {
                    found = node;
                    break;
                }
                node = node->next;
            } while (node != nullptr && node != table->end);
        }
    }

    bool any = found != nullptr;
    if (any)
        BGSSynchronizedAnimationManager_SceneEventData_op_assign(out, found->unk08);
    return any;
}
}   // namespace f4m_140815710

// @f4 0x140815770
// IsInArray<BSTEventSink<BSTransformDeltaEvent> *,ArrayEqualFunctor<BSTEventSink<BSTransformDeltaEvent> *,BSTEventSink<BSTransformDeltaEvent> *>,BSTArrayHeapAllocator,BSTEventSink<BSTransformDeltaEvent>   bstarrayalg.h:305
namespace f4m_140815780 {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray contains, one instance of the template). Whether some item equals item.
bool IsInArray_f(const PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (static_cast<void* const*>(array->data)[i] == item) {
            index = i;
        }
    }
    return index != -1;
}
}   // namespace f4m_140815780

// @f4 0x1408157d0
// IsInArray<BSTEventSink<BSTransformDeltaEvent> *,BSTArrayHeapAllocator,BSTEventSink<BSTransformDeltaEvent> *>   bstarrayalg.h:310
namespace f4m_1408157e0 {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray contains, one instance of the template). Whether some item equals item.
bool IsInArray_2(const PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (static_cast<void* const*>(array->data)[i] == item) {
            index = i;
        }
    }
    return index != -1;
}
}   // namespace f4m_1408157e0

// @f4 0x140815830
// IsInArray<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,ArrayEqualFunctor<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,BSPointerHandle<TESObjectREFR,BSUntypedPointerHand   bstarrayalg.h:305
namespace f4m_140815840 {
struct KeyArrayStorage
{
    const int32_t* entries;
    uint32_t capacity;
};

struct KeyCollection
{
    const void* vtable;
    KeyArrayStorage storage;
    uint32_t count;
};

bool IsInArray_3(const KeyCollection* collection, const int32_t& key)
{
    const uint32_t count = collection->count;
    int32_t foundIndex = -1;
    uint32_t index = 0;
    if (count)
    {
        size_t offset = 0;
        do
        {
            if (foundIndex != -1)
                break;
            const uint8_t* entries = reinterpret_cast<const uint8_t*>(collection->storage.entries);
            if (*reinterpret_cast<const int32_t*>(entries + offset) == key)
                foundIndex = static_cast<int32_t>(index);
            ++index;
            offset += sizeof(key);
        } while (index < count);
    }

    return foundIndex != -1;
}
}   // namespace f4m_140815840

// @f4 0x140815890
// IsInArray<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,BSScrapArrayAllocator,BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> > >   bstarrayalg.h:310
namespace f4m_1408158a0 {
struct SearchArray
{
    uint8_t unknown000[0x8];
    uint32_t* entries;
    uint8_t unknown010[0x8];
    uint32_t count;
};

struct SearchValue
{
    uint32_t value;
};

bool IsInArray_4(SearchArray* array, SearchValue* target)
{
    uint32_t count = array->count;
    int found = -1;
    for (uint32_t i = 0; i < count && found == -1; ++i)
    {
        if (array->entries[i] == target->value)
            found = (int)i;
    }
    return found != -1;
}
}   // namespace f4m_1408158a0

// @f4 0x1408158f0
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,SyncData *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsig   bstscattertable.h:962
namespace f4m_140815900 {
struct PoolEntry {
    char field_00[8];
    char payload[8];
    void* handle;
};

struct PoolOwner {
    char field_00[4];
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0C;
    char field_10[0x10];
    PoolEntry* entries;
};

struct PoolAllocator;

extern int DAT_1438cce00;
extern PoolAllocator DAT_1438cc980;

void MemoryManager_UpdateInitState(PoolAllocator* allocator, int* state);
void MemoryManager_Deallocate(PoolAllocator* allocator, void* block, int flags);

void BSTScatterTableBase_KillTable(PoolOwner* owner, void (*release)(PoolEntry*, void*), bool freeEntries)
{
    PoolEntry* entry = owner->entries;
    if (entry != 0) {
        uint32_t remaining = owner->count;
        while (remaining != 0) {
            remaining--;
            if (entry->handle != 0) {
                release(entry, entry->payload);
                entry->handle = 0;
            }
            entry++;
        }
        if (freeEntries) {
            PoolEntry* block = owner->entries;
            if (DAT_1438cce00 != 2) {
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            }
            MemoryManager_Deallocate(&DAT_1438cc980, block, 0);
            owner->count = 0;
            owner->entries = 0;
        }
    } else {
        owner->count = 0;
    }
    owner->field_08 = owner->count;
    owner->field_0C = owner->count;
}
}   // namespace f4m_140815900

// @f4 0x1408159b0
// BSTScatterTableBase<BSTScatterTableTraits<SubgraphIdentifier,SyncData *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<SubgraphIdentifier>,BSTScatterTableHeapAllocator<BSTScatterTabl   bstscattertable.h:962
namespace f4m_1408159c0 {
struct PoolEntry {
    char field_00[8];
    char payload[8];
    void* handle;
};

struct PoolOwner {
    char field_00[4];
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0C;
    char field_10[0x10];
    PoolEntry* entries;
};

struct PoolAllocator;

extern int DAT_1438cce00;
extern PoolAllocator DAT_1438cc980;

void MemoryManager_UpdateInitState(PoolAllocator* allocator, int* state);
void MemoryManager_Deallocate(PoolAllocator* allocator, void* block, int flags);

void BSTScatterTableBase_KillTable_2(PoolOwner* owner, void (*release)(PoolEntry*, void*), bool freeEntries)
{
    PoolEntry* entry = owner->entries;
    if (entry != 0) {
        uint32_t remaining = owner->count;
        while (remaining != 0) {
            remaining--;
            if (entry->handle != 0) {
                release(entry, entry->payload);
                entry->handle = 0;
            }
            entry++;
        }
        if (freeEntries) {
            PoolEntry* block = owner->entries;
            if (DAT_1438cce00 != 2) {
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            }
            MemoryManager_Deallocate(&DAT_1438cc980, block, 0);
            owner->count = 0;
            owner->entries = 0;
        }
    } else {
        owner->count = 0;
    }
    owner->field_08 = owner->count;
    owner->field_0C = owner->count;
}
}   // namespace f4m_1408159c0

// @f4 0x140815a70
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,BGSSynchronizedAnimationManager::SceneEventData &,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTabl   bstscattertable.h:962
namespace f4m_140815a80 {
struct FixedString
{
    const char* text;
};

struct HashEntry
{
    FixedString key;
    void* value;
    HashEntry* next;
};

struct HashTable
{
    uint32_t growth;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t nextFree;
    HashEntry* sentinel;
    void* allocator;
    HashEntry* entries;
};

struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void BSFixedString_dtor(FixedString* key);
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* allocation, bool aligned);

typedef void (*EntryCleanup)(const FixedString& key, void* value);

void BSTScatterTableBase_KillTable_3(HashTable* table, EntryCleanup cleanup, bool releaseStorage)
{
    HashEntry* entry = table->entries;
    if (entry)
    {
        uint32_t remaining = table->capacity;
        while (remaining != 0)
        {
            --remaining;
            if (entry->next)
            {
                cleanup(entry->key, entry->value);
                entry->next = 0;
                BSFixedString_dtor(&entry->key);
            }
            ++entry;
        }
        if (releaseStorage)
        {
            HashEntry* allocation = table->entries;
            if (DAT_1438cce00 != 2)
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            MemoryManager_Deallocate(&DAT_1438cc980, allocation, false);
            table->capacity = 0;
            table->entries = 0;
        }
    }
    else
    {
        table->capacity = 0;
    }
    table->freeCount = table->capacity;
    table->nextFree = table->capacity;
}
}   // namespace f4m_140815a80

// @f4 0x140815b30
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,SyncData *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsig   bstscattertable.h:962
namespace f4m_140815b40 {
struct HashTable_140817810;
struct BucketEntry_140815b40;
struct BucketObject_140815b40;

void BSTScatterTableBase_dtor(HashTable_140817810*);
void BSTObjectArena_Clear(BucketObject_140815b40*, uint8_t);
void MemoryManager_Deallocate(void* global, void* block, int mode);
void MemoryManager_UpdateInitState(void* global, void* flag);

extern uint8_t DAT_1438cc980[];
extern uint32_t DAT_1438cce00;

struct BucketTable_140815b40 {
    uint32_t unk00;
    uint32_t count;
    uint32_t unk08;
    uint32_t unk0c;
    uint64_t unk10;
    uint64_t unk18;
    BucketEntry_140815b40* entries;
};

struct BucketEntry_140815b40 {
    uint64_t unk00;
    BucketObject_140815b40* object;
    int64_t unk10;
};

struct BucketObject_140815b40 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
};

int BSTScatterTableBase_KillTable_4(BucketTable_140815b40* self, void* unused, bool freeAll)
{
    BucketEntry_140815b40* entry = self->entries;
    if (entry != nullptr)
    {
        uint32_t remaining = self->count;
        while (remaining--)
        {
            if (entry->unk10 != 0)
            {
                BucketObject_140815b40* object = entry->object;
                if (object != nullptr)
                {
                    BSTScatterTableBase_dtor((HashTable_140817810*)&object->unk40);
                    BSTObjectArena_Clear(object, 1);
                    if (DAT_1438cce00 != 2)
                    {
                        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
                    }
                    MemoryManager_Deallocate(DAT_1438cc980, object, 0);
                }
                entry->unk10 = 0;
            }
            ++entry;
        }
        if (freeAll)
        {
            BucketEntry_140815b40* released = self->entries;
            if (DAT_1438cce00 != 2)
            {
                MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
            }
            MemoryManager_Deallocate(DAT_1438cc980, released, 0);
            self->count = 0;
            self->entries = nullptr;
        }
    }
    else
    {
        self->count = 0;
    }
    self->unk08 = self->count;
    self->unk0c = self->count;
    return self->count;
}
}   // namespace f4m_140815b40

// @f4 0x140815c40
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,SyncData *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<uns   bstscattertable.h:438
namespace f4m_140815c50 {
struct HashEntry
{
    uint32_t key;
    uintptr_t value;
    HashEntry* next;
};

struct HashTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    HashEntry* chainEnd;
};

extern HashEntry* BSTScatterTableKernel_GetNewEntry(HashTable* table, HashEntry* entries);
extern void BSCRC32_GenerateCRC_3(uint32_t* result, uint32_t key, uint32_t seed);

inline void Fill(HashEntry* entry, HashEntry* next, const uint32_t* key, const uintptr_t* value)
{
    entry->key = *key;
    entry->value = *value;
    entry->next = next;
}

inline HashEntry* Find(HashTable* table, HashEntry* start, const uint32_t* key)
{
    HashEntry* entry = start;
    do {
        if (entry->key == *key) {
            return entry;
        }
        entry = entry->next;
    } while (entry != table->chainEnd);
    return 0;
}

// Inserts a key and value into a chained scatter table, or updates the value of an existing key.
bool BSTScatterTableKernel_SetAt_2(HashTable* table, HashEntry* entries, uint32_t hash, const uint32_t* key, const uintptr_t* value)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            Fill(bucket, table->chainEnd, key, value);
            --table->freeCount;
            inserted = true;
        } else {
            HashEntry* found = Find(table, bucket, key);
            if (found) {
                found->value = *value;
                inserted = true;
            } else {
                HashEntry* freeEntry = BSTScatterTableKernel_GetNewEntry(table, entries);
                if (freeEntry) {
                    uint32_t residentHash;
                    BSCRC32_GenerateCRC_3(&residentHash, bucket->key, 0);
                    HashEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
                    if (bucket == home) {
                        Fill(freeEntry, bucket->next, key, value);
                        bucket->next = freeEntry;
                    } else {
                        while (home->next != bucket) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                        home->next = freeEntry;
                        Fill(bucket, table->chainEnd, key, value);
                    }
                    inserted = true;
                }
            }
        }
    }
    return inserted;
}
}   // namespace f4m_140815c50

// @f4 0x140815db0
// BSTScatterTableKernel<BSTScatterTableTraits<SubgraphIdentifier,SyncData *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<SubgraphIdentifier>,BSTScatterTableHeapAllocator<BSTScatterTa   bstscattertable.h:438
namespace f4m_140815dc0 {
// BSTScatterTable<uint64_t, uint64_t>  // src: modding community
struct ScatterTableEntry {
    uint64_t           key;
    uint64_t           value;
    ScatterTableEntry* next;

    void Set(const uint64_t& newKey, const uint64_t& newValue, ScatterTableEntry* nextEntry) {
        key   = newKey;
        value = newValue;
        next  = nextEntry;
    }
};

struct BSTScatterTable;

extern "C" ScatterTableEntry* BSTScatterTableKernel_GetNewEntry_2(BSTScatterTable* table, ScatterTableEntry* entries);
extern "C" void               BSCRC32_GenerateCRC(uint32_t* outHash, uint64_t key, uint32_t seed);

struct BSTScatterTable {
    uint32_t           flagsOrReserved;
    uint32_t           capacity;
    uint32_t           freeCount;
    uint32_t           lastFreeIndex;
    ScatterTableEntry* sentinel;

    // BSTScatterTable<uint64_t, uint64_t>::InsertEntry instantiation; exact owner unverified
    bool BSTScatterTableKernel_SetAt_3(
        ScatterTableEntry* entries,
        uint32_t           hash,
        const uint64_t*    key,
        const uint64_t*    value);
};

bool BSTScatterTable::BSTScatterTableKernel_SetAt_3(
    ScatterTableEntry* entries,
    uint32_t           hash,
    const uint64_t*    key,
    const uint64_t*    value) {
    bool result = false;
    if (entries) {
        ScatterTableEntry* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            entry->Set(*key, *value, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterTableEntry* cur = entry;
            do {
                if (cur->key == *key) {
                    cur->value = *value;
                    result     = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);

            if (!result) {
                ScatterTableEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_2(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC(&existingHash, entry->key, 0);
                    ScatterTableEntry* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        freeEntry->Set(*key, *value, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(
                            freeEntry,
                            sizeof(ScatterTableEntry),
                            entry,
                            sizeof(ScatterTableEntry));
                        home->next = freeEntry;
                        entry->Set(*key, *value, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_140815dc0

// @f4 0x140815f20
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,BGSSynchronizedAnimationManager::SceneEventData &,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTa   bstscattertable.h:438
namespace f4m_140815f30 {
typedef void* PtrT_140815f30;
struct FixedStr_140815f30 { const void* pData; };
extern "C" {
void BSFixedString_ctor(FixedStr_140815f30* dst, const FixedStr_140815f30* src);
void BGSSynchronizedAnimationManager_SceneEventData_op_assign(void* dst, const void* src);
}
struct ScatterEntry_140815f30;
struct ScatterTable_140815f30;

extern "C" {
void BSTScatterTableKernel_ConstructEntry(ScatterEntry_140815f30* dst, ScatterEntry_140815f30* next, const FixedStr_140815f30* key, const PtrT_140815f30* value);
}
extern ScatterEntry_140815f30* BSTScatterTableKernel_GetNewEntry_3(ScatterTable_140815f30* table, ScatterEntry_140815f30* entries);
extern void BSCRC32_GenerateCRC(uint32_t* outHash, const void* key, uint32_t seed);

struct ScatterEntry_140815f30 {
    FixedStr_140815f30 key;
    PtrT_140815f30 value;
    ScatterEntry_140815f30* next;

    __forceinline ScatterEntry_140815f30(ScatterEntry_140815f30* nextEntry, const FixedStr_140815f30& newKey, const PtrT_140815f30& newValue) {
        BSFixedString_ctor(&key, &newKey); value = (void*)&newValue; next = nextEntry;
    }
};

struct ScatterTable_140815f30 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_140815f30* sentinel;

    bool SetAt(ScatterEntry_140815f30* entries, uint32_t hash, const FixedStr_140815f30* key, const PtrT_140815f30* value);
};

// src: PC_PDB_2019 0x140815f30
bool ScatterTable_140815f30::SetAt(ScatterEntry_140815f30* entries, uint32_t hash, const FixedStr_140815f30* key, const PtrT_140815f30* value) {
    bool result = false;
    if (entries) {
        ScatterEntry_140815f30* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry_140815f30(sentinel, *key, *value);
            --freeCount;
            result = true;
        } else {
            ScatterEntry_140815f30* cur = entry;
            do {
                if (cur->key.pData == key->pData) {
                    BGSSynchronizedAnimationManager_SceneEventData_op_assign(cur->value, value);
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);
            if (!result) {
                ScatterEntry_140815f30* freeEntry = BSTScatterTableKernel_GetNewEntry_3(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC(&existingHash, entry->key.pData, 0);
                    ScatterEntry_140815f30* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        BSTScatterTableKernel_ConstructEntry(freeEntry, entry->next, key, value);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry_140815f30), entry, sizeof(ScatterEntry_140815f30));
                        home->next = freeEntry;
                        BSTScatterTableKernel_ConstructEntry(entry, sentinel, key, value);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_140815f30

// @f4 0x140816090
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,SyncData *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsig   bstscattertable.h:1058
namespace f4m_1408160a0 {
struct Key {
    uint32_t value;
};

struct Object {
    char field_00[0x20];
    void* field_20;
};

void BSCRC32_GenerateCRC_3(Key* key, uint32_t id, uint32_t flag);
bool BSTScatterTableKernel_SetAt_2(Object* object, void* first, uint32_t key, uint32_t* id, void* arg, void* extra);
void BSTScatterTableBase_Rehash_2(Object* object);

// Retries an operation until it succeeds.
void BSTScatterTableBase_SetAtImpl_2(Object* object, uint32_t* id, void* arg, void* extra)
{
    Key key;
    BSCRC32_GenerateCRC_3(&key, *id, 0);
    uint32_t value = key.value;
    while (!BSTScatterTableKernel_SetAt_2(object, object->field_20, value, id, arg, extra))
        BSTScatterTableBase_Rehash_2(object);
}
}   // namespace f4m_1408160a0

// @f4 0x140816120
// BSTScatterTableBase<BSTScatterTableTraits<SubgraphIdentifier,SyncData *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<SubgraphIdentifier>,BSTScatterTableHeapAllocator<BSTScatterTabl   bstscattertable.h:1058
namespace f4m_140816130 {
struct ScatterTable {
    uint64_t state;
    uint64_t count;
    uint64_t capacity;
    uint64_t flags;
    void* entries;
};

void BSTScatterTableBase_Rehash_3(ScatterTable* table);
void BSCRC32_GenerateCRC(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt_3(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl_3(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_3(table, table->entries, keyHash, key, value, extra)) {
        BSTScatterTableBase_Rehash_3(table);
    }
}
}   // namespace f4m_140816130

// @f4 0x1408161b0
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,BGSSynchronizedAnimationManager::SceneEventData &,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTabl   bstscattertable.h:1058
namespace f4m_1408161c0 {
struct ScatterTable {
    uint64_t state;
    uint64_t count;
    uint64_t capacity;
    uint64_t flags;
    void* entries;
};

void BSTScatterTableBase_Rehash(ScatterTable* table);
void BSCRC32_GenerateCRC(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl_4(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt(table, table->entries, keyHash, key, value, extra)) {
        BSTScatterTableBase_Rehash(table);
    }
}
}   // namespace f4m_1408161c0

// @f4 0x140816240
// BSAnimationGraphManager::VisitActiveGraph<AnimationSystemUtils::VisithkbGraphFunctor<`anonymous namespace'::GetAnimTimeFunctor> >   bsanimationgraphmanager.h:183
namespace f4m_140816250 {
// The interlocked intrinsics take a pointer to a volatile long.
typedef volatile long InterlockedLong;

extern __declspec(thread) uint32_t etMemContextS;

void BSSpinLock_Lock(BSSpinLock* lock, uint32_t spinCount) throw();
void** BShkbAnimationGraph_GetGraphTypeImpl(void* entry) throw();
void GetAnimTimeFunctor_op_call(void* target, void* entry) throw();

extern void* BShkbAnimationGraph_GraphTypeName;

struct BSAutoLock {
    BSAutoLock(BSSpinLock* lock) : lock(lock) { BSSpinLock_Lock(lock, 0); }
    ~BSAutoLock()
    {
        if (lock) {
            uint32_t count = lock->lockCount;
            if (count - 1 == 0) {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((InterlockedLong*)&lock->lockCount, 0, count);
            } else {
                _InterlockedDecrement((InterlockedLong*)&lock->lockCount);
            }
        }
    }
    BSSpinLock* lock;
};

// Sets the thread's current context id for the lifetime of the scope.
struct ScopedThreadContext {
    ScopedThreadContext(uint32_t context) : saved(etMemContextS) { etMemContextS = context; }
    ~ScopedThreadContext() { etMemContextS = saved; }
    uint32_t saved;
};

// A one-slot small array of entry pointers (inline storage while the top capacity bit is set).
struct EntrySmallArray140816250 {
    uint32_t capacity;
    union {
        void** heapData;
        void* localData[1];
    };
    BSTArrayBase count;

    void** GetData() { return (capacity & 0x80000000) ? localData : heapData; }
};

struct EntryQueue140816250 {
    char pad00[0x40];
    EntrySmallArray140816250 entries;
    char pad58[0xc8 - 0x58];
    BSSpinLock lock;
    char padD0[0x8];
    uint32_t currentIndex;
};

// src: reasoned name (passes the current queue entry to the target when it is of the expected type)
void ProcessCurrentEntry_140816250(EntryQueue140816250* queue, void** target)
{
    ScopedThreadContext context(0x73);
    BSAutoLock guard(&queue->lock);
    uint32_t index = queue->currentIndex;
    if (index < queue->entries.count.size) {
        void** slot = &queue->entries.GetData()[index];
        if (*slot && *BShkbAnimationGraph_GetGraphTypeImpl(*slot) == BShkbAnimationGraph_GraphTypeName)
            GetAnimTimeFunctor_op_call(*target, *slot);
    }
}
}   // namespace f4m_140816250

// @f4 0x140816360
// BSTArray<BSTEventSource<BSTransformDeltaEvent> *,BSTArrayHeapAllocator>::BSTArray<BSTEventSource<BSTransformDeltaEvent> *,BSTArrayHeapAllocator>   bstarray.inl:102
namespace f4m_140816370 {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown140816370Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// BSTArrayHeapAllocator::BSTArrayHeapAllocator, BSTArrayBase::BSTArrayBase and BSTArrayBase::InitialReserve.
// src: f4decomp_symbols.json
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator) throw();
void BSTArrayBase_ctor(BSTArrayBase* base) throw();
bool BSTArrayBase_InitialReserve(BSTArrayBase* base, Unknown140816370Functor& functor, uint32_t count, uint32_t itemSize);

template <class Event>
class BSTEventSource;

class BSTransformDeltaEvent;

// A BSTArray<BSTEventSource<BSTransformDeltaEvent>*> on the heap allocator.  src: PC_PDB_2019 0x140816370
class Unknown140816370 {
public:
    // The copy constructor.  src: PC_PDB_2019 0x140816370
    Unknown140816370* BSTArray_ctor(const Unknown140816370& aCopy);

    BSTEventSource<BSTransformDeltaEvent>* const* begin() const
    {
        BSTEventSource<BSTransformDeltaEvent>* const* first = nullptr;
        if (base.size) {
            first = static_cast<BSTEventSource<BSTransformDeltaEvent>* const*>(allocator.data);
        }
        return first;
    }
    BSTEventSource<BSTransformDeltaEvent>* const* end() const
    {
        BSTEventSource<BSTransformDeltaEvent>* const* last;
        if (base.size == 0) {
            last = nullptr;
        } else {
            last = static_cast<BSTEventSource<BSTransformDeltaEvent>* const*>(allocator.data) + base.size;
        }
        return last;
    }

    void InitialReserve(uint32_t count)
    {
        Unknown140816370Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = &allocator;
        BSTArrayBase_InitialReserve(&base, functor, count, sizeof(BSTEventSource<BSTransformDeltaEvent>*));
    }

    void Add(BSTEventSource<BSTransformDeltaEvent>* const& item)
    {
        Unknown140816370Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity, sizeof(BSTEventSource<BSTransformDeltaEvent>*));
        functor.vtable = DAT_142c496c8;
        if (index != 0xffffffff) {
            new (static_cast<BSTEventSource<BSTransformDeltaEvent>**>(allocator.data) + index) BSTEventSource<BSTransformDeltaEvent>*(item);
        }
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

Unknown140816370* Unknown140816370::BSTArray_ctor(const Unknown140816370& aCopy)
{
    BSTArrayHeapAllocator_ctor(&allocator);
    BSTArrayBase_ctor(&base);
    InitialReserve(aCopy.base.size);
    BSTEventSource<BSTransformDeltaEvent>* const* item = aCopy.begin();
    BSTEventSource<BSTransformDeltaEvent>* const* last = aCopy.end();
    for (; item != last; ++item) {
        Add(*item);
    }
    return this;
}
}   // namespace f4m_140816370

// @f4 0x140816450
// BSTArray<BSTEventSource<BSTransformDeltaEvent> *,BSTArrayHeapAllocator>::BSTArray<BSTEventSource<BSTransformDeltaEvent> *,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_140816460 {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_2(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace f4m_140816460

// @f4 0x140816470
// BSTArray<CharacterData,BSTAlignedHeapArrayAllocator<16>::Allocator>::BSTArray<CharacterData,BSTAlignedHeapArrayAllocator<16>::Allocator>   bstarray.inl:56
namespace f4m_140816480 {
extern void BSTArrayBase_ctor(BSTArrayBase*);
extern const void* const DAT_142c6b140[];
extern void BSTAlignedHeapArrayAllocatorBase_ctor(void*);
extern bool BSTArrayBase_InitialReserve(BSTArrayBase*, void*, uint32_t, uint32_t);

// src: REASONED initializes the array and reserves storage with the allocator identified by RTTI.
uint8_t* InitializeAlignedArrayFor150ByteEntries(uint8_t* fields, uint32_t count) {
    BSTAlignedHeapArrayAllocatorBase_ctor(fields);
    BSTArrayBase* entries = reinterpret_cast<BSTArrayBase*>(fields + 0x10);
    BSTArrayBase_ctor(entries);
    const void* callback[] = {DAT_142c6b140, fields};
    BSTArrayBase_InitialReserve(entries, callback, count, 0x150);
    return fields;
}
}   // namespace f4m_140816480

// @f4 0x1408164d0
// BSTArray<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,BSTSmallArrayHeapAllocator<8> >::BSTArray<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,BSTSmallArrayHeapAllocator<   bstarray.inl:43
namespace f4m_1408164e0 {
void BSTArrayBase_ctor(void*);

void* BSTArray_ctor_3(void* apArg1)
{
    *(int*)apArg1 = 0x80000000;
    BSTArrayBase_ctor((char*)apArg1 + 0x10);
    return apArg1;
}
}   // namespace f4m_1408164e0

// @f4 0x140816500
// BSTArray<BSTSmartPointer<BGSSynchronizedAnimationInstance,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>::BSTArray<BSTSmartPointer<BGSSynchronizedAnimationInstance,BSTSmartPointerIntrusiveRe   bstarray.inl:43
namespace f4m_140816510 {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_4(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace f4m_140816510

// @f4 0x1408166c0
// BSTObjectArena<BSTTuple<SubgraphIdentifier,BGSSynchronizedAnimationManager::SceneEventData>,BSTObjectArenaScrapAlignAlloc<16>,32>::BSTObjectArena<BSTTuple<SubgraphIdentifier,BGSSynchronizedAnimationMa   bstobjectarena.h:145
namespace f4m_1408166d0 {
void BSTObjectArenaScrapAllocBase_ctor(void*);

struct Object
{
    uint8_t pad0[0x8];
    void* field1;
    void* field2;
    void* field3;
    void* field4;
    void* field5;
    void* field6;
    int32_t field7;
};

void* BSTObjectArena_ctor(void* apArg1)
{
    BSTObjectArenaScrapAllocBase_ctor(apArg1);
    Object* obj = static_cast<Object*>(apArg1);
    obj->field3 = nullptr;
    obj->field4 = nullptr;
    obj->field1 = nullptr;
    obj->field2 = (uint8_t*)apArg1 + 8;
    obj->field5 = nullptr;
    obj->field6 = nullptr;
    obj->field7 = 0;
    return apArg1;
}
}   // namespace f4m_1408166d0

// @f4 0x140816720
// BSTObjectArena<BSTTuple<BSFixedString,BGSSynchronizedAnimationManager::SceneEventData>,BSTObjectArenaScrapAlignAlloc<16>,32>::BSTObjectArena<BSTTuple<BSFixedString,BGSSynchronizedAnimationManager::Sce   bstobjectarena.h:145
namespace f4m_140816730 {
void BSTObjectArenaScrapAllocBase_ctor(void*);

struct Object
{
    uint8_t pad0[0x8];
    void* field1;
    void* field2;
    void* field3;
    void* field4;
    void* field5;
    void* field6;
    int32_t field7;
};

void* BSTObjectArena_ctor_2(void* apArg1)
{
    BSTObjectArenaScrapAllocBase_ctor(apArg1);
    Object* obj = static_cast<Object*>(apArg1);
    obj->field3 = nullptr;
    obj->field4 = nullptr;
    obj->field1 = nullptr;
    obj->field2 = (uint8_t*)apArg1 + 8;
    obj->field5 = nullptr;
    obj->field6 = nullptr;
    obj->field7 = 0;
    return apArg1;
}
}   // namespace f4m_140816730

// @f4 0x140816760
// BSTObjectArena<CharacterData,BSTObjectArenaScrapAlignAlloc<16>,32>::BSTObjectArena<CharacterData,BSTObjectArenaScrapAlignAlloc<16>,32>   bstobjectarena.h:145
namespace f4m_140816770 {
void BSTObjectArenaScrapAllocBase_ctor(void*);

struct Object
{
    uint8_t pad0[0x8];
    void* field1;
    void* field2;
    void* field3;
    void* field4;
    void* field5;
    void* field6;
    int32_t field7;
};

void* BSTObjectArena_ctor_3(void* apArg1)
{
    BSTObjectArenaScrapAllocBase_ctor(apArg1);
    Object* obj = static_cast<Object*>(apArg1);
    obj->field3 = nullptr;
    obj->field4 = nullptr;
    obj->field1 = nullptr;
    obj->field2 = (uint8_t*)apArg1 + 8;
    obj->field5 = nullptr;
    obj->field6 = nullptr;
    obj->field7 = 0;
    return apArg1;
}
}   // namespace f4m_140816770

// @f4 0x1408168b0
// BSTScatterTableDefaultKVStorage<BSFixedString,BGSSynchronizedAnimationManager::SceneEventData &>::BSTScatterTableDefaultKVStorage<BSFixedString,BGSSynchronizedAnimationManager::SceneEventData &>   bstscattertable.h:1611
namespace f4m_1408168c0 {
// src: reasoned name. A BSFixedString followed by a pointer-sized value.
struct NamedValuePair {
    void* name;   // 00  BSFixedString handle
    void* value;  // 08
};

void BSFixedString_ctor(NamedValuePair* string, const char* text);  // BSFixedString's constructor from text

// src: reasoned name (one instance of a pair constructor, written out as a free function). Makes the name from
// the text, stores the value and returns the pair.
NamedValuePair* BSTScatterTableDefaultKVStorage_ctor(NamedValuePair* pair, const char* text, void* value)
{
    BSFixedString_ctor(pair, text);
    pair->value = value;
    return pair;
}
}   // namespace f4m_1408168c0

// @f4 0x140816920
// BSTScatterTableEntry<BSFixedString,BGSSynchronizedAnimationManager::SceneEventData &,BSTScatterTableDefaultKVStorage>::BSTScatterTableEntry<BSFixedString,BGSSynchronizedAnimationManager::SceneEventDat   bstscattertable.h:70
namespace f4m_140816930 {
// src: reasoned name. A name and two pointer-sized values.
struct NamedPair930 {
    void* name;    // 00
    void* first;   // 08
    void* second;  // 10
};

void BSFixedString_ctor(void* name, const void* source);  // builds the name

// src: reasoned name (a constructor, written out). Builds the name from the source and keeps the two values;
// returns the object.
NamedPair930* BSTScatterTableEntry_ctor(NamedPair930* object, void* second, const void* source, void* first)
{
    BSFixedString_ctor(&object->name, source);
    object->first = first;
    object->second = second;
    return object;
}
}   // namespace f4m_140816930

// @f4 0x140816ad0
// BSTSmallArray<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,2>::BSTSmallArray<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,2>   bstsmallarray.inl:129
namespace f4m_140816ae0 {
void BSTArrayBase_ctor(void*);

void* BSTSmallArray_ctor(void* apArg1)
{
    *(int*)apArg1 = 0x80000000;
    BSTArrayBase_ctor((char*)apArg1 + 0x10);
    return apArg1;
}
}   // namespace f4m_140816ae0

// @f4 0x140816b30
// BSTTuple<SubgraphIdentifier,BGSSynchronizedAnimationManager::SceneEventData>::BSTTuple<SubgraphIdentifier,BGSSynchronizedAnimationManager::SceneEventData>   bsttuple.h:35
namespace f4m_140816b40 {
class BSFixedString {
public:
    BSFixedString(const BSFixedString&);
    void* data;
};

// Four aligned rows. The last component is forced to 1, then the source row overwrites it.
// src: reasoned from the movaps copy and the 1.0f store.
struct __declspec(align(16)) Rows {
    __m128 row0;
    __m128 row1;
    __m128 row2;
    __m128 row3;
    Rows(const Rows& other);
};

Rows::Rows(const Rows& other) {
    _mm_store_ps(&row0.m128_f32[0], _mm_load_ps(&other.row0.m128_f32[0]));
    _mm_store_ps(&row1.m128_f32[0], _mm_load_ps(&other.row1.m128_f32[0]));
    _mm_store_ps(&row2.m128_f32[0], _mm_load_ps(&other.row2.m128_f32[0]));
    row3.m128_f32[3] = 1.0f;
    _mm_store_ps(&row3.m128_f32[0], _mm_load_ps(&other.row3.m128_f32[0]));
}

// Copies a keyed transform and its name. src: reasoned from the movaps copy and the string constructor.
struct __declspec(align(16)) KeyedTransform {
    uint64_t key;
    Rows rows;
    float extra;
    BSFixedString name;
    KeyedTransform(const KeyedTransform& other);
};

KeyedTransform::KeyedTransform(const KeyedTransform& other)
    : key(other.key), rows(other.rows), extra(other.extra), name(other.name) {}
}   // namespace f4m_140816b40

// @f4 0x140816b90
// BSTTuple<SubgraphIdentifier,BGSSynchronizedAnimationManager::SceneEventData>::BSTTuple<SubgraphIdentifier,BGSSynchronizedAnimationManager::SceneEventData>   bsttuple.h:30
namespace f4m_140816ba0 {
class BSFixedString
{
public:
    BSFixedString();
    BSFixedString(const BSFixedString&);
    ~BSFixedString();

private:
    const char* data;
};

class NiMatrix3
{
public:
    NiMatrix3(const NiMatrix3& other)
    {
        _mm_store_ps(rows[0].m128_f32, _mm_load_ps(other.rows[0].m128_f32));
        _mm_store_ps(rows[1].m128_f32, _mm_load_ps(other.rows[1].m128_f32));
        _mm_store_ps(rows[2].m128_f32, _mm_load_ps(other.rows[2].m128_f32));
    }

    __m128 rows[3];
};

class NiTransform
{
public:
    NiTransform(const NiTransform& other) : rotation(other.rotation), scale(1.0f)
    {
        // Translation and scale share the last SIMD lane group.
        _mm_store_ps(&translation.x, _mm_load_ps(&other.translation.x));
    }

    NiMatrix3 rotation;
    NiPoint3 translation;
    float scale;
};

class BGSSynchronizedAnimationManager
{
public:
    struct SceneEventData
    {
        SceneEventData(const SceneEventData& other)
            : transform(other.transform), eventFlags(other.eventFlags), eventName(other.eventName)
        {}

        NiTransform transform;
        unsigned int eventFlags;
        BSFixedString eventName;
    };
};

struct SubgraphIdentifier
{
    unsigned __int64 value;
};

template <class First, class Second>
struct BSTTuple
{
    BSTTuple(const First&, const Second&);

    First first;
    Second second;
};

// src: PDB 1.10.155
template <>
BSTTuple<SubgraphIdentifier, BGSSynchronizedAnimationManager::SceneEventData>::BSTTuple(
    const SubgraphIdentifier& key, const BGSSynchronizedAnimationManager::SceneEventData& value)
    : first(key), second(value)
{}
}   // namespace f4m_140816ba0

// @f4 0x140816bf0
// BSTTuple<BSFixedString,BGSSynchronizedAnimationManager::SceneEventData>::BSTTuple<BSFixedString,BGSSynchronizedAnimationManager::SceneEventData>   bsttuple.h:35
namespace f4m_140816c00 {
struct Object_140816c00 {
    uint64_t unk00;                          
};

struct Transform_140816c00 {
    uint64_t unk00;                          
    uint64_t unk08;                          
    __m128 row0;                             
    __m128 row1;                             
    __m128 row2;                             
    __m128 row3;                             
    uint32_t unk50;                          
    uint32_t unk54;                          
    Object_140816c00 name;            
};

void BSFixedString_ctor_2(Transform_140816c00* destination, const Transform_140816c00* source);
extern "C" void BSFixedString_ctor(Object_140816c00* destination, const Object_140816c00* source);

Transform_140816c00* BSTTuple_ctor(Transform_140816c00* destination, const Transform_140816c00* source)
{
    BSFixedString_ctor_2(destination, source);
    _mm_store_ps(destination->row0.m128_f32, _mm_load_ps(source->row0.m128_f32));
    _mm_store_ps(destination->row1.m128_f32, _mm_load_ps(source->row1.m128_f32));
    _mm_store_ps(destination->row2.m128_f32, _mm_load_ps(source->row2.m128_f32));
    destination->row3.m128_f32[3] = 1.0f;
    _mm_store_ps(destination->row3.m128_f32, _mm_load_ps(source->row3.m128_f32));
    destination->unk50 = source->unk50;
    BSFixedString_ctor(&destination->name, &source->name);
    return destination;
}
}   // namespace f4m_140816c00

// @f4 0x140816c50
// BSTTuple<BSFixedString,BGSSynchronizedAnimationManager::SceneEventData>::BSTTuple<BSFixedString,BGSSynchronizedAnimationManager::SceneEventData>   bsttuple.h:31
namespace f4m_140816c60 {
struct Object_140816c00 {
    uint64_t unk00;                          
};

struct Transform_140816c00 {
    uint64_t unk00;                          
    uint64_t unk08;                          
    __m128 row0;                             
    __m128 row1;                             
    __m128 row2;                             
    __m128 row3;                             
    uint32_t unk50;                          
    uint32_t unk54;                          
    Object_140816c00 name;            
};

void BSFixedString_ctor(Transform_140816c00* destination, const Transform_140816c00* source);
extern "C" void BSFixedString_ctor(Object_140816c00* destination, const Object_140816c00* source);

Transform_140816c00* BSTTuple_ctor(Transform_140816c00* destination, const Transform_140816c00* source)
{
    BSFixedString_ctor(destination, source);
    _mm_store_ps(destination->row0.m128_f32, _mm_load_ps(source->row0.m128_f32));
    _mm_store_ps(destination->row1.m128_f32, _mm_load_ps(source->row1.m128_f32));
    _mm_store_ps(destination->row2.m128_f32, _mm_load_ps(source->row2.m128_f32));
    destination->row3.m128_f32[3] = 1.0f;
    _mm_store_ps(destination->row3.m128_f32, _mm_load_ps(source->row3.m128_f32));
    destination->unk50 = source->unk50;
    BSFixedString_ctor(&destination->name, &source->name);
    return destination;
}
}   // namespace f4m_140816c60

// @f4 0x140816cb0
// BSTTuple<BSFixedString,BGSSynchronizedAnimationManager::SceneEventData>::BSTTuple<BSFixedString,BGSSynchronizedAnimationManager::SceneEventData>   bsttuple.h:30
namespace f4m_140816cc0 {
extern "C" void BSFixedString_ctor(void* dst, void* src);

struct Cls_140816cc0 {
    uint8_t unk00[0x10];
    uint8_t m10[0x10];
    uint8_t m20[0x10];
    uint8_t m30[0x10];
    uint8_t m40[0x10];
    float f50;
    uint8_t unk54[4];
    uint8_t m58[0x48];
};

extern "C" Cls_140816cc0* BSTTuple_ctor_2(Cls_140816cc0* self, void* a2, uint8_t* src)
{
    BSFixedString_ctor(self, a2);
    __m128 x0 = _mm_load_ps(reinterpret_cast<const float*>(src));
    _mm_store_ps(reinterpret_cast<float*>(self->m10), x0);
    __m128 x1 = _mm_load_ps(reinterpret_cast<const float*>(src + 0x10));
    _mm_store_ps(reinterpret_cast<float*>(self->m20), x1);
    __m128 x2 = _mm_load_ps(reinterpret_cast<const float*>(src + 0x20));
    _mm_store_ps(reinterpret_cast<float*>(self->m30), x2);
    *reinterpret_cast<uint32_t*>(self->unk00 + 0x4c) = 0x3f800000U;
    __m128 x3 = _mm_load_ps(reinterpret_cast<const float*>(src + 0x30));
    _mm_store_ps(reinterpret_cast<float*>(self->m40), x3);
    self->f50 = *reinterpret_cast<float*>(src + 0x40);
    BSFixedString_ctor(self->m58, src + 0x48);
    return self;
}
}   // namespace f4m_140816cc0

// @f4 0x140816d40
// CharacterData::CharacterData
namespace f4m_140816d50 {
// src: PC_PDB_2019 0x140816d50
// CharacterData::CharacterData(CharacterData const&) - Shared/Animation/BGSSynchronizedAnimationManager.cpp

class BSFixedString {
public:
    BSFixedString(const BSFixedString& rhs);
    const char* m_data;
};

class BSTransformDeltaEvent;
template <class T> class BSTEventSource;

template <class T, class Allocator>
class BSTArray {
public:
    BSTArray(const BSTArray& rhs);
    void* m_data;
    uint32_t m_capacity;
    uint32_t m_padA;
    uint32_t m_size;
    uint32_t m_padB;
};

struct NiTransform {
    __m128 m_row0;
    __m128 m_row1;
    __m128 m_row2;
    float m_x;
    float m_y;
    float m_z;
    float m_fScale;

    NiTransform(const NiTransform& o) {
        _mm_store_ps(reinterpret_cast<float*>(&m_row0), _mm_load_ps(reinterpret_cast<const float*>(&o.m_row0)));
        _mm_store_ps(reinterpret_cast<float*>(&m_row1), _mm_load_ps(reinterpret_cast<const float*>(&o.m_row1)));
        _mm_store_ps(reinterpret_cast<float*>(&m_row2), _mm_load_ps(reinterpret_cast<const float*>(&o.m_row2)));
        m_fScale = 1.0f;
        _mm_store_ps(&m_x, _mm_load_ps(&o.m_x));
    }
    NiTransform() {}
};

struct CharacterData {
    NiTransform InitialMarkMS;
    NiTransform CurrentOffsetMS;
    NiTransform CurrentTransWS;
    NiTransform UpdateDelta;
    BSFixedString sEventName;
    uint32_t hRefr;
    uint32_t m_pad0;
    BSTArray<BSTEventSource<BSTransformDeltaEvent>*, BSTArrayHeapAllocator> DeltaTransformSourceA;
    BSFixedString AnimationName;
    float LastFrameZTranslation;
    float LastFrameZDelta;
    uint32_t uiStoredCollisionGroup;
    int CharacterStateType;
    bool bMarkComputed;
    bool bLead;
    bool bAddedToScene;
    bool bRemovedEarly;
    bool bFlaggedForEarlyRemoval;
    bool bForcedTo3rdPerson;

    CharacterData(const CharacterData& that);
};

CharacterData::CharacterData(const CharacterData& that)
  : InitialMarkMS(that.InitialMarkMS),
    CurrentOffsetMS(that.CurrentOffsetMS),
    CurrentTransWS(that.CurrentTransWS),
    UpdateDelta(that.UpdateDelta),
    sEventName(that.sEventName),
    hRefr(that.hRefr),
    DeltaTransformSourceA(that.DeltaTransformSourceA),
    AnimationName(that.AnimationName),
    LastFrameZTranslation(that.LastFrameZTranslation),
    LastFrameZDelta(that.LastFrameZDelta),
    uiStoredCollisionGroup(that.uiStoredCollisionGroup),
    CharacterStateType(that.CharacterStateType),
    bMarkComputed(that.bMarkComputed),
    bLead(that.bLead),
    bAddedToScene(that.bAddedToScene),
    bRemovedEarly(that.bRemovedEarly),
    bFlaggedForEarlyRemoval(that.bFlaggedForEarlyRemoval),
    bForcedTo3rdPerson(that.bForcedTo3rdPerson)
{
}
}   // namespace f4m_140816d50

// @f4 0x1408170a0
// BGSSynchronizedAnimationManager::SceneEventData::SceneEventData
namespace f4m_1408170b0 {
class BSFixedString_FUN_141b41d70
{
public:
    BSFixedString_FUN_141b41d70(const BSFixedString_FUN_141b41d70& other) throw();
    const char* data;
};

struct Record_1408170b0
{
    __m128 a;                               // 0x00
    __m128 b;                               // 0x10
    __m128 c;                               // 0x20
    __m128 d;                               // 0x30
    uint32_t e;                             // 0x40
    BSFixedString_FUN_141b41d70 name;       // 0x48
};

Record_1408170b0* BSFixedString_ctor(BSFixedString_FUN_141b41d70* self, const BSFixedString_FUN_141b41d70* src);

Record_1408170b0* BGSSynchronizedAnimationManager_SceneEventData_ctor(Record_1408170b0* self, const Record_1408170b0* o)
{
    _mm_store_ps((float*)&self->a, _mm_load_ps((float*)&o->a));
    _mm_store_ps((float*)&self->b, _mm_load_ps((float*)&o->b));
    _mm_store_ps((float*)&self->c, _mm_load_ps((float*)&o->c));
    ((float*)&self->d)[3] = 1.0f;
    _mm_store_ps((float*)&self->d, _mm_load_ps((float*)&o->d));
    self->e = o->e; BSFixedString_ctor(&self->name,&o->name); return self;
}
}   // namespace f4m_1408170b0

// @f4 0x1408170f0
// SyncData::SyncData   bgssynchronizedanimationmanager.cpp:187
namespace f4m_140817100 {
class BSFixedString;

class BGSSynchronizedAnimationManager
{
public:
    struct SceneEventData;
};

template <class T1, class T2>
struct BSTTuple;

template <unsigned int ALIGN>
struct BSTObjectArenaHeapAlignAlloc
{
};

template <unsigned int ALIGN>
struct BSTObjectArenaScrapAlignAlloc
{
    void* pAllocator;
};

template <class T, class Alloc, unsigned int PAGE>
class BSTObjectArena : public Alloc
{
public:
    struct Page;

    BSTObjectArena() : pHead(0), ppTail(&pHead), pCurr(0), pAvail(0), pCurrAddPos(0), pCurrHeadPos(0), Size(0) {}

    Page* pHead;
    Page** ppTail;
    Page* pCurr;
    Page* pAvail;
    char* pCurrAddPos;
    char* pCurrHeadPos;
    unsigned int Size;
};

struct Sentinel_140817100;
extern Sentinel_140817100 DAT_14374bc00;   // deadbeef (scatter-table end-of-list sentinel)

// BSTHashMap<BSFixedString,SceneEventData&,BSTDefaultScatterTable>
#pragma pack(push, 4)
struct HashMap_140817100
{
    HashMap_140817100() : uiSize(0), uiFreeCount(0), uiFreeOffset(0), pSentinel(&DAT_14374bc00), pTable(0) {}

    char pad00[0x0c];
    unsigned int uiSize;                // 0x0c
    unsigned int uiFreeCount;           // 0x10
    unsigned int uiFreeOffset;          // 0x14
    Sentinel_140817100* pSentinel;      // 0x18
    char pad20[8];
    void* pTable;                       // 0x28
};
#pragma pack(pop)

typedef BSTTuple<BSFixedString, BGSSynchronizedAnimationManager::SceneEventData> SceneTuple_140817100;
typedef BSTObjectArena<SceneTuple_140817100, BSTObjectArenaScrapAlignAlloc<16>, 32> ScrapArena_140817100;
typedef BSTObjectArena<SceneTuple_140817100, BSTObjectArenaHeapAlignAlloc<16>, 32> HeapArena_140817100;

class SyncData;

// stand-ins for the two [this] lambdas passed to BSTObjectArena::ForEach (callees bound by address)
struct AddEntryFn_140817100 { SyncData* pThis; };
struct BuildLookupFn_140817100 { SyncData* pThis; };

void BSTObjectArena_ForEach_2(const ScrapArena_140817100* arena, AddEntryFn_140817100* fn);
void BSTObjectArena_ForEach(HeapArena_140817100* arena, BuildLookupFn_140817100* fn);

class SyncData
{
public:
    SyncData(const ScrapArena_140817100& arEventToSceneDataM);

    HeapArena_140817100 EventToSceneDataM;          // 0x00
    HashMap_140817100 EventToSceneDataLookup;       // 0x38
    unsigned int EventToSceneCRC;                   // 0x68
};

// src: PC_PDB_2019 0x140817100
SyncData::SyncData(const ScrapArena_140817100& arEventToSceneDataM)
{
    {
        AddEntryFn_140817100 addEntry = { this };
        BSTObjectArena_ForEach_2(&arEventToSceneDataM, &addEntry);
    }
    {
        BuildLookupFn_140817100 buildLookup = { this };
        BSTObjectArena_ForEach(&EventToSceneDataM, &buildLookup);
    }
}
}   // namespace f4m_140817100

// @f4 0x1408171a0
// BSTArray<BSTEventSource<BSTransformDeltaEvent> *,BSTArrayHeapAllocator>::~BSTArray<BSTEventSource<BSTransformDeltaEvent> *,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_1408171b0 {
struct BSTEventSourceBSTransformDeltaEvent;  // BSTEventSource<BSTransformDeltaEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSource<BSTransformDeltaEvent>*, BSTArrayHeapAllocator>
struct BSTEventSourceBSTransformDeltaEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSourceBSTransformDeltaEventPtrArray::BSTArray_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_1408171b0

// @f4 0x1408171e0
// BSTArray<CharacterData,BSTAlignedHeapArrayAllocator<16>::Allocator>::~BSTArray<CharacterData,BSTAlignedHeapArrayAllocator<16>::Allocator>   bstarray.inl:155
namespace f4m_1408171f0 {
void BSTArray_Clear(void*, unsigned char);
void BSTArrayBase_dtor(unsigned char*);
void BSTAlignedHeapArrayAllocatorBase_dtor(void*);

void BSTArray_dtor_2(void* apArg1)
{
    BSTArray_Clear(apArg1, 1);
    BSTArrayBase_dtor(reinterpret_cast<unsigned char*>(apArg1) + 0x10);
    BSTAlignedHeapArrayAllocatorBase_dtor(apArg1);
}
}   // namespace f4m_1408171f0

// @f4 0x140817210
// BSTArray<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,BSTSmallArrayHeapAllocator<8> >::~BSTArray<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,BSTSmallArrayHeapAllocator   bstarray.inl:155
namespace f4m_140817220 {
// An array that keeps a few items inline: the top bit of the first word says which storage is live.  src: modding community (BSTSmallArray)
struct SmallArray {
    uint32_t capacity;
    uint32_t unknown004;
    union {
        void* heap;
        char local[8];
    } storage;
    BSTArrayBase base;

    void BSTArray_dtor_3();
};

void BSTSmallArrayHeapAllocatorCore_Deallocate(SmallArray* array);
// The count's destructor.  src: BSTArray.h note
void BSTArrayBase_dtor(BSTArrayBase* base);

// Frees the storage if there is any, empties the array and destroys the count.
void SmallArray::BSTArray_dtor_3()
{
    void* data = (capacity & 0x80000000) ? storage.local : storage.heap;
    if (data) {
        BSTSmallArrayHeapAllocatorCore_Deallocate(this);
        base.size = 0;
    }
    BSTArrayBase_dtor(&base);
}
}   // namespace f4m_140817220

// @f4 0x140817250
// BSTArray<BSTSmartPointer<BGSSynchronizedAnimationInstance,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>::~BSTArray<BSTSmartPointer<BGSSynchronizedAnimationInstance,BSTSmartPointerIntrusiveR   bstarray.inl:155
namespace f4m_140817260 {
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// An object kept alive by an intrusive reference count.
struct RefCountedItem_140817260 {
    virtual ~RefCountedItem_140817260();

    long refCount;  // 08
};

// A BSTArray of reference-counted pointers.
struct RefCountedItemArray_140817260 {
    BSTArrayHeapAllocator allocator;  // 00
    BSTArrayBase base;                // 10
};

void BSTArray_dtor_4(RefCountedItemArray_140817260* array)
{
    RefCountedItem_140817260** items = static_cast<RefCountedItem_140817260**>(array->allocator.data);
    if (items) {
        uint32_t count = array->base.size;
        if (count) {
            for (uint64_t i = count; i != 0; --i) {
                RefCountedItem_140817260* item = *items;
                if (item && _InterlockedDecrement(&item->refCount) == 0) {
                    delete item;
                }
                ++items;
            }
        }
        array->allocator.Deallocate();
        array->base.size = 0;
    }
    BSTArrayBase_dtor(&array->base);
    BSTArrayHeapAllocator_dtor(&array->allocator);
}
}   // namespace f4m_140817260

// @f4 0x1408173c0
// BSTObjectArena<BSTTuple<SubgraphIdentifier,BGSSynchronizedAnimationManager::SceneEventData>,BSTObjectArenaScrapAlignAlloc<16>,32>::~BSTObjectArena<BSTTuple<SubgraphIdentifier,BGSSynchronizedAnimationM   bstobjectarena.h:149
namespace f4m_1408173d0 {
extern "C" void BSFixedString_dtor(void* str);
extern "C" void ScrapHeap_Deallocate(void* alloc, void* page);
extern "C" void BSTObjectArenaScrapAllocBase_dtor(void* q);

struct FixedStr_1408173d0 { void* s; ~FixedStr_1408173d0() { BSFixedString_dtor(this); } };
struct Item_1408173d0 { uint8_t pad00[0x58]; FixedStr_1408173d0 str; };
struct Page_1408173d0 { Item_1408173d0 items[32]; Page_1408173d0* next; };
struct ChunkQueue_1408173d0 {
    void* alloc; Page_1408173d0* head; Page_1408173d0** tailNext; Page_1408173d0* tail;
    Page_1408173d0* freeList; Item_1408173d0* headPtr; Item_1408173d0* curItem; uint32_t count;
    void PopFrontPage(Page_1408173d0* cur, Page_1408173d0* next) {
        if (cur == tail) { headPtr = NULL; curItem = NULL; tailNext = &head; tail = NULL; }
        else { curItem = next->items; }
        ScrapHeap_Deallocate(alloc, cur); head = next;
    }
    ~ChunkQueue_1408173d0();
};

// Destroys remaining items and releases active and free-list pages to the pool allocator.
// src: reasoned name
ChunkQueue_1408173d0::~ChunkQueue_1408173d0() {
    while (count != 0) { curItem->~Item_1408173d0(); Page_1408173d0* cur = head; ++curItem; if (curItem >= &cur->items[32]) PopFrontPage(cur, cur->next); --count; }
    while (head != NULL) { PopFrontPage(head, head->next); }
    tail = NULL; headPtr = NULL; curItem = NULL; tailNext = &head;
    while (freeList != NULL) { Page_1408173d0* next = freeList->next; ScrapHeap_Deallocate(alloc, freeList); freeList = next; }
    BSTObjectArenaScrapAllocBase_dtor(this);
}
}   // namespace f4m_1408173d0

// @f4 0x140817620
// BSTObjectArena<CharacterData,BSTObjectArenaScrapAlignAlloc<16>,32>::~BSTObjectArena<CharacterData,BSTObjectArenaScrapAlignAlloc<16>,32>   bstobjectarena.h:149
namespace f4m_140817630 {
void BSTObjectArena_Clear_2(void*, unsigned char);
void BSTObjectArenaScrapAllocBase_dtor(void*);

void BSTObjectArena_dtor(void* apArg1)
{
    BSTObjectArena_Clear_2(apArg1, 1);
    BSTObjectArenaScrapAllocBase_dtor(apArg1);
}
}   // namespace f4m_140817630

// @f4 0x140817680
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,SyncData *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsig   bstscattertable.h:1024
namespace f4m_140817690 {
struct Entry {
    void* value;
    void* owner;
    void* data;
};

struct Collection {
    uint32_t type;
    uint32_t size;
    uint32_t capacity;
    uint32_t flags;
    void* first;
    void* second;
    Entry* entries;
};

void BSTScatterTableKernel_NoOpFunctor_2(Entry* entry, void** owner);
extern char DAT_1438cc980;
extern uint32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(void* heap, uint32_t* flags);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t flags);

// Releases every entry that still holds data, frees the entry storage and resets the collection.
void BSTScatterTableBase_dtor_2(Collection* object)
{
    Entry* entry = object->entries;
    if (entry) {
        uint32_t count = object->size;
        while (count-- != 0) {
            if (entry->data) {
                BSTScatterTableKernel_NoOpFunctor_2(entry, &entry->owner);
                entry->data = 0;
            }
            ++entry;
        }
        Entry* memory = object->entries;
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, memory, 0);
        object->size = 0;
        object->capacity = 0;
        object->entries = 0;
        object->flags = 0;
        return;
    }
    object->size = 0;
    object->capacity = 0;
    object->flags = 0;
}
}   // namespace f4m_140817690

// @f4 0x140817740
// BSTScatterTableBase<BSTScatterTableTraits<SubgraphIdentifier,SyncData *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<SubgraphIdentifier>,BSTScatterTableHeapAllocator<BSTScatterTabl   bstscattertable.h:1024
namespace f4m_140817750 {
struct Entry {
    void* value;
    void* owner;
    void* data;
};

struct Collection {
    uint32_t type;
    uint32_t size;
    uint32_t capacity;
    uint32_t flags;
    void* first;
    void* second;
    Entry* entries;
};

void BSTScatterTableKernel_NoOpFunctor(Entry* entry, void** owner);
extern char DAT_1438cc980;
extern uint32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(void* heap, uint32_t* flags);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t flags);

// Releases every entry that still holds data, frees the entry storage and resets the collection.
void BSTScatterTableBase_dtor_3(Collection* object)
{
    Entry* entry = object->entries;
    if (entry) {
        uint32_t count = object->size;
        while (count-- != 0) {
            if (entry->data) {
                BSTScatterTableKernel_NoOpFunctor(entry, &entry->owner);
                entry->data = 0;
            }
            ++entry;
        }
        Entry* memory = object->entries;
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, memory, 0);
        object->size = 0;
        object->capacity = 0;
        object->entries = 0;
        object->flags = 0;
        return;
    }
    object->size = 0;
    object->capacity = 0;
    object->flags = 0;
}
}   // namespace f4m_140817750

// @f4 0x140817800
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,BGSSynchronizedAnimationManager::SceneEventData &,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTabl   bstscattertable.h:1024
namespace f4m_140817810 {
// One chained hash-table slot.
struct HashEntry_140817810
{
    void* key;        // 00
    void* value;      // 08
    HashEntry_140817810* next;  // 10
};

// The table: bucket array at 0x20.
struct HashTable_140817810
{
    int unk00;
    uint32_t count;    // 04
    uint32_t limit;    // 08
    uint32_t unk0C;    // 0C
    void* end;         // 10
    int unk18;
    HashEntry_140817810* buckets;  // 20
};

extern uint8_t DAT_1438cc980[];
extern uint32_t DAT_1438cce00;

void BSTScatterTableKernel_NoOpFunctor_3(HashEntry_140817810* entry, void* value);
void BSFixedString_dtor(HashEntry_140817810* entry);
void MemoryManager_UpdateInitState(void* global, void* flag);
void MemoryManager_Deallocate(void* global, void* block, int mode);

// Releases every node of the table and frees its bucket array.
void BSTScatterTableBase_dtor(HashTable_140817810* table)
{
    HashEntry_140817810* entry = table->buckets;
    if (entry != 0)
    {
        uint32_t remaining = table->count;
        while (remaining != 0)
        {
            --remaining;
            if (entry->next != 0)
            {
                BSTScatterTableKernel_NoOpFunctor_3(entry, entry->value);
                entry->next = 0;
                BSFixedString_dtor(entry);
            }
            ++entry;
        }
        entry = table->buckets;
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(DAT_1438cc980, entry, 0);
        table->count = 0;
        table->limit = 0;
        table->buckets = 0;
        table->unk0C = 0;
    }
    else
    {
        table->count = 0;
        table->limit = 0;
        table->unk0C = 0;
    }
}
}   // namespace f4m_140817810

// @f4 0x1408179e0
// BSTSmallArray<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,2>::~BSTSmallArray<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,2>
namespace f4m_1408179f0 {
// An array that keeps a few items inline: the top bit of the first word says which storage is live.  src: modding community (BSTSmallArray)
struct SmallArray {
    uint32_t capacity;
    uint32_t unknown004;
    union {
        void* heap;
        char local[8];
    } storage;
    BSTArrayBase base;

    void BSTSmallArray_dtor();
};

void BSTSmallArrayHeapAllocatorCore_Deallocate(SmallArray* array);
// The count's destructor.  src: BSTArray.h note
void BSTArrayBase_dtor(BSTArrayBase* base);

// Frees the storage if there is any, empties the array and destroys the count.
void SmallArray::BSTSmallArray_dtor()
{
    void* data = (capacity & 0x80000000) ? storage.local : storage.heap;
    if (data) {
        BSTSmallArrayHeapAllocatorCore_Deallocate(this);
        base.size = 0;
    }
    BSTArrayBase_dtor(&base);
}
}   // namespace f4m_1408179f0

// @f4 0x140817a50
// BSTTuple<BSFixedString,BGSSynchronizedAnimationManager::SceneEventData>::~BSTTuple<BSFixedString,BGSSynchronizedAnimationManager::SceneEventData>
namespace f4m_140817a60 {
// src: reasoned name. The object being torn down, seen as the members its destructor visits.
struct MemberChain_140817a60 {
    char unk0[0x58];  // 0
    char part58[8];    // 58
};

void BSFixedString_dtor(void* part);  // destroys one member
void BSFixedString_dtor(MemberChain_140817a60* object);  // the rest of the teardown (base part)

// src: reasoned name (a destructor body, written out as a free function). Destroys the members in reverse order
// of declaration, then runs the base part's teardown.
void BSTTuple_dtor(MemberChain_140817a60* object)
{
    BSFixedString_dtor(object->part58);
    BSFixedString_dtor(object);
}
}   // namespace f4m_140817a60

// @f4 0x140817a70
// CharacterData::~CharacterData
namespace f4m_140817a80 {
struct HashEntry_140817810;

struct Object_140817a80
{
    void* data;                              
};

struct HeapArray_140817a80
{
    BSTArrayHeapAllocator allocator;         
    BSTArrayBase base;                       
};

struct OwnerObject_140817a80
{
    uint64_t unk00[32];                      
    Object_140817a80 firstString;       
    uint64_t unk108;                         
    HeapArray_140817a80 array;               
    Object_140817a80 secondString;      
};
void BSFixedString_dtor(HashEntry_140817810*);
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

static inline void ClearArray_140817a80(HeapArray_140817a80* array)
{
    if (array->allocator.data)
    {
        array->allocator.Deallocate();
        array->base.size = 0;
    }
}

void CharacterData_dtor(OwnerObject_140817a80* self)
{
    BSFixedString_dtor((HashEntry_140817810*)&self->secondString);
    ClearArray_140817a80(&self->array);
    BSTArrayBase_dtor(&self->array.base);
    BSTArrayHeapAllocator_dtor(&self->array.allocator);
    BSFixedString_dtor((HashEntry_140817810*)&self->firstString);
}
}   // namespace f4m_140817a80

// @f4 0x140817b10
// SyncData::~SyncData
namespace f4m_140817b20 {
// src: reasoned name. The fields this function touches.
struct Record_140817b20 {
    char unk0[0x40];
    void* part;  // 40
};

void BSTScatterTableBase_dtor(void* part);  // works on the part
void BSTObjectArena_Clear(Record_140817b20* record, bool flag);  // the follow-up

// src: reasoned name. Works on the part at +0x40, then runs 0x140819340 with true.
void SyncData_dtor(Record_140817b20* record)
{
    BSTScatterTableBase_dtor(&record->part);
    BSTObjectArena_Clear(record, true);
}
}   // namespace f4m_140817b20

// @f4 0x140817b50
// BSTSmartPointer<BGSSynchronizedAnimationInstance,BSTSmartPointerIntrusiveRefCount>::operator=   bstsmartpointer.h:175
namespace f4m_140817b60 {
// A reference-counted object with a virtual destructor; the count lives at +0x8.  src: modding community (BSIntrusiveRefCounted)
struct RefObject {
    virtual ~RefObject();
    volatile long refCount;
};

// A counted pointer.  src: modding community (BSTSmartPointer)
struct RefPtr {
    RefObject* object;

    RefPtr* BSTSmartPointer_op_assign(RefObject* other);
};

// Takes a reference to the new object and releases the old one.
RefPtr* RefPtr::BSTSmartPointer_op_assign(RefObject* other)
{
    RefObject* old = object;
    if (other != old) {
        if (other)
            _InterlockedIncrement(&other->refCount);
        object = other;
        if (old && _InterlockedDecrement(&old->refCount) == 0)
            delete old;
    }
    return this;
}
}   // namespace f4m_140817b60

// @f4 0x140817bc0
// BGSSynchronizedAnimationManager::SceneEventData::operator=
namespace f4m_140817bd0 {
struct NameString {
    void BSFixedString_op_assign(const NameString& other);

    const char* data;
};

struct Channel {
    void AssignReversed(const Channel& other) {
        uint32_t newType = other.type;
        float newZ = other.z;
        float newY = other.y;
        float newX = other.x;
        type = newType;
        x = newX;
        y = newY;
        z = newZ;
    }

    void Assign(const Channel& other) {
        uint32_t newType = other.type;
        float newX = other.x;
        float newY = other.y;
        float newZ = other.z;
        type = newType;
        x = newX;
        y = newY;
        z = newZ;
    }

    uint32_t type;
    float x;
    float y;
    float z;
};

struct EffectSetting {
    EffectSetting& BGSSynchronizedAnimationManager_SceneEventData_op_assign(const EffectSetting& other);

    Channel channels[3];
    uint32_t values[5];
    uint32_t unk44;
    NameString name;
};

// Copies the setting.
EffectSetting& EffectSetting::BGSSynchronizedAnimationManager_SceneEventData_op_assign(const EffectSetting& other) {
    channels[0].AssignReversed(other.channels[0]);
    channels[1].Assign(other.channels[1]);
    channels[2].Assign(other.channels[2]);
    for (int i = 0; i < 5; ++i) {
        values[i] = other.values[i];
    }
    name.BSFixedString_op_assign(other.name);
    return *this;
}
}   // namespace f4m_140817bd0

// @f4 0x140817f60
// BSContainer::HashMapDeleter<unsigned int,SyncData *>::operator()   bsthashmaputils.h:36
namespace f4m_140817f70 {
extern "C" void BSTScatterTableBase_dtor(void* self);
extern "C" void BSTObjectArena_Clear(void* self, bool flag);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" uint32_t DAT_1438cce00;
extern "C" void* DAT_1438cc980;

extern "C" int BSContainer_HashMapDeleter_op_call(void* a1, void* a2, void* a3)
{
    if (a3 != nullptr) {
        BSTScatterTableBase_dtor(reinterpret_cast<uint8_t*>(a3) + 0x40);
        BSTObjectArena_Clear(a3, true);
        if (DAT_1438cce00 != 2U) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, a3, false);
    }
    return 1;
}
}   // namespace f4m_140817f70

// @f4 0x140817fc0
// AnimationSystemUtils::VisithkbGraphFunctor<ChangeRegistrationForTransformDelta>::operator()   animationsystemutils_visitor.h:28
namespace f4m_140817fd0 {
struct Info_140817fd0
{
    void* type;                 // 0x00
};

extern void* BShkbAnimationGraph_GraphTypeName;

Info_140817fd0* BShkbAnimationGraph_GetGraphTypeImpl(void* object);
int ChangeRegistrationForTransformDelta_op_call(void* context, void* object);

// Visitor step: objects whose info has type BShkbAnimationGraph_GraphTypeName are handled by ChangeRegistrationForTransformDelta_op_call; the walk continues otherwise.
int AnimationSystemUtils_VisithkbGraphFunctor_op_call(void** context, void** object)
{
    int result = 1;
    if (*object) {
        Info_140817fd0* info = BShkbAnimationGraph_GetGraphTypeImpl(*object);
        if (info->type == BShkbAnimationGraph_GraphTypeName)
            result = ChangeRegistrationForTransformDelta_op_call(*context, *object);
    }
    return result;
}
}   // namespace f4m_140817fd0

// @f4 0x140818020
// AnimationSystemUtils::VisithkbGraphFunctor<`anonymous namespace'::GetAnimTimeFunctor>::operator()   animationsystemutils_visitor.h:38
namespace f4m_140818030 {
struct UnkTyped_140818030
{
    void* type;  // 00
};

struct UnkOwner_140818030
{
    void* handler;  // 00
};

extern void* BShkbAnimationGraph_GraphTypeName;

UnkTyped_140818030* BShkbAnimationGraph_GetGraphTypeImpl(void* object);
int GetAnimTimeFunctor_op_call(void* handler, void* object, UnkTyped_140818030* typed);
int AnimationSystemUtils_VisithkbGraphFunctor_op_call_2(UnkOwner_140818030* owner, void** object)
{
    int result = 1;
    if (*object)
    {
        UnkTyped_140818030* typed = BShkbAnimationGraph_GetGraphTypeImpl(*object);
        if (typed->type == BShkbAnimationGraph_GraphTypeName)
        {
            result = GetAnimTimeFunctor_op_call(owner->handler, *object, typed);
        }
    }
    return result;
}
}   // namespace f4m_140818030

// @f4 0x140818080
// ChangeRegistrationForTransformDelta::operator()   bgssynchronizedanimationmanager.cpp:610
namespace f4m_140818090 {
// Link endpoint embedded in the objects being connected.
struct LinkEndpoint
{
    uint8_t endpointData[0x10];

    void BSTEventSource_UnregisterSink(LinkEndpoint* first);
    void BSTEventSource_RegisterSink(LinkEndpoint* second);
};

// Data in front of the endpoint of a source object.
struct SourceHeader
{
    uint8_t headerData[0x140];
};

// Source object; its endpoint sits at 0x140.
struct SourceObject : SourceHeader, LinkEndpoint
{
};

// Data in front of the endpoint of a target object.
struct TargetHeader
{
    uint8_t headerData[0x170];
};

// Target object; its endpoint sits at 0x170.
struct TargetObject : TargetHeader, LinkEndpoint
{
};

void BGSSynchronizedAnimationInstance_SetTransformDeltaSource(LinkEndpoint* endpoint, SourceObject* source, LinkEndpoint* target);

// Connection between an endpoint and a source, in either direction.
struct LinkRequest
{
    LinkEndpoint* endpoint;
    SourceObject* source;  // 0x08
    bool reversed;         // 0x10

    int ChangeRegistrationForTransformDelta_op_call(TargetObject* target);
};

// Links the target's endpoint to the request's endpoint and source in the requested order; always returns 1.
int LinkRequest::ChangeRegistrationForTransformDelta_op_call(TargetObject* target)
{
    if (reversed)
    {
        target->BSTEventSource_UnregisterSink(source);
        target->BSTEventSource_RegisterSink(endpoint);
        BGSSynchronizedAnimationInstance_SetTransformDeltaSource(endpoint, source, target);
    }
    else
    {
        target->BSTEventSource_UnregisterSink(endpoint);
        target->BSTEventSource_RegisterSink(source);
    }
    return 1;
}
}   // namespace f4m_140818090

// @f4 0x140818140
// `anonymous namespace'::GetAnimTimeFunctor::operator()   bgssynchronizedanimationmanager.cpp:1356
namespace f4m_140818150 {
struct Localm68;
struct Arg1;
struct Localm98;
struct Object;

struct Localm68
{
	char pad00[0x60];
};

struct Member1c8_Arg1
{
	char data[0x8];
};

struct Arg1
{
	char pad00[0x1c8];
	Member1c8_Arg1 k1c8;
};

struct Localm98
{
	void** pVtable;
	unsigned __int64 u8;
	unsigned int u10;
	char pad14[0x4];
	unsigned __int64 u18;
	void* p20;
	unsigned __int64 u28;
};

struct Object
{
	unsigned __int64 u0;
	unsigned __int64 u8;
};

extern void* DAT_142d05ba0[];
void hkbContext_ctor(void*, void*, unsigned int, unsigned int);
void BShkbAnimationGraph_VisitGraph(Arg1*, void*);
void BSAnimGraphVisit_BShkbVisitor_dtor(void*);
void hkbContext_dtor(void*);

unsigned int GetAnimTimeFunctor_op_call(Object* apThis, Arg1* apArg1)
{
	Localm98 kLocalm98;
	Localm68 kLocalm68;
	hkbContext_ctor(&kLocalm68, &apArg1->k1c8, 0, 0);
	kLocalm98.pVtable = DAT_142d05ba0;
	kLocalm98.u18 = apThis->u0;
	kLocalm98.u8 = 0;
	kLocalm98.p20 = &kLocalm68;
	unsigned __int64 v0 = apThis->u8;
	kLocalm98.u10 = 1;
	kLocalm98.u28 = v0;
	BShkbAnimationGraph_VisitGraph(apArg1, &kLocalm98);
	BSAnimGraphVisit_BShkbVisitor_dtor(&kLocalm98);
	hkbContext_dtor(&kLocalm68);
	return 0;
}
}   // namespace f4m_140818150

// @f4 0x1408181f0
// BSTEventSink<BSTransformDeltaEvent>::`scalar deleting destructor'
namespace f4m_140818200 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142d05a08;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* BSTEventSink_scalar_deleting_destructor(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142d05a08;

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }

        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }

    return object;
}
}   // namespace f4m_140818200

// @f4 0x140818240
// BSTScatterTableEntry<unsigned int,SyncData *,BSTScatterTableDefaultKVStorage>::`scalar deleting destructor'
namespace f4m_140818250 {
struct MemoryManager;

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;

void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

// Returns memory to the game heap, setting the heap up first if needed.
inline void GameHeapFree(void* memory)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    MemoryManager_Deallocate(&DAT_1438cc980, memory, false);
}

// Heap object whose destructor clears the reference at 0x10.
struct ClearedReference
{
    uint8_t pad00[0x10];
    void* target;  // 0x10

    ~ClearedReference() { target = 0; }

    ClearedReference* BSTScatterTableEntry_scalar_deleting_destructor(uint32_t flags);
};

// Deleting destructor: destroys the object and frees it when asked to.
ClearedReference* ClearedReference::BSTScatterTableEntry_scalar_deleting_destructor(uint32_t flags)
{
    this->~ClearedReference();
    if (flags & 1)
        GameHeapFree(this);
    return this;
}
}   // namespace f4m_140818250

// @f4 0x140818290
// BSTScatterTableEntry<SubgraphIdentifier,SyncData *,BSTScatterTableDefaultKVStorage>::`scalar deleting destructor'
namespace f4m_1408182a0 {
// The global heap and its singleton state (2 = initialised).
extern char DAT_1438cc980[];
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(void* heap, int* state);
void MemoryManager_Deallocate(void* heap, void* block, bool aligned);

struct Object1408182a0 {
    void* vftable;  // 00
    char pad08[8];
    void* link;     // 10

    Object1408182a0* BSTScatterTableEntry_scalar_deleting_destructor_2(uint32_t flags);
};

// Scalar deleting destructor: clear the link, then free the object when asked.
Object1408182a0* Object1408182a0::BSTScatterTableEntry_scalar_deleting_destructor_2(uint32_t flags)
{
    link = NULL;
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_1408182a0

// @f4 0x1408182e0
// BSTScatterTableEntry<BSFixedString,BGSSynchronizedAnimationManager::SceneEventData &,BSTScatterTableDefaultKVStorage>::`scalar deleting destructor'
namespace f4m_1408182f0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSFixedString_dtor(void*, int);

void* BSTScatterTableEntry_scalar_deleting_destructor_3(void* apArg1, int apArg2)
{
    *(void**)((char*)apArg1 + 0x10) = 0;
    BSFixedString_dtor(apArg1, apArg2);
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
}   // namespace f4m_1408182f0

// @f4 0x140818340
// BSTSmartPointer<BGSSynchronizedAnimationInstance,BSTSmartPointerIntrusiveRefCount>::`scalar deleting destructor'
namespace f4m_140818350 {
// src: modding community (BSIntrusiveRefCounted: a reference count at +8 of an object deleted through its virtual
// destructor when the count reaches zero)
class IntrusiveCountedObject {
public:
    virtual ~IntrusiveCountedObject();

    long refCount;  // 08
};

// src: modding community (BSTSmartPointer with the intrusive reference count: one counted reference)
struct IntrusiveCountedPointer {
    IntrusiveCountedObject* object;
};

void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

// src: reasoned name (the scalar deleting destructor of a heap-allocated holder of one intrusively counted
// reference, written out). Drops the reference, deleting the object when it was the last, and returns the holder's
// memory to the engine heap when bit 0 of flags is set.
IntrusiveCountedPointer* BSTSmartPointer_scalar_deleting_destructor(IntrusiveCountedPointer* holder, uint32_t flags)
{
    IntrusiveCountedObject* object = holder->object;
    if (object && _InterlockedDecrement(&object->refCount) == 0) {
        delete object;
    }
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(holder, false);
    }
    return holder;
}
}   // namespace f4m_140818350

// @f4 0x1408183b0
// BSTTuple<SubgraphIdentifier,BGSSynchronizedAnimationManager::SceneEventData>::`scalar deleting destructor'
namespace f4m_1408183c0 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

// src: reasoned name. An object seen only as the parts its destructor destroys.
struct DeletedObject1408183c0 {
    char unk000[0x58];
    char part058[8];  // 58
};

void BSFixedString_dtor(void* part);  // destroys a member

// src: reasoned name (a scalar deleting destructor, written out). Destroys the member at +0x58,
// then returns the memory to the engine heap when bit 0 of flags is set.
void* BSTTuple_scalar_deleting_destructor(DeletedObject1408183c0* object, unsigned int flags)
{
    BSFixedString_dtor(object->part058);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_1408183c0

// @f4 0x140818410
// BSTTuple<BSFixedString,BGSSynchronizedAnimationManager::SceneEventData>::`scalar deleting destructor'
namespace f4m_140818420 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

void BSFixedString_dtor(void* string);  // BSFixedString's destructor (releases the handle)

// src: reasoned name. A heap object holding BSFixedStrings at +0 and +0x58.
struct TwoStringHolder58 {
    void* first;          // 00 (a BSFixedString)
    char unk08[0x50];
    void* second;         // 58 (a BSFixedString)
};

// src: reasoned name (the scalar deleting destructor of such an object, written out). Releases the strings
// (second first) and returns the memory to the engine heap when bit 0 of flags is set.
TwoStringHolder58* BSTTuple_scalar_deleting_destructor_2(TwoStringHolder58* holder, uint32_t flags)
{
    BSFixedString_dtor(&holder->second);
    BSFixedString_dtor(&holder->first);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(holder, false);
    }
    return holder;
}
}   // namespace f4m_140818420

// @f4 0x140818480
// BGSSynchronizedAnimationInstance::`scalar deleting destructor'
namespace f4m_140818490 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void BGSSynchronizedAnimationInstance_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* BGSSynchronizedAnimationInstance_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    BGSSynchronizedAnimationInstance_dtor(apArg1, apArg2);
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
}   // namespace f4m_140818490

// @f4 0x1408184e0
// BGSSynchronizedAnimationManager::`scalar deleting destructor'
namespace f4m_1408184f0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void BGSSynchronizedAnimationManager_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* BGSSynchronizedAnimationManager_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    BGSSynchronizedAnimationManager_dtor(apArg1, apArg2);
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
}   // namespace f4m_1408184f0

// @f4 0x140818540
// CharacterData::`scalar deleting destructor'
namespace f4m_140818550 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void CharacterData_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* CharacterData_scalar_deleting_destructor(void* object, uint32_t flags)
{
    CharacterData_dtor(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_140818550

// @f4 0x1408185a0
// `anonymous namespace'::ClipTimeVisitor::`scalar deleting destructor'
namespace f4m_1408185b0 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void BSAnimGraphVisit_BShkbVisitor_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* ClipTimeVisitor_scalar_deleting_destructor(void* object, uint32_t flags)
{
    BSAnimGraphVisit_BShkbVisitor_dtor(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_1408185b0

// @f4 0x140818600
// ISynchronizedAnimationSingleton::`scalar deleting destructor'
namespace f4m_140818610 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142d059f0;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* ISynchronizedAnimationSingleton_scalar_deleting_destructor(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142d059f0;

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }

        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }

    return object;
}
}   // namespace f4m_140818610

// @f4 0x140818650
// SyncData::`scalar deleting destructor'
namespace f4m_140818660 {
struct MemoryManager
{
    static MemoryManager& GetSingleton();
};

extern MemoryManager DAT_1438cc980;
extern uint32_t      DAT_1438cce00; // 2 once the heap is initialised

void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned); // frees a block

inline MemoryManager& MemoryManager::GetSingleton()
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    return DAT_1438cc980;
}

struct Member_140818660
{
    void BSTScatterTableBase_dtor(); // destructor

    uint8_t unk00[8];
};

struct Object_140818660
{
    Object_140818660* SyncData_scalar_deleting_destructor(uint32_t flags);
    void              BSTObjectArena_Clear(bool full); // base class destructor

    uint8_t          unk00[0x40];
    Member_140818660 member; // 0x40
};

// Deleting destructor: destroys the member and the base, and frees the object when bit 0 is set.
Object_140818660* Object_140818660::SyncData_scalar_deleting_destructor(uint32_t flags)
{
    member.BSTScatterTableBase_dtor();
    BSTObjectArena_Clear(true);
    if (flags & 1)
    {
        MemoryManager_Deallocate(&MemoryManager::GetSingleton(), this, false);
    }
    return this;
}
}   // namespace f4m_140818660

// @f4 0x1408186c0
// SynchronizedAnimationSingleton::`scalar deleting destructor'
namespace f4m_1408186d0 {
extern MemoryManager DAT_1438cc980;
extern unsigned int DAT_1438cce00;
extern void MemoryManager_UpdateInitState(MemoryManager*, unsigned int*);

class SynchronizedAnimationSingleton;
extern SynchronizedAnimationSingleton* DAT_145a588f0;

// src: RTTI
class ISynchronizedAnimationSingleton {
public:
    virtual ~ISynchronizedAnimationSingleton() {}
};

class SynchronizedAnimationSingleton : public ISynchronizedAnimationSingleton {
public:
    ~SynchronizedAnimationSingleton() { DAT_145a588f0 = NULL; }
    void* SynchronizedAnimationSingleton_scalar_deleting_destructor(unsigned int flags);

    static void operator delete(void* memory)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        DAT_1438cc980.Deallocate(memory, false);
    }
};

void* SynchronizedAnimationSingleton::SynchronizedAnimationSingleton_scalar_deleting_destructor(unsigned int flags)
{
    this->SynchronizedAnimationSingleton::~SynchronizedAnimationSingleton();
    if (flags & 1)
        operator delete(this);
    return this;
}
}   // namespace f4m_1408186d0

// @f4 0x140818730
// BSTArray<BSTEventSink<BSTransformDeltaEvent> *,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_140818740 {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_Add_4(PointerArray* array, void* const& item) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xffffffff) {
        void** elements = static_cast<void**>(array->allocator.data);
        void** slot = &elements[index];
        if (slot) {
            *slot = item;
        }
    }
    return index;
}
}   // namespace f4m_140818740

// @f4 0x140818790
// BSTArray<BSTEventSource<BSTransformDeltaEvent> *,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_1408187a0 {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_Add_5(PointerArray* array, void* const& item) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xffffffff) {
        void** elements = static_cast<void**>(array->allocator.data);
        void** slot = &elements[index];
        if (slot) {
            *slot = item;
        }
    }
    return index;
}
}   // namespace f4m_1408187a0

// @f4 0x1408187f0
// BSTArray<CharacterData,BSTAlignedHeapArrayAllocator<16>::Allocator>::Add   bstarray.inl:584
namespace f4m_140818800 {
// src: RTTI (BSTAlignedHeapArrayAllocator<16>::AllocatorFunctor): an array allocator for 16-byte aligned heap
// blocks, with its functor.
template <uint32_t Alignment>
class BSTAlignedHeapArrayAllocator {
public:
    struct AllocatorFunctor : BSTArrayBase::IAllocatorFunctor {
        AllocatorFunctor(BSTAlignedHeapArrayAllocator* allocator) : allocator(allocator) {}
        bool Allocate(uint32_t count, uint32_t itemSize);
        bool Reallocate(uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);
        void Deallocate();

        BSTAlignedHeapArrayAllocator* allocator;
    };

    void* data;         // 00
    uint32_t capacity;  // 08
};

// A BSTArray seen as its allocator and base parts.
struct AlignedHeapArrayParts {
    BSTAlignedHeapArrayAllocator<16> allocator;  // 00
    BSTArrayBase base;  // 10
};

// src: reasoned name. One 0x150-byte item of the array.
struct ArrayItem150 {
    char unk[0x150];
};

void BSTArray_ConstructItems(AlignedHeapArrayParts* array, uint32_t index, uint32_t count, const ArrayItem150& value);  // constructs items

// src: reasoned name (BSTArray<T, A>::push_back, one instance of the template). Makes room for one 0x150-byte item
// through the allocator functor and copies the value in; returns its index, or -1.
uint32_t BSTArray_Add_6(AlignedHeapArrayParts* array, const ArrayItem150& value)
{
    BSTAlignedHeapArrayAllocator<16>::AllocatorFunctor allocator(&array->allocator);
    uint32_t index = array->base.AddUninitialized(allocator, array->allocator.capacity, 0x150);
    if (index != 0xffffffff) {
        BSTArray_ConstructItems(array, index, 1, value);
    }
    return index;
}
}   // namespace f4m_140818800

// @f4 0x140818860
// BSTArray<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,BSTSmallArrayHeapAllocator<8> >::Add   bstarray.inl:584
namespace f4m_140818870 {
extern void* DAT_142c4b9d0[];
struct SmallArray { uint32_t capacity; uint32_t padding; union { uint32_t* heap; uint32_t inlineData[2]; }; uint32_t count; };
struct Allocator { void* vtable; SmallArray* array; };
uint32_t BSTArrayBase_AddUninitialized(uint32_t*, Allocator*, uint32_t, uint32_t);
uint32_t BSTArray_Add_3(SmallArray* array, const uint32_t* value) {
 Allocator allocator = { DAT_142c4b9d0, array };
 uint32_t index = BSTArrayBase_AddUninitialized(&array->count, &allocator, array->capacity & 0x7fffffff, 4);
 if (index != uint32_t(-1)) { uint32_t* data = (array->capacity & 0x80000000) ? array->inlineData : array->heap; uint32_t* slot = data + index; if (slot) *slot = *value; }
 return index;
}
}   // namespace f4m_140818870

// @f4 0x1408188e0
// BSTArray<BSTSmartPointer<BGSSynchronizedAnimationInstance,BSTSmartPointerIntrusiveRefCount>,BSScrapArrayAllocator>::Add   bstarray.inl:584
namespace f4m_1408188f0 {
// The heap block of a scrap array (memory from the thread's scrap heap).  src: RTTI (class key from
// BSTArrayAllocatorFunctor<BSScrapArrayAllocator>)
class BSScrapArrayAllocator {
public:
    void* allocator;
    void* data;
    uint32_t capacity;

    uint32_t GetCapacity() const { return capacity; }
};

// An object with an intrusive reference count at +8.
struct RefCountedEntry8 {
    void* m_unk00;
    volatile long m_refCount;
};

// A smart pointer to such an object: copying it takes a reference.
struct EntryPointer8 {
    RefCountedEntry8* m_object;

    EntryPointer8(const EntryPointer8& a_rhs) :
        m_object(a_rhs.m_object)
    {
        if (a_rhs.m_object)
            _InterlockedIncrement(&a_rhs.m_object->m_refCount);
    }
};

// A scrap array of smart pointers.
struct EntryPointerScrapArray_1408188f0 : BSScrapArrayAllocator {
    BSTArrayBase base;

    uint32_t BSTArray_Add_7(const EntryPointer8& a_item);
};

// Appends a copy of a_item; returns its index, or 0xFFFFFFFF when the array could not grow.
uint32_t EntryPointerScrapArray_1408188f0::BSTArray_Add_7(const EntryPointer8& a_item)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    uint32_t index = base.AddUninitialized(functor, GetCapacity(), sizeof(EntryPointer8));
    if (index != 0xFFFFFFFF)
        new (&static_cast<EntryPointer8*>(data)[index]) EntryPointer8(a_item);
    return index;
}
}   // namespace f4m_1408188f0

// @f4 0x140818950
// BSTArray<BSTSmartPointer<BGSSynchronizedAnimationInstance,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_140818960 {
struct Counted {
    uint64_t field_00;
    uint32_t refCount;
};

struct CountedArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

uint32_t BSTArray_Add_8(CountedArray* array, Counted** value) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xFFFFFFFF) {
        Counted** slot = &static_cast<Counted**>(array->allocator.data)[index];
        if (slot) {
            *slot = *value;
            if (*value) {
                _InterlockedIncrement(reinterpret_cast<long*>(&(*value)->refCount));
            }
        }
    }
    return index;
}
}   // namespace f4m_140818960

// @f4 0x140818ab0
// BSTObjectArena<BSTTuple<BSFixedString,BGSSynchronizedAnimationManager::SceneEventData>,BSTObjectArenaHeapAlignAlloc<16>,32>::Add   bstobjectarena.h:176
namespace f4m_140818ac0 {
extern "C" void* BSTObjectArena_Reserve(void* self);
extern "C" void BSFixedString_ctor(void* a, void* b);

struct Cls_140818ac0 {
    uint8_t unk00[0x10];
    uint8_t unk10[0x30];
    uint8_t unk40[0x0c];
    float f4c;
    uint8_t unk50[0x08];
    uint8_t unk58[0x08];
};

extern "C" uint32_t BSTObjectArena_Add(Cls_140818ac0* self, Cls_140818ac0* src)
{
    Cls_140818ac0* obj = static_cast<Cls_140818ac0*>(BSTObjectArena_Reserve(self));
    if (obj != nullptr) {
        BSFixedString_ctor(obj, src);
        __m128 xmm0 = _mm_load_ps(reinterpret_cast<const float*>(src->unk10));
        _mm_store_ps(reinterpret_cast<float*>(obj->unk10), xmm0);
        xmm0 = _mm_load_ps(reinterpret_cast<const float*>(src->unk10 + 0x10));
        _mm_store_ps(reinterpret_cast<float*>(obj->unk10 + 0x10), xmm0);
        xmm0 = _mm_load_ps(reinterpret_cast<const float*>(src->unk10 + 0x20));
        _mm_store_ps(reinterpret_cast<float*>(obj->unk10 + 0x20), xmm0);
        obj->f4c = 1.0f;
        xmm0 = _mm_load_ps(reinterpret_cast<const float*>(src->unk40));
        _mm_store_ps(reinterpret_cast<float*>(obj->unk40), xmm0);
        *reinterpret_cast<uint32_t*>(obj->unk50) = *reinterpret_cast<const uint32_t*>(src->unk50);
        BSFixedString_ctor(obj->unk58, src->unk58);
    }
    return *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(self) + 0x30) - 1;
}
}   // namespace f4m_140818ac0

// @f4 0x140818bb0
// BSTObjectArena<CharacterData,BSTObjectArenaScrapAlignAlloc<16>,32>::Add   bstobjectarena.h:176
namespace f4m_140818bc0 {
// src: reasoned name. A container whose item count is at +0x38.
struct PushContainerBC0 {
    char unk00[0x38];
    uint32_t count;  // 38
};

void* BSTObjectArena_Reserve_2(PushContainerBC0* container);  // makes room for one more item
void CharacterData_ctor(void* item, const void* value);  // constructs the item from the value

// src: reasoned name (one instance of a push template). Appends a copy of the value and returns the new item's
// index.
uint32_t BSTObjectArena_Add_2(PushContainerBC0* container, const void* value)
{
    void* slot = BSTObjectArena_Reserve_2(container);
    if (slot) {
        CharacterData_ctor(slot, value);
    }
    return container->count - 1;
}
}   // namespace f4m_140818bc0

// @f4 0x140818bf0
// BSTArray<BSTEventSink<BSTransformDeltaEvent> *,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_140818c00 {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray<T*>::AddUninitialized, one instance of the template). Makes room for one more item
// through the heap allocator's functor and returns its index, or -1.
uint32_t BSTArray_AddUninitialized(PointerArray* array)
{
    uint32_t capacity = array->capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(array);
    return array->AddUninitialized(functor, capacity, sizeof(void*));
}
}   // namespace f4m_140818c00

// @f4 0x140818c30
// BSTArray<BSTEventSource<BSTransformDeltaEvent> *,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_140818c40 {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray<T*>::AddUninitialized, one instance of the template). Makes room for one more item
// through the heap allocator's functor and returns its index, or -1.
uint32_t BSTArray_AddUninitialized_2(PointerArray* array)
{
    uint32_t capacity = array->capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(array);
    return array->AddUninitialized(functor, capacity, sizeof(void*));
}
}   // namespace f4m_140818c40

// @f4 0x140818c70
// BSTArray<CharacterData,BSTAlignedHeapArrayAllocator<16>::Allocator>::AddUninitialized   bstarray.inl:731
namespace f4m_140818c80 {
// src: RTTI (BSTAlignedHeapArrayAllocator<16>::AllocatorFunctor): an array allocator for 16-byte aligned heap
// blocks, with its functor.
template <uint32_t Alignment>
class BSTAlignedHeapArrayAllocator {
public:
    struct AllocatorFunctor : BSTArrayBase::IAllocatorFunctor {
        AllocatorFunctor(BSTAlignedHeapArrayAllocator* allocator) : allocator(allocator) {}
        bool Allocate(uint32_t count, uint32_t itemSize);
        bool Reallocate(uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);
        void Deallocate();

        BSTAlignedHeapArrayAllocator* allocator;
    };

    void* data;         // 00
    uint32_t capacity;  // 08
};

// A BSTArray on 16-byte aligned heap blocks, seen as its allocator and base parts.
struct AlignedHeapArrayParts {
    BSTAlignedHeapArrayAllocator<16> allocator;  // 00
    BSTArrayBase base;                           // 10
};

// src: reasoned name (BSTArray<T, BSTAlignedHeapArrayAllocator<16>>::AddUninitialized, one instance of the
// template). Makes room for one more 0x150-byte item and returns its index, or -1.
uint32_t BSTArray_AddUninitialized_3(AlignedHeapArrayParts* array)
{
    uint32_t capacity = array->allocator.capacity;
    BSTAlignedHeapArrayAllocator<16>::AllocatorFunctor allocator(&array->allocator);
    return array->base.AddUninitialized(allocator, capacity, 0x150);
}
}   // namespace f4m_140818c80

// @f4 0x140818cb0
// BSTArray<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,BSTSmallArrayHeapAllocator<8> >::AddUninitialized   bstarray.inl:731
namespace f4m_140818cc0 {
// The small-block allocator of a 32-bit-handle array. Its first word holds the capacity
// with the top bit set when the sole element is stored inline instead of on the heap.
// include/ does not model this allocator type yet.  src: RTTI
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacityAndFlags;
    uint32_t pad0C;
    union {
        uint32_t* heapData;
        uint32_t inlineData;
    };
};

// The array object: its allocator first, then the shared element-count base.
struct HandleArray {
    BSTSmallArrayHeapAllocator<8> allocator;
    BSTArrayBase base;
};

// Adds one uninitialized 32-bit handle to the array and returns its index.
uint32_t BSTArray_AddUninitialized_4(HandleArray* self)
{
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<8>> functor(&self->allocator);
    return self->base.AddUninitialized(functor, self->allocator.capacityAndFlags & 0x7FFFFFFF, sizeof(uint32_t));
}
}   // namespace f4m_140818cc0

// @f4 0x140818cf0
// BSTArray<BSTSmartPointer<BGSSynchronizedAnimationInstance,BSTSmartPointerIntrusiveRefCount>,BSScrapArrayAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_140818d00 {
// A BSTArray of pointer-sized items on a scrap heap (allocator at +0, count at +0x18).
struct ScrapPointerArray : public BSScrapArrayAllocator, public BSTArrayBase {
};

// src: reasoned name (BSScrapArray<T*>::AddUninitialized, one instance of the template). Makes room for one more
// item through the scrap allocator's functor and returns its index, or -1.
uint32_t BSTArray_AddUninitialized_5(ScrapPointerArray* array)
{
    uint32_t capacity = array->capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(array);
    return array->AddUninitialized(functor, capacity, sizeof(void*));
}
}   // namespace f4m_140818d00

// @f4 0x140818d30
// BSTArray<BSTSmartPointer<BGSSynchronizedAnimationInstance,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_140818d40 {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray<T*>::AddUninitialized, one instance of the template). Makes room for one more item
// through the heap allocator's functor and returns its index, or -1.
uint32_t BSTArray_AddUninitialized_6(PointerArray* array)
{
    uint32_t capacity = array->capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(array);
    return array->AddUninitialized(functor, capacity, sizeof(void*));
}
}   // namespace f4m_140818d40

// @f4 0x140818d70
// BSTObjectArenaHeapAlignAlloc<16>::Allocate   bstobjectarena.h:601
namespace f4m_140818d80 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTObjectArenaHeapAlignAlloc_Allocate(void*, uint32_t bytes)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    return MemoryManager_Allocate(&DAT_1438cc980, bytes, 16, true);
}
}   // namespace f4m_140818d80

// @f4 0x140818dc0
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int,SyncData *,BSTScatterTableDefaultKVStorage> >::Allocate   bstscattertable.h:1665
namespace f4m_140818dd0 {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate(ArrayAllocator*, uint32_t count)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    const size_t elementSize = 24;
    return MemoryManager_Allocate(&DAT_1438cc980, count * elementSize, 0, false);
}
}   // namespace f4m_140818dd0

// @f4 0x140818e10
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<SubgraphIdentifier,SyncData *,BSTScatterTableDefaultKVStorage> >::Allocate   bstscattertable.h:1665
namespace f4m_140818e20 {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_2(ArrayAllocator*, uint32_t count)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    const size_t elementSize = 24;
    return MemoryManager_Allocate(&DAT_1438cc980, count * elementSize, 0, false);
}
}   // namespace f4m_140818e20

// @f4 0x140818e60
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString,BGSSynchronizedAnimationManager::SceneEventData &,BSTScatterTableDefaultKVStorage> >::Allocate   bstscattertable.h:1665
namespace f4m_140818e70 {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_3(ArrayAllocator*, uint32_t count)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    const size_t elementSize = 24;
    return MemoryManager_Allocate(&DAT_1438cc980, count * elementSize, 0, false);
}
}   // namespace f4m_140818e70

// @f4 0x140818eb0
// BSTObjectArena<BSTTuple<SubgraphIdentifier,BGSSynchronizedAnimationManager::SceneEventData>,BSTObjectArenaScrapAlignAlloc<16>,32>::Begin   bstobjectarena.h:554
namespace f4m_140818ec0 {
struct StreamChunk
{
    uint8_t payload[0xc00];
    uint8_t* nextPayload;
};

struct StreamIterator
{
    uint8_t* position;
    StreamChunk* chunk;

    StreamIterator(uint8_t* position, StreamChunk* chunk) : position(position), chunk(chunk) {}
    StreamIterator(const StreamIterator& other) : position(other.position), chunk(other.chunk) {}
};

struct ChunkStream
{
    size_t length;
    StreamChunk* firstChunk;
    StreamChunk* lastChunk;
    StreamChunk* writeChunk;
    size_t capacity;
    uint8_t* readPosition;
    uint8_t* writePosition;

    StreamIterator BSTObjectArena_Begin() const;
};

inline uint8_t* NextReadablePosition(uint8_t* position, StreamChunk* chunk)
{
    if (chunk && position >= chunk->payload + sizeof(chunk->payload))
    {
        uint8_t* next = chunk->nextPayload;
        if (next)
            position = next;
    }
    return position;
}

StreamIterator ChunkStream::BSTObjectArena_Begin() const
{
    uint8_t* end = writePosition;
    uint8_t* position = readPosition;
    return end == position
        ? StreamIterator(NextReadablePosition(position, writeChunk), 0)
        : StreamIterator(firstChunk ? end : 0, firstChunk);
}
}   // namespace f4m_140818ec0

// @f4 0x140818f20
// BSTObjectArena<BSTTuple<BSFixedString,BGSSynchronizedAnimationManager::SceneEventData>,BSTObjectArenaHeapAlignAlloc<16>,32>::Begin   bstobjectarena.h:554
namespace f4m_140818f30 {
// A position in the queue: the current item and the queue that owns it (null for the end).
struct QueueIterator140818f30 {
    QueueIterator140818f30(char* item, void* owner) : item(item), owner(owner) {}
    char* item;
    void* owner;
};

// A block queue: items live in 0xc00-byte blocks; the link to the next block follows each block.
struct BlockQueue140818f30 {
    void* owner;      // 00
    char pad08[8];
    char* block;      // 10
    char pad18[8];
    char* readPos;    // 20
    char* writePos;   // 28

    // The read position, moved to the next block when it is at the end of the current one.
    char* ReadItem() const
    {
        char* item = readPos;
        if (block != NULL)
        {
            char* const* link = reinterpret_cast<char* const*>(block + 0xc00);
            if (item >= reinterpret_cast<const char*>(link) && *link != NULL)
            {
                item = *link;
            }
        }
        return item;
    }

    QueueIterator140818f30 BSTObjectArena_Begin_2() const;
};

// begin(): the first unread item, or the end iterator when the queue is empty.
QueueIterator140818f30 BlockQueue140818f30::BSTObjectArena_Begin_2() const
{
    return writePos == readPos ? QueueIterator140818f30(ReadItem(), NULL)
                               : QueueIterator140818f30(owner ? writePos : NULL, owner);
}
}   // namespace f4m_140818f30

// @f4 0x140818f90
// BSTObjectArena<CharacterData,BSTObjectArenaScrapAlignAlloc<16>,32>::Begin   bstobjectarena.h:554
namespace f4m_140818fa0 {
// src: reasoned name. A block of a chunked queue: 0x2a00 bytes of items, then the link to the next block.
struct QueueBlock2A00 {
    char items[0x2a00];    // 000
    QueueBlock2A00* next;  // 2a00
};

// src: reasoned name. A position in a chunked queue: the item pointer and the block it lies in (null for "at the
// read position").
struct QueuePosition2A00 {
    QueuePosition2A00(char* item, QueueBlock2A00* block) : item(item), block(block) {}

    char* item;            // 00
    QueueBlock2A00* block;  // 08
};

// src: reasoned name. A chunked queue of 0x2a00-byte blocks.
struct ChunkedQueue2A00 {
    void* unk00;           // 00
    QueueBlock2A00* first;  // 08
    void* unk10;           // 10
    QueueBlock2A00* last;   // 18
    void* unk20;           // 20
    char* readPosition;    // 28
    char* writePosition;   // 30
};

class ChunkedQueue2A00Reader_140818fa0 : public ChunkedQueue2A00 {
public:
    QueuePosition2A00 BSTObjectArena_Begin_3();

    // The read position, moved on to the next block when it sits at the end of the last one.
    char* ReadStart() const
    {
        char* item = readPosition;
        if (last) {
            char* end = last->items + sizeof(last->items);
            if (item >= end && last->next) {
                item = reinterpret_cast<char*>(last->next);
            }
        }
        return item;
    }
};

// src: reasoned name (one instance of a chunked-queue template; the class exists only to make it a member). The
// position to start reading from: when nothing is queued it is the read position, moved on to the next block when
// it sits at the end of the last one; otherwise the write position in the first block.
QueuePosition2A00 ChunkedQueue2A00Reader_140818fa0::BSTObjectArena_Begin_3()
{
    return writePosition == readPosition ? QueuePosition2A00(ReadStart(), 0)
                                         : QueuePosition2A00(first ? writePosition : 0, first);
}
}   // namespace f4m_140818fa0

// @f4 0x140819000
// BSTArray<BSTEventSource<BSTransformDeltaEvent> *,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_140819010 {
struct BSTEventSourceBSTransformDeltaEvent;  // BSTEventSource<BSTransformDeltaEvent>

// BSTArray<BSTEventSource<BSTransformDeltaEvent>*, BSTArrayHeapAllocator>
struct BSTEventSourceBSTransformDeltaEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSourceBSTransformDeltaEventPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140819010

// @f4 0x140819030
// BSTArray<CharacterData,BSTAlignedHeapArrayAllocator<16>::Allocator>::Clear   bstarray.inl:1188
namespace f4m_140819040 {
// An eight-byte interned string: only the text pointer is stored here. // src: PDB 1.10.155
struct FixedString
{
    const char* text;
};

// One synchronized-animation character record. // src: PDB 1.10.155
struct CharacterData
{
    char reserved0[0x100];           // +0x000
    FixedString name;                // +0x100
    char reserved1[8];               // +0x108
    BSTArrayHeapAllocator allocator; // +0x110
    BSTArrayBase base;               // +0x120
    char reserved2[4];               // +0x124
    FixedString sceneName;           // +0x128
    char reserved3[0x20];            // +0x130
};

// BSTArray<CharacterData, BSTAlignedHeapArrayAllocator<16>::Allocator> // src: PDB 1.10.155
struct CharacterArray
{
    CharacterData* pBuffer;        // +0x00
    unsigned __int64 reserved;     // +0x08
    unsigned int iSize;            // +0x10
};

extern "C" {
void BSTArrayBase_dtor(void* base);          // BSTArrayBase::~BSTArrayBase
void BSTArrayHeapAllocator_Deallocate(void* allocator);     // BSTArrayHeapAllocator::Deallocate
void BSTArrayHeapAllocator_dtor(void* allocator);     // BSTArrayHeapAllocator::~BSTArrayHeapAllocator
void BSTAlignedHeapArrayAllocatorBase_Deallocate(void* array);         // BSTAlignedHeapArrayAllocatorBase::Deallocate
void BSFixedString_dtor(void* str);           // FixedString::~FixedString
}

// BSTArray<CharacterData, BSTAlignedHeapArrayAllocator<16>::Allocator>::Clear // src: PDB 1.10.155
void BSTArray_Clear(CharacterArray* this_, bool abFreeMemory)
{
    CharacterData* element = this_->pBuffer;
    if (element != nullptr)
    {
        unsigned int count = this_->iSize;
        if (count != 0)
        {
            unsigned __int64 remaining = count;
            CharacterData* cursor = element;
        loop_top:
            BSFixedString_dtor(&cursor->sceneName);
            if (cursor->allocator.data != nullptr)
            {
                BSTArrayHeapAllocator_Deallocate(&cursor->allocator);
                cursor->base.size = 0;
            }
            BSTArrayBase_dtor(&cursor->base);
            BSTArrayHeapAllocator_dtor(&cursor->allocator);
            BSFixedString_dtor(&cursor->name);
            ++cursor;
            if (--remaining)
                goto loop_top;
        }
        if (abFreeMemory)
            BSTAlignedHeapArrayAllocatorBase_Deallocate(this_);
        this_->iSize = 0;
    }
}
}   // namespace f4m_140819040

// @f4 0x1408190e0
// BSTArray<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,BSTSmallArrayHeapAllocator<8> >::Clear   bstarray.inl:1188
namespace f4m_1408190f0 {
// src: RTTI (BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<N>>): the allocator of small arrays that keep
// up to N bytes inline. The top bit of the capacity word says the items are stored inline at +8; otherwise +8
// points at a heap block.
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacityAndFlag;  // 00
    uint32_t pad04;            // 04
    union {
        void* heapData;      // 08
        char inlineData[N];  // 08
    };
};

// A small array keeping up to 0x8 bytes inline (count after the inline space).
struct SmallArray8 : public BSTSmallArrayHeapAllocator<0x8>, public BSTArrayBase {
};

void BSTSmallArrayHeapAllocatorCore_Deallocate(void* allocator);  // frees the heap block of a small array

// src: reasoned name (BSTSmallArray<T>::clear, one instance of the template, written out as a free function; the
// items need no destructor). Empties the array, freeing the heap block when asked to.
void BSTArray_Clear_2(SmallArray8* array, bool freeMemory)
{
    void* data = (array->capacityAndFlag & 0x80000000) ? array->inlineData : array->heapData;
    if (data) {
        if (freeMemory) {
            BSTSmallArrayHeapAllocatorCore_Deallocate(array);
        }
        array->size = 0;
    }
}
}   // namespace f4m_1408190f0

// @f4 0x140819120
// BSTArray<BSTSmartPointer<BGSSynchronizedAnimationInstance,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_140819130 {
struct RefCountedObject {
    virtual void DeleteThis(uint32_t flags);
    uint32_t refCount;
};

struct RefCountedArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

void BSTArray_Clear_3(RefCountedArray* array, bool freeMemory)
{
    if (array->allocator.data) {
        uint32_t count = array->base.size;
        if (count != 0) {
            size_t remaining = count;
            RefCountedObject** entry = static_cast<RefCountedObject**>(array->allocator.data);
            do {
                RefCountedObject* object = *entry;
                if (object && _InterlockedDecrement(reinterpret_cast<long*>(&object->refCount)) == 0) {
                    object->DeleteThis(1);
                }
                ++entry;
            } while (--remaining != 0);
        }
        if (freeMemory) {
            array->allocator.Deallocate();
        }
        array->base.size = 0;
    }
}
}   // namespace f4m_140819130

// @f4 0x1408191e0
// BSTObjectArena<BSTTuple<SubgraphIdentifier,BGSSynchronizedAnimationManager::SceneEventData>,BSTObjectArenaScrapAlignAlloc<16>,32>::Clear   bstobjectarena.h:367
namespace f4m_1408191f0 {
// Pool block deallocator and the string destructor, by placeholder address.
extern "C" {
void ScrapHeap_Deallocate(void* alloc, void* page);
void BSFixedString_dtor(void* str);
}

struct FixedStr_1408191f0 {
    void* str;

    ~FixedStr_1408191f0() { BSFixedString_dtor(this); }
};

struct Item_1408191f0 {
    uint8_t pad00[0x58];
    FixedStr_1408191f0 str;
};

// One queue page: a full run of items, chained at +0xC00.
struct Page_1408191f0 {
    Item_1408191f0 items[32];
    Page_1408191f0* next;
};

// Chunked FIFO queue over pool-allocated pages.
struct ChunkQueue_1408191f0 {
    void* alloc;
    Page_1408191f0* head;
    Page_1408191f0** tailNext;
    Page_1408191f0* tail;
    Page_1408191f0* freeList;
    Item_1408191f0* headPtr;
    Item_1408191f0* curItem;
    uint32_t count;

    void PopFrontPage(Page_1408191f0* cur, Page_1408191f0* next, bool freePages) {
        if (cur == tail) {
            headPtr = NULL;
            curItem = NULL;
            tailNext = &head;
            tail = NULL;
        } else {
            curItem = next->items;
        }
        if (freePages) {
            ScrapHeap_Deallocate(alloc, cur);
        } else {
            cur->next = freeList;
            freeList = head;
        }
        head = next;
    }

    void Clear(bool freePages);
};

// Destructs every queued item, then unlinks every remaining page and, when
// freePages is set, returns the whole free list to the pool.
// src: reasoned name
void ChunkQueue_1408191f0::Clear(bool freePages)
{
    while (count != 0) {
        curItem->str.~FixedStr_1408191f0();
        Page_1408191f0* cur = head;
        ++curItem;
        if (curItem >= cur->items + 32) {
            Page_1408191f0* next = cur->next;
            if (cur == tail) {
                headPtr = NULL;
                curItem = NULL;
                tailNext = &head;
                tail = NULL;
            } else {
                curItem = next->items;
            }
            if (freePages) {
                ScrapHeap_Deallocate(alloc, cur);
            } else {
                cur->next = freeList;
                freeList = head;
            }
            head = next;
        }
        --count;
    }

    while (head != NULL) {
        PopFrontPage(head, head->next, freePages);
    }

    tail = NULL;
    headPtr = NULL;
    curItem = NULL;
    tailNext = &head;

    if (freePages) {
        while (freeList != NULL) {
            Page_1408191f0* next = freeList->next;
            ScrapHeap_Deallocate(alloc, freeList);
            freeList = next;
        }
    }
}
}   // namespace f4m_1408191f0

// @f4 0x140819330
// BSTObjectArena<BSTTuple<BSFixedString,BGSSynchronizedAnimationManager::SceneEventData>,BSTObjectArenaHeapAlignAlloc<16>,32>::Clear   bstobjectarena.h:367
namespace f4m_140819340 {
// src: reasoned name. Empties a block-chunked queue of 0x60-byte entries (two BSFixedStrings each): destroys the
// queued entries front to back, pops every block, resets the bookkeeping and, when asked, also frees the spare
// blocks kept for reuse.

class BSFixedString
{
public:
    ~BSFixedString() throw();

    void* data;
};

extern int DAT_1438cce00;               // MemoryManager singleton init state
extern MemoryManager DAT_1438cc980;     // MemoryManager singleton
void MemoryManager_UpdateInitState(MemoryManager* singleton, int* state);

struct QueuedEntry
{
    BSFixedString name;          // 00
    char unk08[0x58 - 0x08];
    BSFixedString extra;         // 58
};

struct QueueBlock
{
    ~QueueBlock() {}

    QueuedEntry* End() { return (QueuedEntry*)(storage + sizeof(storage)); }

    char storage[32 * sizeof(QueuedEntry)];   // 000: raw room for 32 entries, constructed in place
    QueueBlock* next;                         // c00

    static void operator delete(void* block)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        DAT_1438cc980.Deallocate(block, true);
    }
};

struct BlockQueue
{
    void Clear(bool freeSpareBlocks);

    QueueBlock* frontBlock;      // 00
    BlockQueue* self;            // 08
    void* unk10;                 // 10
    QueueBlock* spareBlocks;     // 18
    void* unk20;                 // 20
    QueuedEntry* front;          // 28
    uint32_t count;              // 30
};

void BSTObjectArena_RemoveHeadPage(BlockQueue* queue, bool freeBlock);

void BlockQueue::Clear(bool freeSpareBlocks)
{
    while (count) {
        front->~QueuedEntry();
        ++front;
        if (front >= frontBlock->End())
            BSTObjectArena_RemoveHeadPage(this, freeSpareBlocks);
        --count;
    }
    while (frontBlock)
        BSTObjectArena_RemoveHeadPage(this, freeSpareBlocks);
    self = this;
    unk10 = 0;
    unk20 = 0;
    front = 0;
    if (freeSpareBlocks) {
        while (spareBlocks) {
            QueueBlock* block = spareBlocks;
            QueueBlock* next = spareBlocks->next;
            delete block;
            spareBlocks = next;
        }
    }
}
}   // namespace f4m_140819340

// @f4 0x140819580
// BSTObjectArena<CharacterData,BSTObjectArenaScrapAlignAlloc<16>,32>::Clear   bstobjectarena.h:367
namespace f4m_140819590 {
// src: PC_PDB_2019
class ScrapHeap {
public:
    void Deallocate(void* block);
};

void BSFixedString_dtor(BSFixedString* string);
void BSTArrayBase_dtor(BSTArrayBase* array);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// src: reasoned name for the array members destroyed with CharacterData.
struct CharacterAnimationArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void Destroy()
    {
        if (allocator.data) {
            allocator.Deallocate();
            base.size = 0;
        }
        BSTArrayBase_dtor(&base);
        BSTArrayHeapAllocator_dtor(&allocator);
    }
};

// src: PC_PDB_2019
struct __declspec(align(16)) CharacterData {
    std::aligned_storage<0x100, 16>::type animationData;
    BSFixedString characterName;
    std::aligned_storage<8, 8>::type characterState;
    CharacterAnimationArray animations;
    BSFixedString eventName;
    std::aligned_storage<0x18, 8>::type playbackData;

    ~CharacterData()
    {
        BSFixedString_dtor(&eventName);
        animations.Destroy();
        BSFixedString_dtor(&characterName);
    }
};

// src: PC_PDB_2019
template <int Alignment>
struct BSTObjectArenaScrapAlignAlloc {
    ScrapHeap* pHeap;

    void Deallocate(void* page) { pHeap->Deallocate(page); }
};

// src: PC_PDB_2019
template <class T, class Allocator, int PageSize>
class BSTObjectArena : private Allocator {
public:
    void Clear(bool abFreeMemory);

private:
    struct Page {
        T objects[PageSize];
        Page* pNext;
    };

    Page* pHead;
    Page** ppTail;
    Page* pCurr;
    Page* pAvail;
    char* pCurrAddPos;
    char* pCurrHeadPos;
    unsigned int Size;

    void RemoveHeadPage(bool abFreeMemory, Page* page, Page*& nextLink)
    {
        Page* next = nextLink;
        if (page == pCurr) {
            pCurrAddPos = nullptr;
            pCurrHeadPos = nullptr;
            ppTail = &pHead;
            pCurr = nullptr;
        } else {
            pCurrHeadPos = reinterpret_cast<char*>(next);
        }

        if (abFreeMemory) {
            this->Deallocate(page);
        } else {
            nextLink = pAvail;
            pAvail = pHead;
        }
        pHead = next;
    }
};

// src: PC_PDB_2019 0x140819590
template <>
void BSTObjectArena<CharacterData, BSTObjectArenaScrapAlignAlloc<16>, 32>::Clear(bool abFreeMemory)
{
    while (Size) {
        reinterpret_cast<CharacterData*>(pCurrHeadPos)->~CharacterData();
        Page* page = pHead;
        Page*& nextLink = page->pNext;
        pCurrHeadPos += sizeof(CharacterData);
        if (pCurrHeadPos >= reinterpret_cast<char*>(&nextLink)) {
            RemoveHeadPage(abFreeMemory, page, nextLink);
        }
        --Size;
    }

    while (pHead) {
        Page* page = pHead;
        Page* next = pHead->pNext;
        if (pHead == pCurr) {
            pCurrAddPos = nullptr;
            pCurrHeadPos = nullptr;
            ppTail = &pHead;
            pCurr = nullptr;
        } else {
            pCurrHeadPos = reinterpret_cast<char*>(next);
        }

        if (abFreeMemory) {
            this->Deallocate(pHead);
        } else {
            pHead->pNext = pAvail;
            pAvail = pHead;
        }
        pHead = next;
    }

    pCurr = nullptr;
    pCurrAddPos = nullptr;
    pCurrHeadPos = nullptr;
    ppTail = &pHead;

    if (abFreeMemory) {
        while (pAvail) {
            Page* next = pAvail->pNext;
            this->Deallocate(pAvail);
            pAvail = next;
        }
    }
}
}   // namespace f4m_140819590

// @f4 0x140819730
// BSTObjectArena<BSTTuple<SubgraphIdentifier,BGSSynchronizedAnimationManager::SceneEventData>,BSTObjectArenaScrapAlignAlloc<16>,32>::ClearFront   bstobjectarena.h:346
namespace f4m_140819740 {
// One page of the arena: 32 tuples of 96 bytes, then the link that chains pages together.  // src: CommonLibF4
struct SceneEventPage {
	char buffer[0xC00];        // 32 * sizeof(BSTTuple<SubgraphIdentifier, SceneEventData>)
	SceneEventPage* pNext;     // src: PDB 1.10.155
};

// BSTObjectArena<BSTTuple<SubgraphIdentifier, BGSSynchronizedAnimationManager::SceneEventData>,
//                BSTObjectArenaScrapAlignAlloc<16>, 32>  // src: PDB 1.10.155
struct SceneEventTupleArena {
	void ClearFront(bool abFreeMemory);  // src: PDB 1.10.155

	char pad_00[0x08];         // BSTObjectArenaScrapAlignAlloc<16>: scrap heap pointer  // src: CommonLibF4
	SceneEventPage* pHead;     // 08 // src: PDB 1.10.155
	char pad_10[0x20];         // next-link tail, page tail, free list, end-of-lifetime pointer
	char* pCurrHeadPos;        // 30 // src: PDB 1.10.155
	int Size;                  // 38 // src: PDB 1.10.155
};

// BSTObjectArena<...>::RemoveHeadPage  // src: PDB 1.10.155
void BSTObjectArena_RemoveHeadPage_2(SceneEventTupleArena* pArena, bool abFreeMemory);

// BSFixedString::~BSFixedString  // src: PDB 1.10.155
void BSFixedString_dtor(char* pString);

// Frees the front element of the arena: runs the tuple's BSFixedString destructor, steps over the
// 96-byte tuple and returns the page once its last element is consumed.
void SceneEventTupleArena::ClearFront(bool abFreeMemory)
{
	BSFixedString_dtor(pCurrHeadPos + 88);
	SceneEventPage* pHead = this->pHead;
	this->pCurrHeadPos += 96;
	if (this->pCurrHeadPos >= (char*)&pHead->pNext)
		BSTObjectArena_RemoveHeadPage_2(this, abFreeMemory);
	--Size;
}
}   // namespace f4m_140819740

// @f4 0x140819780
// BSTObjectArena<BSTTuple<BSFixedString,BGSSynchronizedAnimationManager::SceneEventData>,BSTObjectArenaHeapAlignAlloc<16>,32>::ClearFront   bstobjectarena.h:346
namespace f4m_140819790 {
// src: modding community (BSFixedString: one pooled string handle).
struct PooledStringHandle {
    void* handle;  // 00
};

void BSFixedString_dtor(PooledStringHandle* string);  // BSFixedString's destructor

// src: reasoned name. One 0x60-byte entry of the stack: two names at +0x58 and +0x0.
struct NamedStackEntry60 {
    PooledStringHandle name00;  // 00
    char unk08[0x50];
    PooledStringHandle name58;  // 58
};

// src: reasoned name. A stack of entries kept in 0xc00-byte blocks: the block at +0x0, the top at +0x28 and
// the count at +0x30.
struct NamedEntryStack60 {
    char* block;  // 00
    char unk08[0x20];
    NamedStackEntry60* top;  // 28
    uint32_t count;  // 30
};

void BSTObjectArena_RemoveHeadPage(NamedEntryStack60* stack, bool flag);  // moves to the next block

// src: reasoned name (one instance of a pop template). Destroys the top entry's names, steps past it (moving to the
// next block at the end of this one) and counts one entry less.
void BSTObjectArena_ClearFront(NamedEntryStack60* stack, bool flag)
{
    NamedStackEntry60* entry = stack->top;
    BSFixedString_dtor(&entry->name58);
    BSFixedString_dtor(&entry->name00);
    stack->top = reinterpret_cast<NamedStackEntry60*>(reinterpret_cast<char*>(stack->top) + 0x60);
    if (reinterpret_cast<char*>(stack->top) >= stack->block + 0xc00) {
        BSTObjectArena_RemoveHeadPage(stack, flag);
    }
    --stack->count;
}
}   // namespace f4m_140819790

// @f4 0x1408197e0
// BSTObjectArena<BSTTuple<BSFixedString,BGSSynchronizedAnimationManager::SceneEventData>,BSTObjectArenaScrapAlignAlloc<16>,32>::ClearFront   bstobjectarena.h:346
namespace f4m_1408197f0 {
struct StringHandle;
void BSFixedString_dtor(StringHandle** string); // releases a string handle

// One queued entry, 0x60 bytes.
struct QueueEntry
{
    StringHandle* first;  // 0x00
    uint64_t      unk08[10];
    StringHandle* second; // 0x58
};

// A block of 32 entries.
struct QueueBlock
{
    QueueEntry entries[32];
};

struct BlockQueue
{
    void BSTObjectArena_ClearFront_2(bool release);

    uint64_t    unk00;
    QueueBlock* frontBlock; // 0x08
    uint64_t    unk10[4];
    QueueEntry* front;      // 0x30
    uint32_t    count;      // 0x38
};

void BSTObjectArena_RemoveHeadPage_3(BlockQueue* queue, bool release); // moves on to the next block

// Destroys the front entry and removes it from the queue.
void BlockQueue::BSTObjectArena_ClearFront_2(bool release)
{
    QueueEntry* entry = front;
    BSFixedString_dtor(&entry->second);
    BSFixedString_dtor(&entry->first);
    ++front;
    if (front >= frontBlock->entries + 32)
        BSTObjectArena_RemoveHeadPage_3(this, release);
    --count;
}
}   // namespace f4m_1408197f0

// @f4 0x140819840
// BSTObjectArena<CharacterData,BSTObjectArenaScrapAlignAlloc<16>,32>::ClearFront   bstobjectarena.h:346
namespace f4m_140819850 {
extern "C" void CharacterData_dtor(void* self);
extern "C" void BSTObjectArena_RemoveHeadPage_4(void* self, uint8_t flag);

struct FUN_140819850_Struct
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint32_t unk38;
    uint32_t unk3c;
};

extern "C" void BSTObjectArena_ClearFront_3(FUN_140819850_Struct* self, uint8_t flag)
{
    CharacterData_dtor((void*)self->unk30);
    uint64_t limit = self->unk08 + 0x2a00;
    self->unk30 += 0x150;
    if (self->unk30 >= limit) {
        BSTObjectArena_RemoveHeadPage_4(self, flag);
    }
    --self->unk38;
}
}   // namespace f4m_140819850

// @f4 0x1408198f0
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,BGSSynchronizedAnimationManager::SceneEventData &,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTa   bstscattertable.h:209
namespace f4m_140819900 {
void BSFixedString_ctor(void* string, const char* text);  // BSFixedString's constructor from text

// src: reasoned name. A name and two values.
struct NamedPair {
    void* name;    // 00
    void* second;  // 08
    void* first;   // 10
};

// src: reasoned name (a constructor in place, written out). Builds the entry, if there is memory for it.
void BSTScatterTableKernel_ConstructEntry(NamedPair* entry, void* first, const char* name, void* second)
{
    if (entry) {
        BSFixedString_ctor(&entry->name, name);
        entry->first = first;
        entry->second = second;
    }
}
}   // namespace f4m_140819900

// @f4 0x140819930
// SyncData::ContainsEvent   bgssynchronizedanimationmanager.cpp:213
namespace f4m_140819940 {
// src: PC_PDB_2019 (class key; an empty aligned heap allocator)
template <unsigned int ALIGN>
struct BSTObjectArenaHeapAlignAlloc
{
};

// src: PC_PDB_2019 (class key)
template <class T1, class T2>
struct BSTTuple
{
    T1 first;
    T2 second;
};

// src: PC_PDB_2019 (class key, 0x58 bytes; its members are not read here)
namespace BGSSynchronizedAnimationManager
{
    struct SceneEventData
    {
        uint64_t uiData[11];
    };
}

// src: PC_PDB_2019 (class key; a paged arena with a (current, page) iterator)
template <class T, class Alloc, unsigned int N>
class BSTObjectArena : public Alloc
{
public:
    struct Page
    {
        T aItems[N];
        Page* pNext;
    };

    class const_iterator
    {
    public:
        const_iterator(const T* apCurrent, const Page* apPage) : pCurrent(apCurrent), pPage(apPage) {}
        bool operator!=(const const_iterator& arOther) const { return pCurrent != arOther.pCurrent; }
        const_iterator& operator++()
        {
            const T* pPageEnd = pPage->aItems + N;
            ++pCurrent;
            if (pCurrent >= pPageEnd) {
                pPage = pPage->pNext;
                if (pPage)
                    pCurrent = pPage->aItems;
            }
            return *this;
        }
        const T& operator*() const { return *pCurrent; }
        const T* operator->() const { return pCurrent; }
        const T* pCurrent;
        const Page* pPage;
    };

    // Moves a position that has run off the end of its page to the start of the next page.
    static const T* Normalize(const T* apCurrent, const Page* apPage)
    {
        if (apPage && apCurrent >= apPage->aItems + N) {
            apPage = apPage->pNext;   // Q14: the page argument is advanced in place
            if (apPage)
                apCurrent = apPage->aItems;
        }
        return apCurrent;
    }

    const_iterator end() const
    {
        return const_iterator(Normalize(reinterpret_cast<const T*>(pCurrAddPos), pCurr), 0);
    }

    const_iterator begin() const
    {
        return pCurrHeadPos == pCurrAddPos ? end() : const_iterator(pHead ? reinterpret_cast<const T*>(pCurrHeadPos) : 0, pHead);
    }

    Page* pHead;          // +00
    Page** ppTail;        // +08
    Page* pCurr;          // +10
    Page* pAvail;         // +18
    char* pCurrAddPos;    // +20
    char* pCurrHeadPos;   // +28
    unsigned int Size;    // +30
};

// src: PC_PDB_2019 (layout; the lookup map at +0x38 is not used here)
class SyncData
{
public:
    bool ContainsEvent(const BSFixedString& arEventName) const;

    BSTObjectArena<BSTTuple<BSFixedString, BGSSynchronizedAnimationManager::SceneEventData>, BSTObjectArenaHeapAlignAlloc<16>, 32> EventToSceneDataM;   // 00
    uint64_t EventToSceneDataLookup[6];     // 38
    unsigned int EventToSceneCRC;           // 68
};

// src: PC_PDB_2019 0x140819940
bool SyncData::ContainsEvent(const BSFixedString& arEventName) const
{
    typedef BSTObjectArena<BSTTuple<BSFixedString, BGSSynchronizedAnimationManager::SceneEventData>, BSTObjectArenaHeapAlignAlloc<16>, 32> Arena;
    bool bFound = false;
    Arena::const_iterator kIter = EventToSceneDataM.begin();
    while (kIter != EventToSceneDataM.end() && !bFound)
    {
        bFound = (*kIter).first.pData == arEventName.pData;
        ++kIter;
    }
    return bFound;
}
}   // namespace f4m_140819940

// @f4 0x140819a00
// BSTObjectArenaHeapAlignAlloc<16>::Deallocate   bstobjectarena.h:602
namespace f4m_140819a10 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;

void MemoryManager_Deallocate(void*, void*, bool);
void MemoryManager_UpdateInitState(void*, void*);

void BSTObjectArenaHeapAlignAlloc_Deallocate(void*, void* object)
{
    if (object != 0) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, true);
    }
}
}   // namespace f4m_140819a10

// @f4 0x140819a50
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int,SyncData *,BSTScatterTableDefaultKVStorage> >::Deallocate   bstscattertable.h:1666
namespace f4m_140819a60 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    MemoryManager_Deallocate(&DAT_1438cc980, block, false);
}
}   // namespace f4m_140819a60

// @f4 0x140819a90
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<SubgraphIdentifier,SyncData *,BSTScatterTableDefaultKVStorage> >::Deallocate   bstscattertable.h:1666
namespace f4m_140819aa0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_2(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    MemoryManager_Deallocate(&DAT_1438cc980, block, false);
}
}   // namespace f4m_140819aa0

// @f4 0x140819ad0
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString,BGSSynchronizedAnimationManager::SceneEventData &,BSTScatterTableDefaultKVStorage> >::Deallocate   bstscattertable.h:1666
namespace f4m_140819ae0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_3(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    MemoryManager_Deallocate(&DAT_1438cc980, block, false);
}
}   // namespace f4m_140819ae0

// @f4 0x140819c10
// BSTArray<BSTSmartPointer<BGSSynchronizedAnimationInstance,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_140819c20 {
class NiRefObject
{
public:
    virtual ~NiRefObject();

    volatile long refCount;  // 08

    void DecRefCount()
    {
        if (_InterlockedDecrement(&refCount) == 0) {
            delete this;
        }
    }
};

struct RefObjectPtrArray_140819c20
{
    NiRefObject** data;  // 00
};

void BSTArray_DestructItems(RefObjectPtrArray_140819c20* a_array, uint32_t a_start, uint32_t a_count)
{
    NiRefObject** iter = a_array->data + a_start;
    for (uint32_t i = 0; i < a_count; ++i) {
        NiRefObject* object = iter[i];
        if (object) {
            object->DecRefCount();
        }
    }
}
}   // namespace f4m_140819c20

// @f4 0x140819d50
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,SyncData *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<uns   bstscattertable.h:301
namespace f4m_140819d60 {
struct TableEntry {
    uint32_t key;
    uint32_t pad04;
    uint64_t value;
    TableEntry* next;
};

struct HashTable {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    TableEntry* sentinel;

    TableEntry* BSTScatterTableKernel_GetAt_5(TableEntry* table, uint32_t hash, const uint32_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::BSTScatterTableKernel_GetAt_5(TableEntry* table, uint32_t hash, const uint32_t& key) const {
    TableEntry* res = 0;
    if (table) {
        TableEntry* entry = &table[hash & (capacity - 1)];
        if (entry && entry->next) {
            uint32_t k = key;
            do {
                if (entry->key == k) {
                    res = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
    }
    return res;
}
}   // namespace f4m_140819d60

// @f4 0x140819db0
// BSTScatterTableKernel<BSTScatterTableTraits<SubgraphIdentifier,SyncData *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<SubgraphIdentifier>,BSTScatterTableHeapAllocator<BSTScatterTa   bstscattertable.h:301
namespace f4m_140819dc0 {
// One bucket entry of the scatter table: an 8-byte key, its value and the chain link.
struct ScatterEntry {
    uint64_t key;
    void* value;
    ScatterEntry* next;
};

// Hash table with chained buckets ending at a sentinel.
struct ScatterTable {
    uint32_t unk00;
    uint32_t capacity;
    uint32_t free;
    uint32_t good;
    ScatterEntry* sentinel;

    ScatterEntry* BSTScatterTableKernel_GetAt_6(ScatterEntry* entries, uint32_t hash, const uint64_t& key);
};

// Finds the entry for the key in the bucket chain the hash selects.
ScatterEntry* ScatterTable::BSTScatterTableKernel_GetAt_6(ScatterEntry* entries, uint32_t hash, const uint64_t& key)
{
    ScatterEntry* found = 0;
    if (entries) {
        size_t index = hash;
        ScatterEntry* entry = &entries[index & (capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
    }
    return found;
}
}   // namespace f4m_140819dc0

// @f4 0x140819e10
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,BGSSynchronizedAnimationManager::SceneEventData &,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTa   bstscattertable.h:301
namespace f4m_140819e20 {
struct TableEntry {
    uint64_t key;
    uint64_t value;
    TableEntry* next;
};

struct HashTable {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    TableEntry* sentinel;

    TableEntry* BSTScatterTableKernel_GetAt_7(TableEntry* table, uint32_t hash, const uint64_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::BSTScatterTableKernel_GetAt_7(TableEntry* table, uint32_t hash, const uint64_t& key) const {
    TableEntry* res = 0;
    if (table) {
        TableEntry* entry = &table[hash & (capacity - 1)];
        if (entry && entry->next) {
            uint64_t k = key;
            do {
                if (entry->key == k) {
                    res = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
    }
    return res;
}
}   // namespace f4m_140819e20

// @f4 0x140819e70
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,SyncData *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsig   bstscattertable.h:1133
namespace f4m_140819e80 {
void BSCRC32_GenerateCRC_3(uint32_t* hash, uint32_t key, uint32_t seed);  // the CRC32 of a four-byte key

// src: modding community (BSTScatterTable entry: key, value, next link).
struct ScatterEntryU32 {
    uint32_t key;            // 00
    uint32_t pad04;          // 04
    void* value;             // 08
    ScatterEntryU32* next;   // 10  null for an empty slot
};

// src: modding community (BSTScatterTable / BSTHashMap with four-byte keys and pointer values).
struct ScatterTableU32 {
    uint32_t unk00;              // 00
    uint32_t capacity;           // 04  a power of two
    uint32_t free;               // 08
    uint32_t unk0C;              // 0C
    ScatterEntryU32* sentinel;   // 10  ends every chain
    void* unk18;                 // 18
    ScatterEntryU32* entries;    // 20
};

// src: modding community (BSTScatterTable::find with the value copied out, one instance of the template). Looks
// the key up; when it is there, copies its value out and returns true.
bool BSTScatterTableBase_GetAtImpl_2(ScatterTableU32* table, const uint32_t* key, void** value)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_3(&hash, *key, 0);
    ScatterEntryU32* found = 0;
    if (table->entries) {
        ScatterEntryU32* entry = &table->entries[hash & (table->capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == *key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
                if (!entry) {
                    break;
                }
            } while (entry != table->sentinel);
        }
    }
    bool ok = found != 0;
    if (ok) {
        *value = found->value;
    }
    return ok;
}
}   // namespace f4m_140819e80

// @f4 0x140819f00
// BSTScatterTableBase<BSTScatterTableTraits<SubgraphIdentifier,SyncData *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<SubgraphIdentifier>,BSTScatterTableHeapAllocator<BSTScatterTabl   bstscattertable.h:1133
namespace f4m_140819f10 {
void BSCRC32_GenerateCRC(uint32_t *hash, const void *key, uint32_t unk);

// One chained entry of the map: the key, the value and the next entry.
struct HashEntry {
    const void *key;    // +0x00
    uint64_t value;     // +0x08
    HashEntry *next;    // +0x10
};

// The map: a bucket array of chained entries plus the end marker it stops at.
struct HashTable {
    uint32_t unk000;      // +0x00
    uint32_t mask;        // +0x04
    uint32_t unk008;      // +0x08
    uint32_t unk00c;      // +0x0c
    HashEntry *end;       // +0x10
    uint64_t unk018;      // +0x18
    HashEntry *buckets;   // +0x20
};

bool BSTScatterTableBase_GetAtImpl_3(HashTable *table, const void **key, uint64_t *out)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);

    HashEntry *found = 0;
    HashEntry *buckets = table->buckets;
    if (buckets) {
        uint64_t index = (table->mask - 1) & (uint64_t)hash;
        HashEntry *entry = &buckets[index];
        if (entry && entry->next) {
            do {
                if (entry->key == *key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
                if (!entry)
                    break;
            } while (entry != table->end);
        }
    }

    bool result = found != 0;
    if (result)
        *out = found->value;

    return result;
}
}   // namespace f4m_140819f10

// @f4 0x140819fa0
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,BGSSynchronizedAnimationManager::SceneEventData &,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTabl   bstscattertable.h:1133
namespace f4m_140819fb0 {
extern "C" void BSCRC32_GenerateCRC(uint32_t* out, uint64_t key, uint32_t seed);
extern "C" void BGSSynchronizedAnimationManager_SceneEventData_op_assign(void* out, void* value);

// A node of the chained hash table.  src: reasoned name
struct Node
{
    uint64_t m_uKey;    // 0x00
    void* m_pValue;     // 0x08
    Node* m_pNext;      // 0x10
};

// The chained hash table.  src: reasoned name
struct Map
{
    uint32_t m_uField00;  // 0x00
    uint32_t m_uCount;    // 0x04
    uint8_t m_auGap08[8];
    Node* m_pEnd;         // 0x10
    uint8_t m_auGap18[8];
    Node* m_pBuckets;     // 0x20
};

// src: reasoned name — finds the key and copies its value to the output.
bool BSTScatterTableBase_GetAtImpl(Map* self, uint64_t* keyPtr, void* out)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *keyPtr, 0);

    Node* node = NULL;
    Node* bucket = self->m_pBuckets ? &self->m_pBuckets[hash & (self->m_uCount - 1)] : NULL;
    if (bucket && bucket->m_pNext)
    {
        uint64_t key = *keyPtr;
        do
        {
            if (bucket->m_uKey == key)
            {
                node = bucket;
                break;
            }
            bucket = bucket->m_pNext;
            if (!bucket)
                break;
        } while (bucket != self->m_pEnd);
    }

    bool found = node != NULL;
    if (found)
        BGSSynchronizedAnimationManager_SceneEventData_op_assign(out, node->m_pValue);
    return found;
}
}   // namespace f4m_140819fb0

// @f4 0x14081a090
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,SyncData *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<uns   bstscattertable.h:236
namespace f4m_14081a0a0 {
struct Entry_14081a0a0
{
    char value[0x10];
    Entry_14081a0a0* next;          // 0x10: null = slot free
};

// BSTScatterTable bookkeeping.
struct ScatterTable_14081a0a0
{
    Entry_14081a0a0* BSTScatterTableKernel_GetNewEntry(Entry_14081a0a0* entries);

    uint32_t pad00;
    uint32_t capacity;              // 0x04
    uint32_t freeCount;             // 0x08
    uint32_t freeIndex;             // 0x0C
};

// Finds a free slot, walking down from the last free index; null when none are free.
Entry_14081a0a0* ScatterTable_14081a0a0::BSTScatterTableKernel_GetNewEntry(Entry_14081a0a0* entries)
{
    Entry_14081a0a0* result = 0;
    if (freeCount)
    {
        uint32_t mask = capacity - 1;
        do
        {
            freeIndex = (freeIndex - 1) & mask;
            Entry_14081a0a0* entry = &entries[freeIndex];
            if (!entry->next)
                result = entry;
        } while (!result);
        --freeCount;
    }
    return result;
}
}   // namespace f4m_14081a0a0

// @f4 0x14081a0f0
// BSTScatterTableKernel<BSTScatterTableTraits<SubgraphIdentifier,SyncData *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<SubgraphIdentifier>,BSTScatterTableHeapAllocator<BSTScatterTa   bstscattertable.h:236
namespace f4m_14081a100 {
// The same machine code as BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,IBSTCreator<IProcedure>*,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTStaticHashMapBase<BSFixedString,IBSTCreator<IProcedure>*,256,BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<BSFixedString,IBSTCreator<IProcedure>*,BSTScatterTableDefaultKVStorage>>,256>>::GetNewEntry(BSTScatterTableEntry<BSFixedString,IBSTCreator<IProcedure>*,BSTScatterTableDefaultKVStorage>*) (0x140011ca0); the declarations below are named after that copy's types.

// BSTScatterTableEntry<BSFixedString, IBSTCreator<IProcedure>*>: one slot of the hash table.
struct BSFixedStringIBSTCreatorIProcedureEntry {
    void* key;
    void* value;
    BSFixedStringIBSTCreatorIProcedureEntry* next;
};

// BSTScatterTableKernel for keys BSFixedString and values IBSTCreator<IProcedure>*: the counts of a hash table.
struct BSFixedStringIBSTCreatorIProcedureEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BSFixedStringIBSTCreatorIProcedureEntry* BSTScatterTableKernel_GetNewEntry_2(BSFixedStringIBSTCreatorIProcedureEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BSFixedStringIBSTCreatorIProcedureEntry* BSFixedStringIBSTCreatorIProcedureEntryKernel::BSTScatterTableKernel_GetNewEntry_2(BSFixedStringIBSTCreatorIProcedureEntry* entries)
{
    BSFixedStringIBSTCreatorIProcedureEntry* entry = nullptr;
    if (freeCount) {
        uint32_t mask = capacity - 1;
        do {
            freeIndex = (freeIndex - 1) & mask;
            if (!entries[freeIndex].next) {
                entry = &entries[freeIndex];
            }
        } while (!entry);
        --freeCount;
    }
    return entry;
}
}   // namespace f4m_14081a100

// @f4 0x14081a150
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,BGSSynchronizedAnimationManager::SceneEventData &,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTa   bstscattertable.h:236
namespace f4m_14081a160 {
// The same machine code as BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,IBSTCreator<IProcedure>*,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTStaticHashMapBase<BSFixedString,IBSTCreator<IProcedure>*,256,BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<BSFixedString,IBSTCreator<IProcedure>*,BSTScatterTableDefaultKVStorage>>,256>>::GetNewEntry(BSTScatterTableEntry<BSFixedString,IBSTCreator<IProcedure>*,BSTScatterTableDefaultKVStorage>*) (0x140011ca0); the declarations below are named after that copy's types.

// BSTScatterTableEntry<BSFixedString, IBSTCreator<IProcedure>*>: one slot of the hash table.
struct BSFixedStringIBSTCreatorIProcedureEntry {
    void* key;
    void* value;
    BSFixedStringIBSTCreatorIProcedureEntry* next;
};

// BSTScatterTableKernel for keys BSFixedString and values IBSTCreator<IProcedure>*: the counts of a hash table.
struct BSFixedStringIBSTCreatorIProcedureEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BSFixedStringIBSTCreatorIProcedureEntry* BSTScatterTableKernel_GetNewEntry_3(BSFixedStringIBSTCreatorIProcedureEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BSFixedStringIBSTCreatorIProcedureEntry* BSFixedStringIBSTCreatorIProcedureEntryKernel::BSTScatterTableKernel_GetNewEntry_3(BSFixedStringIBSTCreatorIProcedureEntry* entries)
{
    BSFixedStringIBSTCreatorIProcedureEntry* entry = nullptr;
    if (freeCount) {
        uint32_t mask = capacity - 1;
        do {
            freeIndex = (freeIndex - 1) & mask;
            if (!entries[freeIndex].next) {
                entry = &entries[freeIndex];
            }
        } while (!entry);
        --freeCount;
    }
    return entry;
}
}   // namespace f4m_14081a160

// @f4 0x14081a2b0
// BSTScatterTableDefaultHashPolicy<SubgraphIdentifier>::Hash   bstscattertable.h:1634
namespace f4m_14081a2c0 {
struct Key;
struct Context;

// A 32-bit handle.  src: reasoned name
struct Handle {
    uint32_t value;
};

void BSCRC32_GenerateCRC(Handle* handle, Key* key, int flags);

// Returns the handle for the key.
uint32_t BSTScatterTableDefaultHashPolicy_Hash(Context* context, Key** key)
{
    Handle handle;
    BSCRC32_GenerateCRC(&handle, *key, 0);
    return handle.value;
}
}   // namespace f4m_14081a2c0

// @f4 0x14081a3c0
// BSTArray<BSTEventSource<BSTransformDeltaEvent> *,BSTArrayHeapAllocator>::InitialReserve   bstarray.inl:1486
namespace f4m_14081a3d0 {
// A BSTArray on the engine heap, seen as its allocator and base parts.
struct HeapArrayParts {
    BSTArrayHeapAllocator allocator;  // 00
    BSTArrayBase base;                // 10
};

void BSTArrayBase_InitialReserve(BSTArrayBase* base, const BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count,
                   uint32_t itemSize);  // reserves room for count items

// src: reasoned name (BSTArray<T>::reserve, one instance of the template). Makes room for count items of 0x8 bytes
// through a temporary heap-allocator functor.
void BSTArray_InitialReserve(HeapArrayParts* array, uint32_t count)
{
    BSTArrayBase_InitialReserve(&array->base, BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>(&array->allocator), count, 0x8);
}
}   // namespace f4m_14081a3d0

// @f4 0x14081a400
// BSTArray<CharacterData,BSTAlignedHeapArrayAllocator<16>::Allocator>::InitialReserve   bstarray.inl:1486
namespace f4m_14081a410 {
// src: RTTI (BSTAlignedHeapArrayAllocator<16>::AllocatorFunctor): an array allocator for 16-byte aligned heap
// blocks, with its functor.
template <uint32_t Alignment>
class BSTAlignedHeapArrayAllocator {
public:
    struct AllocatorFunctor : BSTArrayBase::IAllocatorFunctor {
        AllocatorFunctor(BSTAlignedHeapArrayAllocator* allocator) : allocator(allocator) {}
        bool Allocate(uint32_t count, uint32_t itemSize);
        bool Reallocate(uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);
        void Deallocate();

        BSTAlignedHeapArrayAllocator* allocator;
    };

    void* data;         // 00
    uint32_t capacity;  // 08
};

// A BSTArray on 16-byte aligned heap blocks, seen as its allocator and base parts.
struct AlignedHeapArrayParts {
    BSTAlignedHeapArrayAllocator<16> allocator;  // 00
    BSTArrayBase base;                           // 10
};

void BSTArrayBase_InitialReserve(BSTArrayBase* base, const BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count,
                   uint32_t itemSize);  // reserves room for count items

// src: reasoned name (BSTArray<T, BSTAlignedHeapArrayAllocator<16>>::reserve, one instance of the template). Makes
// room for count items of 0x150 bytes through a temporary allocator functor.
void BSTArray_InitialReserve_2(AlignedHeapArrayParts* array, uint32_t count)
{
    BSTArrayBase_InitialReserve(&array->base, BSTAlignedHeapArrayAllocator<16>::AllocatorFunctor(&array->allocator), count, 0x150);
}
}   // namespace f4m_14081a410

// @f4 0x14081a4b0
// BSTSingletonSDM<SynchronizedAnimationSingleton,BSTSingletonSDMOpStaticBuffer>::KillSDM   bstsingleton.h:197
namespace f4m_14081a4c0 {
// SynchronizedAnimationSingleton: the singleton object (destroyed through its virtual destructor).
class SynchronizedAnimationSingleton {
public:
    virtual ~SynchronizedAnimationSingleton();
};

extern SynchronizedAnimationSingleton* g_145a588f0;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<SynchronizedAnimationSingleton,BSTSingletonSDMOpStaticBuffer>
struct SynchronizedAnimationSingletonSingleton {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void SynchronizedAnimationSingletonSingleton::KillSDM()
{
    if (g_145a588f0) {
        g_145a588f0->~SynchronizedAnimationSingleton();
        g_145a588f0 = nullptr;
    }
}
}   // namespace f4m_14081a4c0

// @f4 0x14081a4e0
// BSTSingletonSDMBase<BSTSDMTraits<SynchronizedAnimationSingleton,BSTSingletonSDMOpStaticBuffer<SynchronizedAnimationSingleton> > >::KillSDM   bstsingleton.h:128
namespace f4m_14081a4f0 {
// SynchronizedAnimationSingleton: the singleton object (destroyed through its virtual destructor).
class SynchronizedAnimationSingleton {
public:
    virtual ~SynchronizedAnimationSingleton();
};

extern SynchronizedAnimationSingleton* g_145a588f0;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<SynchronizedAnimationSingleton,BSTSingletonSDMOpStaticBuffer<SynchronizedAnimationSingleton>>>
struct SynchronizedAnimationSingletonSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void SynchronizedAnimationSingletonSDMBase::KillSDM()
{
    if (g_145a588f0) {
        g_145a588f0->~SynchronizedAnimationSingleton();
        g_145a588f0 = nullptr;
    }
}
}   // namespace f4m_14081a4f0

// @f4 0x14081a520
// BSTArray<BSTEventSink<BSTransformDeltaEvent> *,BSTArrayHeapAllocator>::MoveItems   bstarray.inl:1478
namespace f4m_14081a530 {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray<T*>::MoveItems, one instance of the template). Moves count items from srcIndex to
// destIndex inside the block.
void BSTArray_MoveItems(PointerArray* array, uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    array->MoveItems(array->data, destIndex, srcIndex, count, sizeof(void*));
}
}   // namespace f4m_14081a530

// @f4 0x14081a550
// BSTArray<BSTSmartPointer<BGSSynchronizedAnimationInstance,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>::MoveItems   bstarray.inl:1478
namespace f4m_14081a560 {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray<T*>::MoveItems, one instance of the template). Moves count items from srcIndex to
// destIndex inside the block.
void BSTArray_MoveItems_2(PointerArray* array, uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    array->MoveItems(array->data, destIndex, srcIndex, count, sizeof(void*));
}
}   // namespace f4m_14081a560

// @f4 0x14081a580
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,SyncData *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<uns   bstscattertable.h:148
namespace f4m_14081a590 {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_2()
{
}
}   // namespace f4m_14081a590

// @f4 0x14081a590
// BSTScatterTableKernel<BSTScatterTableTraits<SubgraphIdentifier,SyncData *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<SubgraphIdentifier>,BSTScatterTableHeapAllocator<BSTScatterTa   bstscattertable.h:148
namespace f4m_14081a5a0 {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor()
{
}
}   // namespace f4m_14081a5a0

// @f4 0x14081a5a0
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,BGSSynchronizedAnimationManager::SceneEventData &,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTa   bstscattertable.h:148
namespace f4m_14081a5b0 {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_3()
{
}
}   // namespace f4m_14081a5b0

// @f4 0x14081a5b0
// BSTObjectArena<BSTTuple<SubgraphIdentifier,BGSSynchronizedAnimationManager::SceneEventData>,BSTObjectArenaScrapAlignAlloc<16>,32>::PageEnd   bstobjectarena.h:66
namespace f4m_14081a5c0 {
// src: reasoned name. An owner with an embedded member at +0xc00.
struct MemberOwnerc00 {
    char unk00[0xc00];
    char member[1];  // c00
};

// src: reasoned name (one instance of a member getter). Returns the address of the embedded member.
void* BSTObjectArena_PageEnd(MemberOwnerc00* owner)
{
    return owner->member;
}
}   // namespace f4m_14081a5c0

// @f4 0x14081a5c0
// BSTObjectArena<BSTTuple<BSFixedString,BGSSynchronizedAnimationManager::SceneEventData>,BSTObjectArenaHeapAlignAlloc<16>,32>::PageEnd   bstobjectarena.h:66
namespace f4m_14081a5d0 {
// src: reasoned name. An owner with an embedded member at +0xc00.
struct MemberOwnerc00 {
    char unk00[0xc00];
    char member[1];  // c00
};

// src: reasoned name (one instance of a member getter). Returns the address of the embedded member.
void* BSTObjectArena_PageEnd_2(MemberOwnerc00* owner)
{
    return owner->member;
}
}   // namespace f4m_14081a5d0

// @f4 0x14081a5d0
// BSTObjectArena<BSTTuple<BSFixedString,BGSSynchronizedAnimationManager::SceneEventData>,BSTObjectArenaScrapAlignAlloc<16>,32>::PageEnd   bstobjectarena.h:66
namespace f4m_14081a5e0 {
// src: reasoned name. An owner with an embedded member at +0xc00.
struct MemberOwnerc00 {
    char unk00[0xc00];
    char member[1];  // c00
};

// src: reasoned name (one instance of a member getter). Returns the address of the embedded member.
void* BSTObjectArena_PageEnd_3(MemberOwnerc00* owner)
{
    return owner->member;
}
}   // namespace f4m_14081a5e0

// @f4 0x14081a5e0
// BSTObjectArena<CharacterData,BSTObjectArenaScrapAlignAlloc<16>,32>::PageEnd   bstobjectarena.h:66
namespace f4m_14081a5f0 {
// src: reasoned name. An owner with an embedded member at +0x2a00.
struct MemberOwner2a00 {
    char unk00[0x2a00];
    char member[1];  // 2a00
};

// src: reasoned name (one instance of a member getter). Returns the address of the embedded member.
void* BSTObjectArena_PageEnd_4(MemberOwner2a00* owner)
{
    return owner->member;
}
}   // namespace f4m_14081a5f0

// @f4 0x14081a5f0
// BSTObjectArena<BSTTuple<SubgraphIdentifier,BGSSynchronizedAnimationManager::SceneEventData>,BSTObjectArenaScrapAlignAlloc<16>,32>::PageEndT   bstobjectarena.h:68
namespace f4m_14081a600 {
// src: reasoned name. An owner with an embedded member at +0xc00.
struct MemberOwnerc00 {
    char unk00[0xc00];
    char member[1];  // c00
};

// src: reasoned name (one instance of a member getter). Returns the address of the embedded member.
void* BSTObjectArena_PageEndT(MemberOwnerc00* owner)
{
    return owner->member;
}
}   // namespace f4m_14081a600

// @f4 0x14081a600
// BSTObjectArena<BSTTuple<BSFixedString,BGSSynchronizedAnimationManager::SceneEventData>,BSTObjectArenaHeapAlignAlloc<16>,32>::PageEndT   bstobjectarena.h:68
namespace f4m_14081a610 {
// src: reasoned name. An owner with an embedded member at +0xc00.
struct MemberOwnerc00 {
    char unk00[0xc00];
    char member[1];  // c00
};

// src: reasoned name (one instance of a member getter). Returns the address of the embedded member.
void* BSTObjectArena_PageEndT_2(MemberOwnerc00* owner)
{
    return owner->member;
}
}   // namespace f4m_14081a610

// @f4 0x14081a610
// BSTObjectArena<BSTTuple<BSFixedString,BGSSynchronizedAnimationManager::SceneEventData>,BSTObjectArenaScrapAlignAlloc<16>,32>::PageEndT   bstobjectarena.h:68
namespace f4m_14081a620 {
// src: reasoned name. An owner with an embedded member at +0xc00.
struct MemberOwnerc00 {
    char unk00[0xc00];
    char member[1];  // c00
};

// src: reasoned name (one instance of a member getter). Returns the address of the embedded member.
void* BSTObjectArena_PageEndT_3(MemberOwnerc00* owner)
{
    return owner->member;
}
}   // namespace f4m_14081a620

// @f4 0x14081a620
// BSTObjectArena<CharacterData,BSTObjectArenaScrapAlignAlloc<16>,32>::PageEndT   bstobjectarena.h:68
namespace f4m_14081a630 {
// src: reasoned name. An owner with an embedded member at +0x2a00.
struct MemberOwner2a00 {
    char unk00[0x2a00];
    char member[1];  // 2a00
};

// src: reasoned name (one instance of a member getter). Returns the address of the embedded member.
void* BSTObjectArena_PageEndT_4(MemberOwner2a00* owner)
{
    return owner->member;
}
}   // namespace f4m_14081a630

// @f4 0x14081a630
// BoundAnimationData::QAnimationFilepath   animationclipdatasingleton.h:347
namespace f4m_14081a640 {
// src: reasoned name. An owner with an embedded member at +0x28.
struct MemberOwner28 {
    char unk00[0x28];
    char member[1];  // 28
};

// src: reasoned name (one instance of a member getter). Returns the address of the embedded member.
void* BoundAnimationData_QAnimationFilepath(MemberOwner28* owner)
{
    return owner->member;
}
}   // namespace f4m_14081a640

// @f4 0x14081a640
// BSTHashMapBase<BSTHashMapTraits<SubgraphIdentifier,SyncData *,BSTDefaultScatterTable<SubgraphIdentifier,SyncData *> > >::QContainsKey   bsthashmap.h:216
namespace f4m_14081a650 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void BSTScatterTableBase_QContainsKeyImpl(void*);

void BSTHashMapBase_QContainsKey(Object* apArg1)
{
    BSTScatterTableBase_QContainsKeyImpl(&apArg1->m8);
}
}   // namespace f4m_14081a650

// @f4 0x14081a650
// BSTScatterTableKernel<BSTScatterTableTraits<SubgraphIdentifier,SyncData *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<SubgraphIdentifier>,BSTScatterTableHeapAllocator<BSTScatterTa   bstscattertable.h:360
namespace f4m_14081a660 {
struct HashEntry
{
    unsigned long long key;     // 00
    unsigned long long value;   // 08
    HashEntry* next;            // 10
};

struct HashTableHeader_14081a660
{
    unsigned int pad00;         // 00
    unsigned int capacity;      // 04
    unsigned long long pad08;   // 08
    HashEntry* sentinel;        // 10
};

bool BSTScatterTableKernel_QContainsKey(HashTableHeader_14081a660* table, HashEntry* entries, unsigned int hash, const unsigned long long* key)
{
    HashEntry* found = 0;
    if (entries) {
        HashEntry* entry = &entries[hash & (table->capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == *key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
                if (!entry) {
                    break;
                }
            } while (entry != table->sentinel);
        }
    }
    return found ? true : false;
}
}   // namespace f4m_14081a660

// @f4 0x14081a6c0
// BSTScatterTableBase<BSTScatterTableTraits<SubgraphIdentifier,SyncData *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<SubgraphIdentifier>,BSTScatterTableHeapAllocator<BSTScatterTabl   bstscattertable.h:1138
namespace f4m_14081a6d0 {
// Folds an eight-byte value into a CRC-32 hash, writing the result.
void BSCRC32_GenerateCRC(unsigned int* a_result, unsigned __int64 a_value, unsigned int a_seed);

// One entry of the scatter table: the key, its value and the next entry of the chain (none marks a free slot).
struct ScatterEntry_14081a6d0
{
	unsigned __int64 m_key;           // 00
	unsigned __int64 m_value;         // 08
	ScatterEntry_14081a6d0* m_next;   // 10
};

// A scatter (open hash) table keyed by an eight-byte value: the capacity at +4 (a power of two), the chain end marker
// at +0x10 and the entries at +0x20.
struct ScatterTable_14081a6d0
{
	unsigned int m_unk00;                  // 00
	unsigned int m_capacity;               // 04
	unsigned int m_free;                   // 08
	unsigned int m_good;                   // 0C
	ScatterEntry_14081a6d0* m_sentinel;    // 10
	void* m_unk18;                         // 18
	ScatterEntry_14081a6d0* m_entries;     // 20

	bool BSTScatterTableBase_QContainsKeyImpl(const unsigned __int64& a_key) const;
};

// Whether the table holds the key.
bool ScatterTable_14081a6d0::BSTScatterTableBase_QContainsKeyImpl(const unsigned __int64& a_key) const
{
	unsigned int hash;
	BSCRC32_GenerateCRC(&hash, a_key, 0);
	ScatterEntry_14081a6d0* found = 0;
	if (m_entries)
	{
		ScatterEntry_14081a6d0* entry = &m_entries[hash & (m_capacity - 1)];
		if (entry && entry->m_next)
		{
			do
			{
				if (entry->m_key == a_key)
				{
					found = entry;
					break;
				}
				entry = entry->m_next;
				if (!entry)
					break;
			} while (entry != m_sentinel);
		}
	}
	return found ? true : false;
}
}   // namespace f4m_14081a6d0

// @f4 0x14081a900
// BSTEventSource<BSTransformDeltaEvent>::RegisterSink   bstevent.h:131
namespace f4m_14081a910 {
struct PointerArray
{
	BSTArrayHeapAllocator allocator;
	BSTArrayBase base;

	__forceinline uint32_t Find(void* item) const
	{
		uint32_t index = 0xFFFFFFFF;
		for (uint32_t i = 0; i < base.size && index == 0xFFFFFFFF; ++i)
		{
			if (static_cast<void**>(allocator.data)[i] == item)
				index = i;
		}
		return index;
	}

	__forceinline void PushBack(void* item)
	{
		BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
		uint32_t index = base.AddUninitialized(functor, allocator.capacity, sizeof(void*));
		if (index != 0xFFFFFFFF)
			new (&static_cast<void**>(allocator.data)[index]) void*(item);
	}

	__forceinline void AddUnique(void* item)
	{
		if (Find(item) == 0xFFFFFFFF)
			PushBack(item);
	}

	__forceinline void RemoveAt(uint32_t index)
	{
		uint32_t size = base.size;
		uint32_t after = size - index - 1;
		uint32_t count = after < 1 ? after : 1;
		base.MoveItems(allocator.data, index, size - count, count, sizeof(void*));
		--base.size;
	}
};

void BSSpinLock_Lock(BSSpinLock* lock, uint32_t pauseCount);

struct RegistrationLists
{
	BSSpinLock lock;
	PointerArray inactive;
	PointerArray active;
	PointerArray pending;
	uint8_t useActive;
};

// Registers item in the active or inactive list (once) and drops it from the pending list.
void BSTEventSource_RegisterSink(RegistrationLists* lists, void* item)
{
	if (!item)
		return;
	BSSpinLock_Lock(&lists->lock, 0);
	if (lists->useActive > 0)
		lists->active.AddUnique(item);
	else
		lists->inactive.AddUnique(item);
	uint32_t index = lists->pending.Find(item);
	if (index != 0xFFFFFFFF)
		lists->pending.RemoveAt(index);
	lists->lock.Unlock();
}
}   // namespace f4m_14081a910

// @f4 0x14081aab0
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,SyncData *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsig   bstscattertable.h:916
namespace f4m_14081aac0 {
// Hash table grow: doubles the slot count (8 when empty), makes a new slot
// array, marks every slot empty, then re-inserts each used old slot and frees
// the old array.

extern int DAT_1438cce00;
extern char DAT_1438cc980;

void MemoryManager_UpdateInitState(void* heap, void* initState);
void* MemoryManager_Allocate(void* heap, size_t size, unsigned int alignment, bool aligned);
void MemoryManager_Deallocate(void* heap, void* memory, bool aligned);
void BSCRC32_GenerateCRC_3(unsigned int* hash, unsigned int key, unsigned int seed);

struct Entry_FUN_14081aac0
{
    unsigned int key;
    unsigned int pad04;
    void* value;
    Entry_FUN_14081aac0* next;
};

struct Table_FUN_14081aac0
{
    unsigned int pad00;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int freeIndex;
    void* pad10;
    void* sentinel;
    Entry_FUN_14081aac0* entries;
};

void BSTScatterTableKernel_SetAt_4(Table_FUN_14081aac0* table, Entry_FUN_14081aac0* entries, unsigned int hash, Entry_FUN_14081aac0* source);

void BSTScatterTableBase_Rehash_2(Table_FUN_14081aac0* table)
{
    unsigned int oldCapacity = table->capacity;
    Entry_FUN_14081aac0* oldEntries = table->entries;
    unsigned int newCapacity = oldCapacity ? oldCapacity * 2 : 8;

    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    Entry_FUN_14081aac0* entries = (Entry_FUN_14081aac0*)MemoryManager_Allocate(&DAT_1438cc980, (size_t)newCapacity * sizeof(Entry_FUN_14081aac0), 0, false);
    table->capacity = newCapacity;
    table->freeCount = newCapacity;
    table->entries = entries;
    table->freeIndex = newCapacity;

    if (entries)
    {
        for (unsigned int n = newCapacity; n; --n)
        {
            entries->next = 0;
            ++entries;
        }
    }

    if (oldEntries)
    {
        Entry_FUN_14081aac0* e = oldEntries;
        while (oldCapacity)
        {
            --oldCapacity;
            if (e->next)
            {
                unsigned int hash;
                BSCRC32_GenerateCRC_3(&hash, e->key, 0);
                BSTScatterTableKernel_SetAt_4(table, table->entries, hash, e);
            }
            ++e;
        }
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, oldEntries, false);
    }
}
}   // namespace f4m_14081aac0

// @f4 0x14081abc0
// BSTScatterTableBase<BSTScatterTableTraits<SubgraphIdentifier,SyncData *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<SubgraphIdentifier>,BSTScatterTableHeapAllocator<BSTScatterTabl   bstscattertable.h:916
namespace f4m_14081abd0 {
// src: modding community
struct MemoryManager;
// src: reasoned
extern "C" void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
// src: reasoned
extern "C" void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
// src: reasoned
extern "C" void MemoryManager_Deallocate(MemoryManager* manager, void* ptr, bool aligned);
// src: reasoned
extern "C" void BSCRC32_GenerateCRC(uint32_t* outHash, uint64_t key, uint32_t seed);

// src: reasoned
extern "C" MemoryManager DAT_1438cc980;
// src: reasoned
extern "C" uint32_t DAT_1438cce00;

// src: modding community
struct MemoryManager {
    static MemoryManager* GetSingleton() {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        return &DAT_1438cc980;
    }
};

// BSTScatterTable<uint64_t, uint64_t> entry; value type unverified  // src: modding community
struct ScatterEntry {
    uint64_t key;
    uint64_t value;
    ScatterEntry* next;
};

// src: modding community
struct BSTScatterTable;
// src: reasoned
extern "C" void BSTScatterTableKernel_SetAt_5(
    BSTScatterTable* table,
    ScatterEntry* entries,
    uint32_t hash,
    ScatterEntry* sourceEntry);

// BSTScatterTable  // src: modding community
struct BSTScatterTable {
    uint32_t tableFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFree;
    const ScatterEntry* sentinel;
    uint64_t allocatorTag;
    ScatterEntry* entries;

    // BSTScatterTable<uint64_t, uint64_t>::Grow instantiation; exact owner unverified
    void BSTScatterTableBase_Rehash_3();
};

void BSTScatterTable::BSTScatterTableBase_Rehash_3() {
    uint32_t oldCapacity = capacity;
    ScatterEntry* oldEntries = entries;
    uint32_t newCapacity = (oldCapacity != 0) ? (oldCapacity * 2) : 8;

    ScatterEntry* newEntries = static_cast<ScatterEntry*>(
        MemoryManager_Allocate(
            MemoryManager::GetSingleton(),
            static_cast<size_t>(newCapacity) * sizeof(ScatterEntry),
            0,
            false));
    capacity = newCapacity;
    freeCount = newCapacity;
    entries = newEntries;
    lastFree = newCapacity;

    if (newEntries) {
        ScatterEntry* cur = newEntries;
        for (uint32_t count = newCapacity; count != 0; --count) {
            cur->next = nullptr;
            ++cur;
        }
    }

    if (oldEntries) {
        ScatterEntry* entry = oldEntries;
        uint32_t remaining = oldCapacity;
        while (remaining != 0) {
            --remaining;
            if (entry->next != nullptr) {
                uint32_t hash;
                BSCRC32_GenerateCRC(&hash, entry->key, 0);
                BSTScatterTableKernel_SetAt_5(this, entries, hash, entry);
            }
            ++entry;
        }
        MemoryManager_Deallocate(MemoryManager::GetSingleton(), oldEntries, false);
    }
}
}   // namespace f4m_14081abd0

// @f4 0x14081acd0
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,BGSSynchronizedAnimationManager::SceneEventData &,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTabl   bstscattertable.h:916
namespace f4m_14081ace0 {
// src: modding community
struct MemoryManager;
// src: reasoned
extern "C" void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
// src: reasoned
extern "C" void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
// src: reasoned
extern "C" void MemoryManager_Deallocate(MemoryManager* manager, void* ptr, bool aligned);
// src: reasoned
extern "C" void BSCRC32_GenerateCRC(uint32_t* outHash, uint64_t key, uint32_t seed);

// src: reasoned
extern "C" MemoryManager DAT_1438cc980;
// src: reasoned
extern "C" uint32_t DAT_1438cce00;

// src: modding community
struct MemoryManager {
    static MemoryManager* GetSingleton() {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        return &DAT_1438cc980;
    }
};

// BSTScatterTable<uint64_t, uint64_t> entry; value type unverified  // src: modding community
struct ScatterEntry {
    uint64_t key;
    uint64_t value;
    ScatterEntry* next;
};

// src: modding community
struct BSTScatterTable;
// src: reasoned
extern "C" void BSTScatterTableKernel_SetAt_6(
    BSTScatterTable* table,
    ScatterEntry* entries,
    uint32_t hash,
    ScatterEntry* sourceEntry);

// BSTScatterTable  // src: modding community
struct BSTScatterTable {
    uint32_t tableFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFree;
    const ScatterEntry* sentinel;
    uint64_t allocatorTag;
    ScatterEntry* entries;

    // BSTScatterTable<uint64_t, uint64_t>::Grow instantiation; exact owner unverified
    void BSTScatterTableBase_Rehash();
};

void BSTScatterTable::BSTScatterTableBase_Rehash() {
    uint32_t oldCapacity = capacity;
    ScatterEntry* oldEntries = entries;
    uint32_t newCapacity = (oldCapacity != 0) ? (oldCapacity * 2) : 8;

    ScatterEntry* newEntries = static_cast<ScatterEntry*>(
        MemoryManager_Allocate(
            MemoryManager::GetSingleton(),
            static_cast<size_t>(newCapacity) * sizeof(ScatterEntry),
            0,
            false));
    capacity = newCapacity;
    freeCount = newCapacity;
    entries = newEntries;
    lastFree = newCapacity;

    if (newEntries) {
        ScatterEntry* cur = newEntries;
        for (uint32_t count = newCapacity; count != 0; --count) {
            cur->next = nullptr;
            ++cur;
        }
    }

    if (oldEntries) {
        ScatterEntry* entry = oldEntries;
        uint32_t remaining = oldCapacity;
        while (remaining != 0) {
            --remaining;
            if (entry->next != nullptr) {
                uint32_t hash;
                BSCRC32_GenerateCRC(&hash, entry->key, 0);
                BSTScatterTableKernel_SetAt_6(this, entries, hash, entry);
            }
            ++entry;
        }
        MemoryManager_Deallocate(MemoryManager::GetSingleton(), oldEntries, false);
    }
}
}   // namespace f4m_14081ace0

// @f4 0x14081ae00
// BSTArray<BSTSmartPointer<BGSSynchronizedAnimationInstance,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>::Remove   bstarray.inl:1040
namespace f4m_14081ae10 {
struct RefCounted {
    virtual void* Destroy(uint32_t flags) = 0;
    uint32_t refCount;
};

struct RefArray {
    RefCounted** data;
    uint32_t capacity;
    uint32_t pad_0c;
    BSTArrayBase base;
};

static inline void Release(RefCounted* object)
{
    if (object && _InterlockedDecrement(reinterpret_cast<long*>(&object->refCount)) == 0)
        object->Destroy(1);
}

// Removes a run of reference-counted elements from an array, releasing them.
void BSTArray_Remove(RefArray* array, uint32_t index, uint32_t count)
{
    if (count == array->base.size) {
        RefCounted** item = array->data;
        if (item) {
            if (array->base.size != 0) {
                for (uint64_t remaining = array->base.size; remaining != 0; ++item, --remaining)
                    Release(*item);
            }
            array->base.size = 0;
        }
    } else {
        RefCounted** item = array->data + index;
        if (count != 0) {
            for (uint64_t remaining = count; remaining != 0; ++item, --remaining)
                Release(*item);
        }
        array->base.MoveItems(array->data, index, index + count, array->base.size - index - count, 8);
        array->base.size -= count;
    }
}
}   // namespace f4m_14081ae10

// @f4 0x14081aef0
// BSTArray<BSTSmartPointer<BGSSynchronizedAnimationInstance,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>::RemoveAt   bstarray.inl:1076
namespace f4m_14081af00 {
class BGSSynchronizedAnimationInstance;

struct BSTSmartPointerIntrusiveRefCount;

// A counted reference to an object.  src: PC_PDB_2019 (class name)
template <class T, class RefCount>
class BSTSmartPointer
{
public:
    T* object;
};

// Points at one element of a BSTArray.  src: PC_PDB_2019 (class name)
template <class T>
class BSTArrayIterator
{
public:
    BSTArrayIterator(T* item) : ptr(item) {}
    BSTArrayIterator(const BSTArrayIterator& other) : ptr(other.ptr) {}
    ~BSTArrayIterator() {}

    T* ptr;
};

// The engine's dynamic array.  src: PC_PDB_2019 (class name)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    // src: PC_PDB_2019
    void Remove(uint32_t index, uint32_t count);

    uint32_t IndexOf(BSTArrayIterator<T> it) { return static_cast<uint32_t>(it.ptr - static_cast<T*>(this->data)); }

    BSTArrayIterator<T> RemoveAt(BSTArrayIterator<T> it);
};

// Removes the element the iterator points at; returns an iterator to the element now at that index.
// src: PC_PDB_2019 0x14081af00
template <class T, class Allocator>
BSTArrayIterator<T> BSTArray<T, Allocator>::RemoveAt(BSTArrayIterator<T> it)
{
    uint32_t index = IndexOf(it);
    Remove(index, 1);
    return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->data) + index);
}

template BSTArrayIterator<BSTSmartPointer<BGSSynchronizedAnimationInstance, BSTSmartPointerIntrusiveRefCount> > BSTArray<BSTSmartPointer<BGSSynchronizedAnimationInstance, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::RemoveAt(BSTArrayIterator<BSTSmartPointer<BGSSynchronizedAnimationInstance, BSTSmartPointerIntrusiveRefCount> >);
}   // namespace f4m_14081af00

// @f4 0x14081af60
// BSTArray<BSTEventSink<BSTransformDeltaEvent> *,BSTArrayHeapAllocator>::RemoveFast   bstarray.inl:1146
namespace f4m_14081af70 {
void BSTArray_RemoveFast(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - first - count;
    const uint32_t moved = remaining < count ? remaining : count;
    array->elements.MoveItems(array->allocator.data, first, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= count;
}
}   // namespace f4m_14081af70

// @f4 0x14081afc0
// BSTArray<BSTSmartPointer<BGSSynchronizedAnimationInstance,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>::RemoveFast   bstarray.inl:1121
namespace f4m_14081afd0 {
// One entry of the synchronized-animation array: an intrusive smart pointer.  // src: PDB 1.10.155
struct SyncAnimationRef
{
    void* pPtr;
};

// Points at the element to remove.  // src: PDB 1.10.155
template <class T>
struct BSTArrayIterator
{
    T* pCurrent;
};

// The byte distance from the buffer, narrowed when passed to the element helpers.  // src: PDB 1.10.155
struct ArrayIndex
{
    __int64 value;
    ArrayIndex(__int64 v) : value(v) {}
    operator uint32_t() const { return (uint32_t)value; }
};

// The array keeps the allocator block then the element count.  // src: PDB 1.10.155
struct SyncAnimArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
};

// Removes a run of elements beginning at the given index.  // src: PDB 1.10.155
void BSTArray_RemoveFast_2(void* self, uint32_t index, uint32_t count);

// Remove the element at aWhere and return an iterator for the next element.  // src: PC_PDB_2019 0x14081afd0
BSTArrayIterator<SyncAnimationRef>* BSTArray_RemoveFast_3(SyncAnimArray* arr,
                                                  BSTArrayIterator<SyncAnimationRef>* result,
                                                  const BSTArrayIterator<SyncAnimationRef>& where)
{
    SyncAnimationRef* items = (SyncAnimationRef*)arr->data;
    ArrayIndex index = ((__int64)where.pCurrent - (__int64)items) >> 3;

    BSTArray_RemoveFast_2(arr, (uint32_t)index, 1);

    if (arr->size == 0)
        result->pCurrent = nullptr;
    else
        result->pCurrent = (SyncAnimationRef*)arr->data + (uint32_t)index;
    return result;
}
}   // namespace f4m_14081afd0

// @f4 0x14081b030
// BSTArray<BSTSmartPointer<BGSSynchronizedAnimationInstance,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>::RemoveFast   bstarray.inl:1146
namespace f4m_14081b040 {
struct _14081b040_Ref {
    void* vtbl;
    volatile long refCount;
    void Delete(int d) {
        typedef void (__fastcall *Fn)(void*, int);
        (*(Fn**)this)[0](this, d);
    }
};

struct _14081b040_Ptr {
    _14081b040_Ref* p;
    ~_14081b040_Ptr() {
        _14081b040_Ref* r = p;
        if (r && _InterlockedDecrement(&r->refCount) == 0) {
            r->Delete(1);
        }
    }
};

struct _14081b040_Arr {
    _14081b040_Ptr* data;
    uint32_t pad08;
    uint32_t cap;
    uint32_t size;

    // src: reasoned name
    void __fastcall RemoveRange(uint32_t idx, uint32_t count);
};

void __fastcall _14081b040_Arr::RemoveRange(uint32_t idx, uint32_t count) {
    uint32_t tail = size - idx - count;
    uint32_t moveCnt = count;
    if (tail < count) {
        moveCnt = tail;
    }
    _14081b040_Ptr* p = &data[idx];
    if (count) {
        uint64_t i = count;
        do {
            p->~_14081b040_Ptr();
            ++p;
            --i;
        } while (i);
    }
    ((BSTArrayBase*)&size)->MoveItems(data, idx, size - moveCnt, moveCnt, 8);
    size -= count;
}
}   // namespace f4m_14081b040

// @f4 0x14081b0f0
// BSTObjectArena<BSTTuple<SubgraphIdentifier,BGSSynchronizedAnimationManager::SceneEventData>,BSTObjectArenaScrapAlignAlloc<16>,32>::RemoveHeadPage   bstobjectarena.h:105
namespace f4m_14081b100 {
// The scrap heap: a fast per-thread heap for short-lived blocks.  src: RTTI
class ScrapHeap {
public:
    // ScrapHeap::Deallocate  // src: modding community (Buffout 4 PDB)
    void ScrapHeap_Deallocate(void* block);
};

// The page allocator of an object arena: aligned pages from the scrap heap.  src: modding community (Buffout 4 PDB)
template <uint32_t ALIGN>
class BSTObjectArenaScrapAlignAlloc {
public:
    void Deallocate(void* block) { heap->ScrapHeap_Deallocate(block); }

    ScrapHeap* heap;  // src: reasoned (the pointer the free call is made on)
};

// A stand-in for BSTTuple<SubgraphIdentifier,BGSSynchronizedAnimationManager::SceneEventData> (96 bytes, read from the page size).  src: reasoned
struct BSTTupleSubgraphIdentifierBGSSynchronizedAnimationManager_SceneEventDataItem {
    uint8_t bytes[0x60];
};

// An arena of objects in pages of N items, used as a queue: items are added at the back and removed from the front.
// src: modding community (Buffout 4 PDB)
template <class T, class Allocator, uint32_t N>
class BSTObjectArena : public Allocator {
public:
    // One page: N items, then the link to the next page.  src: reasoned (the link follows the items)
    struct Page {
        T items[N];
        Page* next;
    };

    void RemoveHeadPage(bool freePage);

    // src: reasoned (the field offsets are read from the code)
    Page* head;
    Page** tail;
    Page* last;
    Page* freePages;
    T* back;
    T* front;
    uint32_t size;
};

// Removes the first page; frees it, or keeps it for reuse.  src: modding community (Buffout 4 PDB)
template <>
void BSTObjectArena<BSTTupleSubgraphIdentifierBGSSynchronizedAnimationManager_SceneEventDataItem, BSTObjectArenaScrapAlignAlloc<16>, 32>::RemoveHeadPage(bool freePage)
{
    Page* page = head;
    Page* next = page->next;
    if (page == last) {
        tail = &head;
        back = 0;
        front = 0;
        last = 0;
    } else {
        front = next->items;
    }
    if (freePage) {
        Deallocate(page);
        head = next;
    } else {
        page->next = freePages;
        freePages = head;
        head = next;
    }
}
}   // namespace f4m_14081b100

// @f4 0x14081b170
// BSTObjectArena<BSTTuple<BSFixedString,BGSSynchronizedAnimationManager::SceneEventData>,BSTObjectArenaHeapAlignAlloc<16>,32>::RemoveHeadPage   bstobjectarena.h:105
namespace f4m_14081b180 {
// addr: 0x14081b180

class MemoryManager_14081b180
{
protected:
    static void MemoryManager_UpdateInitState(char* apInstance, unsigned int* apState);
public:
    void MemoryManager_Deallocate(void* apMemory, bool abAligned);
    static void FreeAligned(void* apMemory)
    {
        if (apMemory)
        {
            extern unsigned int DAT_1438cce00;
            extern MemoryManager_14081b180 DAT_1438cc980;
            if (DAT_1438cce00 != 2)
                MemoryManager_UpdateInitState((char*)&DAT_1438cc980, &DAT_1438cce00);
            DAT_1438cc980.MemoryManager_Deallocate(apMemory, true);
        }
    }
};

struct SceneEventPage_14081b180
{
    char data[0xc00];
    SceneEventPage_14081b180* pNext;
};

class SceneEventArena_14081b180
{
public:
    void BSTObjectArena_RemoveHeadPage(bool abFreeMemory);

    SceneEventPage_14081b180* pHead;
    SceneEventPage_14081b180** ppTail;
    SceneEventPage_14081b180* pCurr;
    SceneEventPage_14081b180* pAvail;
    char* pCurrAddPos;
    char* pCurrHeadPos;
    unsigned int Size;
};

// src: Fallout object arena page removal (PC_PDB_2019 0x14081b180)
void SceneEventArena_14081b180::BSTObjectArena_RemoveHeadPage(bool abFreeMemory)
{
    SceneEventPage_14081b180* head = pHead;
    SceneEventPage_14081b180* next = pHead->pNext;
    if (head == pCurr)
    {
        ppTail = &pHead;
        pCurrAddPos = 0;
        pCurrHeadPos = 0;
        pCurr = 0;
    }
    else
    {
        pCurrHeadPos = (char*)next;
    }
    if (abFreeMemory)
    {
        MemoryManager_14081b180::FreeAligned(head);
    }
    else
    {
        head->pNext = pAvail;
        pAvail = pHead;
    }
    pHead = next;
}
}   // namespace f4m_14081b180

// @f4 0x14081b220
// BSTObjectArena<BSTTuple<BSFixedString,BGSSynchronizedAnimationManager::SceneEventData>,BSTObjectArenaScrapAlignAlloc<16>,32>::RemoveHeadPage   bstobjectarena.h:105
namespace f4m_14081b230 {
// The scrap heap: a fast per-thread heap for short-lived blocks.  src: RTTI
class ScrapHeap {
public:
    // ScrapHeap::Deallocate  // src: modding community (Buffout 4 PDB)
    void ScrapHeap_Deallocate(void* block);
};

// The page allocator of an object arena: aligned pages from the scrap heap.  src: modding community (Buffout 4 PDB)
template <uint32_t ALIGN>
class BSTObjectArenaScrapAlignAlloc {
public:
    void Deallocate(void* block) { heap->ScrapHeap_Deallocate(block); }

    ScrapHeap* heap;  // src: reasoned (the pointer the free call is made on)
};

// A stand-in for BSTTuple<BSFixedString,BGSSynchronizedAnimationManager::SceneEventData> (96 bytes, read from the page size).  src: reasoned
struct BSTTupleBSFixedStringBGSSynchronizedAnimationManager_SceneEventDataItem {
    uint8_t bytes[0x60];
};

// An arena of objects in pages of N items, used as a queue: items are added at the back and removed from the front.
// src: modding community (Buffout 4 PDB)
template <class T, class Allocator, uint32_t N>
class BSTObjectArena : public Allocator {
public:
    // One page: N items, then the link to the next page.  src: reasoned (the link follows the items)
    struct Page {
        T items[N];
        Page* next;
    };

    void RemoveHeadPage(bool freePage);

    // src: reasoned (the field offsets are read from the code)
    Page* head;
    Page** tail;
    Page* last;
    Page* freePages;
    T* back;
    T* front;
    uint32_t size;
};

// Removes the first page; frees it, or keeps it for reuse.  src: modding community (Buffout 4 PDB)
template <>
void BSTObjectArena<BSTTupleBSFixedStringBGSSynchronizedAnimationManager_SceneEventDataItem, BSTObjectArenaScrapAlignAlloc<16>, 32>::RemoveHeadPage(bool freePage)
{
    Page* page = head;
    Page* next = page->next;
    if (page == last) {
        tail = &head;
        back = 0;
        front = 0;
        last = 0;
    } else {
        front = next->items;
    }
    if (freePage) {
        Deallocate(page);
        head = next;
    } else {
        page->next = freePages;
        freePages = head;
        head = next;
    }
}
}   // namespace f4m_14081b230

// @f4 0x14081b2a0
// BSTObjectArena<CharacterData,BSTObjectArenaScrapAlignAlloc<16>,32>::RemoveHeadPage   bstobjectarena.h:105
namespace f4m_14081b2b0 {
// The scrap heap: a fast per-thread heap for short-lived blocks.  src: RTTI
class ScrapHeap {
public:
    // ScrapHeap::Deallocate  // src: modding community (Buffout 4 PDB)
    void ScrapHeap_Deallocate(void* block);
};

// The page allocator of an object arena: aligned pages from the scrap heap.  src: modding community (Buffout 4 PDB)
template <uint32_t ALIGN>
class BSTObjectArenaScrapAlignAlloc {
public:
    void Deallocate(void* block) { heap->ScrapHeap_Deallocate(block); }

    ScrapHeap* heap;  // src: reasoned (the pointer the free call is made on)
};

// class key unknown (no RTTI)
class CharacterData {
public:
    uint8_t bytes[0x150];  // src: reasoned (the page holds 32 items)
};

// An arena of objects in pages of N items, used as a queue: items are added at the back and removed from the front.
// src: modding community (Buffout 4 PDB)
template <class T, class Allocator, uint32_t N>
class BSTObjectArena : public Allocator {
public:
    // One page: N items, then the link to the next page.  src: reasoned (the link follows the items)
    struct Page {
        T items[N];
        Page* next;
    };

    void RemoveHeadPage(bool freePage);

    // src: reasoned (the field offsets are read from the code)
    Page* head;
    Page** tail;
    Page* last;
    Page* freePages;
    T* back;
    T* front;
    uint32_t size;
};

// Removes the first page; frees it, or keeps it for reuse.  src: modding community (Buffout 4 PDB)
template <>
void BSTObjectArena<CharacterData, BSTObjectArenaScrapAlignAlloc<16>, 32>::RemoveHeadPage(bool freePage)
{
    Page* page = head;
    Page* next = page->next;
    if (page == last) {
        tail = &head;
        back = 0;
        front = 0;
        last = 0;
    } else {
        front = next->items;
    }
    if (freePage) {
        Deallocate(page);
        head = next;
    } else {
        page->next = freePages;
        freePages = head;
        head = next;
    }
}
}   // namespace f4m_14081b2b0

// @f4 0x14081b320
// BSTObjectArena<BSTTuple<SubgraphIdentifier,BGSSynchronizedAnimationManager::SceneEventData>,BSTObjectArenaScrapAlignAlloc<16>,32>::Reserve   bstobjectarena.h:72
namespace f4m_14081b330 {
// src: reasoned name. The heap the pool takes its blocks from; 0x141b13f70 is its Allocate(size, alignment).
class PoolHeap {
public:
    void* ScrapHeap_Allocate(size_t size, uint32_t alignment);
};

// src: reasoned name. One pool block: 32 items of 0x60 bytes, then the link to the next block.
struct PoolBlock60 {
    char items[0xc00];  // 000
    PoolBlock60* next;  // c00
};

// src: reasoned name. A pool of 0x60-byte items carved out of linked blocks.
struct ItemPool60 {
    PoolHeap* heap;            // 00
    void* unk08;               // 08
    PoolBlock60** tail;        // 10  link field of the last block
    PoolBlock60* current;      // 18  block items are taken from
    PoolBlock60* freeBlocks;   // 20  blocks to reuse
    char* cursor;              // 28  next free item in the current block
    PoolBlock60* first;        // 30
    uint32_t count;            // 38
};

// src: reasoned name. Returns room for one more item, starting a new block (reused or from the heap) when the
// current one is full.
void* BSTObjectArena_Reserve_3(ItemPool60* pool)
{
    if (!pool->current || pool->cursor == pool->current->items + 0xc00) {
        PoolBlock60* block = pool->freeBlocks;
        if (block) {
            pool->freeBlocks = block->next;
        } else {
            block = static_cast<PoolBlock60*>(pool->heap->ScrapHeap_Allocate(sizeof(PoolBlock60), 0x10));
        }
        if (block) {
            block->next = 0;
            *pool->tail = block;
            pool->tail = &block->next;
        }
        pool->current = block;
        pool->cursor = block->items;
        if (!pool->first) {
            pool->first = block;
        }
    }
    char* item = pool->cursor;
    ++pool->count;
    pool->cursor = item + 0x60;
    return item;
}
}   // namespace f4m_14081b330

// @f4 0x14081b3b0
// BSTObjectArena<BSTTuple<BSFixedString,BGSSynchronizedAnimationManager::SceneEventData>,BSTObjectArenaHeapAlignAlloc<16>,32>::Reserve   bstobjectarena.h:72
namespace f4m_14081b3c0 {
struct MemoryManager;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);

// src: reasoned name (the global memory manager and its init state)
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

// src: reasoned name
struct Item {
    char unknown000[0x60];
};

// 32 items plus a link to the next block.  src: reasoned name
struct Block {
    Item items[32];
    Block* next;
};

// src: reasoned name
struct ItemPool {
    void* unknown000;
    Block** tail;
    Block* current;
    Block* free;
    Item* next;
    Block* first;
    uint32_t count;
};

// Hands out the next item, taking a new block when the current one is full.  src: reasoned name
Item* BSTObjectArena_Reserve(ItemPool* pool)
{
    if (!pool->current || pool->next == (Item*)&pool->current->next) {
        Block* block = pool->free;
        if (block) {
            pool->free = block->next;
        } else {
            if (DAT_1438cce00 != 2)
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            block = (Block*)MemoryManager_Allocate(&DAT_1438cc980, sizeof(Block), 0x10, true);
        }
        if (block) {
            block->next = 0;
            *pool->tail = block;
            pool->tail = &block->next;
        }
        pool->current = block;
        pool->next = (Item*)block;
        if (!pool->first)
            pool->first = block;
    }
    Item* item = pool->next;
    ++pool->count;
    pool->next = item + 1;
    return item;
}
}   // namespace f4m_14081b3c0

// @f4 0x14081b470
// BSTObjectArena<BSTTuple<BSFixedString,BGSSynchronizedAnimationManager::SceneEventData>,BSTObjectArenaScrapAlignAlloc<16>,32>::Reserve   bstobjectarena.h:72
namespace f4m_14081b480 {
// src: reasoned name. The heap the pool takes its blocks from; 0x141b13f70 is its Allocate(size, alignment).
class PoolHeap {
public:
    void* ScrapHeap_Allocate(size_t size, uint32_t alignment);
};

// src: reasoned name. One pool block: 32 items of 0x60 bytes, then the link to the next block.
struct PoolBlock60 {
    char items[0xc00];  // 000
    PoolBlock60* next;  // c00
};

// src: reasoned name. A pool of 0x60-byte items carved out of linked blocks.
struct ItemPool60 {
    PoolHeap* heap;            // 00
    void* unk08;               // 08
    PoolBlock60** tail;        // 10  link field of the last block
    PoolBlock60* current;      // 18  block items are taken from
    PoolBlock60* freeBlocks;   // 20  blocks to reuse
    char* cursor;              // 28  next free item in the current block
    PoolBlock60* first;        // 30
    uint32_t count;            // 38
};

// src: reasoned name. Returns room for one more item, starting a new block (reused or from the heap) when the
// current one is full.
void* BSTObjectArena_Reserve_4(ItemPool60* pool)
{
    if (!pool->current || pool->cursor == pool->current->items + 0xc00) {
        PoolBlock60* block = pool->freeBlocks;
        if (block) {
            pool->freeBlocks = block->next;
        } else {
            block = static_cast<PoolBlock60*>(pool->heap->ScrapHeap_Allocate(sizeof(PoolBlock60), 0x10));
        }
        if (block) {
            block->next = 0;
            *pool->tail = block;
            pool->tail = &block->next;
        }
        pool->current = block;
        pool->cursor = block->items;
        if (!pool->first) {
            pool->first = block;
        }
    }
    char* item = pool->cursor;
    ++pool->count;
    pool->cursor = item + 0x60;
    return item;
}
}   // namespace f4m_14081b480

// @f4 0x14081b500
// BSTObjectArena<CharacterData,BSTObjectArenaScrapAlignAlloc<16>,32>::Reserve   bstobjectarena.h:72
namespace f4m_14081b510 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;
struct Object7;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    Object6* m10; // +0x10
    Object2* m18; // +0x18
    Object3* m20; // +0x20
    Object7* m28; // +0x28
    void* m30; // +0x30
    int m38; // +0x38
};

struct Object2
{
    uint8_t pad0[0x2a00];
    unsigned char m2a00; // +0x2a00
};

struct Object3
{
    uint8_t pad0[0x2a00];
    void* m2a00; // +0x2a00
};

struct Object4
{
    uint8_t pad0[0x2a00];
    unsigned char m2a00; // +0x2a00
};

struct Object5
{
    void* m0; // +0x0
};

struct Object6
{
    void* m0; // +0x0
};

struct Object7
{
    uint8_t pad0[0x150];
    unsigned char m150; // +0x150
};

void* ScrapHeap_Allocate(void*, int, int);

void* BSTObjectArena_Reserve_2(Object* apArg1)
{
    void* value;
    void* result;
    Object5* sub;
    void* value6;
    Object7* value8;
    if (apArg1->m18 != 0)
    {
        if ((void*)apArg1->m28 != (void*)&apArg1->m18->m2a00)
        {
            goto L_7b;
        }
    }
    Object4* value3;
    void* value4;
    if (apArg1->m20 != 0)
    {
        value = apArg1->m20;
        apArg1->m20 = (Object3*)apArg1->m20->m2a00;
        value3 = (Object4*)value;
        value4 = apArg1->m20->m2a00;
    }
    else
    {
        result = ScrapHeap_Allocate(apArg1->m0, 0x2a08, 0x10);
        value3 = (Object4*)result;
        value4 = result;
    }
    if (value3 != 0)
    {
        sub = (Object5*)&value3->m2a00;
        sub->m0 = 0;
        value6 = apArg1->m10;
        apArg1->m10->m0 = value3;
        apArg1->m10 = (Object6*)sub;
    }
    apArg1->m18 = (Object2*)value3;
    apArg1->m28 = (Object7*)value3;
    if (apArg1->m30 == 0)
    {
        apArg1->m30 = value3;
    }
    L_7b: ;
    value8 = apArg1->m28;
    ++apArg1->m38;
    apArg1->m28 = (Object7*)&value8->m150;
    return value8;
}
}   // namespace f4m_14081b510

// @f4 0x14081b5a0
// BSTArray<BSTSmartPointer<BGSSynchronizedAnimationInstance,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>::SetAllocSize   bstarray.inl:451
namespace f4m_14081b5b0 {
// A BSTArray on the engine heap (allocator first, then the count).
struct HeapArrayForResize : public BSTArrayHeapAllocator, public BSTArrayBase {
};

void BSTArrayBase_SetAllocSize(BSTArrayBase* base, const BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity,
                   uint32_t count, uint32_t itemSize);  // sets the capacity for count items

// src: reasoned name (one instance of a BSTArray template). Passes the current capacity and the wanted count of
// 0x8-byte items to 0x141b10f40 with a heap-allocator functor.
void BSTArray_SetAllocSize(HeapArrayForResize* array, uint32_t count)
{
    uint32_t capacity = array->capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(array);
    BSTArrayBase_SetAllocSize(&static_cast<BSTArrayBase&>(*array), allocator, capacity, count, 0x8);
}
}   // namespace f4m_14081b5b0

// @f4 0x14081b610
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,SyncData *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<uns   bstscattertable.h:370
namespace f4m_14081b620 {
struct ScatterEntry
{
    uint32_t key;
    uint64_t value;
    ScatterEntry* next;
};

struct ScatterTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    ScatterEntry* chainEnd;
};

extern ScatterEntry* BSTScatterTableKernel_GetNewEntry(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_3(uint32_t* result, uint32_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool BSTScatterTableKernel_SetAt_4(ScatterTable* table, ScatterEntry* entries, uint32_t hash, const ScatterEntry* source)
{
    bool inserted = false;
    if (entries) {
        ScatterEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), source, sizeof(*source));
            bucket->next = table->chainEnd;
            --table->freeCount;
            inserted = true;
        } else {
            ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC_3(&residentHash, bucket->key, 0);
            ScatterEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), source, sizeof(*source));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket) {
                    home = home->next;
                }
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), source, sizeof(*source));
                bucket->next = table->chainEnd;
            }
            inserted = true;
        }
    }
    return inserted;
}
}   // namespace f4m_14081b620

// @f4 0x14081b760
// BSTScatterTableKernel<BSTScatterTableTraits<SubgraphIdentifier,SyncData *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<SubgraphIdentifier>,BSTScatterTableHeapAllocator<BSTScatterTa   bstscattertable.h:370
namespace f4m_14081b770 {
// BSTScatterTable<uint64_t, uint64_t>  // src: modding community
class BSTScatterTable {
public:
    // src: modding community
    struct Entry {
        uint64_t key;
        uint64_t value;
        Entry* next;
    };

    uint32_t tableFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeOffset;
    Entry* sentinel;

    // BSTScatterTable<uint64_t, uint64_t>::InsertNoGrow instantiation; exact owner unverified
    bool BSTScatterTableKernel_SetAt_5(Entry* entries, uint32_t hash, const Entry* entry);
};

extern "C" {
// src: reasoned
BSTScatterTable::Entry* BSTScatterTableKernel_GetNewEntry_2(BSTScatterTable* table, BSTScatterTable::Entry* entries);
// src: reasoned
void BSCRC32_GenerateCRC(uint32_t* outHash, uint64_t key, uint32_t seed);
}

bool BSTScatterTable::BSTScatterTableKernel_SetAt_5(Entry* entries, uint32_t hash, const Entry* entry) {
    bool result = false;
    if (entries) {
        Entry* bucket = &entries[hash & (capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(Entry), entry, sizeof(Entry));
            bucket->next = sentinel;
            --freeCount;
        } else {
            Entry* freeSlot = BSTScatterTableKernel_GetNewEntry_2(this, entries);
            uint32_t existingHash;
            BSCRC32_GenerateCRC(&existingHash, bucket->key, 0);
            Entry* home = &entries[existingHash & (capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeSlot, sizeof(Entry), entry, sizeof(Entry));
                freeSlot->next = bucket->next;
                bucket->next = freeSlot;
            } else {
                while (home->next != bucket) {
                    home = home->next;
                }
                memcpy_s(freeSlot, sizeof(Entry), bucket, sizeof(Entry));
                home->next = freeSlot;
                memcpy_s(bucket, sizeof(Entry), entry, sizeof(Entry));
                bucket->next = sentinel;
            }
        }
        result = true;
    }
    return result;
}
}   // namespace f4m_14081b770

// @f4 0x14081b8b0
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,BGSSynchronizedAnimationManager::SceneEventData &,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTa   bstscattertable.h:370
namespace f4m_14081b8c0 {
// BSTScatterTable<uint64_t, uint64_t>  // src: modding community
class BSTScatterTable {
public:
    // src: modding community
    struct Entry {
        uint64_t key;
        uint64_t value;
        Entry* next;
    };

    uint32_t tableFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeOffset;
    Entry* sentinel;

    // BSTScatterTable<uint64_t, uint64_t>::InsertNoGrow instantiation; exact owner unverified
    bool BSTScatterTableKernel_SetAt_6(Entry* entries, uint32_t hash, const Entry* entry);
};

extern "C" {
// src: reasoned
BSTScatterTable::Entry* BSTScatterTableKernel_GetNewEntry_3(BSTScatterTable* table, BSTScatterTable::Entry* entries);
// src: reasoned
void BSCRC32_GenerateCRC(uint32_t* outHash, uint64_t key, uint32_t seed);
}

bool BSTScatterTable::BSTScatterTableKernel_SetAt_6(Entry* entries, uint32_t hash, const Entry* entry) {
    bool result = false;
    if (entries) {
        Entry* bucket = &entries[hash & (capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(Entry), entry, sizeof(Entry));
            bucket->next = sentinel;
            --freeCount;
        } else {
            Entry* freeSlot = BSTScatterTableKernel_GetNewEntry_3(this, entries);
            uint32_t existingHash;
            BSCRC32_GenerateCRC(&existingHash, bucket->key, 0);
            Entry* home = &entries[existingHash & (capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeSlot, sizeof(Entry), entry, sizeof(Entry));
                freeSlot->next = bucket->next;
                bucket->next = freeSlot;
            } else {
                while (home->next != bucket) {
                    home = home->next;
                }
                memcpy_s(freeSlot, sizeof(Entry), bucket, sizeof(Entry));
                home->next = freeSlot;
                memcpy_s(bucket, sizeof(Entry), entry, sizeof(Entry));
                bucket->next = sentinel;
            }
        }
        result = true;
    }
    return result;
}
}   // namespace f4m_14081b8c0

// @f4 0x14081ba00
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,SyncData *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsig   bstscattertable.h:1077
namespace f4m_14081ba10 {
// A hash map whose entry table sits at +0x20.
struct HashMap_14081ba10
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC_3(uint32_t* hash, uint32_t key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_2(HashMap_14081ba10* map, void* entries, uint32_t hash, const uint32_t* key, void* value, bool* existed);
void BSTScatterTableBase_Rehash_2(HashMap_14081ba10* map);

inline uint32_t CalcHash(const uint32_t& key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_3(&hash, key, 0);
    return hash;
}

void BSTScatterTableBase_SetAtImpl_5(HashMap_14081ba10* map, const uint32_t* key, void* value)
{
    uint32_t hash = CalcHash(*key);
    bool existed;
    while (!BSTScatterTableKernel_SetAt_2(map, map->entries, hash, key, value, &existed))
    {
        BSTScatterTableBase_Rehash_2(map);
    }
}
}   // namespace f4m_14081ba10

// @f4 0x14081ba90
// BSTScatterTableBase<BSTScatterTableTraits<SubgraphIdentifier,SyncData *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<SubgraphIdentifier>,BSTScatterTableHeapAllocator<BSTScatterTabl   bstscattertable.h:1077
namespace f4m_14081baa0 {
struct HashMap_14081baa0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_3(HashMap_14081baa0* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash_3(HashMap_14081baa0* map);

void BSTScatterTableBase_SetAtImpl_6(HashMap_14081baa0* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_3(map, map->entries, keyHash, key, value, &result))
        BSTScatterTableBase_Rehash_3(map);
}
}   // namespace f4m_14081baa0

// @f4 0x14081bb20
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,BGSSynchronizedAnimationManager::SceneEventData &,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTabl   bstscattertable.h:1077
namespace f4m_14081bb30 {
struct HashMap_14081bb30
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt(HashMap_14081bb30* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash(HashMap_14081bb30* map);

void BSTScatterTableBase_SetAtImpl(HashMap_14081bb30* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt(map, map->entries, keyHash, key, value, &result))
        BSTScatterTableBase_Rehash(map);
}
}   // namespace f4m_14081bb30

// @f4 0x14081bcf0
// BSTEventSource<BSTransformDeltaEvent>::UnregisterSink   bstevent.h:166
namespace f4m_14081bd00 {
struct ListedObject;

// A BSTArray<ListedObject*> laid out as the engine's arrays are.
struct ListedObjectArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// A lock-guarded set of object lists.
struct ObjectLists {
    BSSpinLock lock;
    ListedObjectArray activeObjects;
    ListedObjectArray pendingObjects;
    ListedObjectArray deferredObjects;
    uint8_t deferring;
};

void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void BSTArray_RemoveFast(ListedObjectArray* array, uint32_t index, uint32_t count);

void BSTEventSource_UnregisterSink(ObjectLists* lists, ListedObject* object)
{
    if (!object) {
        return;
    }
    BSSpinLock_Lock(&lists->lock, NULL);

    uint32_t index = 0xFFFFFFFF;
    if (lists->deferring > 0) {
        ListedObjectArray& deferred = lists->deferredObjects;
        for (uint32_t i = 0; i < deferred.base.size && index == 0xFFFFFFFF; ++i) {
            if (static_cast<ListedObject**>(deferred.allocator.data)[i] == object) {
                index = i;
            }
        }
        if (index == 0xFFFFFFFF) {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&deferred.allocator);
            uint32_t slot = deferred.base.AddUninitialized(functor, deferred.allocator.capacity, sizeof(ListedObject*));
            if (slot != 0xFFFFFFFF) {
                ListedObject** entry = &static_cast<ListedObject**>(deferred.allocator.data)[slot];
                if (entry) {
                    *entry = object;
                }
            }
        }
    } else {
        ListedObjectArray& active = lists->activeObjects;
        for (uint32_t i = 0; i < active.base.size && index == 0xFFFFFFFF; ++i) {
            if (static_cast<ListedObject**>(active.allocator.data)[i] == object) {
                index = i;
            }
        }
        if (index != 0xFFFFFFFF) {
            BSTArray_RemoveFast(&active, index, 1);
        }
    }

    ListedObjectArray& pending = lists->pendingObjects;
    uint32_t pendingIndex = 0xFFFFFFFF;
    for (int j = 0; static_cast<uint32_t>(j) < pending.base.size && pendingIndex == 0xFFFFFFFF; ++j) {
        if (static_cast<ListedObject**>(pending.allocator.data)[j] == object) {
            pendingIndex = j;
        }
    }
    if (pendingIndex != 0xFFFFFFFF) {
        uint32_t count = 1;
        uint32_t tail = pending.base.size - pendingIndex - 1;
        if (tail < count) {
            count = tail;
        }
        pending.base.MoveItems(pending.allocator.data, pendingIndex, pending.base.size - count, count, sizeof(ListedObject*));
        --pending.base.size;
    }

    uint32_t lockCount = lists->lock.lockCount;
    if (lockCount - 1 == 0) {
        lists->lock.owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&lists->lock.lockCount, 0, lockCount);
    } else {
        _InterlockedDecrement((long*)&lists->lock.lockCount);
    }
}
}   // namespace f4m_14081bd00

// @f4 0x14081c070
// BSTObjectArena<CharacterData,BSTObjectArenaScrapAlignAlloc<16>,32>::begin   bstobjectarena.h:555
namespace f4m_14081c080 {
// src: reasoned name. A block of a chunked queue: 0x2a00 bytes of items, then the link to the next block.
struct QueueBlock2A00 {
    char items[0x2a00];    // 000
    QueueBlock2A00* next;  // 2a00
};

// src: reasoned name. A position in a chunked queue: the item pointer and the block it lies in (null for "at the
// read position").
struct QueuePosition2A00 {
    QueuePosition2A00(char* item, QueueBlock2A00* block) : item(item), block(block) {}

    char* item;            // 00
    QueueBlock2A00* block;  // 08
};

// src: reasoned name. A chunked queue of 0x2a00-byte blocks.
struct ChunkedQueue2A00 {
    void* unk00;           // 00
    QueueBlock2A00* first;  // 08
    void* unk10;           // 10
    QueueBlock2A00* last;   // 18
    void* unk20;           // 20
    char* readPosition;    // 28
    char* writePosition;   // 30
};

class ChunkedQueue2A00Reader_14081c080 : public ChunkedQueue2A00 {
public:
    QueuePosition2A00 BSTObjectArena_begin();

    // The read position, moved on to the next block when it sits at the end of the last one.
    char* ReadStart() const
    {
        char* item = readPosition;
        if (last) {
            char* end = last->items + sizeof(last->items);
            if (item >= end && last->next) {
                item = reinterpret_cast<char*>(last->next);
            }
        }
        return item;
    }
};

// src: reasoned name (one instance of a chunked-queue template; the class exists only to make it a member). The
// position to start reading from: when nothing is queued it is the read position, moved on to the next block when
// it sits at the end of the last one; otherwise the write position in the first block.
QueuePosition2A00 ChunkedQueue2A00Reader_14081c080::BSTObjectArena_begin()
{
    return writePosition == readPosition ? QueuePosition2A00(ReadStart(), 0)
                                         : QueuePosition2A00(first ? writePosition : 0, first);
}
}   // namespace f4m_14081c080

// @f4 0x142a6c570
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_142a6c580 {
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
}   // namespace f4m_142a6c580

// @f4 0x142a6c5a0
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_142a6c5b0 {
extern uint8_t BSPointerHandleManager_HandleManagerLock;
void* BSReadWriteLock_ctor(void*);

void* init_HandleManagerLock(void) {
    return BSReadWriteLock_ctor(&BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_142a6c5b0

// @f4 0x142a6c5b0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_142a6c5c0 {
extern uint8_t destroy_MaxKeyValue;
void* atexit_f(void*);

void* init_MaxKeyValue(void) {
    return atexit_f(&destroy_MaxKeyValue);
}
}   // namespace f4m_142a6c5c0

// @f4 0x142a6c5c0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSTerrainVisibilityData *,BSResource::EntryDBTraits<BGSTerrainVisibilityDataDB::DBTraits,BSResource::Ent   bsresourcestreamer.h:162
namespace f4m_142a6c5d0 {
extern uint8_t destroy_MaxKeyValue_2;
void* atexit_f(void*);

void* init_MaxKeyValue_2(void) {
    return atexit_f(&destroy_MaxKeyValue_2);
}
}   // namespace f4m_142a6c5d0

// @f4 0x142a6c5d0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_142a6c5e0 {
extern uint8_t destroy_MaxKeyValue_3;
void* atexit_f(void*);

void* init_MaxKeyValue_3(void) {
    return atexit_f(&destroy_MaxKeyValue_3);
}
}   // namespace f4m_142a6c5e0

// @f4 0x142a6c5e0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimDB::DBT   bsresourcestreamer.h:162
namespace f4m_142a6c5f0 {
extern uint8_t destroy_MaxKeyValue_4;
void* atexit_f(void*);

void* init_MaxKeyValue_4(void) {
    return atexit_f(&destroy_MaxKeyValue_4);
}
}   // namespace f4m_142a6c5f0

// @f4 0x142a6c5f0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData,BSTSmartPointerIntrusiveRefCount>,BSResource:   bsresourcestreamer.h:162
namespace f4m_142a6c600 {
extern uint8_t destroy_MaxKeyValue_5;
void* atexit_f(void*);

void* init_MaxKeyValue_5(void) {
    return atexit_f(&destroy_MaxKeyValue_5);
}
}   // namespace f4m_142a6c600

// @f4 0x142a6c600
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits>    bsresourcestreamer.h:162
namespace f4m_142a6c610 {
extern uint8_t destroy_MaxKeyValue_6;
void* atexit_f(void*);

void* init_MaxKeyValue_6(void) {
    return atexit_f(&destroy_MaxKeyValue_6);
}
}   // namespace f4m_142a6c610

// @f4 0x142a6c610
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_142a6c620 {
extern float DEG_1_f;
extern float DEG_15_f;

// Derives one global setting from another at startup.
void init_DEG_15()
{
    DEG_15_f = DEG_1_f * 15.0f;
}
}   // namespace f4m_142a6c620

// @f4 0x142a6c630
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_142a6c640 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_142a6c640

// @f4 0x142a6c650
// `dynamic initializer for 'DeferredSceneRemovalA''   bgssynchronizedanimationmanager.cpp:573
namespace f4m_142a6c660 {
// dynamic initializer for 'DeferredSceneRemovalA'  // src: PDB 1.10.155

extern unsigned char DeferredSceneRemovalA_f[];
extern unsigned char DAT_145a588c8[];

void BSTArrayBase_ctor(__int64);    // BSTArrayBase::BSTArrayBase
void BSTArrayHeapAllocator_ctor(__int64);    // BSTArrayHeapAllocator::BSTArrayHeapAllocator
__int64 atexit_f(__int64); // register an atexit callback
void destroy_DeferredSceneRemovalA();           // dynamic atexit destructor for 'DeferredSceneRemovalA'

__int64 init_DeferredSceneRemovalA()
{
    BSTArrayHeapAllocator_ctor((__int64)DeferredSceneRemovalA_f);
    BSTArrayBase_ctor((__int64)DAT_145a588c8);
    return atexit_f((__int64)destroy_DeferredSceneRemovalA);
}
}   // namespace f4m_142a6c660

// @f4 0x142a6c680
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142a6c690 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142a6c690

// @f4 0x142a6c690
// `dynamic initializer for 'SyncAnimData''   bgssynchronizedanimationmanager.cpp:272
namespace f4m_142a6c6a0 {
extern uint8_t destroy_SyncAnimData;
void* atexit_f(void*);

void* init_SyncAnimData(void) {
    return atexit_f(&destroy_SyncAnimData);
}
}   // namespace f4m_142a6c6a0

// @f4 0x142a6c6a0
// `dynamic initializer for 'SyncDataA''   bgssynchronizedanimationmanager.cpp:273
namespace f4m_142a6c6b0 {
extern uint8_t destroy_SyncDataA;
void* atexit_f(void*);

void* init_SyncDataA(void) {
    return atexit_f(&destroy_SyncDataA);
}
}   // namespace f4m_142a6c6b0

// @f4 0x142a6c710
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_142a6c720 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

// Derives one global setting from another at startup.
void bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_142a6c720

// @f4 0x142a6c730
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_142a6c740 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_142a6c740

// @f4 0x142a6c750
// AnimationSpeedInformationConstants::`dynamic initializer for 'fMaxDirectionAngleDifferenceToDetermineAlignedSC''   animationspeedinformation.h:148
namespace f4m_142a6c760 {
extern float DEG_15_f;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_f;

void AnimationSpeedInformationConstants_init_fMaxDirectionAngleDifferenceToDetermineAlignedSC()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_f = DEG_15_f;
}
}   // namespace f4m_142a6c760

// @f4 0x142a6c7e0
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_142a6c7f0 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_142a6c7f0

// @f4 0x142a6c800
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_142a6c810 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_142a6c810

// @f4 0x142a6c820
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_142a6c830 {
extern float fBS2HkScaleSC_f;
extern float vBS2HkScaleSC_f;
extern float DAT_145a588e4;
extern float DAT_145a588e8;

// Fills three global settings from one at startup.
void bhkConvert_init_vBS2HkScaleSC()
{
    vBS2HkScaleSC_f = fBS2HkScaleSC_f;
    DAT_145a588e4 = fBS2HkScaleSC_f;
    DAT_145a588e8 = fBS2HkScaleSC_f;
}
}   // namespace f4m_142a6c830

// @f4 0x142a6c850
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_142a6c860 {
extern float fHk2BSScaleSC;
extern float vHk2BSScaleSC_f;
extern float DAT_145a588d4;
extern float DAT_145a588d8;

// Fills three global settings from one at startup.
void bhkConvert_init_vHk2BSScaleSC()
{
    vHk2BSScaleSC_f = fHk2BSScaleSC;
    DAT_145a588d4 = fHk2BSScaleSC;
    DAT_145a588d8 = fHk2BSScaleSC;
}
}   // namespace f4m_142a6c860

// @f4 0x142bc2850
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142bc2860 {
// Stand-in for a ref-counted object: the count's low 10 bits are the references, slot 1 frees it.
struct RefCountedObj
{
	virtual void Unk00();
	virtual void DeleteThis();
	long refCount;
};

// One 16-byte slot of a large static table; only the object pointer is used here.
struct RefSlot
{
	RefCountedObj* obj;
	void* unk08;
};

// One past the last slot of the table (0x200000 slots).
extern RefSlot DAT_1458cd038;

// Exit-time destructor for the table: releases every slot from the last to the first.
void destroy_HandleEntries()
{
	int i = 0x1fffff;
	RefSlot* slot = &DAT_1458cd038;
	do
	{
		--slot;
		RefCountedObj* obj = slot->obj;
		if (obj && (_InterlockedDecrement(&obj->refCount) & 0x3ff) == 0)
			obj->DeleteThis();
	} while (--i >= 0);
}
}   // namespace f4m_142bc2860

// @f4 0x142bc28b0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142bc28c0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_7()
{
}
}   // namespace f4m_142bc28c0

// @f4 0x142bc28c0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSTerrainVisibilityData *,BSResource::EntryDBTraits<BGSTerrainVisibilityDataDB::DBTraits,BSResourc
namespace f4m_142bc28d0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_8()
{
}
}   // namespace f4m_142bc28d0

// @f4 0x142bc28d0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142bc28e0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_9()
{
}
}   // namespace f4m_142bc28e0

// @f4 0x142bc28e0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimD
namespace f4m_142bc28f0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_10()
{
}
}   // namespace f4m_142bc28f0

// @f4 0x142bc28f0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData,BSTSmartPointerIntrusiveRefCount>,BSRes
namespace f4m_142bc2900 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_11()
{
}
}   // namespace f4m_142bc2900

// @f4 0x142bc2900
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTr
namespace f4m_142bc2910 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_12()
{
}
}   // namespace f4m_142bc2910

// @f4 0x142bc2910
// `dynamic atexit destructor for 'DeferredSceneRemovalA''
namespace f4m_142bc2920 {
extern "C" {
extern BSTArrayHeapAllocator DeferredSceneRemovalA_f;
extern uint32_t DAT_145a588c8;
void BSTArrayBase_dtor(void* ptr);
void BSTArrayHeapAllocator_dtor(void* ptr);
}

// A reference-counted element held by the global array. The virtual release
// routine is the first entry of its vtable; the count sits just after it.
struct RefCounted {
    virtual void Release(uint32_t arg) = 0;
    volatile long refCount;
};

void destroy_DeferredSceneRemovalA() {
    if (DeferredSceneRemovalA_f.data) {
        uint32_t count = DAT_145a588c8;
        if (count) {
            RefCounted** elements = static_cast<RefCounted**>(DeferredSceneRemovalA_f.data);
            for (uint32_t i = 0; i < count; ++i) {
                RefCounted* element = elements[i];
                if (element) {
                    if (_InterlockedDecrement(&element->refCount) == 0) {
                        element->Release(1);
                    }
                }
            }
        }
        DeferredSceneRemovalA_f.Deallocate();
        DAT_145a588c8 = 0;
    }
    BSTArrayBase_dtor(&DAT_145a588c8);
    BSTArrayHeapAllocator_dtor(&DeferredSceneRemovalA_f);
}
}   // namespace f4m_142bc2920

// @f4 0x142bc2990
// `dynamic atexit destructor for 'SyncAnimData''
namespace f4m_142bc29a0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_14374bb78;
void BSTScatterTableBase_dtor_3(void *object);

void destroy_SyncAnimData_2() { BSTScatterTableBase_dtor_3(&DAT_14374bb78); }
}   // namespace f4m_142bc29a0

// @f4 0x142bc29a0
// `dynamic atexit destructor for 'SyncDataA''
namespace f4m_142bc29b0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_14374bba8;
void BSTScatterTableBase_dtor_2(void *object);

void destroy_SyncDataA_2() { BSTScatterTableBase_dtor_2(&DAT_14374bba8); }
}   // namespace f4m_142bc29b0
