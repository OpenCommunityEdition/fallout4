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

// @f4 0x141dd2320
// bhkCharProxyManager::DeferredHkObjectInteractionsCmd::DeferredHkObjectInteractionsCmd   bhkcharproxymanager.cpp:30
namespace f4m_141dd2330 {
struct hkArr_141dd2330 {
    void* data;
    int32_t size;
    int32_t capacityAndFlags;
};

struct Obj_141dd2330 {
    void* first;
    hkArr_141dd2330 arr;
};

extern char hkContainerHeapAllocator_s_alloc;
void hkArrayBase_append(hkArr_141dd2330* arr, void* typeInfo, void* srcData, int32_t srcSize);

Obj_141dd2330* bhkCharProxyManager_DeferredHkObjectInteractionsCmd_ctor(Obj_141dd2330* self, const Obj_141dd2330* src)
{
    self->first = src->first;
    hkArr_141dd2330* a = &self->arr;
    a->data = 0;
    a->size = 0;
    a->capacityAndFlags = 0x80000000;
    hkArrayBase_append(a, &hkContainerHeapAllocator_s_alloc, src->arr.data, src->arr.size);
    return self;
}
}   // namespace f4m_141dd2330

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

// @f4 0x141dd2970
// BSCRC32::CRC<bhkCharProxyController *>   bscrc32.h:107
namespace f4m_141dd2980 {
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
}   // namespace f4m_141dd2980

// @f4 0x141dd2990
// BSCRC32::CRC<bhkCharProxyController *>   bscrc32.h:96
namespace f4m_141dd29a0 {
void BSCRC32_GenerateCRC(uint32_t*, uint64_t, uint32_t);

uint32_t BSCRC32_CRC_2(uint64_t* source, uint32_t scale, uint32_t count)
{
    uint32_t value;
    BSCRC32_GenerateCRC(&value, *source, scale);
    return value;
}
}   // namespace f4m_141dd29a0

// @f4 0x141dd29b0
// BSTScatterTableKernel<BSTScatterTableTraits<bhkCharProxyController *,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<bhkCharProxyController *>,BSTScatterTableHeapAllocato   bstscattertable.h:606
namespace f4m_141dd29c0 {
struct ScatterTableEntry141dd29c0
{
    uint64_t key;
    uint32_t value;
    ScatterTableEntry141dd29c0* next;
};

struct ScatterTable141dd29c0
{
    uint32_t pad00;
    uint32_t capacity;
    uint32_t free;
    uint32_t good;
    ScatterTableEntry141dd29c0* sentinel;
};

// src: reasoned name (BSTScatterTable remove: finds the key in its bucket chain, hands the value out, unlinks it)
bool ScatterTable_Remove_141dd29c0(ScatterTable141dd29c0* table, ScatterTableEntry141dd29c0* entries, uint32_t hash, const uint64_t* key, uint32_t** value)
{
    bool removed = false;
    if (entries) {
        ScatterTableEntry141dd29c0* entry = &entries[hash & (table->capacity - 1)];
        if (entry->next) {
            ScatterTableEntry141dd29c0* previous = 0;
            do {
                if (entry->key == *key) {
                    removed = true;
                    **value = entry->value;
                    ScatterTableEntry141dd29c0* next = entry->next;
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
}   // namespace f4m_141dd29c0

// @f4 0x141dd2ab0
// Find<bhkCharProxyController *,ArrayEqualFunctor<bhkCharProxyController *,NiPointer<bhkCharProxyController> >,BSTArrayHeapAllocator,NiPointer<bhkCharProxyController> >   bstarrayalg.h:197
namespace f4m_141dd2ac0 {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t Find_f(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_141dd2ac0

// @f4 0x141dd2b00
// Find<bhkCharProxyController *,BSTArrayHeapAllocator,NiPointer<bhkCharProxyController> >   bstarrayalg.h:220
namespace f4m_141dd2b10 {
// The same machine code as Find<BSTEventSink<MovementMessageUpdateRequestImmediate>*,BSTArrayHeapAllocator,BSTEventSink<MovementMessageUpdateRequestImmediate>*>(BSTArray<BSTEventSink<MovementMessageUpdateRequestImmediate>*,BSTArrayHeapAllocator>&,BSTEventSink<MovementMessageUpdateRequestImmediate>*&) (0x14001cf40); the declarations below are named after that copy's types.

struct BSTEventSinkMovementMessageUpdateRequestImmediate;  // BSTEventSink<MovementMessageUpdateRequestImmediate>

// BSTArray<BSTEventSink<MovementMessageUpdateRequestImmediate>*, BSTArrayHeapAllocator>
struct BSTEventSinkMovementMessageUpdateRequestImmediatePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t Find_2(BSTEventSinkMovementMessageUpdateRequestImmediatePtrArray& array, BSTEventSinkMovementMessageUpdateRequestImmediate*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkMovementMessageUpdateRequestImmediate**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_141dd2b10

// @f4 0x141dd2b50
// BSTScatterTableKernel<BSTScatterTableTraits<bhkCharProxyController *,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<bhkCharProxyController *>,BSTScatterTableHeapAllocato   bstscattertable.h:342
namespace f4m_141dd2b60 {
struct HashEntry
{
    unsigned long long key;     // 00
    unsigned long long value;   // 08
    HashEntry* next;            // 10
};

struct HashTableHeader_141dd2b60
{
    unsigned int pad00;         // 00
    unsigned int capacity;      // 04
    unsigned long long pad08;   // 08
    HashEntry* sentinel;        // 10
};

bool BSTScatterTableKernel_GetAt(HashTableHeader_141dd2b60* table, HashEntry* entries, unsigned int hash, const unsigned long long* key)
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
}   // namespace f4m_141dd2b60

// @f4 0x141dd2bc0
// BSTScatterTableKernel<BSTScatterTableTraits<bhkCharProxyController *,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<bhkCharProxyController *>,BSTScatterTableHeapAllocato   bstscattertable.h:438
namespace f4m_141dd2bd0 {
struct HashEntry
{
    uint64_t key;
    uint32_t value;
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
extern void BSCRC32_GenerateCRC(uint32_t* result, uint64_t key, uint32_t seed);

inline void Construct(HashEntry* entry, const uint64_t* key, const uint32_t* value, HashEntry* next)
{
    entry->key = *key;
    entry->value = *value;
    entry->next = next;
}

inline HashEntry* Find(HashTable* table, HashEntry* start, const uint64_t* key)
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
bool BSTScatterTableKernel_SetAt(HashTable* table, HashEntry* entries, uint32_t hash, const uint64_t* key, const uint32_t* value)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            Construct(bucket, key, value, table->chainEnd);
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
                    BSCRC32_GenerateCRC(&residentHash, bucket->key, 0);
                    HashEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
                    if (bucket == home) {
                        Construct(freeEntry, key, value, bucket->next);
                        bucket->next = freeEntry;
                    } else {
                        while (home->next != bucket) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                        home->next = freeEntry;
                        Construct(bucket, key, value, table->chainEnd);
                    }
                    inserted = true;
                }
            }
        }
    }
    return inserted;
}
}   // namespace f4m_141dd2bd0

// @f4 0x141dd2ea0
// BSTScatterTableBase<BSTScatterTableTraits<bhkCharProxyController *,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<bhkCharProxyController *>,BSTScatterTableHeapAllocator<   bstscattertable.h:1098
namespace f4m_141dd2eb0 {
struct Key
{
    uint64_t value;
};
struct Entry;
struct Value;
struct InsertResult;
struct Table
{
    uint8_t countsAndPolicy[0x20];
    Entry* entries;
};

void BSCRC32_GenerateCRC(uint32_t* hash, uint64_t key, uint32_t seed);
uint32_t BSTScatterTableKernel_SetAtIfNotPresent(Table* table, Entry* entries, uint32_t hash, const Key* key,
                       const Value* value, InsertResult* result);
void BSTScatterTableBase_Rehash(Table* table);

bool BSTScatterTableBase_SetAtIfNotPresentImpl(Table* table, const Key* key, const Value* value, InsertResult* result)
{
    uint32_t computedHash;
    BSCRC32_GenerateCRC(&computedHash, key->value, 0);
    const uint32_t hash = computedHash;

    uint32_t status = BSTScatterTableKernel_SetAtIfNotPresent(table, table->entries, hash, key, value, result);
    while (!status)
    {
        BSTScatterTableBase_Rehash(table);
        status = BSTScatterTableKernel_SetAtIfNotPresent(table, table->entries, hash, key, value, result);
    }
    return status == 1;
}
}   // namespace f4m_141dd2eb0

// @f4 0x141dd2f40
// BSTScatterTableBase<BSTScatterTableTraits<bhkCharProxyController *,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<bhkCharProxyController *>,BSTScatterTableHeapAllocator<   bstscattertable.h:1058
namespace f4m_141dd2f50 {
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
void BSTScatterTableBase_SetAtImpl(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt(table, table->entries, keyHash, key, value, extra)) {
        BSTScatterTableBase_Rehash(table);
    }
}
}   // namespace f4m_141dd2f50

// @f4 0x141dd3030
// BSTArray<bhkCharProxyManager::AddDynamicBodyContactCmd,BSTAlignedHeapArrayAllocator<16>::Allocator>::BSTArray<bhkCharProxyManager::AddDynamicBodyContactCmd,BSTAlignedHeapArrayAllocator<16>::Allocator>   bstarray.inl:43
namespace f4m_141dd3040 {
// The allocator and the count are built by their own constructors, which the
// shared headers do not declare yet: they are called by placeholder.
void BSTAlignedHeapArrayAllocatorBase_ctor(BSTArrayHeapAllocator* self);
void BSTArrayBase_ctor(BSTArrayBase* self);

// A record's dynamic array: the heap allocator first, its count at 0x10.
struct RecordArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase count;
};

// Builds the allocator and the count of the array inside a record.
RecordArray* BSTArray_ctor(RecordArray* self)
{
    BSTAlignedHeapArrayAllocatorBase_ctor(&self->allocator);
    BSTArrayBase_ctor(&self->count);
    return self;
}
}   // namespace f4m_141dd3040

// @f4 0x141dd3050
// BSTArray<bhkCharProxyManager::DeferredHkObjectInteractionsCmd,BSTAlignedHeapArrayAllocator<16>::Allocator>::BSTArray<bhkCharProxyManager::DeferredHkObjectInteractionsCmd,BSTAlignedHeapArrayAllocator<1   bstarray.inl:43
namespace f4m_141dd3060 {
extern "C" {
void BSTAlignedHeapArrayAllocatorBase_ctor(void* self);
void BSTArrayBase_ctor(void* self);
}

// BSTArray_ctor_2: construct the array allocator and base, then return it.
void* BSTArray_ctor_2(void* array)
{
    BSTAlignedHeapArrayAllocatorBase_ctor(array);
    BSTArrayBase_ctor((char*)array + 0x10);
    return array;
}
}   // namespace f4m_141dd3060

// @f4 0x141dd3070
// BSTArray<bhkCharProxyManager::HandleBumpedCharacterCmd,BSTAlignedHeapArrayAllocator<16>::Allocator>::BSTArray<bhkCharProxyManager::HandleBumpedCharacterCmd,BSTAlignedHeapArrayAllocator<16>::Allocator>   bstarray.inl:43
namespace f4m_141dd3080 {
extern "C" {
void BSTAlignedHeapArrayAllocatorBase_ctor(void* self);
void BSTArrayBase_ctor(void* self);
}

// BSTArray_ctor_3: construct the array allocator and base, then return it.
void* BSTArray_ctor_3(void* array)
{
    BSTAlignedHeapArrayAllocatorBase_ctor(array);
    BSTArrayBase_ctor((char*)array + 0x10);
    return array;
}
}   // namespace f4m_141dd3080

// @f4 0x141dd3090
// BSTArray<bhkCharProxyManager::TriggerVolumeEventCmd,BSTAlignedHeapArrayAllocator<16>::Allocator>::BSTArray<bhkCharProxyManager::TriggerVolumeEventCmd,BSTAlignedHeapArrayAllocator<16>::Allocator>   bstarray.inl:43
namespace f4m_141dd30a0 {
extern "C" {
void BSTAlignedHeapArrayAllocatorBase_ctor(void* self);
void BSTArrayBase_ctor(void* self);
}

// BSTArray_ctor_4: construct the array allocator and base, then return it.
void* BSTArray_ctor_4(void* array)
{
    BSTAlignedHeapArrayAllocatorBase_ctor(array);
    BSTArrayBase_ctor((char*)array + 0x10);
    return array;
}
}   // namespace f4m_141dd30a0

// @f4 0x141dd3160
// bhkCharProxyManager::ThreadLocalCharRBDeferredCmds::ThreadLocalCharRBDeferredCmds
namespace f4m_141dd3170 {
class BSScrapArrayAllocator {
public:
    void* heap;
    void* data;
};

void BSTAlignedHeapArrayAllocatorBase_ctor(BSScrapArrayAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);

struct ScrapArray {
    __forceinline void Construct() {
        BSTAlignedHeapArrayAllocatorBase_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }

    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
};

struct ScrapArraySet {
    ScrapArraySet* bhkCharProxyManager_ThreadLocalCharRBDeferredCmds_ctor();

    ScrapArray arrays[4];
};

// Constructs the four scrap arrays in place.
ScrapArraySet* ScrapArraySet::bhkCharProxyManager_ThreadLocalCharRBDeferredCmds_ctor() {
    arrays[0].Construct();
    arrays[1].Construct();
    arrays[2].Construct();
    arrays[3].Construct();
    return this;
}
}   // namespace f4m_141dd3170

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

// @f4 0x141dd32c0
// `anonymous namespace'::CharProxyBeforeWholePhysicsUpdateTriggerSeenTask::`scalar deleting destructor'
namespace f4m_141dd32d0 {
extern const void* const DAT_142c4a7c0[];
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
extern unsigned long hkMemoryRouter_s_memoryRouter;
typedef void (*FreePhysicsStorage)(void*, void*, uint32_t);

// src: RTTI CharProxyBeforeWholePhysicsUpdateTriggerSeenTask; REASONED destroys the object and conditionally releases its storage.
void* DeleteCharProxyBeforeWholePhysicsUpdateTriggerSeenTask(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = DAT_142c4a7c0;
    if (flags & 1) {
        uint16_t storedSize = *reinterpret_cast<uint16_t*>(static_cast<unsigned char*>(object) + 0xA);
        const uint32_t size = storedSize == 0xFFFF ? 32 : storedSize;
        auto context = static_cast<unsigned char*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        void* allocator = *reinterpret_cast<void**>(context + 0x58);
        auto methods = *static_cast<FreePhysicsStorage**>(allocator);
        methods[2](allocator, object, size);
    }
    return object;
}
}   // namespace f4m_141dd32d0

// @f4 0x141dd3320
// BSTArray<bhkCharProxyController *,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_141dd3330 {
struct BhkCharProxyController;  // bhkCharProxyController

// BSTArray<bhkCharProxyController*, BSTArrayHeapAllocator>
struct BhkCharProxyControllerPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(BhkCharProxyController* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BhkCharProxyControllerPtrArray::Add(BhkCharProxyController* const& item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BhkCharProxyController*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BhkCharProxyController**>(data)[index]) BhkCharProxyController*(item);
    }
    return index;
}
}   // namespace f4m_141dd3330

// @f4 0x141dd3380
// BSTArray<bhkCharProxyController *,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_141dd3390 {
struct BhkCharProxyController;  // bhkCharProxyController

// BSTArray<bhkCharProxyController*, BSTArrayHeapAllocator>
struct BhkCharProxyControllerPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BhkCharProxyControllerPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BhkCharProxyController*));
}
}   // namespace f4m_141dd3390

// @f4 0x141dd33c0
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<bhkCharProxyController *,unsigned int,BSTScatterTableDefaultKVStorage> >::Allocate   bstscattertable.h:1665
namespace f4m_141dd33d0 {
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
}   // namespace f4m_141dd33d0

// @f4 0x141dd3440
// BSTArray<bhkCharProxyManager::ThreadLocalCharRBDeferredCmds,BSTAlignedHeapArrayAllocator<16>::Allocator>::ConstructDefaultItems   bstarray.inl:1313
namespace f4m_141dd3450 {
extern "C" void BSTAlignedHeapArrayAllocatorBase_ctor(void* alloc);
extern "C" void BSTArrayBase_ctor(BSTArrayBase* base);

namespace bst_cdi_141dd3450 {
struct SubArr {
    BSTArrayHeapAllocator alloc;
    BSTArrayBase base;
    __forceinline SubArr() {
        BSTAlignedHeapArrayAllocatorBase_ctor(&alloc);
        BSTArrayBase_ctor(&base);
    }
};
struct Elem {
    SubArr a0;
    SubArr a1;
    SubArr a2;
    SubArr a3;
};
struct Arr {
    BSTArrayHeapAllocator alloc;
    BSTArrayBase base;
};
} // namespace bst_cdi_141dd3450

extern "C" void BSTArray_ConstructDefaultItems(bst_cdi_141dd3450::Arr* self, uint32_t startIdx, uint32_t count) {
    using namespace bst_cdi_141dd3450;
    Elem* p = static_cast<Elem*>(self->alloc.data) + startIdx;
    for (uint32_t i = 0; i < count; ++i, ++p) {
        if (p) {
            ::new (p) Elem();
        }
    }
}
}   // namespace f4m_141dd3450

// @f4 0x141dd3500
// BSTScatterTableKernel<BSTScatterTableTraits<bhkCharProxyController *,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<bhkCharProxyController *>,BSTScatterTableHeapAllocato   bstscattertable.h:301
namespace f4m_141dd3510 {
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

    TableEntry* BSTScatterTableKernel_GetAt_2(TableEntry* table, uint32_t hash, const uint64_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::BSTScatterTableKernel_GetAt_2(TableEntry* table, uint32_t hash, const uint64_t& key) const {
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
}   // namespace f4m_141dd3510

// @f4 0x141dd3570
// BSTScatterTableKernel<BSTScatterTableTraits<bhkCharProxyController *,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<bhkCharProxyController *>,BSTScatterTableHeapAllocato   bstscattertable.h:236
namespace f4m_141dd3580 {
// BSTScatterTableEntry<bhkCharProxyController*, uint>: one slot of the hash table.
struct BhkCharProxyControllerUintEntry {
    void* key;
    uint32_t value;
    BhkCharProxyControllerUintEntry* next;
};

// BSTScatterTableKernel for keys bhkCharProxyController* and values uint: the counts of a hash table.
struct BhkCharProxyControllerUintEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BhkCharProxyControllerUintEntry* GetNewEntry(BhkCharProxyControllerUintEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BhkCharProxyControllerUintEntry* BhkCharProxyControllerUintEntryKernel::GetNewEntry(BhkCharProxyControllerUintEntry* entries)
{
    BhkCharProxyControllerUintEntry* entry = nullptr;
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
}   // namespace f4m_141dd3580

// @f4 0x141dd35d0
// BSTScatterTableDefaultHashPolicy<bhkCharProxyController *>::Hash   bstscattertable.h:1634
namespace f4m_141dd35e0 {
void BSCRC32_GenerateCRC(uint32_t* result, uint64_t value, uint32_t seed);

uint32_t BSTScatterTableDefaultHashPolicy_Hash(void* unused, const uint64_t* value)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *value, 0);
    return hash;
}
}   // namespace f4m_141dd35e0

// @f4 0x141dd3660
// BSTArray<bhkCharProxyController *,BSTArrayHeapAllocator>::MoveItems   bstarray.inl:1478
namespace f4m_141dd3670 {
// BSTArray<char*, BSTArrayHeapAllocator>
struct CharPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTArray_MoveItems(CharPtrArray* array, uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    array->MoveItems(array->data, destIndex, srcIndex, count, sizeof(char*));
}
}   // namespace f4m_141dd3670

// @f4 0x141dd36a0
// BSTScatterTableKernel<BSTScatterTableTraits<bhkCharProxyController *,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<bhkCharProxyController *>,BSTScatterTableHeapAllocato   bstscattertable.h:360
namespace f4m_141dd36b0 {
struct HashEntry
{
    unsigned long long key;     // 00
    unsigned long long value;   // 08
    HashEntry* next;            // 10
};

struct HashTableHeader_141dd36b0
{
    unsigned int pad00;         // 00
    unsigned int capacity;      // 04
    unsigned long long pad08;   // 08
    HashEntry* sentinel;        // 10
};

bool BSTScatterTableKernel_QContainsKey(HashTableHeader_141dd36b0* table, HashEntry* entries, unsigned int hash, const unsigned long long* key)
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
}   // namespace f4m_141dd36b0

// @f4 0x141dd3710
// BSTScatterTableBase<BSTScatterTableTraits<bhkCharProxyController *,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<bhkCharProxyController *>,BSTScatterTableHeapAllocator<   bstscattertable.h:1138
namespace f4m_141dd3720 {
extern "C" void BSCRC32_GenerateCRC(uint32_t* hash, uint64_t key, uint32_t seed);

struct ScatterEntry_141dd3720 { uint64_t key; void* value; ScatterEntry_141dd3720* next; };

struct ScatterTable_141dd3720 {
    uint32_t pad0;
    uint32_t capacity;
    uint8_t pad8[8];
    ScatterEntry_141dd3720* sentinel;
    uint8_t pad18[8];
    ScatterEntry_141dd3720* entries;

    __forceinline ScatterEntry_141dd3720* find(const uint64_t& key)
    {
        uint32_t hash;
        BSCRC32_GenerateCRC(&hash, key, 0);
        ScatterEntry_141dd3720* result = 0;
        if (entries) {
            ScatterEntry_141dd3720* e = &entries[hash & (capacity - 1)];
            if (e && e->next) {
                do {
                    if (e->key == key) { result = e; break; }
                    e = e->next;
                } while (e && e != sentinel);
            }
        }
        return result;
    }
};

// src: reasoned name (hash-table membership test)
bool ScatterTableContains_141dd3720(ScatterTable_141dd3720* table, const uint64_t& key)
{
    return table->find(key) ? true : false;
}
}   // namespace f4m_141dd3720

// @f4 0x141dd37a0
// BSTScatterTableBase<BSTScatterTableTraits<bhkCharProxyController *,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<bhkCharProxyController *>,BSTScatterTableHeapAllocator<   bstscattertable.h:916
namespace f4m_141dd37b0 {
struct ScatterEntry
{
	void* key;
	void* value;
	ScatterEntry* next;
};

struct ScatterTable
{
	uint32_t unk00;
	uint32_t capacity;
	uint32_t freeCount;
	uint32_t freeOffset;
	ScatterEntry* sentinel;
	void* unk18;
	ScatterEntry* entries;
};

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);
void BSCRC32_GenerateCRC(uint32_t* hash, void* key, uint32_t seed);
void BSTScatterTableKernel_SetAt_2(ScatterTable* table, ScatterEntry* entries, uint32_t hash, ScatterEntry* entry);

// Doubles the table (8 entries when empty) and re-inserts every used entry.
void BSTScatterTableBase_Rehash(ScatterTable* table)
{
	uint32_t oldCapacity = table->capacity;
	ScatterEntry* oldEntries = table->entries;
	uint32_t newCapacity = oldCapacity ? oldCapacity * 2 : 8;
	if (DAT_1438cce00 != 2)
		MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
	ScatterEntry* entries = static_cast<ScatterEntry*>(
		MemoryManager_Allocate(&DAT_1438cc980, newCapacity * sizeof(ScatterEntry), 0, false));
	table->capacity = newCapacity;
	table->freeCount = newCapacity;
	table->entries = entries;
	table->freeOffset = newCapacity;
	if (entries)
	{
		ScatterEntry* slot = entries;
		for (uint32_t n = newCapacity; n != 0; --n)
		{
			slot->next = NULL;
			++slot;
		}
	}
	if (!oldEntries)
		return;
	ScatterEntry* entry = oldEntries;
	uint32_t remaining = oldCapacity;
	while (remaining)
	{
		--remaining;
		if (entry->next)
		{
			uint32_t hash;
			BSCRC32_GenerateCRC(&hash, entry->key, 0);
			BSTScatterTableKernel_SetAt_2(table, table->entries, hash, entry);
		}
		++entry;
	}
	if (DAT_1438cce00 != 2)
		MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
	MemoryManager_Deallocate(&DAT_1438cc980, oldEntries, false);
}
}   // namespace f4m_141dd37b0

// @f4 0x141dd38b0
// BSTHashMapBase<BSTHashMapTraits<bhkCharProxyController *,unsigned int,BSTDefaultScatterTable<bhkCharProxyController *,unsigned int> > >::RemoveAt   bsthashmap.h:228
namespace f4m_141dd38c0 {
// BSTHashMapBase_RemoveAt: hashes a pointer key and inserts (key, value) into the hash table at +0x08.
// src: reasoned (shape of a BSTHashMap insert; name unknown)

void BSCRC32_GenerateCRC(uint32_t* a_out, void* a_data, uint32_t a_seed);  // hashes a pointer-sized key

struct Table_141dd38c0
{
	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	void*    entries;  // 20

	void BSTScatterTableKernel_ConditionalRemoveAt(void* a_entries, uint32_t a_hash, void* const& a_key, void* const& a_value);
};

struct Owner_141dd38c0
{
	void*           vtbl;   // 00
	Table_141dd38c0 table;  // 08

	void BSTHashMapBase_RemoveAt(void* const& a_key, void* a_value);
};
void Owner_141dd38c0::BSTHashMapBase_RemoveAt(void* const& a_key, void* a_value)
{
	Table_141dd38c0* t = &table;
	uint32_t hash;
	BSCRC32_GenerateCRC(&hash, a_key, 0);
	void* value = a_value;
	t->BSTScatterTableKernel_ConditionalRemoveAt(t->entries, hash, a_key, value);
}
}   // namespace f4m_141dd38c0

// @f4 0x141dd3910
// BSTScatterTableKernel<BSTScatterTableTraits<bhkCharProxyController *,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<bhkCharProxyController *>,BSTScatterTableHeapAllocato   bstscattertable.h:681
namespace f4m_141dd3920 {
struct Arg;

// An 8-byte value passed by copy.  src: reasoned name
struct Value {
    void* data;
};

void BSTScatterTableKernel_ConditionalRemoveAt(Arg* a, Arg* b, Arg* c, Arg* d, Value* value);

// Forwards the call, passing the fifth argument wrapped in a value by address.
void BSTScatterTableKernel_RemoveAt(Arg* a, Arg* b, Arg* c, Arg* d, void* data)
{
    Value value;
    value.data = data;
    BSTScatterTableKernel_ConditionalRemoveAt(a, b, c, d, &value);
}
}   // namespace f4m_141dd3920

// @f4 0x141dd3940
// BSTScatterTableBase<BSTScatterTableTraits<bhkCharProxyController *,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<bhkCharProxyController *>,BSTScatterTableHeapAllocator<   bstscattertable.h:1150
namespace f4m_141dd3950 {
// BSTScatterTableBase_RemoveAtImpl: hashes a pointer key and inserts (key, value) into this hash table.
// src: reasoned (shape of a BSTHashMap insert; name unknown)

void BSCRC32_GenerateCRC(uint32_t* a_out, void* a_data, uint32_t a_seed);  // hashes a pointer-sized key

struct Table_141dd3950
{
	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	void*    entries;  // 20

	void BSTScatterTableKernel_ConditionalRemoveAt(void* a_entries, uint32_t a_hash, void* const& a_key, void* const& a_value);
	void BSTScatterTableBase_RemoveAtImpl(void* const& a_key, void* a_value);
};

void Table_141dd3950::BSTScatterTableBase_RemoveAtImpl(void* const& a_key, void* a_value)
{
	Table_141dd3950* t = this;
	uint32_t hash;
	BSCRC32_GenerateCRC(&hash, a_key, 0);
	void* value = a_value;
	t->BSTScatterTableKernel_ConditionalRemoveAt(t->entries, hash, a_key, value);
}
}   // namespace f4m_141dd3950

// @f4 0x141dd39a0
// BSTArray<bhkCharProxyController *,BSTArrayHeapAllocator>::RemoveFast   bstarray.inl:1146
namespace f4m_141dd39b0 {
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
}   // namespace f4m_141dd39b0

// @f4 0x141dd3a10
// BSTScatterTableKernel<BSTScatterTableTraits<bhkCharProxyController *,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<bhkCharProxyController *>,BSTScatterTableHeapAllocato   bstscattertable.h:370
namespace f4m_141dd3a20 {
struct ScatterEntry
{
    uint64_t key;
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
extern void BSCRC32_GenerateCRC(uint32_t* result, uint64_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool BSTScatterTableKernel_SetAt_2(ScatterTable* table, ScatterEntry* entries, uint32_t hash, const ScatterEntry* source)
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
            BSCRC32_GenerateCRC(&residentHash, bucket->key, 0);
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
}   // namespace f4m_141dd3a20

// @f4 0x141dd3b70
// BSTScatterTableBase<BSTScatterTableTraits<bhkCharProxyController *,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<bhkCharProxyController *>,BSTScatterTableHeapAllocator<   bstscattertable.h:1120
namespace f4m_141dd3b80 {
struct Owner_141dd3b80
{
    char pad[0x20];
    void* table;        // 0x20

    int BSTScatterTableKernel_SetAtIfNotPresent(void* table, uint32_t hash, void* key, void* extra, void* out);
    void BSTScatterTableBase_Rehash();
    bool BSTScatterTableBase_SetAtIfNotPresentImpl_2(void** key, void* extra);
};

void BSCRC32_GenerateCRC(uint32_t* hash, void* name, int seed);

bool Owner_141dd3b80::BSTScatterTableBase_SetAtIfNotPresentImpl_2(void** key, void* extra)
{
    bool found;
    uint32_t hashValue;
    BSCRC32_GenerateCRC(&hashValue, *key, 0);
    uint32_t hash = hashValue;
    int result = BSTScatterTableKernel_SetAtIfNotPresent(table, hash, key, extra, &found);
    while (result == 0)
    {
        BSTScatterTableBase_Rehash();
        result = BSTScatterTableKernel_SetAtIfNotPresent(table, hash, key, extra, &found);
    }
    return result == 1;
}
}   // namespace f4m_141dd3b80

// @f4 0x141dd3c10
// BSTScatterTableBase<BSTScatterTableTraits<bhkCharProxyController *,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<bhkCharProxyController *>,BSTScatterTableHeapAllocator<   bstscattertable.h:1077
namespace f4m_141dd3c20 {
struct ScatterEntry;
struct PointerIndex
{
    uint32_t size;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeHint;
    ScatterEntry* endOfChain;
    void* allocator;
    ScatterEntry* entries;
};

void BSCRC32_GenerateCRC(uint32_t* hash, const void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt(PointerIndex* table, ScatterEntry* entries, uint32_t hash,
                   const void* const& key, const uint32_t& index, bool* replaced);
void BSTScatterTableBase_Rehash(PointerIndex* table);

void BSTScatterTableBase_SetAtImpl_2(PointerIndex* table, const void* const& key, const uint32_t& index)
{
    bool replaced;
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, key, 0);
    const uint32_t keyHash = hash;
    if (!BSTScatterTableKernel_SetAt(table, table->entries, keyHash, key, index, &replaced))
    {
        do
        {
            BSTScatterTableBase_Rehash(table);
        } while (!BSTScatterTableKernel_SetAt(table, table->entries, keyHash, key, index, &replaced));
    }
}
}   // namespace f4m_141dd3c20

// @f4 0x141dd3ca0
// BSTArray<bhkCharProxyManager::ThreadLocalCharRBDeferredCmds,BSTAlignedHeapArrayAllocator<16>::Allocator>::SetSize   bstarray.inl:380
namespace f4m_141dd3cb0 {
struct Item60;
void bhkCharProxyManager_ThreadLocalCharRBDeferredCmds_dtor(Item60* item);

struct Item60 {
    __forceinline ~Item60() {
        bhkCharProxyManager_ThreadLocalCharRBDeferredCmds_dtor(this);
    }

    uint8_t unk00[0x60];
};

struct ItemArray;
bool BSTAlignedHeapArrayAllocatorBase_Allocate(ItemArray* array, uint8_t alignment, uint32_t count, uint32_t itemSize);
bool BSTAlignedHeapArrayAllocatorBase_Reallocate(ItemArray* array, uint8_t alignment, uint32_t count, uint32_t oldCount, uint32_t frontCount, uint32_t shiftCount, uint32_t itemSize);
void BSTArray_DestructItems(ItemArray* array, uint32_t index, uint32_t count);
void BSTArray_ConstructDefaultItems(ItemArray* array, uint32_t index, uint32_t count);

struct ItemArray {
    bool BSTArray_SetSize(uint32_t newSize);

    __forceinline void Clear() {
        Item60* items = data;
        if (items) {
            uint32_t count = size;
            for (uint32_t i = 0; i < count; ++i) {
                items[i].~Item60();
            }
            size = 0;
        }
    }

    Item60* data;
    uint32_t capacity;
    uint32_t unk0c;
    uint32_t size;
};

// Resizes the array, constructing or destroying items as needed.
bool ItemArray::BSTArray_SetSize(uint32_t newSize) {
    bool ok = true;
    if (newSize == 0) {
        Clear();
    } else if (newSize == size) {
        ok = true;
    } else if (newSize > capacity) {
        if (capacity == 0) {
            ok = BSTAlignedHeapArrayAllocatorBase_Allocate(this, 0x10, newSize, sizeof(Item60));
        } else {
            ok = BSTAlignedHeapArrayAllocatorBase_Reallocate(this, 0x10, newSize, size, 0, 0, sizeof(Item60));
        }
        if (!ok) {
            goto done;
        }
        BSTArray_ConstructDefaultItems(this, size, newSize - size);
    } else if (newSize < size) {
        BSTArray_DestructItems(this, newSize, size - newSize);
    } else {
        BSTArray_ConstructDefaultItems(this, size, newSize - size);
    }
    size = newSize;
done:
    return ok;
}
}   // namespace f4m_141dd3cb0

// @f4 0x141dd3eb0
// `anonymous namespace'::CharProxyBeforeWholePhysicsUpdateTask::getName   bhkcharproxymanager.cpp:63
namespace f4m_141dd3ec0 {
void hkStringBuf_op_assign(void*, const char*);

void CharProxyBeforeWholePhysicsUpdateTask_getName(void* apArg1, void* apArg2)
{
    hkStringBuf_op_assign(apArg2, "Character Proxy BetweenCollideAndSolve");
}
}   // namespace f4m_141dd3ec0

// @f4 0x141dd3ec0
// `anonymous namespace'::CharProxyBeforeWholePhysicsUpdateTriggerSeenTask::getName   bhkcharproxymanager.cpp:104
namespace f4m_141dd3ed0 {
void hkStringBuf_op_assign(void*, const char*);

void CharProxyBeforeWholePhysicsUpdateTriggerSeenTask_getName(void* apArg1, void* apArg2)
{
    hkStringBuf_op_assign(apArg2, "Character Proxy BetweenCollideAndSolve ( Update Triggers Seen Only )");
}
}   // namespace f4m_141dd3ed0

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

// @f4 0x142af9280
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_142af9290 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

// Derives one global setting from another at startup.
void bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_142af9290

// @f4 0x142af92a0
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_142af92b0 {
extern float fBS2HkScaleSC_f;
extern float vBS2HkScaleSC_f;
extern float DAT_146565594;
extern float DAT_146565598;

void bhkConvert_init_vBS2HkScaleSC()
{
	vBS2HkScaleSC_f = fBS2HkScaleSC_f;
	DAT_146565594 = fBS2HkScaleSC_f;
	DAT_146565598 = fBS2HkScaleSC_f;
}
}   // namespace f4m_142af92b0
