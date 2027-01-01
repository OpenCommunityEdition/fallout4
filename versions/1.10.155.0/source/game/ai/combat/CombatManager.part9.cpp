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

// @f4 0x142beab70
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTr
namespace f4m_142beab80 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_4()
{
}
}   // namespace f4m_142beab80
