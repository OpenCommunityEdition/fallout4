#include "f4_common.h"
#include "MemoryManager.h"
#include <type_traits>
#include <stdint.h>
#include <new>
#include "TESForm.h"
#include "BSTArray.h"
#include <intrin.h>
#include <string.h>
#include "BSHandleRefObject.h"
#include "NiRefObject.h"
#include "TESObjectREFR.h"

// @f4 0x141083fc0
// <lambda_3763db3ea44bebb6b5a5ba80abe5d030>::<lambda_3763db3ea44bebb6b5a5ba80abe5d030>   bsmodeldb.h:365
namespace f4m_141083fd0 {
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
}   // namespace f4m_141083fd0

// @f4 0x141083fe0
// <lambda_3763db3ea44bebb6b5a5ba80abe5d030>::operator()   bsmodeldb.h:365
namespace f4m_141083ff0 {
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
}   // namespace f4m_141083ff0

// @f4 0x141084020
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::<lambda_3917b636d00e7b1a4c4f23c1c804481b>   bsqueuedresourcecollection.h:216
namespace f4m_141084030 {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* lambda_3917b636_ctor(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}
}   // namespace f4m_141084030

// @f4 0x141084030
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_141084040 {
// Object whose first word keys the handle it owns.
struct HandleOwner
{
    uint32_t key;   // +0x00
};

// Opaque entry of the global handle store.
struct HandleEntry;

// The store keeps its entry table 0x200 bytes into the global object.
extern HandleEntry* DAT_1458cd0a0;

void BSResource_Streamer_RescheduleEntry(void* table, void* entry, uint32_t key);

// Drops the handle held through the pointer to pointer when it is set.
bool lambda_3917b636_op_call(HandleOwner* owner, void** handle)
{
    void* entry = *handle;
    if (entry)
    {
        BSResource_Streamer_RescheduleEntry((char*)DAT_1458cd0a0 + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace f4m_141084040

// @f4 0x141084080
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_141084090 {
struct Asset
{
    void* vtable;
    uint32_t resourceMetadata;
    volatile uint32_t referenceState;
};

struct AssetRegistry
{
    void* registryState;
};

struct AssetManager
{
    std::aligned_storage<0x100, 8>::type managerState;
    AssetRegistry registry;
};

extern AssetManager* DAT_1458cd0a0;
void BSResource_EntryDBBase_ForceLoadEntry(AssetRegistry* registry, Asset* asset);

bool lambda_4b841932_op_call(const void*, Asset* const& entry)
{
    Asset* asset = entry;
    AssetManager* manager = DAT_1458cd0a0;
    const uint32_t kindMask = 0x70000000u;
    const uint32_t kind = asset->referenceState & kindMask;
    // The first two reference states can be registered.
    if (kind == 0x10000000u || kind == 0x20000000u)
    {
        BSResource_EntryDBBase_ForceLoadEntry(&manager->registry, asset);
        (void)asset->referenceState;
    }
    return true;
}
}   // namespace f4m_141084090

// @f4 0x141084180
// CombatManager::~CombatManager   combatmanager.cpp:95
namespace f4m_141084190 {
uint64_t CombatManager_ClearData();
uint64_t CombatMathUtilities_Shutdown();
uint64_t NiFree_f(uint64_t);

extern unsigned char DAT_142d63e10[];
extern uint64_t DAT_1459d9dc8;

uint64_t CombatManager_dtor(uint64_t arg1)
{
    CombatManager_ClearData();
    CombatMathUtilities_Shutdown();
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(arg1 + 0x10);
    *reinterpret_cast<uint64_t*>(arg1 + 0x8) = reinterpret_cast<uintptr_t>(DAT_142d63e10);
    const uint64_t callResult3 = NiFree_f(value3);
    DAT_1459d9dc8 = 0;
    return callResult3;
}
}   // namespace f4m_141084190

// @f4 0x1410841c0
// CombatManager::InitializeData   combatmanager.cpp:102
namespace f4m_1410841d0 {
class MemoryManager;
extern void MemoryManager_UpdateInitState(char *apInstanceBuffer, unsigned *apuiInitFence) throw();
extern void *MemoryManager_Allocate(MemoryManager *self, size_t aSize,
                           unsigned auiAlignment, bool abAlignmentRequired) throw();
extern char DAT_1438cc980[];
extern unsigned DAT_1438cce00;
inline MemoryManager *GetMemoryManager() {
  if (DAT_1438cce00 != 2)
    MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
  return reinterpret_cast<MemoryManager *>(DAT_1438cc980);
}
extern __declspec(thread) unsigned etMemContextS;
struct MemoryScope {
  unsigned previous;
  MemoryScope() : previous(etMemContextS) { etMemContextS = 0x71; }
  ~MemoryScope() { etMemContextS = previous; }
};
class BSReadWriteLock {
public:
  unsigned threadId;
  volatile unsigned lockValue;
  BSReadWriteLock() throw();
};
class CombatCoverMap {
public:
  CombatCoverMap() throw();
};
class CombatThreatMap {
public:
  CombatThreatMap() throw();
};
class CombatTargetMap {
public:
  CombatTargetMap() throw();
};
class CombatPositionMap {
public:
  CombatPositionMap() throw();
};
class CombatMagicEffectDataManager {
public:
  CombatMagicEffectDataManager() throw();
};
class CombatPathManager {
public:
  CombatPathManager() throw();
};
class CombatBlackboard {
public:
  CombatBlackboard() throw();
  static void *operator new(size_t size) throw() {
    return MemoryManager_Allocate(GetMemoryManager(), size, 0, false);
  }
  char data[0x50];
};
extern CombatCoverMap *DAT_145ad73f0;
extern char DAT_145ad8440[];
extern CombatThreatMap *DAT_1458d3478;
extern char DAT_145ad83b0[];
extern CombatTargetMap *DAT_145ad8390;
extern char DAT_145ad8480[];
extern CombatPositionMap *DAT_145a5cd58;
extern char DAT_145ad84c0[];
struct CombatLockedData;
extern CombatLockedData *DAT_145a5c978;
extern char DAT_145ad83a0[];
struct CombatLockedDataSingleton {
  CombatLockedDataSingleton() throw() {
    DAT_145a5c978 = reinterpret_cast<CombatLockedData *>(this);
  }
};
struct CombatLockedData : CombatLockedDataSingleton {
  unsigned value;
  BSReadWriteLock Lock;
  CombatLockedData() throw() {}
};
extern CombatMagicEffectDataManager *DAT_145ad8330;
extern char DAT_145ad8500[];
extern CombatPathManager *DAT_145a5c770;
extern char DAT_145ad8400[];
extern bool DAT_1437c98c0;
extern void *DAT_1459da200;
extern char DAT_1459da260[];
struct ActorTargetEntry;
extern ActorTargetEntry DAT_1437c98e8;
struct LocalActorTargetingMap {
  unsigned __int64 pad00;
  unsigned pad08, capacity, freeCount, goodCount;
  ActorTargetEntry *sentinel;
  unsigned __int64 pad20;
  ActorTargetEntry *entries;
  LocalActorTargetingMap()
      : capacity(0), freeCount(0), goodCount(0), sentinel(&DAT_1437c98e8),
        entries(0) {}
  static void *operator new(size_t size) throw() {
    return MemoryManager_Allocate(GetMemoryManager(), size, 0, false);
  }
};
class CombatManager {
public:
  char singletonData[0x20];
  LocalActorTargetingMap *pLocalActorTargetingMap;
  CombatBlackboard *pCombatBlackboard;
  void InitializeData();
};
// src: PC_PDB_2019 0x1410841d0
void CombatManager::InitializeData() {
  MemoryScope context;
  if (!DAT_145ad73f0)
    DAT_145ad73f0 = new (DAT_145ad8440) CombatCoverMap;
  if (!DAT_1458d3478)
    DAT_1458d3478 = new (DAT_145ad83b0) CombatThreatMap;
  if (!DAT_145ad8390)
    DAT_145ad8390 = new (DAT_145ad8480) CombatTargetMap;
  if (!DAT_145a5cd58)
    DAT_145a5cd58 = new (DAT_145ad84c0) CombatPositionMap;
  if (!DAT_145a5c978)
    DAT_145a5c978 = new (DAT_145ad83a0) CombatLockedData;
  if (!DAT_145ad8330)
    DAT_145ad8330 = new (DAT_145ad8500) CombatMagicEffectDataManager;
  if (!DAT_145a5c770)
    DAT_145a5c770 = new (DAT_145ad8400) CombatPathManager;
  if (DAT_1437c98c0)
  {
    void *pbuffer = DAT_1459da260;
    if (DAT_1459da200)
      pbuffer = DAT_1459da200;
    DAT_1459da200 = pbuffer;
  }
  pLocalActorTargetingMap = new LocalActorTargetingMap;
  pCombatBlackboard = new CombatBlackboard;
}
}   // namespace f4m_1410841d0

// @f4 0x141084730
// CombatManager::UpdateMainThread   combatmanager.cpp:175
namespace f4m_141084740 {
class MemoryManager;
class Actor;

extern char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;
extern void MemoryManager_UpdateInitState(char *apInstanceBuffer, unsigned int *apuiInitFence) throw();  // MemoryManager::UpdateInitState
extern void MemoryManager_Deallocate(MemoryManager *self, void *apMem, bool abAlignmentRequired) throw();  // MemoryManager::Deallocate

class BSReadWriteLock {
public:
  void LockForWrite() throw();
  void UnlockWrite() throw();
  unsigned int uiWriterThread;
  volatile unsigned int uiLockCount;
};

class BSAutoWriteLock {
public:
  explicit BSAutoWriteLock(BSReadWriteLock *apLock) throw() : pLock(apLock) { pLock->LockForWrite(); }
  ~BSAutoWriteLock() throw() { if (pLock) pLock->UnlockWrite(); }
  BSReadWriteLock *pLock;
};

class CombatGroup {
public:
  ~CombatGroup() throw();
  bool IsEmpty() const throw();
  static void operator delete(void *apMem) throw() {
    if (DAT_1438cce00 != 2)
      MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    MemoryManager_Deallocate(reinterpret_cast<MemoryManager *>(DAT_1438cc980), apMem, false);
  }
};

template <class T> class NiTMallocInterface {};

template <class T, class TAlloc> class NiTArray {
public:
  virtual ~NiTArray() throw();
  unsigned short GetSize() const throw() { return m_usSize; }
  unsigned short GetEffectiveSize() const throw() { return m_usESize; }
  T GetAt(unsigned int uiIndex) const throw() { return m_pBase[uiIndex]; }
  void SetAt(unsigned int uiIndex, const T &element) throw() {
    if (uiIndex >= m_usSize) {
      m_usSize = (unsigned short)(uiIndex + 1);
      if (element != T(0))
        m_usESize++;
    } else {
      if (element != T(0)) {
        if (m_pBase[uiIndex] == T(0))
          m_usESize++;
      } else {
        if (m_pBase[uiIndex] != T(0))
          m_usESize--;
      }
    }
    m_pBase[uiIndex] = element;
  }
  void Compact() throw();

  T *m_pBase;
  unsigned short m_usMaxSize;
  unsigned short m_usSize;
  unsigned short m_usESize;
  unsigned short m_usGrowBy;
};

template <class T> class NiTPrimitiveArray : public NiTArray<T, NiTMallocInterface<T> > {};

template <unsigned int B, unsigned int A> class BSUntypedPointerHandle {
public:
  unsigned int uiHandle;
};
template <class T, class H> class BSPointerHandle : public H {};
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;

extern void BSTScatterTableKernel_NoOpFunctor(const ActorHandle &arKey, const __int64 &arValue) throw();  // BSTScatterTableKernel<...>::NoOpFunctor

struct LocalActorTargetingMap {
  struct Entry {
    ActorHandle key;
    __int64 value;
    Entry *next;
  };
  unsigned __int64 pad00;
  unsigned int pad08, capacity, free, lastFree;
  Entry *sentinel;
  void *allocator;
  Entry *entries;

  __forceinline void Clear() throw() {
    if (entries) {
      Entry *e = entries;
      unsigned int n = capacity;
      while (n) {
        --n;
        if (e->next) {
          BSTScatterTableKernel_NoOpFunctor(ActorHandle(e->key), e->value);
          e->next = 0;
        }
        ++e;
      }
    } else {
      capacity = 0;
    }
    free = capacity;
    lastFree = capacity;
  }
};

class CombatBlackboard;
struct AITimeStamp { float fTime; };
struct AITimer { float fStart, fEnd; };

class CombatManager {
public:
  void UpdateMainThread(bool abTimeStopped);
  void UpdateLowMovement() throw();
  void UpdateCombatMusic() throw();

  void *pSingletonPad;                                // +0x00
  NiTPrimitiveArray<CombatGroup *> CombatGroups;      // +0x08
  LocalActorTargetingMap *pLocalActorTargetingMap;    // +0x20
  CombatBlackboard *pCombatBlackboard;                // +0x28
  BSReadWriteLock CombatGroupLock;                    // +0x30
  BSReadWriteLock LocalActorLock;                     // +0x38
  AITimeStamp fCombatMusicStartedTimeStamp;           // +0x40
  AITimer CombatMusicStopTimer;                       // +0x44
  AITimer CombatMusicUpdateTimer;                     // +0x4c
  unsigned int uiCombatantCount;                      // +0x54
  unsigned int uiNextGroupID;                         // +0x58
};

// src: PC_PDB_2019 0x141084740
void CombatManager::UpdateMainThread(bool abTimeStopped) {
  unsigned int uiSize = CombatGroups.GetSize();
  if (uiSize) {
    BSAutoWriteLock lock(&CombatGroupLock);
    for (unsigned int i = 0; i < uiSize; ++i) {
      CombatGroup *pGroup = CombatGroups.GetAt(i);
      if (pGroup && pGroup->IsEmpty()) {
        delete pGroup;
        CombatGroups.SetAt(i, 0);
      }
    }
    if (!CombatGroups.GetEffectiveSize()) {
      CombatGroups.Compact();
      pLocalActorTargetingMap->Clear();
    }
  }
  if (!abTimeStopped)
    UpdateLowMovement();
  UpdateCombatMusic();
}
}   // namespace f4m_141084740

// @f4 0x1410848d0
// CombatManager::UpdateLowMovement   combatmanager.cpp:216
namespace f4m_1410848e0 {
// src: RTTI
class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    void AddReference() { _InterlockedIncrement(&referenceCount); }

    void ReleaseReference()
    {
        if (((_InterlockedExchangeAdd(&referenceCount, -1) - 1) & 0x3ff) == 0)
            DeleteThis();
    }

private:
    long referenceCount;
};

// src: reasoned name for the combat state reached from each actor
struct CombatController {
    std::aligned_storage<0x90, 8>::type combatState;
    float updateDelay;
};

// src: RTTI
struct Actor : TESForm, BSHandleRefObject {
    std::aligned_storage<0x2f8, 8>::type actorState;
    CombatController* combatController;
};

// src: reasoned name for a combat group record keyed by an actor handle
struct CombatGroupMember {
    uint32_t actorHandle;

    uint32_t GetActorHandle() const { return actorHandle; }
    std::aligned_storage<0x10, 8>::type memberState;
};

// src: RTTI
struct CombatGroup {
    std::aligned_storage<0x20, 8>::type groupState;
    BSTArrayHeapAllocator members;
    BSTArrayBase memberCount;
};

// src: RTTI
struct NiCombatGroupArray {
    virtual ~NiCombatGroupArray();

    CombatGroup** groups;
    uint16_t capacity;
    uint16_t firstFreeEntry;
    uint16_t size;
    uint16_t growBy;
};

// src: reasoned name for the combat group owner
struct CombatGroupManager {
    void* managerState;
    NiCombatGroupArray combatGroups;

    void UpdateDelayedActors();
};

// src: reasoned names for the pending actor collection and its insertion value
struct PendingActors {
    // src: reasoned name for the packed capacity and storage mode
    struct StorageHeader {
        unsigned capacity : 31;
        unsigned inlineStorage : 1;

        StorageHeader() : capacity(0) {}
    };

    StorageHeader header;
    union {
        Actor** heapActors;
        Actor* localActors[128];
    };
    BSTArrayBase count;

    PendingActors() { header.inlineStorage = 1; }

    Actor** Data() { return header.inlineStorage ? localActors : heapActors; }

    Actor*& operator[](uint32_t index) { return Data()[index]; }
};

// src: reasoned name for the actor and reference passed to the insertion routine
struct PendingActor {
    Actor* actor;
    Actor* reference;
};

// src: reasoned name for the handle resolution and its retained actor
struct ActorLookup {
    Actor* resolved;
    Actor* retained;

    Actor*& ResetOutput()
    {
        resolved = nullptr;
        return resolved;
    }
};

void BSPointerHandleManagerInterface_GetSmartPointer(const uint32_t& handle, Actor*& actor);
void BSTArray_Add(PendingActors* actors, const PendingActor& actor);
bool Actor_IsPathing(Actor* actor);
void Actor_UpdateLowMovement(Actor* actor, float delay);
void BSTArrayBase_ctor(BSTArrayBase* array);
void BSTArrayBase_dtor(BSTArrayBase* array);
void BSTSmallArrayHeapAllocatorCore_Deallocate(PendingActors* array);

// src: reasoned name from clearing and reapplying positive combat update delays
void CombatGroupManager::UpdateDelayedActors()
{
    PendingActors actors;
    BSTArrayBase_ctor(&actors.count);

    const auto collectActor = [&actors](const CombatGroupMember& member) {
        ActorLookup lookup;
        BSPointerHandleManagerInterface_GetSmartPointer(member.GetActorHandle(), lookup.ResetOutput());
        lookup.retained = lookup.resolved;
        Actor* reference = lookup.retained;
        if (reference) {
            CombatController* controller = reference->combatController;
            if (controller && !(controller->updateDelay <= 0.0f)) {
                reference->AddReference();
                reference = lookup.resolved;
                PendingActor pending = {reference, reference};
                BSTArray_Add(&actors, pending);
            }
            reference->ReleaseReference();
        }
    };

    for (uint32_t groupIndex = 0; groupIndex < combatGroups.firstFreeEntry; ++groupIndex) {
        CombatGroup* group = combatGroups.groups[groupIndex];
        if (!group)
            continue;

        const uint32_t memberCount = group->memberCount.size;
        for (uint32_t memberIndex = 0; memberIndex < memberCount; ++memberIndex) {
            const CombatGroupMember* members = static_cast<const CombatGroupMember*>(group->members.data);
            collectActor(members[memberIndex]);
        }
    }

    uint32_t index = 0;
    uint32_t pendingCount = actors.count.size;
    if (pendingCount) {
        do {
            CombatController* controller = actors[index]->combatController;
            if (controller) {
                const float delay = controller->updateDelay;
                controller->updateDelay = 0.0f;
                if (Actor_IsPathing(actors[index]))
                    Actor_UpdateLowMovement(actors[index], delay);
                pendingCount = actors.count.size;
            }
        } while (++index < pendingCount);
    }

    if (actors.header.inlineStorage || actors.heapActors) {
        Actor** actor = actors.Data();
        if (pendingCount != 0) {
            size_t remaining = pendingCount;
            do {
                if (*actor)
                    (*actor)->ReleaseReference();
                ++actor;
            } while (--remaining);
        }
        BSTSmallArrayHeapAllocatorCore_Deallocate(&actors);
        actors.count.size = 0;
    }
    BSTArrayBase_dtor(&actors.count);
}
}   // namespace f4m_1410848e0

// @f4 0x141084b60
// CombatManager::QueueCombatJobs   combatmanager.cpp:263
namespace f4m_141084b70 {
uint64_t CombatManager_ForEachCombatant(uint64_t, uint64_t);

extern uint64_t DAT_1459d9dc8;

uint64_t CombatManager_QueueCombatJobs(uint64_t arg1, uint64_t arg2)
{
    uint64_t outputValue1;
    const uint64_t value1 = DAT_1459d9dc8;
    outputValue1 = arg2;
    const uint64_t callResult1 = CombatManager_ForEachCombatant(value1, reinterpret_cast<uintptr_t>(&outputValue1));
    return callResult1;
}
}   // namespace f4m_141084b70

// @f4 0x141084da0
// CombatManager::RemoveCombatant   combatmanager.cpp:451
namespace f4m_141084db0 {
// Does nothing (an empty override or callback).
void CombatManager_RemoveCombatant()
{
}
}   // namespace f4m_141084db0

// @f4 0x141084db0
// CombatManager::StopCombatWithActor   combatmanager.cpp:462
namespace f4m_141084dc0 {
void CombatGroup_RemoveTarget(void* item, void* arg);

struct ItemTable_141084dc0 {
    uint8_t unk00[0x10];
    void** items;
    uint8_t unk18[0x2];
    uint16_t count;
};

void CombatManager_StopCombatWithActor(ItemTable_141084dc0* table, void* arg)
{
    uint32_t i = 0;
    while (i < table->count) {
        void* item = table->items[i];
        if (item != 0)
            CombatGroup_RemoveTarget(item, arg);
        i++;
    }
}
}   // namespace f4m_141084dc0

// @f4 0x141084ee0
// CombatManager::CountCombatants   combatmanager.cpp:1218
namespace f4m_141084ef0 {
struct Reference;
struct RegisteredGroup
{
    const void* vtable;
    void* registrations;
    uint32_t registrationCapacity;
    uint32_t registrationAllocatorFlags;
    uint32_t registrationCount;
    uint32_t groupFlags;
    void* groupOwner;
    void* groupData;
    uint32_t memberCount;
};

struct GroupArray
{
    const void* vtable;
    RegisteredGroup** entries;
    uint16_t capacity;
    uint16_t extent;
    uint16_t count;
    uint16_t growBy;
};

struct RegisteredGroups
{
    const void* vtable;
    GroupArray groups;
};

bool CombatGroup_IsTarget(RegisteredGroup* group, const Reference* reference);

uint32_t CombatManager_CountCombatants(const RegisteredGroups* registry, const Reference* reference)
{
    uint32_t total = 0;
    if (reference)
    {
        for (uint32_t index = 0; index < registry->groups.extent; ++index)
        {
            RegisteredGroup* group = registry->groups.entries[index];
            if (group && CombatGroup_IsTarget(group, reference))
                total += group->memberCount;
        }
    }
    return total;
}
}   // namespace f4m_141084ef0

// @f4 0x141084f80
// CombatManager::GetTargetLostPercentage   combatmanager.cpp:1241
namespace f4m_141084f90 {
class Actor;

class CombatGroup
{
public:
    bool GetTargetLost(Actor* apTarget) const;
    float GetTargetLastKnownTime(Actor* apTarget) const;
};

extern float DAT_142c48d68;
extern float DAT_142c48d60;
extern float DAT_1437237c8;

class CombatManager
{
public:
    float GetTargetLostPercentage(Actor* apTarget) const;

    char pad00[0x10];
    CombatGroup** pCombatGroups;    // 0x10
    uint16_t usMaxSize;             // 0x18
    uint16_t usSize;                // 0x1a
};

// src: PC_PDB_2019 0x141084f90
float CombatManager::GetTargetLostPercentage(Actor* apTarget) const
{
    float fLowest = DAT_142c48d68;
    for (uint32_t i = 0; i < usSize; i++)
    {
        CombatGroup* pGroup = pCombatGroups[i];
        if (pGroup && !pGroup->GetTargetLost(apTarget))
        {
            float fTime = pGroup->GetTargetLastKnownTime(apTarget);
            if (fLowest >= fTime)
                fLowest = fTime;
        }
    }
    float fResult = fLowest / DAT_1437237c8;
    return fResult >= DAT_142c48d60 ? DAT_142c48d60 : fResult;
}
}   // namespace f4m_141084f90

// @f4 0x141085030
// CombatManager::GetStealthPoints   combatmanager.cpp:1264
namespace f4m_141085040 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

extern float DAT_143723588;

class Actor;

class CombatGroup
{
public:

    float GetTargetStealthPoints(Actor* target) const;
};

struct CombatManager
{
    uint8_t unknown000[0x10];
    CombatGroup** groups;
    uint8_t unknown018[0x2];
    uint16_t groupCount;
};

float CombatManager_GetStealthPoints(CombatManager* object, Actor* target)
{
    float result = DAT_143723588;
    for (uint32_t index = 0; index < object->groupCount; ++index)
    {
        CombatGroup* group = object->groups[index];
        if (group != nullptr)
        {
            float points = group->GetTargetStealthPoints(target);
            if (result >= points)
                result = points;
        }
    }
    return result;
}
}   // namespace f4m_141085040

// @f4 0x1410850b0
// CombatManager::AddSpectatorForCombatGroup   combatmanager.cpp:499
namespace f4m_1410850c0 {
void Actor_InitiateSpectator(uint64_t, uint64_t);
void SpectatorPackage_AddThreatFromActorToCombatTarget(uint64_t, uint64_t);
void CombatManager_AddLocalActor(uint64_t, uint64_t);

void CombatManager_AddSpectatorForCombatGroup(uint64_t argument1,int64_t argument2,int64_t argument3)



{

  int64_t value1;

  int64_t value2;

  

  if (argument2 != argument3) {

    value1 = *(int64_t *)(argument2 + 0x300);

    value2 = *(int64_t *)(value1 + 0x20);

    if ((value2 == 0) || (*(char *)(value2 + 0x24) != '\x18')) {

      Actor_InitiateSpectator((uint64_t)(argument2),(uint64_t)(argument3));

      value2 = *(int64_t *)(value1 + 0x20);

    }

    if ((value2 != 0) && (*(char *)(value2 + 0x24) == '\x18')) {

      SpectatorPackage_AddThreatFromActorToCombatTarget((uint64_t)(value2),(uint64_t)(argument3));

    }

    CombatManager_AddLocalActor((uint64_t)(argument1),(uint64_t)(argument2));

  }

  return;

}
}   // namespace f4m_1410850c0

// @f4 0x141085310
// CombatManager::GetWantToHelpTarget   combatmanager.cpp:563
namespace f4m_141085320 {
typedef uint64_t code_t(...);

struct PairHolder
{
  int64_t found;
  int64_t copy;
};

uint64_t BSPointerHandleManagerInterface_GetSmartPointer(uint32_t*, int64_t*);
uint8_t CombatManager_GetWanttoHelpGroup(uint64_t, int64_t, int64_t *a3);

static inline int64_t GetSmartPointer(uint32_t handle)
{
  PairHolder holder;
  holder.found = 0;
  BSPointerHandleManagerInterface_GetSmartPointer(&handle, &holder.found);
  int64_t sptarget = holder.found;
  holder.copy = sptarget;
  return sptarget;
}

bool CombatManager_GetWantToHelpTarget(uint64_t a1, uint64_t a2, int64_t *a3)
{
  uint32_t u3;
  int64_t l4;
  char c5;
  int64_t l6;
  int64_t l7;
  uint32_t u8;

  l6 = (**(code_t **)(*a3 + 0x790))(a3);
  if (l6 == 0) {
    return 0;
  }
  u3 = *(uint32_t *)(l6 + 0x18);
  u8 = 0;
  if (u3 != 0) {
    l7 = 0;
    do {
      l4 = GetSmartPointer(*(uint32_t *)(l7 + *(int64_t *)(l6 + 8)));
      c5 = CombatManager_GetWanttoHelpGroup(a1, a2, (int64_t *)(l4));
      if (c5 != '\0') {
        if (l4 != 0) {
          int64_t *sub90 = (int64_t *)(l4 + 0x20);
          if ((_InterlockedDecrement((long *)(sub90 + 1)) & 0x3ff) == 0) {
            (**(code_t **)(*sub90 + 8))(sub90);
          }
        }
        return 1;
      }
      if (l4 != 0) {
        int64_t *sub91 = (int64_t *)(l4 + 0x20);
        if ((_InterlockedDecrement((long *)(sub91 + 1)) & 0x3ff) == 0) {
          (**(code_t **)(*sub91 + 8))(sub91);
        }
      }
      u8 = u8 + 1;
      l7 = l7 + 0xd0;
    } while (u8 < u3);
  }
  return 0;
}
}   // namespace f4m_141085320

// @f4 0x141085430
// CombatManager::GetHostileToActorsTargets   combatmanager.cpp:586
namespace f4m_141085440 {
// src: PC_PDB_2019 0x141085440

class Actor;
class HandleManager;
struct TargetArray;

template <int A, int B> class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle() {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& other) : bits(other.bits) {}
    unsigned int bits;
};

template <class T, class H> class BSPointerHandle {
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& other) : handle(other.handle) {}
    H handle;
};

struct HandleRefObject {
    void** vptr;
    volatile long refCount;
};

class Actor {
public:
    virtual void unusedSlot000() = 0;
    virtual void unusedSlot001() = 0;
    virtual void unusedSlot002() = 0;
    virtual void unusedSlot003() = 0;
    virtual void unusedSlot004() = 0;
    virtual void unusedSlot005() = 0;
    virtual void unusedSlot006() = 0;
    virtual void unusedSlot007() = 0;
    virtual void unusedSlot008() = 0;
    virtual void unusedSlot009() = 0;
    virtual void unusedSlot010() = 0;
    virtual void unusedSlot011() = 0;
    virtual void unusedSlot012() = 0;
    virtual void unusedSlot013() = 0;
    virtual void unusedSlot014() = 0;
    virtual void unusedSlot015() = 0;
    virtual void unusedSlot016() = 0;
    virtual void unusedSlot017() = 0;
    virtual void unusedSlot018() = 0;
    virtual void unusedSlot019() = 0;
    virtual void unusedSlot020() = 0;
    virtual void unusedSlot021() = 0;
    virtual void unusedSlot022() = 0;
    virtual void unusedSlot023() = 0;
    virtual void unusedSlot024() = 0;
    virtual void unusedSlot025() = 0;
    virtual void unusedSlot026() = 0;
    virtual void unusedSlot027() = 0;
    virtual void unusedSlot028() = 0;
    virtual void unusedSlot029() = 0;
    virtual void unusedSlot030() = 0;
    virtual void unusedSlot031() = 0;
    virtual void unusedSlot032() = 0;
    virtual void unusedSlot033() = 0;
    virtual void unusedSlot034() = 0;
    virtual void unusedSlot035() = 0;
    virtual void unusedSlot036() = 0;
    virtual void unusedSlot037() = 0;
    virtual void unusedSlot038() = 0;
    virtual void unusedSlot039() = 0;
    virtual void unusedSlot040() = 0;
    virtual void unusedSlot041() = 0;
    virtual void unusedSlot042() = 0;
    virtual void unusedSlot043() = 0;
    virtual void unusedSlot044() = 0;
    virtual void unusedSlot045() = 0;
    virtual void unusedSlot046() = 0;
    virtual void unusedSlot047() = 0;
    virtual void unusedSlot048() = 0;
    virtual void unusedSlot049() = 0;
    virtual void unusedSlot050() = 0;
    virtual void unusedSlot051() = 0;
    virtual void unusedSlot052() = 0;
    virtual void unusedSlot053() = 0;
    virtual void unusedSlot054() = 0;
    virtual void unusedSlot055() = 0;
    virtual void unusedSlot056() = 0;
    virtual void unusedSlot057() = 0;
    virtual void unusedSlot058() = 0;
    virtual void unusedSlot059() = 0;
    virtual void unusedSlot060() = 0;
    virtual void unusedSlot061() = 0;
    virtual void unusedSlot062() = 0;
    virtual void unusedSlot063() = 0;
    virtual void unusedSlot064() = 0;
    virtual void unusedSlot065() = 0;
    virtual void unusedSlot066() = 0;
    virtual void unusedSlot067() = 0;
    virtual void unusedSlot068() = 0;
    virtual void unusedSlot069() = 0;
    virtual void unusedSlot070() = 0;
    virtual void unusedSlot071() = 0;
    virtual void unusedSlot072() = 0;
    virtual void unusedSlot073() = 0;
    virtual void unusedSlot074() = 0;
    virtual void unusedSlot075() = 0;
    virtual void unusedSlot076() = 0;
    virtual void unusedSlot077() = 0;
    virtual void unusedSlot078() = 0;
    virtual void unusedSlot079() = 0;
    virtual void unusedSlot080() = 0;
    virtual void unusedSlot081() = 0;
    virtual void unusedSlot082() = 0;
    virtual void unusedSlot083() = 0;
    virtual void unusedSlot084() = 0;
    virtual void unusedSlot085() = 0;
    virtual void unusedSlot086() = 0;
    virtual void unusedSlot087() = 0;
    virtual void unusedSlot088() = 0;
    virtual void unusedSlot089() = 0;
    virtual void unusedSlot090() = 0;
    virtual void unusedSlot091() = 0;
    virtual void unusedSlot092() = 0;
    virtual void unusedSlot093() = 0;
    virtual void unusedSlot094() = 0;
    virtual void unusedSlot095() = 0;
    virtual void unusedSlot096() = 0;
    virtual void unusedSlot097() = 0;
    virtual void unusedSlot098() = 0;
    virtual void unusedSlot099() = 0;
    virtual void unusedSlot100() = 0;
    virtual void unusedSlot101() = 0;
    virtual void unusedSlot102() = 0;
    virtual void unusedSlot103() = 0;
    virtual void unusedSlot104() = 0;
    virtual void unusedSlot105() = 0;
    virtual void unusedSlot106() = 0;
    virtual void unusedSlot107() = 0;
    virtual void unusedSlot108() = 0;
    virtual void unusedSlot109() = 0;
    virtual void unusedSlot110() = 0;
    virtual void unusedSlot111() = 0;
    virtual void unusedSlot112() = 0;
    virtual void unusedSlot113() = 0;
    virtual void unusedSlot114() = 0;
    virtual void unusedSlot115() = 0;
    virtual void unusedSlot116() = 0;
    virtual void unusedSlot117() = 0;
    virtual void unusedSlot118() = 0;
    virtual void unusedSlot119() = 0;
    virtual void unusedSlot120() = 0;
    virtual void unusedSlot121() = 0;
    virtual void unusedSlot122() = 0;
    virtual void unusedSlot123() = 0;
    virtual void unusedSlot124() = 0;
    virtual void unusedSlot125() = 0;
    virtual void unusedSlot126() = 0;
    virtual void unusedSlot127() = 0;
    virtual void unusedSlot128() = 0;
    virtual void unusedSlot129() = 0;
    virtual void unusedSlot130() = 0;
    virtual void unusedSlot131() = 0;
    virtual void unusedSlot132() = 0;
    virtual void unusedSlot133() = 0;
    virtual void unusedSlot134() = 0;
    virtual void unusedSlot135() = 0;
    virtual void unusedSlot136() = 0;
    virtual void unusedSlot137() = 0;
    virtual void unusedSlot138() = 0;
    virtual void unusedSlot139() = 0;
    virtual void unusedSlot140() = 0;
    virtual void unusedSlot141() = 0;
    virtual void unusedSlot142() = 0;
    virtual void unusedSlot143() = 0;
    virtual void unusedSlot144() = 0;
    virtual void unusedSlot145() = 0;
    virtual void unusedSlot146() = 0;
    virtual void unusedSlot147() = 0;
    virtual void unusedSlot148() = 0;
    virtual void unusedSlot149() = 0;
    virtual void unusedSlot150() = 0;
    virtual void unusedSlot151() = 0;
    virtual void unusedSlot152() = 0;
    virtual void unusedSlot153() = 0;
    virtual void unusedSlot154() = 0;
    virtual void unusedSlot155() = 0;
    virtual void unusedSlot156() = 0;
    virtual void unusedSlot157() = 0;
    virtual void unusedSlot158() = 0;
    virtual void unusedSlot159() = 0;
    virtual void unusedSlot160() = 0;
    virtual void unusedSlot161() = 0;
    virtual void unusedSlot162() = 0;
    virtual void unusedSlot163() = 0;
    virtual void unusedSlot164() = 0;
    virtual void unusedSlot165() = 0;
    virtual void unusedSlot166() = 0;
    virtual void unusedSlot167() = 0;
    virtual void unusedSlot168() = 0;
    virtual void unusedSlot169() = 0;
    virtual void unusedSlot170() = 0;
    virtual void unusedSlot171() = 0;
    virtual void unusedSlot172() = 0;
    virtual void unusedSlot173() = 0;
    virtual void unusedSlot174() = 0;
    virtual void unusedSlot175() = 0;
    virtual void unusedSlot176() = 0;
    virtual void unusedSlot177() = 0;
    virtual void unusedSlot178() = 0;
    virtual void unusedSlot179() = 0;
    virtual void unusedSlot180() = 0;
    virtual void unusedSlot181() = 0;
    virtual void unusedSlot182() = 0;
    virtual void unusedSlot183() = 0;
    virtual void unusedSlot184() = 0;
    virtual void unusedSlot185() = 0;
    virtual void unusedSlot186() = 0;
    virtual void unusedSlot187() = 0;
    virtual void unusedSlot188() = 0;
    virtual void unusedSlot189() = 0;
    virtual void unusedSlot190() = 0;
    virtual void unusedSlot191() = 0;
    virtual void unusedSlot192() = 0;
    virtual void unusedSlot193() = 0;
    virtual void unusedSlot194() = 0;
    virtual void unusedSlot195() = 0;
    virtual void unusedSlot196() = 0;
    virtual void unusedSlot197() = 0;
    virtual void unusedSlot198() = 0;
    virtual void unusedSlot199() = 0;
    virtual void unusedSlot200() = 0;
    virtual void unusedSlot201() = 0;
    virtual void unusedSlot202() = 0;
    virtual void unusedSlot203() = 0;
    virtual void unusedSlot204() = 0;
    virtual void unusedSlot205() = 0;
    virtual void unusedSlot206() = 0;
    virtual void unusedSlot207() = 0;
    virtual void unusedSlot208() = 0;
    virtual void unusedSlot209() = 0;
    virtual void unusedSlot210() = 0;
    virtual void unusedSlot211() = 0;
    virtual void unusedSlot212() = 0;
    virtual void unusedSlot213() = 0;
    virtual void unusedSlot214() = 0;
    virtual void unusedSlot215() = 0;
    virtual void unusedSlot216() = 0;
    virtual void unusedSlot217() = 0;
    virtual void unusedSlot218() = 0;
    virtual void unusedSlot219() = 0;
    virtual void unusedSlot220() = 0;
    virtual void unusedSlot221() = 0;
    virtual void unusedSlot222() = 0;
    virtual void unusedSlot223() = 0;
    virtual void unusedSlot224() = 0;
    virtual void unusedSlot225() = 0;
    virtual void unusedSlot226() = 0;
    virtual void unusedSlot227() = 0;
    virtual void unusedSlot228() = 0;
    virtual void unusedSlot229() = 0;
    virtual void unusedSlot230() = 0;
    virtual void unusedSlot231() = 0;
    virtual void unusedSlot232() = 0;
    virtual void unusedSlot233() = 0;
    virtual void unusedSlot234() = 0;
    virtual void unusedSlot235() = 0;
    virtual void unusedSlot236() = 0;
    virtual void unusedSlot237() = 0;
    virtual void unusedSlot238() = 0;
    virtual void unusedSlot239() = 0;
    virtual void unusedSlot240() = 0;
    virtual void unusedSlot241() = 0;
    virtual TargetArray* GetHostileTargets() = 0;
    char padToHandleRef[0x18];
    HandleRefObject ref;
    bool GetHostileToActor(Actor* other);
};

template <class T> class NiPointer {
public:
    NiPointer() : ptr(0)  {}
    T* ptr;
    T* mirror;
};

inline void ReleaseActor(Actor* pTarget)
{
    HandleRefObject* ref = &pTarget->ref;
    const long previous = _InterlockedExchangeAdd(&ref->refCount, -1) - 1;
    if ((previous & 0x3ff) == 0)
        ((void (*)(HandleRefObject*))ref->vptr[1])(ref);
}

template <class T, class M> class BSPointerHandleManagerInterface {
public:
    __declspec(noalias) static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& handle, NiPointer<T>& out);
};

struct TargetEntry {
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > handle;
    char pad[0xd0 - 4];
};

struct TargetArray {
    char pad0[8];
    TargetEntry* entries;
    char pad1[8];
    uint32_t count;
};

class CombatManager {
public:
    bool GetHostileToActorsTargets(Actor* apActor, Actor* apAttacker);
};

bool CombatManager::GetHostileToActorsTargets(Actor* apActor, Actor* apAttacker)
{
    TargetArray* targets = apAttacker->GetHostileTargets();
    if (!targets || !apActor)
        return false;

    const uint32_t count = targets->count;
    uint32_t i = 0;
    Actor* pTarget = 0;
    uintptr_t offset;
    if (count) {
        offset = 0;
        do {
            BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > handle = *(BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> >*)((char*)targets->entries + offset);
            NiPointer<Actor> sptarget;
            BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(handle, sptarget);
            pTarget = sptarget.ptr;
            sptarget.mirror = pTarget;
            if (pTarget) {
                if (apActor->GetHostileToActor(pTarget)) {
                    ReleaseActor(pTarget);
                    return true;
                }
                ReleaseActor(pTarget);
            }
            ++i;
            offset += 0xd0;
        } while (i < count);
    }
    return false;
}
}   // namespace f4m_141085440

// @f4 0x141085550
// CombatManager::NotifyCombatGroupAddedTarget   combatmanager.cpp:608
namespace f4m_141085560 {
void CombatManager_TargetLocalActor(void*, void*, void*);

void CombatManager_NotifyCombatGroupAddedTarget(void* apArg1, void* apArg2, void* apArg3)
{
    CombatManager_TargetLocalActor(apArg1, apArg3, apArg2);
}
}   // namespace f4m_141085560

// @f4 0x141085570
// CombatManager::NotifyCombatGroupRemovedTarget   combatmanager.cpp:616
namespace f4m_141085580 {
void CombatManager_UntargetLocalActor(void*, void*, void*);

void CombatManager_NotifyCombatGroupRemovedTarget(void* apArg1, void* apArg2, void* apArg3)
{
    CombatManager_UntargetLocalActor(apArg1, apArg3, apArg2);
}
}   // namespace f4m_141085580

// @f4 0x141085590
// CombatManager::NotifyCombatGroupAddedMember   combatmanager.cpp:624
namespace f4m_1410855a0 {
extern void CombatManager_AddLocalActor(void* object, void* value);

struct CountedDispatcher {
    uint64_t field_0x00;
    uint64_t field_0x08;
    uint64_t field_0x10;
    uint64_t field_0x18;
    uint64_t field_0x20;
    uint64_t field_0x28;
    uint64_t field_0x30;
    uint64_t field_0x38;
    uint64_t field_0x40;
    uint64_t field_0x48;
    uint32_t field_0x50;
    uint32_t callCount;
};

// Forwards the value to the dispatch helper, then counts the call on the object.
void CombatManager_NotifyCombatGroupAddedMember(CountedDispatcher* dispatcher, void* context, void* value)
{
    CombatManager_AddLocalActor(dispatcher, value);
    ++dispatcher->callCount;
}
}   // namespace f4m_1410855a0

// @f4 0x1410855b0
// CombatManager::NotifyCombatGroupRemovedMember   combatmanager.cpp:633
namespace f4m_1410855c0 {
struct UnknownRecord
{
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
    int unk14;
    int unk18;
    int unk1c;
    int unk20;
    int unk24;
    int unk28;
    int unk2c;
    int unk30;
    int unk34;
    int unk38;
    int unk3c;
    int unk40;
    int unk44;
    int unk48;
    int unk4c;
    int unk50;
    int unk54;
};
void CombatManager_NotifyCombatGroupRemovedMember(UnknownRecord* record)
{
    --record->unk54;
}
}   // namespace f4m_1410855c0

// @f4 0x141086d80
// CombatManager::EndLoadGame   combatmanager.cpp:1421
namespace f4m_141086d90 {
extern void* DAT_145ad73f0;
void CombatCoverMap_ValidateCoverEdges(void*);

void CombatManager_EndLoadGame()
{
    CombatCoverMap_ValidateCoverEdges(DAT_145ad73f0);
}
}   // namespace f4m_141086d90

// @f4 0x141086f00
// CombatManager::CreateCombatGroup   combatmanager.cpp:298
namespace f4m_141086f10 {
// src: PC_PDB_2019 0x141086f10
// CombatGroup* CombatManager::CreateCombatGroup() (Game/AI/Combat/CombatManager.cpp): in the combat memory context and
// under the manager's write lock, builds a new combat group with the next group id and stores it in the first free
// slot of the group array.

extern char DAT_1438cc980[];          // the memory manager's storage
extern unsigned int DAT_1438cce00;    // its initialisation fence

// The thread's current memory context id (a field of the thread-local block).
extern __declspec(thread) uint32_t etMemContextS;

// src: PC_PDB_2019 (MemoryManager)
class MemoryManager
{
public:
    static MemoryManager& GetSingleton()
    {
        if (DAT_1438cce00 != 2)
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return *(MemoryManager*)DAT_1438cc980;
    }

    void* Allocate(size_t aSize, unsigned int aAlignment, bool abAligned) throw();

protected:
    static void UpdateInitState(char* apBuffer, unsigned int* apFence) throw();
};

// Sets the thread's memory context for a scope.  Reasoned name.
struct MemoryContextScope
{
    MemoryContextScope(uint32_t context) : saved(etMemContextS) { etMemContextS = context; }
    ~MemoryContextScope() { etMemContextS = saved; }

    uint32_t saved;
};

// src: PC_PDB_2019 (BSReadWriteLock, reduced to what this function uses)
class BSReadWriteLock
{
public:
    void LockForWrite() throw();
    void UnlockWrite() throw();

    uint32_t uiWriterThread;   // 00
    uint32_t uiLockCount;      // 04
};

// src: PC_PDB_2019 (BSAutoWriteLock)
class BSAutoWriteLock
{
public:
    BSAutoWriteLock(BSReadWriteLock* apLock) : pLock(apLock) { pLock->LockForWrite(); }
    ~BSAutoWriteLock()
    {
        if (pLock)
            pLock->UnlockWrite();
    }

    BSReadWriteLock* pLock;
};

// src: PC_PDB_2019 (CombatGroup, reduced)
class CombatGroup
{
public:
    CombatGroup(uint32_t auiGroupID) throw();

    void* operator new(size_t aSize) { return MemoryManager::GetSingleton().Allocate(aSize, 0, false); }

    uint32_t uiGroupID;      // 00
    uint32_t uiGroupIndex;   // 04
    char unk08[0x128 - 0x08];
};

// NiTArray<CombatGroup*>::AddFirstEmpty (shared symbol map name)
struct SlotTable;
int SlotTable_Insert(SlotTable* apTable, void* const& arItem) throw();

// src: PC_PDB_2019 (CombatManager, reduced)
class CombatManager
{
public:
    CombatGroup* CreateCombatGroup();

    void* vtable;                    // 00
    char CombatGroupArray[0x28];     // 08 NiTArray<CombatGroup*>
    BSReadWriteLock GroupLock;       // 30
    char unk38[0x58 - 0x38];
    uint32_t uiNextGroupID;          // 58
};

CombatGroup* CombatManager::CreateCombatGroup()
{
    MemoryContextScope context(0x71);
    BSAutoWriteLock lock(&GroupLock);
    void* pItem = new CombatGroup(uiNextGroupID++);
    CombatGroup* pGroup = (CombatGroup*)pItem;
    pGroup->uiGroupIndex = SlotTable_Insert((SlotTable*)CombatGroupArray, pItem);
    return pGroup;
}
}   // namespace f4m_141086f10

// @f4 0x1410871b0
// <lambda_8be06e800963276701c5c8ec62c51ea0>::operator()   combatpathingrequest.h:70
namespace f4m_1410871c0 {
struct Node_1410871c0
{
    uint8_t unk00;
    uint8_t unk01;
    uint8_t type;
    uint8_t flags;
};

typedef bool (*MatchFunc)(Node_1410871c0* a_node, Node_1410871c0* a_other);

extern MatchFunc** CombatMathUtilities_pCheckIntersectionFunctionArray;

struct NodeRef_1410871c0
{
    Node_1410871c0* node;
};

uint32_t lambda_8be06e80_op_call(NodeRef_1410871c0* a_this, Node_1410871c0* a_node)
{
    if ((a_node->flags & 0x80) ||
        CombatMathUtilities_pCheckIntersectionFunctionArray[a_node->type][a_this->node->type](a_node, a_this->node) != (bool)(a_node->flags & 1))
    {
        return 1;
    }
    return 0;
}
}   // namespace f4m_1410871c0

// @f4 0x141087220
// <lambda_21fb3a70cac74f8cbb40f8361d33f472>::operator()   combatpathingrequest.h:71
namespace f4m_141087230 {
struct ConditionOperand
{
    uint16_t identifier;
    uint8_t type;
    uint8_t flags;
};

struct ConditionContext
{
    const ConditionOperand* operand;
};

typedef bool (*ConditionTest)(const ConditionOperand* condition, const ConditionOperand* operand);
extern const ConditionTest* const* CombatMathUtilities_pCheckIntersectionFunctionArray;

int32_t lambda_21fb3a70_op_call(const ConditionContext* context, const ConditionOperand* condition)
{
    if (!(condition->flags & 0x80))
    {
        const ConditionOperand* operand = context->operand;
        const bool result = CombatMathUtilities_pCheckIntersectionFunctionArray[condition->type][operand->type](condition, operand);
        const bool expected = (condition->flags & 1) != 0;
        if (result == expected)
        {
            return 0;
        }
    }
    return 1;
}
}   // namespace f4m_141087230

// @f4 0x141087290
// <lambda_b82d937864c8563f33c57bfc172cc183>::operator()   combatpathingrequest.h:72
namespace f4m_1410872a0 {
typedef bool (*FUN_1410872a0_Test)(unsigned char* item, unsigned char* other);

extern FUN_1410872a0_Test** CombatMathUtilities_pCheckIntersectionFunctionArray;

int lambda_b82d9378_op_call(unsigned char** owner, unsigned char* item)
{
    if (item[3] & 0x80)
    {
        unsigned char* other = *owner;
        bool result = CombatMathUtilities_pCheckIntersectionFunctionArray[item[2]][other[2]](item, other);
        if (result != (unsigned char)(item[3] & 1))
            return 0;
    }
    return 1;
}
}   // namespace f4m_1410872a0

// @f4 0x141087300
// <lambda_886dc15088ed76f1c320d701fde22d2f>::operator()   aiprocess.h:1380
namespace f4m_141087310 {
void BSTArray_Add_2(void* target);

int32_t lambda_886dc150_op_call(void** owner)
{
    BSTArray_Add_2(*owner);
    return true;
}
}   // namespace f4m_141087310

// @f4 0x141087330
// <lambda_ff79ab10ea6670fb46367e3b0a3386a2>::operator()   aiprocess.h:1395
namespace f4m_141087340 {
void BSTArray_Add_3(void* target);

int32_t lambda_ff79ab10_op_call(void** owner)
{
    BSTArray_Add_3(*owner);
    return true;
}
}   // namespace f4m_141087340

// @f4 0x1410873d0
// <lambda_0170166f66625993824ea469211ba454>::operator()   combatmanager.cpp:271
namespace f4m_1410873e0 {
struct Local8;
struct Object;
struct Result0;

struct Local8
{
	char pad00[0x8];
};

struct Object
{
	unsigned __int64 u0;
};

struct Result0
{
	unsigned int u0;
};

Result0* Actor_GetActorHandle(unsigned __int64, void*);
void CombatUpdateJob();
void BSJobs_JobList_AddJob(unsigned __int64, void*, unsigned int, unsigned int);

unsigned int lambda_0170166f_op_call(Object* apThis, unsigned __int64 auiArg1)
{
	Local8 kLocal8;
	Result0* r0 = Actor_GetActorHandle(auiArg1, &kLocal8);
	BSJobs_JobList_AddJob(apThis->u0, CombatUpdateJob, r0->u0, 0);
	return 1;
}
}   // namespace f4m_1410873e0

// @f4 0x141087410
// CalculatePlayerCombatStrength   combatmanager.cpp:643
namespace f4m_141087420 {
class CombatGroup {
};

struct MemberStrengthCapture {
    const bool& rbDetectedOnly;
    float& rfTotalMemberHealth;
    float& rfGroupCombatStrength;
    float& rfPlayerCombatStrength;

    MemberStrengthCapture(const bool& arbDetectedOnly,
                          float& arfTotalMemberHealth,
                          float& arfGroupCombatStrength,
                          float& arfPlayerCombatStrength)
        : rbDetectedOnly(arbDetectedOnly),
          rfTotalMemberHealth(arfTotalMemberHealth),
          rfGroupCombatStrength(arfGroupCombatStrength),
          rfPlayerCombatStrength(arfPlayerCombatStrength) {}
};

extern void CombatGroup_ForEachMemberT(CombatGroup* apCombatGroup,
                          const MemberStrengthCapture& arFunctor,
                          bool abFlag);

// src: PC_PDB_2019 0x141087420
void CalculatePlayerCombatStrength(CombatGroup* apCombatGroup,
                                   float& arfPlayerCombatStrength,
                                   float& arfGroupCombatStrength,
                                   bool abDetectedOnly) {
    float ftotalMemberHealth = 0.0f;
    CombatGroup_ForEachMemberT(apCombatGroup,
                  MemberStrengthCapture(abDetectedOnly,
                                        ftotalMemberHealth,
                                        arfGroupCombatStrength,
                                        arfPlayerCombatStrength),
                  false);
    arfPlayerCombatStrength =
        (ftotalMemberHealth > 0.0f) ? (arfPlayerCombatStrength / ftotalMemberHealth) : 0.0f;
}
}   // namespace f4m_141087420

// @f4 0x1410874b0
// <lambda_f5130914b85e2d6b857f944847d67ac5>::operator()   combatmanager.cpp:647
namespace f4m_1410874c0 {
struct Object;
struct Type1_0;
struct Type2_8;
struct Type3_10;
struct Type4_18;

struct Object
{
	Type1_0* p0;
	Type2_8* p8;
	Type3_10* p10;
	Type4_18* p18;
};

struct Type1_0
{
	unsigned char u0;
};

struct Type2_8
{
	float f0;
};

struct Type3_10
{
	float f0;
};

struct Type4_18
{
	float f0;
};

extern unsigned __int64 pPlayer;
unsigned char Actor_IsFleeing(unsigned __int64);
unsigned int Actor_RequestDetectionLevel(unsigned __int64, unsigned __int64, unsigned int);
float TESObjectREFR_GetHealth(unsigned __int64);
float Actor_CalculateCombatStrength(unsigned __int64, unsigned __int64);

unsigned int lambda_f5130914_op_call(Object* apThis, unsigned __int64 auiArg1)
{
	unsigned char r0 = Actor_IsFleeing(auiArg1);
	if ((unsigned char)r0)
	{
	return 1;
	}
	if (apThis->p0->u0)
	{
	unsigned int r1 = Actor_RequestDetectionLevel(pPlayer, auiArg1, 3);
	if ((int)((unsigned int)r1) <= 0)
	{
	return 1;
	}
	}
	float r2 = TESObjectREFR_GetHealth(auiArg1);
	Type3_10* v0 = (Type3_10*)apThis->p10;
	float v1 = r2 + apThis->p8->f0;
	apThis->p8->f0 = v1;
	float r3 = Actor_CalculateCombatStrength(auiArg1, pPlayer);
	float v2 = r3 + v0->f0;
	v0->f0 = v2;
	Type4_18* v3 = (Type4_18*)apThis->p18;
	float r4 = Actor_CalculateCombatStrength(pPlayer, auiArg1);
	float v4 = (r4 * r2) + v3->f0;
	v3->f0 = v4;
	return 1;
}
}   // namespace f4m_1410874c0

// @f4 0x141087570
// <lambda_92949aaf4739d17d87c5d31b2909f0a5>::operator()   combatmanager.cpp:1157
namespace f4m_141087580 {
extern "C" int Actor_RequestDetectionLevel(void* manager, void* arg, uint32_t kind);
extern "C" uint8_t pPlayer[];

// src: reasoned name
int lambda_92949aaf_op_call(void* unused, void* arg)
{
    return Actor_RequestDetectionLevel(*(void**)pPlayer, arg, 3) <= 0;
}
}   // namespace f4m_141087580

// @f4 0x1410875a0
// <lambda_92949aaf4739d17d87c5d31b2909f0a5>::<helper_func_cdecl>   combatmanager.cpp:1157
namespace f4m_1410875b0 {
// The engine's global player object.  src: reasoned name
extern "C" void* pPlayer;

// Queries the player for the argument.  src: reasoned name
extern "C" int Actor_RequestDetectionLevel(void* aPlayer, void* aArg, int aMode);

// Reports whether the query result is non-positive.
// src: reasoned name
int lambda_92949aaf(void* a1)
{
    int result = Actor_RequestDetectionLevel(pPlayer, a1, 3);
    return result <= 0;
}
}   // namespace f4m_1410875b0

// @f4 0x1410876a0
// <lambda_b2916fbf3f4d12232e6bbb765872b71c>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1410876b0 {
extern unsigned char* DAT_1438ccfd0;
void BSResource_Streamer_RescheduleEntry_2(void* apList, void* apObject, unsigned int auiValue);

bool lambda_b2916fbf_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_2(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_1410876b0

// @f4 0x141087720
// <lambda_a5668fb54a5ef02501ea7ecfecf66705>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_141087730 {
extern unsigned char* DAT_1438ccfd8;
void BSResource_Streamer_RescheduleEntry_3(void* apList, void* apObject, unsigned int auiValue);

bool lambda_a5668fb5_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_3(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_141087730

// @f4 0x1410877b0
// <lambda_339f74ddcabf07e842442a1524761dfc>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1410877c0 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry1410877c0 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager1410877c0 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager1410877c0* DAT_1438ccfd0;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, Entry1410877c0* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool lambda_339f74dd_op_call(void* context, Entry1410877c0** item)
{
    EntryManager1410877c0* manager = DAT_1438ccfd0;
    Entry1410877c0* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry_2(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_1410877c0

// @f4 0x141087800
// <lambda_339f74ddcabf07e842442a1524761dfc>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_141087810 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_339f74dd(ManagedObject* const& object)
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
}   // namespace f4m_141087810

// @f4 0x141087880
// <lambda_df1d3b1307406219a4ae7725c174213f>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_141087890 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_df1d3b13_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_141087890

// @f4 0x1410878a0
// <lambda_df1d3b1307406219a4ae7725c174213f>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1410878b0 {
// The engine-wide object the registration is sent to.
extern void* DAT_1438ccfd8;

void BSResource_EntryDB_Force(void* registry, void* item);

// Registers the caller's object with the engine-wide registry and reports success.
bool lambda_df1d3b13(void* item)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_1410878b0

// @f4 0x141087910
// <lambda_800a92e03f244210aa1e8f98544fb7f8>::operator()   aiprocess.h:1441
namespace f4m_141087920 {
// src: modding community (TESForm_141087920, formType at 0x1A)
struct TESForm_141087920
{
    uint64_t vtable;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t unk14;
    uint16_t unk18;
    uint8_t formType;
};

void BSTArray_Add_2(void* array, TESForm_141087920* const& form);

struct FormTypeFilter_141087920
{
    const uint8_t* formType;
    void** array;
};

uint32_t lambda_800a92e0_op_call(const FormTypeFilter_141087920* filter, TESForm_141087920* const& form)
{
    if (form->formType == *filter->formType)
    {
        BSTArray_Add_2(*filter->array, form);
    }
    return 1;
}
}   // namespace f4m_141087920

// @f4 0x141087950
// <lambda_36575a21edf783c2c356066fe06c48b5>::operator()   aiprocess.h:1453
namespace f4m_141087960 {
void BSTArray_Add_3(void* apArg1);

int lambda_36575a21_op_call(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    BSTArray_Add_3(apArg1);
    return 1;
}
}   // namespace f4m_141087960

// @f4 0x141087990
// <lambda_7c2ea3d2c80ff131416954625bcd695c>::operator()   aiprocess.h:1441
namespace f4m_1410879a0 {
struct Form_1410879a0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint16_t unk18;
    uint8_t formType;
};

struct Collector_1410879a0
{
    void* unk00;
};

void BSTArray_Add_3(void* collector, Form_1410879a0** form);

struct Functor_1410879a0
{
    const uint8_t* formType;
    Collector_1410879a0** collector;

    uint32_t operator()(Form_1410879a0** form) const
    {
        if ((*form)->formType == *formType)
            BSTArray_Add_3((*collector)->unk00, form);
        return 1;
    }
};

uint32_t lambda_7c2ea3d2_op_call(Functor_1410879a0* self, Form_1410879a0** form)
{
    return (*self)(form);
}
}   // namespace f4m_1410879a0

// @f4 0x141087af0
// BSTScatterTableKernel<BSTScatterTableTraits<BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >,__int64,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSPointerHandle<Actor,BSUntype   bstscattertable.h:606
namespace f4m_141087b00 {
struct ScatterTableEntry141087b00
{
    uint32_t key;
    uint64_t value;
    ScatterTableEntry141087b00* next;
};

struct ScatterTable141087b00
{
    uint32_t pad00;
    uint32_t capacity;
    uint32_t free;
    uint32_t good;
    ScatterTableEntry141087b00* sentinel;
};

// src: reasoned name (BSTScatterTable remove: finds the key in its bucket chain and unlinks it)
bool ScatterTable_Remove_141087b00(ScatterTable141087b00* table, ScatterTableEntry141087b00* entries, uint32_t hash, const uint32_t* key)
{
    bool removed = false;
    if (entries) {
        ScatterTableEntry141087b00* entry = &entries[hash & (table->capacity - 1)];
        if (entry->next) {
            ScatterTableEntry141087b00* previous = 0;
            do {
                if (entry->key == *key) {
                    removed = true;
                    ScatterTableEntry141087b00* next = entry->next;
                    if (next == table->sentinel) {
                        if (previous)
                            previous->next = table->sentinel;
                        entry->next = 0;
                    } else {
                        entry->next = 0;
                        memcpy_s(entry, sizeof(*entry), next, sizeof(*entry));
                        next->next = 0;
                    }
                    ++table->free;
                } else {
                    previous = entry;
                    entry = entry->next;
                }
            } while (!removed && entry != table->sentinel);
        }
    }
    return removed;
}
}   // namespace f4m_141087b00

// @f4 0x141087c40
// CombatManager::ForEachCombatant<<lambda_0170166f66625993824ea469211ba454> >   combatmanager.h:158
namespace f4m_141087c50 {
struct vc0 {
    virtual void s0();
    virtual void s1();
};

struct PairHolder
{
    __int64 found;
    __int64 copy;
};

extern void CombatUpdateJob(void*);
void BSPointerHandleManagerInterface_GetSmartPointer(__int64, __int64);
__int64 Actor_GetActorHandle(__int64, __int64);
int BSJobs_JobList_AddJob(__int64, void (*)(void*), int, int);

static inline int64_t GetSmartPointer(uint32_t handle)
{
    PairHolder holder;
    holder.found = 0;
    BSPointerHandleManagerInterface_GetSmartPointer((__int64)&handle, (__int64)&holder.found);
    int64_t spmember = holder.found;
    holder.copy = spmember;
    return spmember;
}

int CombatManager_ForEachCombatant(__int64 a0, __int64 a1)
{
    __int64 v1008;
    unsigned int v1011;
    __int64 v1012;
    __int64 v1013;
    __int64 v1014;
    unsigned int v1015;
    __int64 v1016;
    __int64 v1018;
    __int64 v1019;
    unsigned int v1020;
    int v_lh0;
    __int64 v1035;
    __int64 v1036;
    __int64 v1037;
    __int64 v1042;
    __int64 v1051;
    unsigned int v1053;
    unsigned int v1054;
    __int64 v1068;
    unsigned int v1071;
    unsigned int v1086;
    unsigned int v1090;
    __int64 v_lh2;
    __int64 t4;
    __int64 t14;
    unsigned int t16;
    v1008 = (unsigned int)((unsigned int)0);
    v1011 = (unsigned int)((unsigned int)(v1008));
    if ((unsigned short)(v1008) < (unsigned short)*(unsigned short*)((char*)((__int64)(a0)) + 26)) {
        do {
            v1012 = (__int64)(*(__int64*)((char*)(a0) + 16));
            v1013 = (unsigned int)(v1011);
            v1014 = (__int64)(*(__int64*)((char*)(v1012) + (v1013)*8));
            if (v1014 != (__int64)0) {
                v1015 = (unsigned int)((unsigned int)(v1008));
                if ((unsigned int)*(int*)((char*)(v1014) + 48) > v1015) {
                    do {
                        v1016 = (unsigned int)(v1015);
                        t4 = (__int64)(v1016 << (int)1);
                        v1018 = (__int64)(v1016 + t4);
                        v1019 = (__int64)(*(__int64*)((char*)(v1014) + 32));
                        v1020 = (unsigned int)(*(int*)((char*)(v1019) + (v1018)*8));
                        v_lh0 = (int)(v1020);
                        v1035 = GetSmartPointer((uint32_t)v_lh0);
                        if (v1035 != (__int64)0) {
                            v1036 = (__int64)((__int64)&v_lh2);
                            v1037 = (__int64)(v1035);
                            v1042 = (__int64)Actor_GetActorHandle((__int64)(v1037), (__int64)(v1036));
                            v1051 = (__int64)(*(__int64*)((char*)(a1)));
                            v1053 = (unsigned int)(*(int*)((char*)(v1042)));
                            v1054 = (unsigned int)((unsigned int)0);
                            BSJobs_JobList_AddJob((__int64)(v1051), CombatUpdateJob, (int)((int)(v1053)), (int)((int)(v1054)));
                            v1068 = (__int64)(v1035 + (__int64)32);
                            t14 = (__int64)((__int64)&*(int*)((char*)(v1068) + 8));
                            v1071 = (int)_InterlockedDecrement((long*)(t14));
                            t16 = (unsigned int)(v1071 & (unsigned int)1023);
                            if (t16 == (unsigned int)0) {
                                (*(__int64*)((char*)(v1068)));
                                ((vc0*)(v1068))->s1();
                            }
                        }
                        v1015 = (unsigned int)(v1015 + (unsigned int)1);
                    } while (v1015 < (unsigned int)*(int*)((char*)(v1014) + 48));
                }
            }
            v1086 = (unsigned int)(*(unsigned short*)((char*)(a0) + 26));
            v1011 = (unsigned int)(v1011 + (unsigned int)1);
        } while (v1011 < v1086);
    }
    v1090 = (unsigned int)((int)1);
    return (int)((int)(v1090));
}
}   // namespace f4m_141087c50

// @f4 0x141087d50
// CombatManager::ForEachCombatant<<lambda_9b696e3c1b3dc301a6a8ff6b851e5d48> >   combatmanager.h:158
namespace f4m_141087d60 {
struct vc0 {
    virtual void s0();
    virtual void s1();
};

struct PairHolder
{
    __int64 found; // +0x0
    __int64 copy; // +0x8
};

int BSPointerHandleManagerInterface_GetSmartPointer(__int64, __int64);

static inline int64_t GetSmartPointer(uint32_t handle)
{
    PairHolder holder;
    holder.found = 0;
    BSPointerHandleManagerInterface_GetSmartPointer((__int64)&handle, (__int64)&holder.found);
    int64_t spmember = holder.found;
    holder.copy = spmember;
    return spmember;
}

int CombatManager_ForEachCombatant_2(__int64 a0)
{
    __int64 v1007;
    __int64 v1008;
    unsigned int v1009;
    __int64 v1010;
    __int64 v1011;
    __int64 v1012;
    unsigned int v1013;
    __int64 v1014;
    __int64 v1016;
    __int64 v1017;
    unsigned int v1018;
    int v_lh0;
    __int64 v1024;
    __int64 v1033;
    __int64 v1034;
    unsigned int v1035;
    unsigned int v1037;
    __int64 v1038;
    unsigned int v1052;
    unsigned int v1055;
    __int64 t4;
    __int64 t8;
    unsigned int t10;
    v1007 = (unsigned int)((unsigned int)0);
    v1008 = (__int64)((__int64)(a0));
    v1009 = (unsigned int)((unsigned int)(v1007));
    if ((unsigned short)(v1007) < (unsigned short)*(unsigned short*)((char*)((__int64)(a0)) + 26)) {
        do {
            v1010 = (__int64)(*(__int64*)((char*)(v1008) + 16));
            v1011 = (unsigned int)(v1009);
            v1012 = (__int64)(*(__int64*)((char*)(v1010) + (v1011)*8));
            if (v1012 != (__int64)0) {
                v1013 = (unsigned int)((unsigned int)(v1007));
                if ((unsigned int)*(int*)((char*)(v1012) + 48) > v1013) {
                    do {
                        v1014 = (unsigned int)(v1013);
                        t4 = (__int64)(v1014 << (int)1);
                        v1016 = (__int64)(v1014 + t4);
                        v1017 = (__int64)(*(__int64*)((char*)(v1012) + 32));
                        v1018 = (unsigned int)(*(int*)((char*)(v1017) + (v1016)*8));
                        v_lh0 = (int)(v1018);
                        v1024 = GetSmartPointer((uint32_t)v_lh0);
                        v1033 = v1024;
                        if (v1033 != (__int64)0) {
                            v1034 = (__int64)(v1033 + (__int64)32);
                            v1035 = (unsigned int)((int)(-1));
                            t8 = (__int64)((__int64)&*(int*)((char*)(v1034) + 8));
                            v1037 = (int)_InterlockedDecrement((long*)(t8));
                            t10 = (unsigned int)(v1037 & (unsigned int)1023);
                            if (t10 == (unsigned int)0) {
                                v1038 = (__int64)(*(__int64*)((char*)(v1034)));
                                ((vc0*)(v1034))->s1();
                            }
                        }
                        v1013 = (unsigned int)(v1013 + (unsigned int)1);
                    } while (v1013 < (unsigned int)*(int*)((char*)(v1012) + 48));
                }
            }
            v1052 = (unsigned int)(*(unsigned short*)((char*)(v1008) + 26));
            v1009 = (unsigned int)(v1009 + (unsigned int)1);
        } while (v1009 < v1052);
    }
    v1055 = (unsigned int)((int)1);
    return (int)((int)(v1055));
}
}   // namespace f4m_141087d60

// @f4 0x141087f30
// CombatGroup::ForEachMemberT<<lambda_92949aaf4739d17d87c5d31b2909f0a5> const >   combatgroup.h:596
namespace f4m_141087f40 {
// src: PC_PDB_2019 0x141087f40

class Actor;
enum DETECTION_PRIORITY { DETECTION_HIGH = 3 };
struct BSHandleRefObject { void** m_vtable; volatile long m_refCount; };
class Actor {
public:
    uint8_t pad0[0x20];
    BSHandleRefObject m_refObject;
    uint8_t pad1[0x60];
    float m_f0x90;
    float m_f0x94;
    int RequestDetectionLevel(Actor* aIgnore, DETECTION_PRIORITY ePriority);
};

template <class T>
class __declspec(align(16)) NiPointer {
public:
    T* m_pObject;
    T* m_pSecond;
    NiPointer() : m_pObject(0) {}
    ~NiPointer() throw() {}
    operator T*() const throw() { return m_pObject; }
};

static inline void releaseActor(Actor* p) {
    BSHandleRefObject* rc = &p->m_refObject;
    long prev = _InterlockedExchangeAdd(&rc->m_refCount, -1);
    if (((prev - 1) & 0x3ff) == 0)
        ((void (*)(BSHandleRefObject*))rc->m_vtable[1])(rc);
}

struct BSPointerHandle { unsigned int m_bits; };
extern "C" {
    bool BSPointerHandleManagerInterface_GetSmartPointer(BSPointerHandle& aHandle, NiPointer<Actor>& aOut);
    int Actor_RequestDetectionLevel(Actor* aThis, Actor* aIgnore, unsigned int ePriority);
}
struct CombatMember { BSPointerHandle m_handle; uint8_t pad[0x14]; };
struct MemberArray { CombatMember* m_pData; uint8_t pad[8]; uint32_t m_uiCount; };
struct CombatGroup { uint8_t pad0[0x20]; MemberArray m_Members; };

extern "C" { extern Actor* pPlayer; }

struct ActorRef { Actor* p; };
struct ResultRef { unsigned int v; };
struct IndexRef { unsigned int v; };
struct W2 { unsigned int a; unsigned int b; };

// src: PC_PDB_2019 0x141087f40
unsigned int CombatGroup_ForEachMemberT_2(CombatGroup const* aGroup, void const* arFunctor, Actor* apIgnoreMember)
{
    W2 result = { 1, 0 };
    unsigned int i = 0;
    for (; i < aGroup->m_Members.m_uiCount; ++i)
    {
        if (result.a != 1) break;
        BSPointerHandle handle = aGroup->m_Members.m_pData[i].m_handle;
        {
            NiPointer<Actor> spmember;
            BSPointerHandleManagerInterface_GetSmartPointer(handle, spmember);
            spmember.m_pSecond = spmember.m_pObject;
            ActorRef ar = { spmember.m_pObject };
            if (ar.p)
            {
                if (ar.p != apIgnoreMember)
                {
                    int level = pPlayer->RequestDetectionLevel(ar.p, DETECTION_HIGH);
                    result.a = (level <= 0) ? 1 : 0;
                }
                releaseActor(ar.p);
            }
        }
    }
    return result.a;
}
}   // namespace f4m_141087f40

// @f4 0x141088000
// CombatGroup::ForEachMemberT<<lambda_f5130914b85e2d6b857f944847d67ac5> const >   combatgroup.h:596
namespace f4m_141088010 {
// src: PC_PDB_2019 0x141088010

class Actor;
struct BSHandleRefObject { void** m_vtable; volatile long m_refCount; };
class Actor {
public:
    uint8_t pad0[0x20];
    BSHandleRefObject m_refObject;
    uint8_t pad1[0x60];
    float m_f0x90;
    float m_f0x94;
};
template <class T>
class __declspec(align(16)) NiPointer {
public:
    T* m_pObject;
    T* m_pSecond;
    NiPointer() : m_pObject(0) {}
    ~NiPointer() throw() {}
    operator T*() const throw() { return m_pObject; }
};
static inline void releaseActor(Actor* p) throw() {
    BSHandleRefObject* rc = &p->m_refObject;
    long prev = _InterlockedExchangeAdd(&rc->m_refCount, -1);
    if (((prev - 1) & 0x3ff) == 0)
        ((void (*)(BSHandleRefObject*))rc->m_vtable[1])(rc);
}
struct BSPointerHandle { unsigned int m_bits; };
extern "C" {
    bool BSPointerHandleManagerInterface_GetSmartPointer(BSPointerHandle& aHandle, NiPointer<Actor>& aOut);
    int  lambda_f5130914_op_call(void const* aFunctor, Actor* aMember);
}
struct CombatMember {
    BSPointerHandle m_handle;
    uint8_t pad[0x14];
};
struct MemberArray {
    CombatMember* m_pData;
    uint8_t pad[8];
    uint32_t m_uiCount;
};
struct CombatGroup {
    uint8_t pad0[0x20];
    MemberArray m_Members;
};

struct ActorRef { Actor* p; };

// src: PC_PDB_2019 0x141088010
int CombatGroup_ForEachMemberT(CombatGroup const* aGroup, void const* arFunctor, Actor* apIgnoreMember)
{
    int result = 1;
    unsigned int i = 0;
    for (; i < aGroup->m_Members.m_uiCount; ++i)
    {
        if (result != 1)
            break;
        BSPointerHandle handle = aGroup->m_Members.m_pData[i].m_handle;
        {
            NiPointer<Actor> spmember;
            BSPointerHandleManagerInterface_GetSmartPointer(handle, spmember);
            spmember.m_pSecond = spmember.m_pObject;
            ActorRef ar = { spmember.m_pObject };
            if (ar.p)
            {
                if (ar.p != apIgnoreMember)
                    result = lambda_f5130914_op_call(arFunctor, ar.p);
                releaseActor(ar.p);
            }
        }
    }
    return result;
}
}   // namespace f4m_141088010

// @f4 0x1410880d0
// BSTScatterTableKernel<BSTScatterTableTraits<BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >,__int64,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSPointerHandle<Actor,BSUntype   bstscattertable.h:342
namespace f4m_1410880e0 {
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
}   // namespace f4m_1410880e0

// @f4 0x141088140
// BSTScatterTableBase<BSTScatterTableTraits<BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >,__int64,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSPointerHandle<Actor,BSUntypedP   bstscattertable.h:962
namespace f4m_141088150 {
struct Entry {
    uint32_t key;
    uint32_t field_04;
    uint64_t value;
    void* occupied;
};

struct Table {
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    uint64_t field_10;
    uint64_t field_18;
    Entry* entries;
};

extern char DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, bool flag);

// Visits every occupied entry with a callback, optionally releases the storage, and resets the counters.
void BSTScatterTableBase_KillTable(Table* table, void (*callback)(uint32_t* key, void* value), bool releaseStorage)
{
    Entry* entry = table->entries;
    if (entry) {
        uint32_t remaining = table->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (entry->occupied) {
                    uint32_t key = entry->key;
                    callback(&key, &entry->value);
                    entry->occupied = 0;
                }
                ++entry;
            } while (remaining != 0);
        }
        if (releaseStorage) {
            Entry* storage = table->entries;
            if (DAT_1438cce00 != 2)
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            MemoryManager_Deallocate(&DAT_1438cc980, storage, false);
            table->count = 0;
            table->entries = 0;
        }
    } else {
        table->count = 0;
    }
    table->field_08 = table->count;
    table->field_0c = table->count;
}
}   // namespace f4m_141088150

// @f4 0x141088200
// BSTScatterTableKernel<BSTScatterTableTraits<BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >,__int64,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSPointerHandle<Actor,BSUntype   bstscattertable.h:438
namespace f4m_141088210 {
struct ScatterEntry_1403e64e0 {
    uint32_t key;
    uint64_t value;
    ScatterEntry_1403e64e0* next;

    ScatterEntry_1403e64e0(const uint32_t& newKey, const uint64_t& newValue, ScatterEntry_1403e64e0* nextEntry)
        : key(newKey), value(newValue), next(nextEntry) {}
};

struct ScatterTable_1403e64e0;
extern ScatterEntry_1403e64e0* BSTScatterTableKernel_GetNewEntry(ScatterTable_1403e64e0* table, ScatterEntry_1403e64e0* entries);
extern void BSCRC32_GenerateCRC(uint32_t* outHash, uint32_t key, uint32_t seed);

struct ScatterTable_1403e64e0 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_1403e64e0* sentinel;

    // src: reasoned name (insert key-value entry into scatter table without growing)
    bool BSTScatterTableKernel_SetAt(ScatterEntry_1403e64e0* entries, uint32_t hash, const uint32_t* key, const uint64_t* value);
};

bool ScatterTable_1403e64e0::BSTScatterTableKernel_SetAt(ScatterEntry_1403e64e0* entries, uint32_t hash, const uint32_t* key, const uint64_t* value) {
    bool result = false;
    if (entries) {
        ScatterEntry_1403e64e0* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry_1403e64e0(*key, *value, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterEntry_1403e64e0* cur = entry;
            do {
                if (cur->key == *key) {
                    cur->value = *value;
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);

            if (!result) {
                ScatterEntry_1403e64e0* freeEntry = BSTScatterTableKernel_GetNewEntry(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC(&existingHash, entry->key, 0);
                    ScatterEntry_1403e64e0* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        new (freeEntry) ScatterEntry_1403e64e0(*key, *value, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry_1403e64e0), entry, sizeof(ScatterEntry_1403e64e0));
                        home->next = freeEntry;
                        new (entry) ScatterEntry_1403e64e0(*key, *value, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_141088210

// @f4 0x141088370
// BSTScatterTableBase<BSTScatterTableTraits<BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >,__int64,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSPointerHandle<Actor,BSUntypedP   bstscattertable.h:1058
namespace f4m_141088380 {
struct Key {
    uint32_t value;
};

struct Object {
    char field_00[0x20];
    void* field_20;
};

void BSCRC32_GenerateCRC(Key* key, uint32_t id, uint32_t flag);
bool BSTScatterTableKernel_SetAt(Object* object, void* first, uint32_t key, uint32_t* id, void* arg, void* extra);
void BSTScatterTableBase_Rehash(Object* object);

// Retries an operation until it succeeds.
void BSTScatterTableBase_SetAtImpl(Object* object, uint32_t* id, void* arg, void* extra)
{
    Key key;
    BSCRC32_GenerateCRC(&key, *id, 0);
    uint32_t value = key.value;
    while (!BSTScatterTableKernel_SetAt(object, object->field_20, value, id, arg, extra))
        BSTScatterTableBase_Rehash(object);
}
}   // namespace f4m_141088380

// @f4 0x141088410
// BSTArray<NiPointer<Actor>,BSTSmallArrayHeapAllocator<1024> >::BSTArray<NiPointer<Actor>,BSTSmallArrayHeapAllocator<1024> >   bstarray.inl:43
namespace f4m_141088420 {
void BSTArrayBase_ctor(void*);

void* BSTArray_ctor(void* apArg1)
{
    *reinterpret_cast<int32_t*>(apArg1) = 0x80000000;
    BSTArrayBase_ctor(reinterpret_cast<uint8_t*>(apArg1) + 0x408);
    return apArg1;
}
}   // namespace f4m_141088420

// @f4 0x1410885a0
// BSTSmallArray<NiPointer<Actor>,128>::BSTSmallArray<NiPointer<Actor>,128>   bstsmallarray.inl:129
namespace f4m_1410885b0 {
void BSTArrayBase_ctor(void*);

void* BSTSmallArray_ctor(void* apArg1)
{
    *reinterpret_cast<int32_t*>(apArg1) = 0x80000000;
    BSTArrayBase_ctor(reinterpret_cast<uint8_t*>(apArg1) + 0x408);
    return apArg1;
}
}   // namespace f4m_1410885b0

// @f4 0x1410885d0
// NiTArray<CombatGroup *,NiTMallocInterface<CombatGroup *> >::NiTArray<CombatGroup *,NiTMallocInterface<CombatGroup *> >   nitarray.inl:19
namespace f4m_1410885e0 {
// NiTArray<CombatGroup*, NiTMallocInterface<CombatGroup*>> (Gamebryo array of 8-byte CombatGroup* elements: base, max size, size, used size, grow-by).  src: RTTI
struct NiTArray_CombatGroup {
    const void* const* vtable;
    void** m_pBase;
    uint16_t m_usMaxSize;
    uint16_t m_usSize;
    uint16_t m_usESize;
    uint16_t m_usGrowBy;
};

// vtable of NiTArray<CombatGroup*, NiTMallocInterface<CombatGroup*>> (src: RTTI)
extern const void* const DAT_142d63e10[];
// NiTMallocInterface allocation
void* NiMalloc(size_t bytes);

// src: RTTI: constructor of NiTArray<CombatGroup*, NiTMallocInterface<CombatGroup*>>(maxSize, growBy)
NiTArray_CombatGroup* ConstructNiTArray_CombatGroup(NiTArray_CombatGroup* array, uint16_t maxSize, uint16_t growBy)
{
    array->vtable = DAT_142d63e10;
    array->m_usMaxSize = maxSize;
    array->m_usGrowBy = growBy;
    array->m_usSize = 0;
    array->m_usESize = 0;
    if (maxSize) {
        array->m_pBase = (void**)NiMalloc(sizeof(void*) * maxSize);
    } else {
        array->m_pBase = nullptr;
    }
    return array;
}
}   // namespace f4m_1410885e0

// @f4 0x141088620
// NiTPrimitiveArray<CombatGroup *>::NiTPrimitiveArray<CombatGroup *>   nitarray.inl:471
namespace f4m_141088630 {
class CombatGroup;

void* NiMalloc(size_t size);

template <class T>
class NiTMallocInterface {};

template <class T, class Allocator>
class NiTArray {
public:
    virtual void Destroy();

    NiTArray(uint16_t initialCapacity, uint16_t growth)
        : capacity(initialCapacity), firstFree(0), size(0), growBy(growth)
    {
        if (initialCapacity)
            entries = static_cast<T*>(NiMalloc(size_t(initialCapacity) * sizeof(T)));
        else
            entries = 0;
    }

    T* entries;
    uint16_t capacity;
    uint16_t firstFree;
    uint16_t size;
    uint16_t growBy;
};

template <class T>
class NiTPrimitiveArray : public NiTArray<T, NiTMallocInterface<T> > {
public:
    virtual void Destroy();

    NiTPrimitiveArray(uint16_t capacity, uint16_t growBy)
        : NiTArray<T, NiTMallocInterface<T> >(capacity, growBy) {}

    NiTPrimitiveArray* NiTPrimitiveArray_ctor(uint16_t capacity, uint16_t growBy);
};

template <>
NiTPrimitiveArray<CombatGroup*>*
NiTPrimitiveArray<CombatGroup*>::NiTPrimitiveArray_ctor(uint16_t capacity, uint16_t growth)
{
    this->NiTPrimitiveArray::NiTPrimitiveArray(capacity, growth);
    return this;
}
}   // namespace f4m_141088630

// @f4 0x141088680
// CombatDialogueManager::CombatDialogueManager
namespace f4m_141088690 {
// src: PC_PDB_2019 0x141088690
class BSReadWriteLock {
public:
	BSReadWriteLock();

	unsigned int uiWriterThread;
	volatile unsigned int uiLock;
};

class CombatDialogueManager;

// Singleton instance pointer (pack: pinstanceS).
extern CombatDialogueManager* g_145a5c978;

// Singleton base stores the instance before member ctors run.  src: PC_PDB_2019 0x141088690
template <class T>
class BSTSingletonSDM {
public:
	BSTSingletonSDM();

	unsigned int pad00;
};

template <>
inline BSTSingletonSDM<CombatDialogueManager>::BSTSingletonSDM()
{
	g_145a5c978 = reinterpret_cast<CombatDialogueManager*>(this);
}

// src: PC_PDB_2019 0x141088690
class CombatDialogueManager : public BSTSingletonSDM<CombatDialogueManager> {
public:
	CombatDialogueManager();

	BSReadWriteLock Lock;
};

CombatDialogueManager::CombatDialogueManager()
{
}
}   // namespace f4m_141088690

// @f4 0x1410886e0
// BSTArray<NiPointer<Actor>,BSTSmallArrayHeapAllocator<1024> >::~BSTArray<NiPointer<Actor>,BSTSmallArrayHeapAllocator<1024> >   bstarray.inl:155
namespace f4m_1410886f0 {
// src: PC_PDB_2019 0x1410886f0
// BSTArray<NiPointer<Actor>, BSTSmallArrayHeapAllocator<1024> >::~BSTArray() (Game/AI/Combat/CombatManager.cpp):
// releases the actors, frees the storage and the BSTArrayBase part.

// BSTArrayBase destructor (not declared by the shared header yet).
void BSTArrayBase_dtor(BSTArrayBase* base);

class Actor : public TESObjectREFR
{
};

// src: modding community (NiPointer<T>)
template <class T>
class NiPointer
{
public:
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }

    T* m_pObject;
};

// src: PC_PDB_2019 (BSTSmallArrayHeapAllocatorCore)
class BSTSmallArrayHeapAllocatorCore
{
public:
    void Deallocate();

    unsigned int uiCapacity : 31;    // 00
    unsigned int bLocal : 1;
};

// src: PC_PDB_2019 (BSTSmallArrayHeapAllocator<N>: N bytes of local storage, heap beyond that)
template <unsigned int N>
class BSTSmallArrayHeapAllocator : public BSTSmallArrayHeapAllocatorCore
{
public:
    void* GetBuffer() const { return bLocal ? (void*)Local : pHeap; }

    union
    {
        void* pHeap;
        char Local[N];
    };                               // 08
};

// src: PC_PDB_2019 (BSTArray<T, Allocator>)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    ~BSTArray()
    {
        if (this->GetBuffer()) {
            unsigned int count = this->size;
            T* items = (T*)this->GetBuffer();
            for (unsigned int i = 0; i < count; ++i)
                items[i].~T();
            this->Deallocate();
            this->size = 0;
        }
        BSTArrayBase_dtor(this);
    }
};

template class BSTArray<NiPointer<Actor>, BSTSmallArrayHeapAllocator<1024> >;
}   // namespace f4m_1410886f0

// @f4 0x1410887c0
// BSTScatterTableBase<BSTScatterTableTraits<BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >,__int64,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSPointerHandle<Actor,BSUntypedP   bstscattertable.h:1024
namespace f4m_1410887d0 {
struct Entry {
    uint32_t key;
    uint32_t field_04;
    uint64_t value;
    void* owned;
};

struct EntryTable {
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    uint8_t field_10[0x10];
    Entry* entries;
};

extern char DAT_1438cc980;
extern int DAT_1438cce00;
void BSTScatterTableKernel_NoOpFunctor(uint32_t* key, uint64_t* value);
void MemoryManager_Deallocate(void* heap, void* memory, int flags);
void MemoryManager_UpdateInitState(void* heap, void* flag);

// Releases the owned pointer of every entry, frees the entry block and resets the table.
void BSTScatterTableBase_dtor(EntryTable* table)
{
    Entry* entries = table->entries;
    if (entries) {
        uint32_t remaining = table->count;
        while (remaining != 0) {
            --remaining;
            if (entries->owned) {
                uint32_t key = entries->key;
                BSTScatterTableKernel_NoOpFunctor(&key, &entries->value);
                entries->owned = 0;
            }
            ++entries;
        }
        void* block = table->entries;
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, block, 0);
        table->count = 0;
        table->field_08 = 0;
        table->entries = 0;
        table->field_0c = 0;
    } else {
        table->count = 0;
        table->field_08 = 0;
        table->field_0c = 0;
    }
}
}   // namespace f4m_1410887d0

// @f4 0x1410889a0
// CombatMagicEffectDataManager::~CombatMagicEffectDataManager
namespace f4m_1410889b0 {
struct Object;

struct Member10_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x10];
	Member10_Object k10;
};

extern unsigned __int64 DAT_145ad8330;
unsigned __int64 BSTScatterTableBase_dtor_2(void*);

void CombatMagicEffectDataManager_dtor(Object* apThis)
{
	unsigned __int64 r0 = BSTScatterTableBase_dtor_2(&apThis->k10);
	unsigned __int64 v0 = r0;
	DAT_145ad8330 = 0;
}
}   // namespace f4m_1410889b0

// @f4 0x141088a70
// BSTHashMap<BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >,__int64,BSTDefaultScatterTable>::`scalar deleting destructor'
namespace f4m_141088a80 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSTScatterTableBase_dtor(void*, int);

void* BSTHashMap_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    BSTScatterTableBase_dtor((char*)apArg1 + 8, apArg2);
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
}   // namespace f4m_141088a80

// @f4 0x141088ad0
// BSTScatterTableEntry<BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >,__int64,BSTScatterTableDefaultKVStorage>::`scalar deleting destructor'
namespace f4m_141088ae0 {
// MemoryManager: the game's heap.
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(char* object, uint32_t* state);
    // MemoryManager::Deallocate  // src: modding community (Buffout 4 PDB)
    void MemoryManager_Deallocate(void* block, bool aligned);
};

extern MemoryManager g_1438cc980;  // the MemoryManager singleton
extern uint32_t g_1438cce00;       // its init state (2 when ready)

inline MemoryManager& GetMemoryManager()
{
    if (g_1438cce00 != 2) {
        MemoryManager::MemoryManager_UpdateInitState(reinterpret_cast<char*>(&g_1438cc980), &g_1438cce00);
    }
    return g_1438cc980;
}

// BSTScatterTableEntry<BSPointerHandle<Actor,BSUntypedPointerHandle<21,5>>, __int64>: one slot of the hash table.
struct BSPointerHandleActorBSUntypedPointerHandle215Int64Entry {
    uint32_t key;
    uint64_t value;
    BSPointerHandleActorBSUntypedPointerHandle215Int64Entry* next;

    // BSTScatterTableEntry::`scalar deleting destructor'  // src: modding community (Buffout 4 PDB)
    BSPointerHandleActorBSUntypedPointerHandle215Int64Entry* BSTScatterTableEntry_scalar_deleting_destructor(uint32_t flags);
};

// Destroys the entry (it only clears its link) and frees it when bit 0 of flags is set.
BSPointerHandleActorBSUntypedPointerHandle215Int64Entry* BSPointerHandleActorBSUntypedPointerHandle215Int64Entry::BSTScatterTableEntry_scalar_deleting_destructor(uint32_t flags)
{
    next = nullptr;
    if (flags & 1) {
        GetMemoryManager().MemoryManager_Deallocate(this, false);
    }
    return this;
}
}   // namespace f4m_141088ae0

// @f4 0x141088b20
// NiTArray<CombatGroup *,NiTMallocInterface<CombatGroup *> >::`scalar deleting destructor'
namespace f4m_141088b30 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142d63e10;

struct ArrayObject {
    void* vtable;
    void* items;
};

void NiFree_f(void* memory);
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

// Resets the vtable, frees the item block, then frees the object itself when the low flag bit is set.
void* NiTArray_scalar_deleting_destructor(ArrayObject* self, uint32_t flags)
{
    self->vtable = &DAT_142d63e10;
    NiFree_f(self->items);

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }

        MemoryManager_Deallocate(&DAT_1438cc980, self, 0);
    }

    return self;
}
}   // namespace f4m_141088b30

// @f4 0x141088b90
// NiTPrimitiveArray<CombatGroup *>::`scalar deleting destructor'
namespace f4m_141088ba0 {
// src: RTTI (the vftable ??_7?$NiTArray@PEAVCombatGroup@@V?$NiTMallocInterface@PEAVCombatGroup@@@@@@6B@).
// NiTArray<CombatGroup*, NiTMallocInterface<CombatGroup*>> teardown entry point (virtual slot 0).
class CombatGroup;

template <class T> class NiTMallocInterface {};

template <class T, class Allocator>
class NiTArray {
public:
    NiTArray(unsigned int destroy);
    virtual ~NiTArray() {}

    void* m_pBase;
};

// The array's block is released with the engine's global allocator.
void NiFree(void* p);

// A lazily initialized, shared bookkeeping object and its initialization guard.
extern "C" int DAT_1438cce00;
extern "C" char DAT_1438cc980[];

extern "C" void MemoryManager_UpdateInitState(void* object, void* guard);
extern "C" void MemoryManager_Deallocate(void* object, void* array, int count);

// src: RTTI — NiTArray<CombatGroup*, NiTMallocInterface<CombatGroup*>>.
template <class T, class Allocator>
NiTArray<T, Allocator>::NiTArray(unsigned int destroy) {
    // Release the element block first; the low bit of the flag selects the
    // additional bookkeeping pass over the array.
    NiFree(m_pBase);
    if (destroy & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, this, 0);
    }
}

template class NiTArray<CombatGroup*, NiTMallocInterface<CombatGroup*> >;
}   // namespace f4m_141088ba0

// @f4 0x141088c00
// CombatCoverMap::`scalar deleting destructor'
namespace f4m_141088c10 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void CombatCoverMap_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatCoverMap_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    CombatCoverMap_dtor(apArg1, apArg2);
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
}   // namespace f4m_141088c10

// @f4 0x141088c60
// CombatDebugManager::`scalar deleting destructor'
namespace f4m_141088c70 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
extern void* DAT_1459da200;
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatDebugManager_scalar_deleting_destructor(void* apArg1, unsigned char apArg2)
{
    DAT_1459da200 = 0;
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
}   // namespace f4m_141088c70

// @f4 0x141088cb0
// CombatDialogueManager::`scalar deleting destructor'
namespace f4m_141088cc0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
extern void* DAT_145a5c978;
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatDialogueManager_scalar_deleting_destructor(void* apArg1, unsigned char apArg2)
{
    DAT_145a5c978 = 0;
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
}   // namespace f4m_141088cc0

// @f4 0x141088d00
// CombatGroup::`scalar deleting destructor'
namespace f4m_141088d10 {
struct CombatObject;
struct MemoryManager;

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void CombatGroup_dtor(CombatObject* object);
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

CombatObject* CombatGroup_scalar_deleting_destructor(CombatObject* object, unsigned flags)
{
    CombatGroup_dtor(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_141088d10

// @f4 0x141088d60
// CombatMagicEffectDataManager::`scalar deleting destructor'
namespace f4m_141088d70 {
// The global heap and its singleton state (2 = initialised).
extern char DAT_1438cc980[];
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(void* heap, int* state);
void MemoryManager_Deallocate(void* heap, void* block, bool aligned);

// The singleton pointer.
extern void* DAT_145ad8330;

struct Singleton141088d70 {
    void* vftable;       // 00
    char pad08[8];
    char source[0x50];   // 10

    Singleton141088d70* CombatMagicEffectDataManager_scalar_deleting_destructor(uint32_t flags);
};
// Destructor of the member at +0x10.
void BSTScatterTableBase_dtor_2(void* source);

// Scalar deleting destructor of a singleton: destroy the member, clear the singleton pointer, free when asked.
Singleton141088d70* Singleton141088d70::CombatMagicEffectDataManager_scalar_deleting_destructor(uint32_t flags)
{
    BSTScatterTableBase_dtor_2(source);
    DAT_145ad8330 = NULL;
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
}   // namespace f4m_141088d70

// @f4 0x141088dd0
// CombatPathManager::`scalar deleting destructor'
namespace f4m_141088de0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void CombatPathManager_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatPathManager_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    CombatPathManager_dtor(apArg1, apArg2);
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
}   // namespace f4m_141088de0

// @f4 0x141088e30
// CombatPositionMap::`scalar deleting destructor'
namespace f4m_141088e40 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void CombatPositionMap_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatPositionMap_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    CombatPositionMap_dtor(apArg1, apArg2);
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
}   // namespace f4m_141088e40

// @f4 0x141088e90
// CombatTargetMap::`scalar deleting destructor'
namespace f4m_141088ea0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void CombatTargetMap_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatTargetMap_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    CombatTargetMap_dtor(apArg1, apArg2);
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
}   // namespace f4m_141088ea0

// @f4 0x141088ef0
// CombatThreatMap::`scalar deleting destructor'
namespace f4m_141088f00 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void CombatThreatMap_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatThreatMap_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    CombatThreatMap_dtor(apArg1, apArg2);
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
}   // namespace f4m_141088f00

// @f4 0x141088f50
// NiTArray<CombatGroup *,NiTMallocInterface<CombatGroup *> >::AddFirstEmpty   nitarray.inl:209
namespace f4m_141088f60 {
// A sparse table of pointer slots: dense storage, a used extent, a live count
// and a growth step.  src: reasoned name
struct SlotTable
{
    void* m_pUnknown;       // +0x00
    void** m_pSlots;        // +0x08
    uint16_t m_uiCapacity;  // +0x10
    uint16_t m_uiSize;      // +0x12
    uint16_t m_uiCount;     // +0x14
    uint16_t m_uiGrow;      // +0x16
};

extern "C" void NiTArray_SetSize(SlotTable* self, uint32_t aCount);

// Inserts the pointer into the first free slot, or appends it; returns the
// slot index, or -1 for a null pointer.  src: reasoned name
int SlotTable_Insert(SlotTable* self, void* const& value)
{
    if (!value)
        return -1;

    for (uint16_t i = 0; i < self->m_uiSize; ++i)
    {
        if (!self->m_pSlots[i])
        {
            self->m_pSlots[i] = value;
            ++self->m_uiCount;
            return i;
        }
    }

    uint32_t index = self->m_uiSize;
    if (index >= self->m_uiCapacity)
        NiTArray_SetSize(self, index + self->m_uiGrow);

    if (index >= self->m_uiSize)
    {
        self->m_uiSize = index + 1;
        if (value)
            ++self->m_uiCount;
    }
    else
    {
        if (value)
        {
            if (!self->m_pSlots[index])
                ++self->m_uiCount;
        }
        else
        {
            if (self->m_pSlots[index])
                --self->m_uiCount;
        }
    }

    self->m_pSlots[index] = value;
    return index;
}
}   // namespace f4m_141088f60

// @f4 0x141089040
// BSTArray<NiPointer<Actor>,BSTSmallArrayHeapAllocator<1024> >::AddUninitialized   bstarray.inl:731
namespace f4m_141089050 {
struct NiPointerActor;  // NiPointer<Actor>

// A BSTArray block that keeps up to LocalSize bytes in the object itself.  src: RTTI
template <uint32_t LocalSize>
class BSTSmallArrayHeapAllocator {
public:
    // The capacity without the "items are local" flag (the top bit).  src: reasoned
    uint32_t GetCapacity() const { return capacityAndFlag & 0x7FFFFFFF; }

    uint32_t capacityAndFlag;
    union {
        void* heapData;
        uint8_t localData[LocalSize];
    };
};

// BSTArray<NiPointer<Actor>, BSTSmallArrayHeapAllocator<1024>>
struct NiPointerActorArraySmall1024 : BSTSmallArrayHeapAllocator<1024>, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t NiPointerActorArraySmall1024::AddUninitialized()
{
    uint32_t currentCapacity = GetCapacity();
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<1024>> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 8  /* sizeof(NiPointer<Actor>) */);
}
}   // namespace f4m_141089050

// @f4 0x141089080
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >,__int64,BSTScatterTableDefaultKVStorage> >::Allocate   bstscattertable.h:1665
namespace f4m_141089090 {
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
}   // namespace f4m_141089090

// @f4 0x1410891a0
// BSTArray<NiPointer<Actor>,BSTSmallArrayHeapAllocator<1024> >::Clear   bstarray.inl:1188
namespace f4m_1410891b0 {
// src: PC_PDB_2019 0x1410891b0
// void BSTArray<NiPointer<Actor>, BSTSmallArrayHeapAllocator<1024> >::Clear(bool abFreeMemory)
// (Game/AI/Combat/CombatManager.cpp): releases the actors and, when asked, frees the storage.

class Actor : public TESObjectREFR
{
};

// src: modding community (NiPointer<T>)
template <class T>
class NiPointer
{
public:
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }

    T* m_pObject;
};

// src: PC_PDB_2019 (BSTSmallArrayHeapAllocatorCore)
class BSTSmallArrayHeapAllocatorCore
{
public:
    void Deallocate();

    unsigned int uiCapacity : 31;    // 00
    unsigned int bLocal : 1;
};

// src: PC_PDB_2019 (BSTSmallArrayHeapAllocator<N>: N bytes of local storage, heap beyond that)
template <unsigned int N>
class BSTSmallArrayHeapAllocator : public BSTSmallArrayHeapAllocatorCore
{
public:
    void* GetBuffer() const { return bLocal ? (void*)Local : pHeap; }

    union
    {
        void* pHeap;
        char Local[N];
    };                               // 08
};

// src: PC_PDB_2019 (BSTArray<T, Allocator>)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    void Clear(bool abFreeMemory)
    {
        if (this->GetBuffer()) {
            unsigned int count = this->size;
            T* items = (T*)this->GetBuffer();
            for (unsigned int i = 0; i < count; ++i)
                items[i].~T();
            if (abFreeMemory)
                this->Deallocate();
            this->size = 0;
        }
    }
};

template void BSTArray<NiPointer<Actor>, BSTSmallArrayHeapAllocator<1024> >::Clear(bool abFreeMemory);
}   // namespace f4m_1410891b0

// @f4 0x141089270
// NiTArray<CombatGroup *,NiTMallocInterface<CombatGroup *> >::Compact   nitarray.inl:400
namespace f4m_141089280 {
void NiFree(void* p);
void* NiMalloc(size_t bytes);      // NiAlloc

// Gamebryo NiTArray (src: Gamebryo SDK layout): sizes are 16-bit.
template <class T>
class NiTArray
{
public:
    virtual ~NiTArray() {}

    void NiTArray_Compact()
    {
        if (usedSize == size)
            return;

        if (usedSize != 0)
        {
            for (uint16_t i = 0, newIndex = 0; i < size; ++i)
            {
                if (base[i] != T(0))
                {
                    if (base[newIndex] != base[i])
                        base[newIndex] = base[i];
                    ++newIndex;
                }
            }
        }
        SetSize(usedSize);
    }

    void SetSize(uint16_t newSize)
    {
        T* saved = base;
        size = newSize;
        maxSize = newSize;
        if (newSize != 0)
        {
            base = (T*)NiMalloc(newSize * sizeof(T));
            for (uint16_t i = 0; i < size; ++i)
                base[i] = saved[i];
        }
        else
        {
            base = 0;
        }
        NiFree(saved);
    }

    T* base;            // 0x08
    uint16_t maxSize;   // 0x10
    uint16_t size;      // 0x12
    uint16_t usedSize;  // 0x14
    uint16_t growBy;    // 0x16
};

class Item_141089280;

typedef NiTArray<Item_141089280*> NiTArray_141089280;
template class NiTArray<Item_141089280*>;
}   // namespace f4m_141089280

// @f4 0x141089380
// BSTSingletonSDMOpStaticBuffer<CombatDialogueManager>::Create   bstsingleton.h:217
namespace f4m_141089390 {
// src: PC_PDB_2019 0x141b10910
class BSReadWriteLock {
public:
    BSReadWriteLock() throw();

private:
    uint32_t owningThread; // src: reasoned from the lock's thread ownership
    volatile uint32_t lockCount;    // src: reasoned from the lock's count
};

// src: PC_PDB_2019 0x141089390
template <class T>
struct BSTSingletonSDMOpStaticBuffer {
    static T* Create();
};

// src: PC_PDB_2019 0x141089390
template <class T, template <class> class Operation>
struct BSTSingletonSDM : Operation<T> {
    bool initialized; // src: reasoned from the singleton base layout
};

class CombatDialogueManager
    : public BSTSingletonSDM<CombatDialogueManager, BSTSingletonSDMOpStaticBuffer> {
public:
    CombatDialogueManager() : Lock(BSReadWriteLock()) {}

    BSReadWriteLock Lock; // src: PC_PDB_2019 0x141089390
};

static_assert(offsetof(CombatDialogueManager, Lock) == 4, "Lock layout");

extern std::aligned_storage<sizeof(CombatDialogueManager), __alignof(CombatDialogueManager)>::type
    DAT_145ad83a0; // src: PC_PDB_2019 0x141089390, cBuffer
extern CombatDialogueManager* DAT_145a5c978; // src: PC_PDB_2019 0x141089390, pinstanceS

// src: PC_PDB_2019 0x141089390
template <>
CombatDialogueManager* BSTSingletonSDMOpStaticBuffer<CombatDialogueManager>::Create() {
    CombatDialogueManager* instance = reinterpret_cast<CombatDialogueManager*>(&DAT_145ad83a0);
    DAT_145a5c978 = instance;
    new (instance) CombatDialogueManager;
    return instance;
}
}   // namespace f4m_141089390

// @f4 0x141089400
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >,__int64,BSTScatterTableDefaultKVStorage> >::Deallocate   bstscattertable.h:1666
namespace f4m_141089410 {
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
}   // namespace f4m_141089410

// @f4 0x141089480
// BSTSingletonSDMOpStaticBuffer<CombatMagicEffectDataManager>::Destroy   bstsingleton.h:225
namespace f4m_141089490 {
struct Object;

struct Member10_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x10];
	Member10_Object k10;
};

extern unsigned __int64 DAT_145ad8330;
unsigned __int64 BSTScatterTableBase_dtor_2(void*);

void BSTSingletonSDMOpStaticBuffer_Destroy(Object* apThis)
{
	unsigned __int64 r0 = BSTScatterTableBase_dtor_2(&apThis->k10);
	unsigned __int64 v0 = r0;
	DAT_145ad8330 = 0;
}
}   // namespace f4m_141089490

// @f4 0x1410894f0
// BSTArray<NiPointer<Actor>,BSTSmallArrayHeapAllocator<1024> >::DestructItems   bstarray.inl:1452
namespace f4m_141089500 {
struct ElementArray
{
    uint32_t flags;
    uint8_t unknown004[4];
    void* elements;
};

class ElementBase
{
public:
    virtual ~ElementBase();
    uint8_t unknown008[0x18];
};

class RefCounter
{
public:
    virtual ~RefCounter();
    virtual void unknown008();

    void release()
    {
        if ((_InterlockedDecrement(&refCount) & 0x3FF) == 0)
            unknown008();
    }

    long refCount;
};

class Element : public ElementBase, public RefCounter
{
};

void BSTArray_DestructItems(ElementArray* object, uint32_t index, uint32_t count)
{
    void** elements;
    if (object->flags & 0x80000000)
        elements = &object->elements;
    else
        elements = (void**)object->elements;
    void** current = elements + index;
    for (uint32_t i = 0; i < count; ++i)
    {
        Element* element = (Element*)*current;
        if (element)
            element->release();
        ++current;
    }
}
}   // namespace f4m_141089500

// @f4 0x141089620
// BSTScatterTableKernel<BSTScatterTableTraits<BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >,__int64,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSPointerHandle<Actor,BSUntype   bstscattertable.h:301
namespace f4m_141089630 {
// One entry of the hash map: key, value, chain link.
struct Entry141089630 {
    uint32_t key;            // 00
    void* value;             // 08
    Entry141089630* next;    // 10 (null when the slot is empty)
};

// A BSTScatterTable keyed by uint32_t.
struct ScatterTable141089630 {
    char pad00[4];
    uint32_t capacity;          // 04
    char pad08[8];
    Entry141089630* sentinel;   // 10 (end of chain)

    Entry141089630* BSTScatterTableKernel_GetAt_2(Entry141089630* entries, uint32_t hash, const uint32_t& key);
};

// BSTScatterTable::find: the entry for `key` in the chain of its bucket, or null.
Entry141089630* ScatterTable141089630::BSTScatterTableKernel_GetAt_2(Entry141089630* entries, uint32_t hash, const uint32_t& key)
{
    Entry141089630* result = NULL;
    if (entries != NULL)
    {
        Entry141089630* entry = &entries[hash & (capacity - 1)];
        if (entry != NULL && entry->next != NULL)
        {
            do
            {
                if (entry->key == key)
                {
                    result = entry;
                    break;
                }
                entry = entry->next;
            } while (entry != NULL && entry != sentinel);
        }
    }
    return result;
}
}   // namespace f4m_141089630

// @f4 0x1410896a0
// BSTScatterTableBase<BSTScatterTableTraits<BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >,__int64,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSPointerHandle<Actor,BSUntypedP   bstscattertable.h:1133
namespace f4m_1410896b0 {
void BSCRC32_GenerateCRC(uint32_t& crc, uint32_t key, uint32_t seed);

struct ScatterEntry
{
    uint32_t key;
    uint32_t pad04;
    void* value;
    ScatterEntry* next;
};

struct ScatterTable
{
    uint32_t unk00;
    uint32_t capacity;
    uint32_t free;
    uint32_t unk0c;
    ScatterEntry* sentinel;
    void* unk18;
    ScatterEntry* entries;

    bool BSTScatterTableBase_GetAtImpl(const uint32_t& key, void*& out);
};

// Looks the key up by its hash and copies the stored value out when found.
bool ScatterTable::BSTScatterTableBase_GetAtImpl(const uint32_t& key, void*& out)
{
    uint32_t crc;
    BSCRC32_GenerateCRC(crc, key, 0);
    ScatterEntry* found = 0;
    if (entries) {
        ScatterEntry* entry = &entries[crc & (capacity - 1)];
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
    bool ok = found != 0;
    if (ok)
        out = found->value;
    return ok;
}
}   // namespace f4m_1410896b0

// @f4 0x141089750
// BSTScatterTableKernel<BSTScatterTableTraits<BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >,__int64,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSPointerHandle<Actor,BSUntype   bstscattertable.h:236
namespace f4m_141089760 {
// BSTScatterTableEntry<BSPointerHandle<Actor,BSUntypedPointerHandle<21,5>>, __int64>: one slot of the hash table.
struct BSPointerHandleActorBSUntypedPointerHandle215Int64Entry {
    uint32_t key;
    uint64_t value;
    BSPointerHandleActorBSUntypedPointerHandle215Int64Entry* next;
};

// BSTScatterTableKernel for keys BSPointerHandle<Actor,BSUntypedPointerHandle<21,5>> and values __int64: the counts of a hash table.
struct BSPointerHandleActorBSUntypedPointerHandle215Int64EntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BSPointerHandleActorBSUntypedPointerHandle215Int64Entry* GetNewEntry(BSPointerHandleActorBSUntypedPointerHandle215Int64Entry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BSPointerHandleActorBSUntypedPointerHandle215Int64Entry* BSPointerHandleActorBSUntypedPointerHandle215Int64EntryKernel::GetNewEntry(BSPointerHandleActorBSUntypedPointerHandle215Int64Entry* entries)
{
    BSPointerHandleActorBSUntypedPointerHandle215Int64Entry* entry = nullptr;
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
}   // namespace f4m_141089760

// @f4 0x141089820
// BSTSingletonSDM<CombatCoverMap,BSTSingletonSDMOpStaticBuffer>::InitSDM   bstsingleton.h:184
namespace f4m_141089830 {
extern unsigned char DAT_145ad8440[];
extern void* DAT_145ad73f0;
void* CombatCoverMap_ctor(void*);

void BSTSingletonSDM_InitSDM()
{
    if (DAT_145ad73f0 == 0)
    {
        DAT_145ad73f0 = CombatCoverMap_ctor(DAT_145ad8440);
    }
}
}   // namespace f4m_141089830

// @f4 0x141089850
// BSTSingletonSDM<CombatDialogueManager,BSTSingletonSDMOpStaticBuffer>::InitSDM   bstsingleton.h:184
namespace f4m_141089860 {
// solved-twin starting_draft (f4decomp maintainers), ported by TW-twin-1 (kylechoidev)

// The singleton guard.  src: reasoned name
extern "C" void* DAT_145a5c978;

// The object the guard points at.  src: reasoned name
extern "C" char DAT_145ad83a0[];

// The object's pointer field.  src: reasoned name
extern "C" char DAT_145ad83a4[];

// The field's default constructor.  src: traced callee
extern "C" void* BSReadWriteLock_ctor(void* p);

// Builds the object on first use and returns its field.  src: reasoned name
#pragma warning(push)
#pragma warning(disable: 4715)
// BSTSingletonSDM<CombatDialogueManager,BSTSingletonSDMOpStaticBuffer>::InitSDM in the 2019 PC symbols; placeholder name kept (template: BSTSingletonSDM<CombatDialogueManager,BSTSingletonSDMOpStaticBuffer>::InitSDM)
void* BSTSingletonSDM_InitSDM_2()
{
    if (!DAT_145a5c978)
    {
        DAT_145a5c978 = DAT_145ad83a0;
        void* p = *(void**)BSReadWriteLock_ctor(DAT_145ad83a4);
        DAT_145a5c978 = DAT_145ad83a0;
        return p;
    }
}
#pragma warning(pop)
}   // namespace f4m_141089860

// @f4 0x1410898a0
// BSTSingletonSDM<CombatMagicEffectDataManager,BSTSingletonSDMOpStaticBuffer>::InitSDM   bstsingleton.h:184
namespace f4m_1410898b0 {
extern unsigned char DAT_145ad8500[];
extern void* DAT_145ad8330;
void* CombatMagicEffectDataManager_ctor(void*);

void BSTSingletonSDM_InitSDM_3()
{
    if (DAT_145ad8330 == 0)
    {
        DAT_145ad8330 = CombatMagicEffectDataManager_ctor(DAT_145ad8500);
    }
}
}   // namespace f4m_1410898b0

// @f4 0x1410898d0
// BSTSingletonSDM<CombatPathManager,BSTSingletonSDMOpStaticBuffer>::InitSDM   bstsingleton.h:184
namespace f4m_1410898e0 {
extern unsigned char DAT_145ad8400[];
extern void* DAT_145a5c770;
void* CombatPathManager_ctor(void*);

void BSTSingletonSDM_InitSDM_4()
{
    if (DAT_145a5c770 == 0)
    {
        DAT_145a5c770 = CombatPathManager_ctor(DAT_145ad8400);
    }
}
}   // namespace f4m_1410898e0

// @f4 0x141089900
// BSTSingletonSDM<CombatPositionMap,BSTSingletonSDMOpStaticBuffer>::InitSDM   bstsingleton.h:184
namespace f4m_141089910 {
extern unsigned char DAT_145ad84c0[];
extern void* DAT_145a5cd58;
void* CombatPositionMap_ctor(void*);

void BSTSingletonSDM_InitSDM_5()
{
    if (DAT_145a5cd58 == 0)
    {
        DAT_145a5cd58 = CombatPositionMap_ctor(DAT_145ad84c0);
    }
}
}   // namespace f4m_141089910

// @f4 0x141089930
// BSTSingletonSDM<CombatTargetMap,BSTSingletonSDMOpStaticBuffer>::InitSDM   bstsingleton.h:184
namespace f4m_141089940 {
extern unsigned char DAT_145ad8480[];
extern void* DAT_145ad8390;
void* CombatTargetMap_ctor(void*);

void BSTSingletonSDM_InitSDM_6()
{
    if (DAT_145ad8390 == 0)
    {
        DAT_145ad8390 = CombatTargetMap_ctor(DAT_145ad8480);
    }
}
}   // namespace f4m_141089940

// @f4 0x141089960
// BSTSingletonSDM<CombatThreatMap,BSTSingletonSDMOpStaticBuffer>::InitSDM   bstsingleton.h:184
namespace f4m_141089970 {
extern unsigned char DAT_145ad83b0[];
extern void* DAT_1458d3478;
void* CombatThreatMap_ctor(void*);

void BSTSingletonSDM_InitSDM_7()
{
    if (DAT_1458d3478 == 0)
    {
        DAT_1458d3478 = CombatThreatMap_ctor(DAT_145ad83b0);
    }
}
}   // namespace f4m_141089970

// @f4 0x141089990
// BSTSingletonSDMBase<BSTSDMTraits<CombatCoverMap,BSTSingletonSDMOpStaticBuffer<CombatCoverMap> > >::InitSDM   bstsingleton.h:101
namespace f4m_1410899a0 {
extern unsigned char DAT_145ad8440[];
extern void* DAT_145ad73f0;
void* CombatCoverMap_ctor(void*);

void BSTSingletonSDMBase_InitSDM()
{
    if (DAT_145ad73f0 == 0)
    {
        DAT_145ad73f0 = CombatCoverMap_ctor(DAT_145ad8440);
    }
}
}   // namespace f4m_1410899a0

// @f4 0x1410899c0
// BSTSingletonSDMBase<BSTSDMTraits<CombatDialogueManager,BSTSingletonSDMOpStaticBuffer<CombatDialogueManager> > >::InitSDM   bstsingleton.h:101
namespace f4m_1410899d0 {
// The singleton guard.  src: reasoned name
extern "C" void* DAT_145a5c978;

// The object the guard points at.  src: reasoned name
extern "C" char DAT_145ad83a0[];

// The object's pointer field.  src: reasoned name
extern "C" char DAT_145ad83a4[];

// The field's default constructor.  src: traced callee
extern "C" void* BSReadWriteLock_ctor(void* p);

// Builds the object on first use and returns its field.  src: reasoned name
#pragma warning(push)
#pragma warning(disable: 4715)
void* BSTSingletonSDMBase_InitSDM_2()
{
    if (!DAT_145a5c978)
    {
        DAT_145a5c978 = DAT_145ad83a0;
        void* p = *(void**)BSReadWriteLock_ctor(DAT_145ad83a4);
        DAT_145a5c978 = DAT_145ad83a0;
        return p;
    }
}
#pragma warning(pop)
}   // namespace f4m_1410899d0

// @f4 0x141089a10
// BSTSingletonSDMBase<BSTSDMTraits<CombatMagicEffectDataManager,BSTSingletonSDMOpStaticBuffer<CombatMagicEffectDataManager> > >::InitSDM   bstsingleton.h:101
namespace f4m_141089a20 {
extern unsigned char DAT_145ad8500[];
extern void* DAT_145ad8330;
void* CombatMagicEffectDataManager_ctor(void*);

void BSTSingletonSDMBase_InitSDM_3()
{
    if (DAT_145ad8330 == 0)
    {
        DAT_145ad8330 = CombatMagicEffectDataManager_ctor(DAT_145ad8500);
    }
}
}   // namespace f4m_141089a20

// @f4 0x141089a40
// BSTSingletonSDMBase<BSTSDMTraits<CombatPathManager,BSTSingletonSDMOpStaticBuffer<CombatPathManager> > >::InitSDM   bstsingleton.h:101
namespace f4m_141089a50 {
extern unsigned char DAT_145ad8400[];
extern void* DAT_145a5c770;
void* CombatPathManager_ctor(void*);

void BSTSingletonSDMBase_InitSDM_4()
{
    if (DAT_145a5c770 == 0)
    {
        DAT_145a5c770 = CombatPathManager_ctor(DAT_145ad8400);
    }
}
}   // namespace f4m_141089a50

// @f4 0x141089a70
// BSTSingletonSDMBase<BSTSDMTraits<CombatPositionMap,BSTSingletonSDMOpStaticBuffer<CombatPositionMap> > >::InitSDM   bstsingleton.h:101
namespace f4m_141089a80 {
extern unsigned char DAT_145ad84c0[];
extern void* DAT_145a5cd58;
void* CombatPositionMap_ctor(void*);

void BSTSingletonSDMBase_InitSDM_5()
{
    if (DAT_145a5cd58 == 0)
    {
        DAT_145a5cd58 = CombatPositionMap_ctor(DAT_145ad84c0);
    }
}
}   // namespace f4m_141089a80

// @f4 0x141089aa0
// BSTSingletonSDMBase<BSTSDMTraits<CombatTargetMap,BSTSingletonSDMOpStaticBuffer<CombatTargetMap> > >::InitSDM   bstsingleton.h:101
namespace f4m_141089ab0 {
extern unsigned char DAT_145ad8480[];
extern void* DAT_145ad8390;
void* CombatTargetMap_ctor(void*);

void BSTSingletonSDMBase_InitSDM_6()
{
    if (DAT_145ad8390 == 0)
    {
        DAT_145ad8390 = CombatTargetMap_ctor(DAT_145ad8480);
    }
}
}   // namespace f4m_141089ab0

// @f4 0x141089ad0
// BSTSingletonSDMBase<BSTSDMTraits<CombatThreatMap,BSTSingletonSDMOpStaticBuffer<CombatThreatMap> > >::InitSDM   bstsingleton.h:101
namespace f4m_141089ae0 {
// CombatThreatMap constructor (CombatThreatMap_ctor) // src: PDB 1.10.155
void * __fastcall CombatThreatMap_ctor(void *buffer);

// Singleton instance pointer // src: PDB 1.10.155
extern void *DAT_1458d3478;

// Static buffer for CombatThreatMap // src: PDB 1.10.155
extern unsigned char DAT_145ad83b0[];

void __fastcall BSTSingletonSDMBase_InitSDM_7(void)
{
	if (DAT_1458d3478 == nullptr) {
		DAT_1458d3478 = CombatThreatMap_ctor(DAT_145ad83b0);
	}
}
}   // namespace f4m_141089ae0

// @f4 0x141089b20
// BSTSingletonSDM<CombatCoverMap,BSTSingletonSDMOpStaticBuffer>::KillSDM   bstsingleton.h:197
namespace f4m_141089b30 {
extern void* DAT_145ad73f0;
void CombatCoverMap_dtor(void*);

void BSTSingletonSDM_KillSDM()
{
    if (DAT_145ad73f0 != 0)
    {
        CombatCoverMap_dtor(DAT_145ad73f0);
        DAT_145ad73f0 = 0;
    }
}
}   // namespace f4m_141089b30

// @f4 0x141089b70
// BSTSingletonSDM<CombatMagicEffectDataManager,BSTSingletonSDMOpStaticBuffer>::KillSDM   bstsingleton.h:197
namespace f4m_141089b80 {
extern void* DAT_145ad8330;

void BSTScatterTableBase_dtor_2(void* ptr);

void BSTSingletonSDM_KillSDM_2()
{
    if (DAT_145ad8330)
    {
        BSTScatterTableBase_dtor_2((char*)DAT_145ad8330 + 0x10);
        DAT_145ad8330 = NULL;
    }
}
}   // namespace f4m_141089b80

// @f4 0x141089ba0
// BSTSingletonSDM<CombatPathManager,BSTSingletonSDMOpStaticBuffer>::KillSDM   bstsingleton.h:197
namespace f4m_141089bb0 {
extern void* DAT_145a5c770;
void CombatPathManager_dtor(void*);

void BSTSingletonSDM_KillSDM_3()
{
    if (DAT_145a5c770 != 0)
    {
        CombatPathManager_dtor(DAT_145a5c770);
        DAT_145a5c770 = 0;
    }
}
}   // namespace f4m_141089bb0

// @f4 0x141089bd0
// BSTSingletonSDM<CombatPositionMap,BSTSingletonSDMOpStaticBuffer>::KillSDM   bstsingleton.h:197
namespace f4m_141089be0 {
extern void* DAT_145a5cd58;
void CombatPositionMap_dtor(void*);

void BSTSingletonSDM_KillSDM_4()
{
    if (DAT_145a5cd58 != 0)
    {
        CombatPositionMap_dtor(DAT_145a5cd58);
        DAT_145a5cd58 = 0;
    }
}
}   // namespace f4m_141089be0

// @f4 0x141089c00
// BSTSingletonSDM<CombatTargetMap,BSTSingletonSDMOpStaticBuffer>::KillSDM   bstsingleton.h:197
namespace f4m_141089c10 {
extern void* DAT_145ad8390;
void CombatTargetMap_dtor(void*);

void BSTSingletonSDM_KillSDM_5()
{
    if (DAT_145ad8390 != 0)
    {
        CombatTargetMap_dtor(DAT_145ad8390);
        DAT_145ad8390 = 0;
    }
}
}   // namespace f4m_141089c10

// @f4 0x141089c30
// BSTSingletonSDM<CombatThreatMap,BSTSingletonSDMOpStaticBuffer>::KillSDM   bstsingleton.h:197
namespace f4m_141089c40 {
extern void* DAT_1458d3478;
void CombatThreatMap_dtor(void*);

void BSTSingletonSDM_KillSDM_6()
{
    if (DAT_1458d3478 != 0)
    {
        CombatThreatMap_dtor(DAT_1458d3478);
        DAT_1458d3478 = 0;
    }
}
}   // namespace f4m_141089c40

// @f4 0x141089c60
// BSTSingletonSDMBase<BSTSDMTraits<CombatCoverMap,BSTSingletonSDMOpStaticBuffer<CombatCoverMap> > >::KillSDM   bstsingleton.h:128
namespace f4m_141089c70 {
// The static instance pointer of the CombatCoverMap singleton manager.
extern unsigned __int64 DAT_145ad73f0;

// CombatCoverMap::~CombatCoverMap  // src: PDB 1.10.155
extern void CombatCoverMap_dtor(void* pInstance);

// BSTSingletonSDMBase<BSTSDMTraits<CombatCoverMap,
// BSTSingletonSDMOpStaticBuffer<CombatCoverMap> > >::KillSDM  // src: PDB 1.10.155
void BSTSingletonSDMBase_KillSDM()
{
    if (DAT_145ad73f0 != 0)
    {
        CombatCoverMap_dtor((void*)DAT_145ad73f0);
        DAT_145ad73f0 = 0;
    }
}
}   // namespace f4m_141089c70

// @f4 0x141089cb0
// BSTSingletonSDMBase<BSTSDMTraits<CombatMagicEffectDataManager,BSTSingletonSDMOpStaticBuffer<CombatMagicEffectDataManager> > >::KillSDM   bstsingleton.h:128
namespace f4m_141089cc0 {
extern void* DAT_145ad8330;

void BSTScatterTableBase_dtor_2(void* ptr);

void BSTSingletonSDMBase_KillSDM_2()
{
    if (DAT_145ad8330)
    {
        BSTScatterTableBase_dtor_2((char*)DAT_145ad8330 + 0x10);
        DAT_145ad8330 = NULL;
    }
}
}   // namespace f4m_141089cc0

// @f4 0x141089ce0
// BSTSingletonSDMBase<BSTSDMTraits<CombatPathManager,BSTSingletonSDMOpStaticBuffer<CombatPathManager> > >::KillSDM   bstsingleton.h:128
namespace f4m_141089cf0 {
extern void* DAT_145a5c770;
void CombatPathManager_dtor(void*);

void BSTSingletonSDMBase_KillSDM_3()
{
    if (DAT_145a5c770 != 0)
    {
        CombatPathManager_dtor(DAT_145a5c770);
        DAT_145a5c770 = 0;
    }
}
}   // namespace f4m_141089cf0

// @f4 0x141089d10
// BSTSingletonSDMBase<BSTSDMTraits<CombatPositionMap,BSTSingletonSDMOpStaticBuffer<CombatPositionMap> > >::KillSDM   bstsingleton.h:128
namespace f4m_141089d20 {
extern void* DAT_145a5cd58;
void CombatPositionMap_dtor(void*);

void BSTSingletonSDMBase_KillSDM_4()
{
    if (DAT_145a5cd58 != 0)
    {
        CombatPositionMap_dtor(DAT_145a5cd58);
        DAT_145a5cd58 = 0;
    }
}
}   // namespace f4m_141089d20

// @f4 0x141089d40
// BSTSingletonSDMBase<BSTSDMTraits<CombatTargetMap,BSTSingletonSDMOpStaticBuffer<CombatTargetMap> > >::KillSDM   bstsingleton.h:128
namespace f4m_141089d50 {
extern void* DAT_145ad8390;
void CombatTargetMap_dtor(void*);

void BSTSingletonSDMBase_KillSDM_5()
{
    if (DAT_145ad8390 != 0)
    {
        CombatTargetMap_dtor(DAT_145ad8390);
        DAT_145ad8390 = 0;
    }
}
}   // namespace f4m_141089d50

// @f4 0x141089d70
// BSTSingletonSDMBase<BSTSDMTraits<CombatThreatMap,BSTSingletonSDMOpStaticBuffer<CombatThreatMap> > >::KillSDM   bstsingleton.h:128
namespace f4m_141089d80 {
struct Manager_141089d80;

void CombatThreatMap_dtor(Manager_141089d80* manager); // destroys and frees the manager

extern Manager_141089d80* DAT_1458d3478;

// Static clean-up: destroys the manager if it exists.
void BSTSingletonSDMBase_KillSDM_6()
{
    if (DAT_1458d3478)
    {
        CombatThreatMap_dtor(DAT_1458d3478);
        DAT_1458d3478 = NULL;
    }
}
}   // namespace f4m_141089d80

// @f4 0x141089db0
// BSTScatterTableKernel<BSTScatterTableTraits<BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >,__int64,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSPointerHandle<Actor,BSUntype   bstscattertable.h:148
namespace f4m_141089dc0 {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor()
{
}
}   // namespace f4m_141089dc0

// @f4 0x141089dc0
// BSTSingletonSDMOpStaticBuffer<CombatCoverMap>::QBuffer   bstsingleton.h:212
namespace f4m_141089dd0 {
extern char DAT_145ad8440;

class BGSProcedureRangeExecState
{
public:
    const void* BSTSingletonSDMOpStaticBuffer_QBuffer() const;
};

const void* BGSProcedureRangeExecState::BSTSingletonSDMOpStaticBuffer_QBuffer() const
{
    return &DAT_145ad8440;
}
}   // namespace f4m_141089dd0

// @f4 0x141089dd0
// BSTSingletonSDMOpStaticBuffer<CombatDialogueManager>::QBuffer   bstsingleton.h:212
namespace f4m_141089de0 {
extern char DAT_145ad83a0;

class BGSProcedureRangeExecState
{
public:
    const void* BSTSingletonSDMOpStaticBuffer_QBuffer_2() const;
};

const void* BGSProcedureRangeExecState::BSTSingletonSDMOpStaticBuffer_QBuffer_2() const
{
    return &DAT_145ad83a0;
}
}   // namespace f4m_141089de0

// @f4 0x141089de0
// BSTSingletonSDMOpStaticBuffer<CombatMagicEffectDataManager>::QBuffer   bstsingleton.h:212
namespace f4m_141089df0 {
extern char DAT_145ad8500;

class BGSProcedureRangeExecState
{
public:
    const void* BSTSingletonSDMOpStaticBuffer_QBuffer_3() const;
};

const void* BGSProcedureRangeExecState::BSTSingletonSDMOpStaticBuffer_QBuffer_3() const
{
    return &DAT_145ad8500;
}
}   // namespace f4m_141089df0

// @f4 0x141089df0
// BSTSingletonSDMOpStaticBuffer<CombatPathManager>::QBuffer   bstsingleton.h:212
namespace f4m_141089e00 {
extern char DAT_145ad8400;

class BGSProcedureRangeExecState
{
public:
    const void* BSTSingletonSDMOpStaticBuffer_QBuffer_4() const;
};

const void* BGSProcedureRangeExecState::BSTSingletonSDMOpStaticBuffer_QBuffer_4() const
{
    return &DAT_145ad8400;
}
}   // namespace f4m_141089e00

// @f4 0x141089e00
// BSTSingletonSDMOpStaticBuffer<CombatPositionMap>::QBuffer   bstsingleton.h:212
namespace f4m_141089e10 {
extern char DAT_145ad84c0;

class BGSProcedureRangeExecState
{
public:
    const void* BSTSingletonSDMOpStaticBuffer_QBuffer_5() const;
};

const void* BGSProcedureRangeExecState::BSTSingletonSDMOpStaticBuffer_QBuffer_5() const
{
    return &DAT_145ad84c0;
}
}   // namespace f4m_141089e10

// @f4 0x141089e10
// BSTSingletonSDMOpStaticBuffer<CombatTargetMap>::QBuffer   bstsingleton.h:212
namespace f4m_141089e20 {
extern char DAT_145ad8480;

class BGSProcedureRangeExecState
{
public:
    const void* BSTSingletonSDMOpStaticBuffer_QBuffer_6() const;
};

const void* BGSProcedureRangeExecState::BSTSingletonSDMOpStaticBuffer_QBuffer_6() const
{
    return &DAT_145ad8480;
}
}   // namespace f4m_141089e20

// @f4 0x141089e20
// BSTSingletonSDMOpStaticBuffer<CombatThreatMap>::QBuffer   bstsingleton.h:212
namespace f4m_141089e30 {
extern char DAT_145ad83b0;

class BGSProcedureRangeExecState
{
public:
    const void* BSTSingletonSDMOpStaticBuffer_QBuffer_7() const;
};

const void* BGSProcedureRangeExecState::BSTSingletonSDMOpStaticBuffer_QBuffer_7() const
{
    return &DAT_145ad83b0;
}
}   // namespace f4m_141089e30

// @f4 0x141089e50
// BSTSingletonSDMBase<BSTSDMTraits<CombatTargetMap,BSTSingletonSDMOpStaticBuffer<CombatTargetMap> > >::QInstancePtr   bstsingleton.h:81
namespace f4m_141089e60 {
extern char DAT_145ad8390;

class BGSProcedureRangeExecState
{
public:
    const void* BSTSingletonSDMBase_QInstancePtr() const;
};

const void* BGSProcedureRangeExecState::BSTSingletonSDMBase_QInstancePtr() const
{
    return &DAT_145ad8390;
}
}   // namespace f4m_141089e60

// @f4 0x141089e60
// HandleDetail::AsKeyStorage<BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >,__int64>::QKey   handletypes.h:117
namespace f4m_141089e70 {
// HandleDetail_AsKeyStorage_QKey: copy dword from arg1 to arg2, return arg2.
// src: reasoned â€” load/store/return-second shape (L42 companion).
int* HandleDetail_AsKeyStorage_QKey(int* src, int* out) { *out = *src; return out; }
}   // namespace f4m_141089e70

// @f4 0x141089e70
// BSTScatterTableEntry<BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >,__int64,BSTScatterTableDefaultKVStorage>::QKey   bstscattertable.h:77
namespace f4m_141089e80 {
// BSTScatterTableEntry_QKey: copy dword from arg1 to arg2, return arg2.
// src: reasoned â€” load/store/return-second shape (L42 companion).
int* BSTScatterTableEntry_QKey(int* src, int* out) { *out = *src; return out; }
}   // namespace f4m_141089e80

// @f4 0x141089e80
// CombatController::QLowMovementDelta   combatcontroller.h:217
namespace f4m_141089e90 {
// src: reasoned - float at offset 0x90
float CombatController_QLowMovementDelta(void* self)
{
    return *(float*)((char*)self + 0x90);
}
}   // namespace f4m_141089e90

// @f4 0x141089e90
// BSTHashMapBase<BSTHashMapTraits<BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >,__int64,BSTDefaultScatterTable<BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >,__int64> > >::QSize   bsthashmap.h:309
namespace f4m_141089ea0 {
struct Obj {
    char m_pad_0x0[0xc];
    int m_a;
    int m_b;
};
int BSTHashMapBase_QSize(Obj* self) { return self->m_a - self->m_b; }
}   // namespace f4m_141089ea0

// @f4 0x141089ea0
// BSTScatterTableBase<BSTScatterTableTraits<BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >,__int64,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSPointerHandle<Actor,BSUntypedP   bstscattertable.h:1243
namespace f4m_141089eb0 {
struct Record_141089eb0
{
    unsigned int unk00;
    unsigned int unk04;
    unsigned int unk08;
};
unsigned int BSTScatterTableBase_QSizeImpl(const Record_141089eb0* record)
{
    return record->unk04 - record->unk08;
}
}   // namespace f4m_141089eb0

// @f4 0x141089eb0
// BSTScatterTableKernel<BSTScatterTableTraits<BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >,__int64,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSPointerHandle<Actor,BSUntype   bstscattertable.h:163
namespace f4m_141089ec0 {
extern char DAT_1437c98e8;

class BGSProcedureRangeExecState
{
public:
    const void* BSTScatterTableKernel_QTerminatorAddr() const;
};

const void* BGSProcedureRangeExecState::BSTScatterTableKernel_QTerminatorAddr() const
{
    return &DAT_1437c98e8;
}
}   // namespace f4m_141089ec0

// @f4 0x141089ec0
// HandleDetail::AsKeyStorage<BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >,__int64>::QValue   handletypes.h:118
namespace f4m_141089ed0 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* HandleDetail_AsKeyStorage_QValue(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_141089ed0

// @f4 0x141089ed0
// BSTScatterTableEntry<BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >,__int64,BSTScatterTableDefaultKVStorage>::QValue   bstscattertable.h:78
namespace f4m_141089ee0 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableEntry_QValue(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_141089ee0

// @f4 0x141089ee0
// BSTScatterTableBase<BSTScatterTableTraits<BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >,__int64,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSPointerHandle<Actor,BSUntypedP   bstscattertable.h:916
namespace f4m_141089ef0 {
// src: modding community
struct MemoryManager;
// src: reasoned
extern "C" void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
// src: reasoned
extern "C" void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
// src: reasoned
extern "C" void MemoryManager_Deallocate(MemoryManager* manager, void* ptr, bool aligned);
// src: reasoned
extern "C" void BSCRC32_GenerateCRC(uint32_t* outHash, uint32_t key, uint32_t seed);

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

// BSTScatterTable<uint32_t, uint64_t> entry; value type unverified  // src: modding community
struct ScatterEntry {
    uint32_t key;
    uint64_t value;
    ScatterEntry* next;
};

// src: modding community
struct BSTScatterTable;
// src: reasoned
extern "C" void BSTScatterTableKernel_SetAt_2(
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

    // BSTScatterTable<uint32_t, uint64_t>::Grow instantiation; exact owner unverified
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
                BSTScatterTableKernel_SetAt_2(this, entries, hash, entry);
            }
            ++entry;
        }
        MemoryManager_Deallocate(MemoryManager::GetSingleton(), oldEntries, false);
    }
}
}   // namespace f4m_141089ef0

// @f4 0x141089ff0
// BSTHashMapBase<BSTHashMapTraits<BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >,__int64,BSTDefaultScatterTable<BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >,__int64> > >::Remove   bsthashmap.h:238
namespace f4m_14108a000 {
struct UnkMap_14108a000
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

struct UnkOwner_14108a000
{
    uint64_t unk00;
    UnkMap_14108a000 map;  // 08
};

void BSCRC32_GenerateCRC(uint32_t* a_hash, uint32_t a_key, uint32_t a_seed);
bool BSTScatterTableKernel_ConditionalRemoveAt(UnkMap_14108a000* a_map, void* a_entries, uint32_t a_hash, const uint32_t* a_key, bool* a_result);

bool BSTHashMapBase_Remove(UnkOwner_14108a000* a_this, const uint32_t* a_key)
{
    UnkMap_14108a000* map = &a_this->map;
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *a_key, 0);
    return BSTScatterTableKernel_ConditionalRemoveAt(map, map->entries, hash, a_key, &result);
}
}   // namespace f4m_14108a000

// @f4 0x14108a040
// BSTScatterTableKernel<BSTScatterTableTraits<BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >,__int64,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSPointerHandle<Actor,BSUntype   bstscattertable.h:691
namespace f4m_14108a050 {
// Removes a key from the chain of its bucket in a scatter table, for callers that do not want the removed key and
// value back; returns whether the key was there.

typedef unsigned int uint32_t;
typedef unsigned long long uint64_t;

// A BSTScatterTable keyed by 32-bit values; a private stand-in until include/ has the type.
class ScatterTable
{
public:
    struct Pair
    {
        uint32_t key;
        uint64_t value;
    };

    struct Entry
    {
        Pair pair;
        Entry* next;
    };

    // The last argument receives the removed key and value (this callee does not fill it).
    bool BSTScatterTableKernel_ConditionalRemoveAt(Entry* table, uint32_t hash, const uint32_t& key, Pair& removed);
    bool BSTScatterTableKernel_Remove(Entry* table, uint32_t hash, const uint32_t& key);
};

bool ScatterTable::BSTScatterTableKernel_Remove(Entry* table, uint32_t hash, const uint32_t& key)
{
    Pair removed;
    return BSTScatterTableKernel_ConditionalRemoveAt(table, hash, key, removed);
}
}   // namespace f4m_14108a050

// @f4 0x14108a090
// BSTScatterTableBase<BSTScatterTableTraits<BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >,__int64,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSPointerHandle<Actor,BSUntypedP   bstscattertable.h:1159
namespace f4m_14108a0a0 {
struct UnkMap_14108a0a0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;
};

void BSCRC32_GenerateCRC(uint32_t* out, uint32_t key, uint32_t seed);
void* BSTScatterTableKernel_ConditionalRemoveAt(UnkMap_14108a0a0* map, void* entries, uint32_t hash, const uint32_t* key, bool* found);

void* BSTScatterTableBase_RemoveImpl(UnkMap_14108a0a0* map, const uint32_t* key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    bool found;
    return BSTScatterTableKernel_ConditionalRemoveAt(map, map->entries, hash, key, &found);
}
}   // namespace f4m_14108a0a0

// @f4 0x14108a100
// BSTScatterTableKernel<BSTScatterTableTraits<BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >,__int64,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSPointerHandle<Actor,BSUntype   bstscattertable.h:370
namespace f4m_14108a110 {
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
extern void BSCRC32_GenerateCRC(uint32_t* result, uint32_t key, uint32_t seed);

bool BSTScatterTableKernel_SetAt_2(HashTable* table, HashEntry* entries, uint32_t hash, const HashEntry* entry)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), entry, sizeof(*entry));
            bucket->next = table->chainEnd;
            --table->freeCount;
        } else {
            HashEntry* freeEntry = BSTScatterTableKernel_GetNewEntry(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC(&residentHash, bucket->key, 0);
            HashEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), entry, sizeof(*entry));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket)
                    home = home->next;
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), entry, sizeof(*entry));
                bucket->next = table->chainEnd;
            }
        }
        inserted = true;
    }
    return inserted;
}
}   // namespace f4m_14108a110

// @f4 0x14108a250
// NiTArray<CombatGroup *,NiTMallocInterface<CombatGroup *> >::SetAt   nitarray.inl:151
namespace f4m_14108a260 {
struct SparsePointerArray
{
    void* allocator;
    void** entries;
    uint16_t capacity;
    uint16_t endIndex;
    uint16_t occupiedCount;
    uint16_t growth;
};

void NiTArray_SetAt(SparsePointerArray* array, uint32_t index, void* const& value)
{
    if (index >= array->endIndex)
    {
        array->endIndex = static_cast<uint16_t>(index + 1);
        if (value)
            ++array->occupiedCount;
    }
    else if (value)
    {
        if (!array->entries[index])
            ++array->occupiedCount;
    }
    else if (array->entries[index])
    {
        --array->occupiedCount;
    }
    array->entries[index] = value;
}
}   // namespace f4m_14108a260

// @f4 0x14108a2c0
// NiTArray<CombatGroup *,NiTMallocInterface<CombatGroup *> >::SetAtGrow   nitarray.inl:189
namespace f4m_14108a2d0 {
struct Object
{
    uint8_t unknown000[0x10];
    uint16_t count;
    uint8_t unknown012[0x4];
    uint16_t offset;
};

void NiTArray_SetSize(Object* object, uint32_t index);
void NiTArray_SetAt(Object* object, uint32_t index, void* context);

uint32_t NiTArray_SetAtGrow(Object* object, uint32_t index, void* context)
{
    if (index >= object->count)
    {
        NiTArray_SetSize(object, object->offset + index);
    }
    NiTArray_SetAt(object, index, context);
    return index;
}
}   // namespace f4m_14108a2d0

// @f4 0x14108a310
// BSTScatterTableBase<BSTScatterTableTraits<BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >,__int64,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSPointerHandle<Actor,BSUntypedP   bstscattertable.h:1077
namespace f4m_14108a320 {
// A hash map whose entry table sits at +0x20.
struct HashMap_14108a320
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC(uint32_t* hash, uint32_t key, uint32_t seed);
bool BSTScatterTableKernel_SetAt(HashMap_14108a320* map, void* entries, uint32_t hash, const uint32_t* key, void* value, bool* existed);
void BSTScatterTableBase_Rehash(HashMap_14108a320* map);

inline uint32_t CalcHash(const uint32_t& key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, key, 0);
    return hash;
}

void BSTScatterTableBase_SetAtImpl_2(HashMap_14108a320* map, const uint32_t* key, void* value)
{
    uint32_t hash = CalcHash(*key);
    bool existed;
    while (!BSTScatterTableKernel_SetAt(map, map->entries, hash, key, value, &existed))
    {
        BSTScatterTableBase_Rehash(map);
    }
}
}   // namespace f4m_14108a320

// @f4 0x14108a3e0
// NiTArray<CombatGroup *,NiTMallocInterface<CombatGroup *> >::SetSize   nitarray.inl:77
namespace f4m_14108a3f0 {
// Resizes a pointer array. Entries above the new size are cleared before the
// block is reallocated, and the vacated slots of the new block are nulled.
// count tracks the number of non-null entries in the array.

struct PointerArray
{
    void* vtable;
    void** data;
    uint16_t capacity;
    uint16_t size;
    uint16_t count;
};

void* NiMalloc(size_t size);
void NiFree_f(void* memory);

void NiTArray_SetSize(PointerArray* array, uint16_t newSize)
{
    if (newSize == array->capacity)
        return;

    if (newSize < array->size)
    {
        for (uint16_t i = newSize; i < array->size; ++i)
        {
            if (array->data[i])
            {
                array->data[i] = 0;
                --array->count;
            }
        }
        array->size = newSize;
    }

    void** oldData = array->data;
    array->capacity = newSize;

    if (newSize != 0)
    {
        array->data = static_cast<void**>(NiMalloc(static_cast<size_t>(newSize) * 8));
        for (uint16_t i = 0; i < array->size; ++i)
            array->data[i] = oldData[i];
        for (uint16_t j = array->size; j < array->capacity; ++j)
            array->data[j] = 0;
    }
    else
    {
        array->data = 0;
    }

    NiFree_f(oldData);
}
}   // namespace f4m_14108a3f0

// @f4 0x142aba480
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_142aba490 {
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
}   // namespace f4m_142aba490

// @f4 0x142aba4b0
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_142aba4c0 {
extern unsigned char BSPointerHandleManager_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_HandleManagerLock()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_142aba4c0

// @f4 0x142aba4c0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_142aba4d0 {
void atexit_f(void (*)());
void destroy_MaxKeyValue();

void init_MaxKeyValue()
{
    atexit_f(destroy_MaxKeyValue);
}
}   // namespace f4m_142aba4d0

// @f4 0x142aba4d0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_142aba4e0 {
void atexit_f(void (*)());
void destroy_MaxKeyValue_2();

void init_MaxKeyValue_2()
{
    atexit_f(destroy_MaxKeyValue_2);
}
}   // namespace f4m_142aba4e0

// @f4 0x142aba4e0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimDB::DBT   bsresourcestreamer.h:162
namespace f4m_142aba4f0 {
void atexit_f(void (*)());
void destroy_MaxKeyValue_3();

void init_MaxKeyValue_3()
{
    atexit_f(destroy_MaxKeyValue_3);
}
}   // namespace f4m_142aba4f0

// @f4 0x142aba4f0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits>    bsresourcestreamer.h:162
namespace f4m_142aba500 {
void atexit_f(void (*)());
void destroy_MaxKeyValue_4();

void init_MaxKeyValue_4()
{
    atexit_f(destroy_MaxKeyValue_4);
}
}   // namespace f4m_142aba500

// @f4 0x142aba500
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_142aba510 {
extern float DEG_1_f;
extern float DEG_15_f;

// Derives one global setting from another at startup.
void init_DEG_15()
{
    DEG_15_f = DEG_1_f * 15.0f;
}
}   // namespace f4m_142aba510

// @f4 0x142aba520
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_142aba530 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_142aba530

// @f4 0x142aba540
// `dynamic initializer for 'DEG_360''   bscoremath.h:58
namespace f4m_142aba550 {
extern float DEG_1_f;
extern float DEG_360_f;

// Derives one global setting from another at startup.
void init_DEG_360()
{
    DEG_360_f = DEG_1_f * 360.0f;
}
}   // namespace f4m_142aba550

// @f4 0x142aba560
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142aba570 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142aba570

// @f4 0x142aba630
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_142aba640 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

// Derives one global setting from another at startup.
void bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_142aba640

// @f4 0x142aba650
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_142aba660 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_142aba660

// @f4 0x142aba670
// AnimationSpeedInformationConstants::`dynamic initializer for 'fMaxDirectionAngleDifferenceToDetermineAlignedSC''   animationspeedinformation.h:148
namespace f4m_142aba680 {
extern float DEG_15_f;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_f;

void AnimationSpeedInformationConstants_init_fMaxDirectionAngleDifferenceToDetermineAlignedSC()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_f = DEG_15_f;
}
}   // namespace f4m_142aba680

// @f4 0x142aba690
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_142aba6a0 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_142aba6a0

// @f4 0x142aba6b0
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_142aba6c0 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_142aba6c0

// @f4 0x142aba6d0
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_142aba6e0 {
extern float fBS2HkScaleSC_f;
extern float vBS2HkScaleSC_f;
extern float DAT_145ad8384;
extern float DAT_145ad8388;

void bhkConvert_init_vBS2HkScaleSC()
{
	vBS2HkScaleSC_f = fBS2HkScaleSC_f;
	DAT_145ad8384 = fBS2HkScaleSC_f;
	DAT_145ad8388 = fBS2HkScaleSC_f;
}
}   // namespace f4m_142aba6e0

// @f4 0x142aba700
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_142aba710 {
extern float fHk2BSScaleSC;
extern float vHk2BSScaleSC_f;
extern float DAT_145ad8374;
extern float DAT_145ad8378;

void bhkConvert_init_vHk2BSScaleSC()
{
	vHk2BSScaleSC_f = fHk2BSScaleSC;
	DAT_145ad8374 = fHk2BSScaleSC;
	DAT_145ad8378 = fHk2BSScaleSC;
}
}   // namespace f4m_142aba710

// @f4 0x142beaae0
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142beaaf0 {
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
}   // namespace f4m_142beaaf0

// @f4 0x142beab40
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142beab50 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue()
{
}
}   // namespace f4m_142beab50

// @f4 0x142beab50
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142beab60 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_2()
{
}
}   // namespace f4m_142beab60

// @f4 0x142beab60
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimD
namespace f4m_142beab70 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_3()
{
}
}   // namespace f4m_142beab70

// @f4 0x142beab70
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTr
namespace f4m_142beab80 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_4()
{
}
}   // namespace f4m_142beab80
