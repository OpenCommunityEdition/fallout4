#include "f4_common.h"
#include <new>
#include <xmmintrin.h>
#include <stdint.h>
#include "BSTArray.h"
#include "BSTArray_inst.h"
#include "hkPlanarPrelude.h"
#include "BSTAlignedHeapArrayAllocator_16.h"
#include <intrin.h>
#include "MemoryManager.h"
#include "BSSpinLock.h"

// @f4 0x141dd1f60
// bhkCharProxyManager::RegisterCharProxyController   bhkcharproxymanager.cpp:130
namespace f4m_141dd1f70 {
class bhkCharProxyController;
class bhkCharProxyManager;

namespace BSCRC32 {
void GenerateCRC(unsigned int& crc, unsigned __int64 pointer, unsigned int seed);
}

struct BSTScatterTableDefaultKVStorage;
template <class Key> struct BSTScatterTableDefaultHashPolicy;
template <class Key, class Value, class Storage> struct BSTScatterTableEntry;
template <class Entry> struct BSTScatterTableHeapAllocator;

template <class Key, class Value, class Storage, class HashPolicy, class Allocator, unsigned InitialSize>
struct BSTScatterTableTraits {
    typedef Key KeyType;
    typedef Value ValueType;
    typedef BSTScatterTableEntry<Key, Value, Storage> Entry;
};

template <class Traits> class BSTScatterTableKernel {
protected:
    typedef typename Traits::Entry Entry;
    typedef typename Traits::KeyType Key;
    typedef typename Traits::ValueType Value;

    unsigned int allocatorState;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int freeIndex;
    const Entry* endOfChain;
    unsigned char tableState[8];
    Entry* entries;

public:
    struct NoOpPreviousValueFunctor {};

    template <class PreviousValueFunctor>
    int SetAtIfNotPresent(Entry* entries, unsigned int hash, const Key& key, const Value& value,
                          PreviousValueFunctor& previousValue);
};

template <class Traits> class BSTScatterTableBase : public BSTScatterTableKernel<Traits> {
    friend class bhkCharProxyManager;

    void Rehash();
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    unsigned int GetSize() const { return size; }

    void PushBack(const T& value)
    {
        BSTArrayAllocatorFunctor<Allocator> allocator(this);
        const unsigned int slot = AddUninitialized(allocator, this->capacity, sizeof(T));
        if (slot != static_cast<unsigned int>(-1)) {
            new (static_cast<T*>(this->data) + slot) T(value);
        }
    }
};


class bhkCharProxyManager {
public:
    bool RegisterCharProxyController(bhkCharProxyController* controller);

private:
    typedef bhkCharProxyController* Controller;
    typedef BSTScatterTableEntry<Controller, unsigned int, BSTScatterTableDefaultKVStorage> ControllerEntry;
    typedef BSTScatterTableTraits<Controller, unsigned int, BSTScatterTableDefaultKVStorage,
                                 BSTScatterTableDefaultHashPolicy<Controller>,
                                 BSTScatterTableHeapAllocator<ControllerEntry>, 8> ControllerIndexTraits;

    unsigned char managerState[0x10];
    BSTArray<Controller> controllers;
    unsigned char indexState[8];
    BSTScatterTableBase<ControllerIndexTraits> controllerIndices;
};

// src: PC_PDB_2019 0x141dd4190
bool bhkCharProxyManager::RegisterCharProxyController(bhkCharProxyController* controller)
{
    const Controller registeredController = controller;
    const unsigned int index = controllers.GetSize();
    BSTScatterTableBase<ControllerIndexTraits>& indices = controllerIndices;
    unsigned int hash;
    BSCRC32::GenerateCRC(hash, reinterpret_cast<unsigned __int64>(controller), 0);
    const unsigned int controllerHash = hash;
    BSTScatterTableKernel<ControllerIndexTraits>::NoOpPreviousValueFunctor previousValue;
    int result = indices.SetAtIfNotPresent(indices.entries, controllerHash, controller, index, previousValue);
    while (result == 0) {
        indices.Rehash();
        result = indices.SetAtIfNotPresent(indices.entries, controllerHash, controller, index, previousValue);
    }
    const bool inserted = result == 1;
    if (inserted) {
        controllers.PushBack(registeredController);
    }
    return inserted;
}
}   // namespace f4m_141dd1f70

// @f4 0x141dd2060
// bhkCharProxyManager::UnregisterCharProxyController   bhkcharproxymanager.cpp:146
namespace f4m_141dd2070 {
class bhkCharProxyController;

namespace BSCRC32 {
void GenerateCRC(unsigned &aiCRC, unsigned __int64 auiData, unsigned aInitialValue);
}

struct ControllerEntry {
  bhkCharProxyController *key;
  unsigned int value;
  ControllerEntry *next;
  ControllerEntry(bhkCharProxyController *const &k, const unsigned &v, ControllerEntry *link)
      : key(k), value(v), next(link) {}
};
struct NoOpPreviousValueFunctor {};

struct ControllerIndexTable {
  unsigned int hashPolicy;
  unsigned int uiCapacity;
  unsigned int uiFree;
  unsigned int uiLastFree;
  ControllerEntry *pSentinel;
  void *pAllocator;
  ControllerEntry *pTable;

  bool BSTScatterTableKernel_SetAt(ControllerEntry *apTable, unsigned int auiHashValue,
                     bhkCharProxyController *const &aKey, const unsigned int &aValue,
                     NoOpPreviousValueFunctor &arPreviousValueHandler);
  void BSTScatterTableBase_Rehash();

  static unsigned int Hash(bhkCharProxyController *const &key) {
    unsigned int crc;
    BSCRC32::GenerateCRC(crc, reinterpret_cast<unsigned __int64>(key), 0);
    return crc;
  }
  __forceinline bool GetAndRemove(bhkCharProxyController *const &key, unsigned int &value) {
    unsigned int hash = Hash(key);
    if (pTable) {
      ControllerEntry *entry = pTable + (hash & (uiCapacity - 1));
      if (entry->next) {
        ControllerEntry *prev = 0;
        do {
          if (entry->key == key) {
            ControllerEntry *next = entry->next;
            value = entry->value;
            if (next == pSentinel) {
              if (prev)
                prev->next = pSentinel;
              entry->next = 0;
            } else {
              entry->next = 0;
              memcpy_s(entry, sizeof(*entry), next, sizeof(*next));
              next->next = 0;
            }
            ++uiFree;
            return true;
          }
          prev = entry;
          entry = entry->next;
        } while (entry != pSentinel);
      }
    }
    return false;
  }
  __forceinline void SetAt(bhkCharProxyController *const &key, const unsigned int &value) {
    unsigned int hash = Hash(key);
    NoOpPreviousValueFunctor functor;
    while (!BSTScatterTableKernel_SetAt(pTable, hash, key, value, functor))
      BSTScatterTableBase_Rehash();
  }
};

// Entry allocation takes the table kernel and its slots separately.
extern ControllerEntry *BSTScatterTableKernel_GetNewEntry(ControllerIndexTable *self, ControllerEntry *apTable);

// @f4-second-body 0x141dd2bd0
bool ControllerIndexTable::BSTScatterTableKernel_SetAt(ControllerEntry *apTable, unsigned int auiHashValue,
                                         bhkCharProxyController *const &aKey,
                                         const unsigned int &aValue,
                                         NoOpPreviousValueFunctor &arPreviousValueHandler) {
  bool result = false;
  if (apTable) {
    ControllerEntry *slot = &apTable[(uiCapacity - 1) & size_t(auiHashValue)];
    if (!slot->next) {
      new (slot) ControllerEntry(aKey, aValue, pSentinel);
      --uiFree;
      result = true;
    } else {
      ControllerEntry *current = slot;
      do {
        if (current->key == aKey) {
          current->value = aValue;
          result = true;
          break;
        }
        current = current->next;
      } while (current != pSentinel);
      if (!result) {
        ControllerEntry *available = BSTScatterTableKernel_GetNewEntry(this, apTable);
        if (available) {
          unsigned hash;
          BSCRC32::GenerateCRC(hash, reinterpret_cast<size_t>(slot->key), 0);
          ControllerEntry *head = &apTable[(uiCapacity - 1) & size_t(hash)];
          if (slot == head) {
            new (available) ControllerEntry(aKey, aValue, slot->next);
            slot->next = available;
          } else {
            while (head->next != slot)
              head = head->next;
            memcpy_s(available, sizeof(ControllerEntry), slot, sizeof(ControllerEntry));
            head->next = available;
            new (slot) ControllerEntry(aKey, aValue, pSentinel);
          }
          result = true;
        }
      }
    }
  }
  return result;
}

struct ControllerIndexMap {
  void *pAllocator;
  ControllerIndexTable kernel;

  __forceinline bool GetAndRemove(bhkCharProxyController *const &key, unsigned int &value) {
    return kernel.GetAndRemove(key, value);
  }

  __forceinline void SetAt(bhkCharProxyController *const &key, const unsigned int &value) {
    kernel.SetAt(key, value);
  }
};

class ControllerArray : public BSTArray<bhkCharProxyController *, BSTArrayHeapAllocator> {
public:
  bhkCharProxyController *&operator[](unsigned int i) {
    return static_cast<bhkCharProxyController **>(data)[i];
  }
  __forceinline void RemoveFast(unsigned int auiIndex, bhkCharProxyController *&last) {
    unsigned int oldSize = size;
    last = (*this)[oldSize - 1];
    unsigned int count = oldSize - auiIndex - 1;
    unsigned int moved = count < 1 ? count : 1;
    MoveItems(data, auiIndex, oldSize - moved, moved, sizeof(bhkCharProxyController *));
    --size;
  }
};

class bhkIWorldStepListener {
public:
  virtual ~bhkIWorldStepListener();
  void *listenerData;
};

class bhkCharProxyManager : public bhkIWorldStepListener {
public:
  bool UnregisterCharProxyController(bhkCharProxyController *apController);

  ControllerArray ProxyControllersA;
  ControllerIndexMap mProxyControllerIndex;
};

// src: PC_PDB_2019 0x141dd2070
bool bhkCharProxyManager::UnregisterCharProxyController(bhkCharProxyController *apController) {
  unsigned int index;
  bool success = false;
  if (mProxyControllerIndex.GetAndRemove(apController, index)) {
    bhkCharProxyController *plastController;
    ProxyControllersA.RemoveFast(index, plastController);
    success = true;
    if (plastController != apController)
      mProxyControllerIndex.SetAt(plastController, index);
  }
  return success;
}
}   // namespace f4m_141dd2070

// @f4 0x141dd2210
// bhkCharProxyManager::IsCharProxyControllerRegistered   bhkcharproxymanager.cpp:168
namespace f4m_141dd2220 {
extern "C" void BSCRC32_GenerateCRC(uint32_t* hash, uint64_t key, uint32_t seed);

class bhkCharProxyController;

struct ProxyControllerIndexEntry {
    bhkCharProxyController* key;
    void* value;
    ProxyControllerIndexEntry* next;
};

struct ProxyControllerIndexTable {
    uint8_t pad0[0x1c];
    uint32_t capacity;
    uint8_t pad20[8];
    ProxyControllerIndexEntry* sentinel;
    uint8_t pad30[8];
    ProxyControllerIndexEntry* entries;

    __forceinline ProxyControllerIndexEntry* find(bhkCharProxyController* const& key) const
    {
        uint32_t hash;
        BSCRC32_GenerateCRC(&hash, (uint64_t)key, 0);
        ProxyControllerIndexEntry* result = 0;
        if (entries) {
            ProxyControllerIndexEntry* entry = &entries[hash & (capacity - 1)];
            if (entry && entry->next) {
                do {
                    if (entry->key == key) { result = entry; break; }
                    entry = entry->next;
                } while (entry && entry != sentinel);
            }
        }
        return result;
    }
};

class bhkIWorldStepListener {
public:
    virtual ~bhkIWorldStepListener() {}
};

class bhkCharProxyManager : public bhkIWorldStepListener {
public:
    bool IsCharProxyControllerRegistered(bhkCharProxyController* apController) const;

private:
    uint8_t pad10[0x10];
    ProxyControllerIndexTable mProxyControllerIndex;
};

// src: PC_PDB_2019 0x141dd2220
bool bhkCharProxyManager::IsCharProxyControllerRegistered(bhkCharProxyController* apController) const
{
    return mProxyControllerIndex.find(apController) ? true : false;
}
}   // namespace f4m_141dd2220

// @f4 0x141dd22a0
// bhkCharProxyManager::UnregisterAllCharProxyControllers   bhkcharproxymanager.cpp:176
namespace f4m_141dd22b0 {
struct Item
{
    uint8_t unknown000[0x8];
    void* unknown008;
    uint64_t unknown010;
};

struct Object
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
    uint8_t unknown018[0x8];
    uint32_t unknown020;
    uint8_t unknown024[0x10];
    uint32_t count;
    uint32_t unknown038;
    uint32_t unknown03c;
    uint8_t unknown040[0x10];
    Item* items;
};

void BSTScatterTableKernel_NoOpFunctor(Item* item, void** data);

void bhkCharProxyManager_UnregisterAllCharProxyControllers(Object* object)
{
    if (object->unknown010 != 0)
        object->unknown020 = 0;

    Item* items = object->items;
    if (items != NULL)
    {
        uint32_t remaining = object->count;
        while (remaining--)
        {
            if (items->unknown010 != 0)
            {
                BSTScatterTableKernel_NoOpFunctor(items, &items->unknown008);
                items->unknown010 = 0;
            }
            ++items;
        }
    }
    else
    {
        object->count = 0;
    }

    uint32_t finalCount = object->count;
    object->unknown038 = finalCount;
    object->unknown03c = finalCount;
}
}   // namespace f4m_141dd22b0

// @f4 0x141dd2740
// bhkCharProxyManager::BeforeWholePhysicsUpdate_FinishImpl   bhkcharproxymanager.cpp:219
namespace f4m_141dd2750 {
// hkMonitorStream thread-local slot and the shared timer-end marker string (as in the verified 0x142010e50).
extern unsigned long hkMonitorStream_m_instance;
extern const char DAT_142c630d0[];

class hkMonitorStream
{
public:
    struct TimerCommand
    {
        const char* m_commandAndMonitor;
        hkUint32 m_time0;
        hkUint32 m_time1;
    };

    static hkMonitorStream* getInstance() { return static_cast<hkMonitorStream*>(TlsGetValue(hkMonitorStream_m_instance)); }

    void timerCommand(const char* commandAndMonitor)
    {
        if (m_end < m_capacityMinus16)
        {
            TimerCommand* command = reinterpret_cast<TimerCommand*>(m_end);
            command->m_commandAndMonitor = commandAndMonitor;
            command->m_time0 = static_cast<hkUint32>(__rdtsc());
            m_end = reinterpret_cast<char*>(command + 1);
        }
    }

    char* m_start;
    char* m_end;
    char* m_capacity;
    char* m_capacityMinus16;
};

typedef BSTAlignedHeapArrayAllocator<16>::BSTAlignedHeapArrayAllocator_Allocator AlignedAllocator16;

// src: PC_PDB_2019 (BSTArray<T, Allocator>; Clear(bool) as in its kept copy 0x141d7abd0)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    T& operator[](uint32_t auiIndex) { return static_cast<T*>(this->pBuffer)[auiIndex]; }

    void Clear(bool abFreeMemory = true)
    {
        if (this->pBuffer)
        {
            DestructItems(0, size);
            if (abFreeMemory)
                Deallocate();
            size = 0;
        }
    }

private:
    // the game's is BSTAlignedHeapArrayAllocatorBase::Deallocate, which the shared header does not declare; never
    // reached here (Clear(false))
    void Deallocate();

    void DestructItems(uint32_t auiStart, uint32_t auiCount)
    {
        T* p = static_cast<T*>(this->pBuffer) + auiStart;
        for (uint32_t i = 0; i < auiCount; ++i)
            p[i].~T();
    }
};

class bhkIWorldStepListener
{
public:
    virtual ~bhkIWorldStepListener();
    virtual void BeforeWholePhysicsUpdate_FinishImpl() = 0;

    void* pUnk08;
};

class bhkCharProxyController;

class bhkCharProxyManager : public bhkIWorldStepListener
{
public:
    // src: reasoned name (one 48-byte interaction record)
    struct HkObjectInteraction
    {
        hkVector4f kUnk00;
        hkVector4f kUnk10;
        hkVector4f kUnk20;
    };

    // src: PC_PDB_2019 (bhkCharProxyManager::DeferredHkObjectInteractionsCmd, 0x18)
    struct DeferredHkObjectInteractionsCmd
    {
        bhkCharProxyController* pController;
        hkArray<HkObjectInteraction> kInteractions;
    };

    // src: PC_PDB_2019 (bhkCharProxyManager::ThreadLocalCharRBDeferredCmds, 0x60)
    struct ThreadLocalCharRBDeferredCmds
    {
        // element types of the first three arrays are not known; they are trivially destructible (Clear only resets size)
        BSTArray<bhkCharProxyController*, AlignedAllocator16> kCmdA;
        BSTArray<bhkCharProxyController*, AlignedAllocator16> kCmdB;
        BSTArray<bhkCharProxyController*, AlignedAllocator16> kCmdC;
        BSTArray<DeferredHkObjectInteractionsCmd, AlignedAllocator16> kInteractionCmds;
    };

    virtual void BeforeWholePhysicsUpdate_FinishImpl();

    char cUnk10[0x58 - 0x10];
    BSTArray<ThreadLocalCharRBDeferredCmds, AlignedAllocator16> DeferredCommandsA;   // 0x58
};

// bhkCharProxyController::BeforeWholePhysicsUpdate_Finish: by address, because the kit spells the allocator
// BSTAlignedHeapArrayAllocator_Allocator (its decorated name has ...Allocator@?$BSTAlignedHeapArrayAllocator@$0BA@)
void bhkCharProxyController_BeforeWholePhysicsUpdate_Finish(const BSTArray<bhkCharProxyManager::ThreadLocalCharRBDeferredCmds, AlignedAllocator16>* apCommands);

// src: PC_PDB_2019 0x141dd2750
void bhkCharProxyManager::BeforeWholePhysicsUpdate_FinishImpl()
{
    hkMonitorStream* monitor = hkMonitorStream::getInstance();
    monitor->timerCommand("TtbhkCharProxyManager-BeforeWholePhysicsUpdate_Finish");
    bhkCharProxyController_BeforeWholePhysicsUpdate_Finish(&DeferredCommandsA);
    for (uint32_t i = 0; i < DeferredCommandsA.size; ++i)
    {
        DeferredCommandsA[i].kCmdA.Clear(false);
        DeferredCommandsA[i].kCmdB.Clear(false);
        DeferredCommandsA[i].kCmdC.Clear(false);
        DeferredCommandsA[i].kInteractionCmds.Clear(false);
    }
    monitor->timerCommand(DAT_142c630d0);
}
}   // namespace f4m_141dd2750

// @f4 0x141dd28d0
// bhkCharProxyManager::AfterWholePhysicsUpdate_GenerateGraphImpl   bhkcharproxymanager.cpp:238
namespace f4m_141dd28e0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern unsigned long hkMonitorStream_m_instance;
extern const char DAT_142c630d0[];

struct ProfileEntry {
    const char* label;
    uint32_t ticks;
};

struct ProfileStack {
    char field_00[8];
    ProfileEntry* top;
    char field_10[8];
    ProfileEntry* limit;

    void Push(const char* label)
    {
        if (top < limit) {
            ProfileEntry* entry = top;
            entry->label = label;
            entry->ticks = static_cast<uint32_t>(__rdtsc());
            top = entry + 1;
        }
    }
};

struct CharProxy;
void bhkCharProxyController_AfterWholePhysicsUpdate(CharProxy* proxy);

class bhkCharProxyManager {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void AfterWholePhysicsUpdate();

    char field_08[8];
    BSTArrayHeapAllocator allocator;
    BSTArrayBase proxies;
};

// src: RTTI (class, virtual function slot 9); method name from the timer label string in the executable
void bhkCharProxyManager::AfterWholePhysicsUpdate()
{
    ProfileStack* stack = static_cast<ProfileStack*>(TlsGetValue(hkMonitorStream_m_instance));
    stack->Push("TtbhkCharProxyManager-AfterWholePhysicsUpdate");

    for (uint32_t index = 0; index < proxies.size; ++index)
        bhkCharProxyController_AfterWholePhysicsUpdate(static_cast<CharProxy**>(allocator.data)[index]);

    stack->Push(DAT_142c630d0);
}
}   // namespace f4m_141dd28e0

// @f4 0x141dd3260
// `anonymous namespace'::CharProxyBeforeWholePhysicsUpdateTask::`scalar deleting destructor'
namespace f4m_141dd3270 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

struct HavokAllocator
{
    virtual void* Allocate(int32_t size);
    virtual void* AllocateAligned(int32_t size);
    virtual void Free(void* memory, int32_t size);
};

struct HavokMemoryRouter
{
    struct AllocatorState { void* allocator; void* start; void* cursor; void* end; };
    AllocatorState stack;
    AllocatorState temporary;
    HavokAllocator* debugAllocator;
    HavokAllocator* solverAllocator;
    HavokAllocator* timerAllocator;
    HavokAllocator* heap;
};

struct CharProxyBeforeWholePhysicsUpdateTask
{
    void* dispatch;
    uint16_t references;
    uint16_t allocationSize;
    CharProxyBeforeWholePhysicsUpdateTask* CharProxyBeforeWholePhysicsUpdateTask_scalar_deleting_destructor(uint32_t flags);
};

extern unsigned long hkMemoryRouter_s_memoryRouter;
extern void* DAT_142c4a7c0[];

CharProxyBeforeWholePhysicsUpdateTask* CharProxyBeforeWholePhysicsUpdateTask::CharProxyBeforeWholePhysicsUpdateTask_scalar_deleting_destructor(uint32_t flags)
{
    dispatch = DAT_142c4a7c0;
    if (flags & 1)
    {
        const uint16_t allocation = allocationSize;
        int32_t size = 0x30;
        if (allocation != 0xffff)
            size = allocation;
        HavokMemoryRouter* router = static_cast<HavokMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        router->heap->Free(this, size);
    }
    return this;
}
}   // namespace f4m_141dd3270

// @f4 0x141dd3ed0
// `anonymous namespace'::CharProxyBeforeWholePhysicsUpdateTask::process   bhkcharproxymanager.cpp:44
namespace f4m_141dd3ee0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);
extern unsigned long hkMonitorStream_m_instance;
extern "C" char DAT_142e44e90[];
extern "C" char DAT_142c630d0[];
extern "C" unsigned long hknpSimulationContext_getCurrentThreadNumber();
extern "C" void bhkCharProxyController_BeforeWholePhysicsUpdate(void* owner, void* element);
extern __declspec(thread) unsigned char bhkAutoWorldMark_UseEmptyMarks[];

struct ProfileEvent {
    void* vftable;
    unsigned int ticks;
};

struct ProfileLog {
    unsigned __int64 unk00;
    ProfileEvent* current;
    unsigned __int64 unk10;
    ProfileEvent* end;
};

struct PhysicsRecord {
    unsigned char data[96];
};

struct ProxyRecord {
    unsigned char data[24];
};

struct TaskOwner {
    unsigned char unk00[0x8b8];
    void* activeElement;
};

struct CharProxyTask {
    unsigned char unk00[0x10];
    TaskOwner* owner;
    PhysicsRecord** physicsRecords;
    ProxyRecord** proxyRecords;
};

void CharProxyBeforeWholePhysicsUpdateTask_process(CharProxyTask* self)
{
    ProfileLog* log = (ProfileLog*)TlsGetValue(hkMonitorStream_m_instance);
    if (log->current < log->end) {
        ProfileEvent* event = log->current;
        event->vftable = DAT_142e44e90;
        event->ticks = (unsigned int)__rdtsc();
        log->current = event + 1;
    }

    bhkAutoWorldMark_UseEmptyMarks[0] = 1;

    unsigned long index = hknpSimulationContext_getCurrentThreadNumber();
    self->owner->activeElement = &(*self->physicsRecords)[index];
    bhkCharProxyController_BeforeWholePhysicsUpdate(self->owner, &(*self->proxyRecords)[index]);
    self->owner->activeElement = 0;

    bhkAutoWorldMark_UseEmptyMarks[0] = 0;

    if (log->current < log->end) {
        ProfileEvent* event = log->current;
        event->vftable = DAT_142c630d0;
        event->ticks = (unsigned int)__rdtsc();
        log->current = event + 1;
    }
}
}   // namespace f4m_141dd3ee0

// @f4 0x141dd3fc0
// `anonymous namespace'::CharProxyBeforeWholePhysicsUpdateTriggerSeenTask::process   bhkcharproxymanager.cpp:85
namespace f4m_141dd3fd0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);

extern unsigned int hkMonitorStream_m_instance;              // TLS index of the monitor stream
extern __declspec(thread) bool bhkAutoWorldMark_UseEmptyMarks;   // thread flag at TLS offset 0x1539
extern const char DAT_142e44f40[];              // timer begin tag
extern const char DAT_142c630d0[];              // timer end tag

struct hkTimerCommand {
    const char* m_commandAndMonitor;
    unsigned int m_time0;
};

struct hkMonitorStream {
    // Field names follow the Havok monitor stream layout (assumed).
    char* m_start;                              // +0x00
    char* m_end;                                // +0x08
    char* m_capacity;                           // +0x10
    char* m_capacityMinus16;                    // +0x18

    void addTimer(const char* apTag)
    {
        if (m_end < m_capacityMinus16) {
            hkTimerCommand* pCommand = (hkTimerCommand*)m_end;
            pCommand->m_commandAndMonitor = apTag;
            pCommand->m_time0 = (unsigned int)__rdtsc();
            m_end = (char*)(pCommand + 1);
        }
    }
};

struct hknpSimulationContext { static int getCurrentThreadNumber(); };

struct hknpThreadData { char unknown00[0x60]; };

struct bhkCharProxyController {
    char unknown00[0x8B8];
    hknpThreadData* pThreadData;                // +0x8B8
    void BeforeWholePhysicsUpdate_UpdateTriggersSeen();
};

struct hknpThreadDataArray { hknpThreadData* pFirst; };

namespace {
class CharProxyBeforeWholePhysicsUpdateTriggerSeenTask {
public:
    unsigned long long uiUnknown08;      // meaning unknown
    bhkCharProxyController* pController;        // +0x10
    hknpThreadDataArray* pThreadDatas;          // +0x18

    virtual void UnknownVirtual00();
    virtual void UnknownVirtual08();
    virtual void UnknownVirtual10();
    virtual void UnknownVirtual18();
    virtual void process();
};

// src: PC_PDB_2019 0x141dd3fd0
void CharProxyBeforeWholePhysicsUpdateTriggerSeenTask::process()
{
    hkMonitorStream* pStream = (hkMonitorStream*)TlsGetValue(hkMonitorStream_m_instance);
    pStream->addTimer(DAT_142e44f40);
    bhkAutoWorldMark_UseEmptyMarks = true;
    pController->pThreadData = pThreadDatas->pFirst + (unsigned int)hknpSimulationContext::getCurrentThreadNumber();
    pController->BeforeWholePhysicsUpdate_UpdateTriggersSeen();
    pController->pThreadData = 0;
    bhkAutoWorldMark_UseEmptyMarks = false;
    pStream->addTimer(DAT_142c630d0);
}
}
}   // namespace f4m_141dd3fd0
