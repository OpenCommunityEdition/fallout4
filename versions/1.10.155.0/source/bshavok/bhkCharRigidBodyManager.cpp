#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include "BSTArray_inst.h"
#include <intrin.h>
#include <stdint.h>
#include "NiRefObject.h"
#include "hkPlanarPrelude.h"
#include "BSSpinLock.h"

// @f4 0x141dd4180
// bhkCharRigidBodyManager::RegisterCharRigidBodyController   bhkcharrigidbodymanager.cpp:91
namespace f4m_141dd4190 {
class bhkCharRigidBodyController;
class bhkCharRigidBodyManager;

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
    friend class bhkCharRigidBodyManager;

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


class bhkCharRigidBodyManager {
public:
    bool RegisterCharRigidBodyController(bhkCharRigidBodyController* controller);

private:
    typedef bhkCharRigidBodyController* Controller;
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
bool bhkCharRigidBodyManager::RegisterCharRigidBodyController(bhkCharRigidBodyController* controller)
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
}   // namespace f4m_141dd4190

// @f4 0x141dd4280
// bhkCharRigidBodyManager::UnregisterCharRigidBodyController   bhkcharrigidbodymanager.cpp:107
namespace f4m_141dd4290 {
// solved-twin starting_draft (f4decomp maintainers), ported by TW-twin-2 (kylechoidev)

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
    int hash = Hash(key);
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
    if (!(&slot->next)[0]) {
      --uiFree;
      new (slot) ControllerEntry(aKey, aValue, pSentinel);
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
          BSCRC32::GenerateCRC(hash, reinterpret_cast<size_t>((&slot->key)[0]), 0);
          ControllerEntry *head = &apTable[(uiCapacity - 1) & size_t(hash)];
          if (slot != head) {
            while (head->next != slot)
              head = head->next;
            memcpy_s(available, sizeof(ControllerEntry), slot, sizeof(ControllerEntry));
            head->next = available;
            new (slot) ControllerEntry(aKey, aValue, pSentinel);
          } else {
            new (available) ControllerEntry(aKey, aValue, slot->next);
            slot->next = available;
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
    int moved = count < 1 ? count : 1;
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
  bool UnregisterCharProxyController_141dd4290(bhkCharProxyController *apController);

  ControllerArray ProxyControllersA;
  ControllerIndexMap mProxyControllerIndex;
};

// src: PC_PDB_2019 0x141dd4290
bool bhkCharProxyManager::UnregisterCharProxyController_141dd4290(bhkCharProxyController *apController) {
  unsigned int index;
  bool success;
  success = false;
  if (mProxyControllerIndex.GetAndRemove(apController, index)) {
    bhkCharProxyController *plastController;
    ProxyControllersA.RemoveFast(index, plastController);
    success = true;
    if (plastController != apController)
      mProxyControllerIndex.SetAt(plastController, index);
  }
  return success;
}
}   // namespace f4m_141dd4290

// @f4 0x141dd4430
// bhkCharRigidBodyManager::IsCharRigidBodyControllerRegistered   bhkcharrigidbodymanager.cpp:129
namespace f4m_141dd4440 {
extern "C" void BSCRC32_GenerateCRC(uint32_t* hash, uint64_t key, uint32_t seed);

struct bhkCharRigidBodyController;

struct Entry_141dd4440 {
    bhkCharRigidBodyController* key;
    uint32_t value;
    uint8_t pad0C[4];
    Entry_141dd4440* next;
};

struct Table_141dd4440 {
    uint8_t pad0[4];
    uint32_t capacity;
    uint8_t pad8[8];
    Entry_141dd4440* sentinel;
    uint8_t pad18[8];
    Entry_141dd4440* entries;

    __forceinline Entry_141dd4440* find(const uint64_t& key) const
    {
        uint32_t hash;
        BSCRC32_GenerateCRC(&hash, key, 0);
        Entry_141dd4440* result = 0;
        if (entries) {
            Entry_141dd4440* e = &entries[hash & (capacity - 1)];
            if (e && e->next) {
                do {
                    if (e->key == (bhkCharRigidBodyController*)key) { result = e; break; }
                    e = e->next;
                } while (e && e != sentinel);
            }
        }
        return result;
    }
};

class bhkIWorldStepListener {
public:
    uint8_t pad0[16];
};

class bhkCharRigidBodyManager : public bhkIWorldStepListener {
public:
    uint8_t pad10[28];
    Table_141dd4440 mRigidBodyControllerIndex;
    uint8_t pad58[48];

    bool IsCharRigidBodyControllerRegistered(bhkCharRigidBodyController* apController) const;
};

// src: PC_PDB_2019 0x141dd4440
bool bhkCharRigidBodyManager::IsCharRigidBodyControllerRegistered(bhkCharRigidBodyController* apController) const
{
    return mRigidBodyControllerIndex.find((uint64_t)apController) ? true : false;
}
}   // namespace f4m_141dd4440

// @f4 0x141dd44c0
// bhkCharRigidBodyManager::UnregisterAllCharRigidBodyControllers   bhkcharrigidbodymanager.cpp:137
namespace f4m_141dd44d0 {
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

void bhkCharRigidBodyManager_UnregisterAllCharRigidBodyControllers(Object* object)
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
}   // namespace f4m_141dd44d0

// @f4 0x141dd4540
// bhkCharRigidBodyManager::BeforeWholePhysicsUpdate_GenerateGraphImpl   bhkcharrigidbodymanager.cpp:146
namespace f4m_141dd4550 {
// src: PC_PDB_2019 0x141dd4550
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern unsigned int hkMonitorStream_m_instance;  // TLS slot of the thread's monitor stream
extern const char DAT_142e45248[];  // "Tt..." timer name
extern const char DAT_142c630d0[];  // "Et" (end timer)

struct hkMonitorStream_141dd4550
{
    struct TimerCommand
    {
        void setTime() { ticks = (unsigned int)__rdtsc(); }
        const char* command;
        unsigned int ticks;
        unsigned int pad0c;
    };
    void* unk00;
    char* current; // +0x08
    void* unk10;
    char* end;     // +0x18

    void Marker(const char* name)
    {
        if (current < end)
        {
            TimerCommand* h = reinterpret_cast<TimerCommand*>(current);
            h->command = name;
            h->setTime();
            current = reinterpret_cast<char*>(h + 1);
        }
    }
};

class hkTaskGraph;
class bhkCharRigidBodyController
{
public:
    void BeforeWholePhysicsUpdate();
};

class bhkIWorldStepListener
{
public:
    virtual ~bhkIWorldStepListener();
};

class bhkCharRigidBodyManager : public bhkIWorldStepListener
{
public:
    virtual void BeforeWholePhysicsUpdate_GenerateGraphImpl(int, hkTaskGraph*);
    char pad08[8];
    bhkCharRigidBodyController** ppControllers; // +0x10
    char pad18[8];
    unsigned int uiControllerCount;             // +0x20
};

void bhkCharRigidBodyManager::BeforeWholePhysicsUpdate_GenerateGraphImpl(int, hkTaskGraph*)
{
    hkMonitorStream_141dd4550& stream = *(hkMonitorStream_141dd4550*)TlsGetValue(hkMonitorStream_m_instance);
    stream.Marker(DAT_142e45248);
    for (unsigned int i = 0; i < uiControllerCount; ++i)
        ppControllers[i]->BeforeWholePhysicsUpdate();
    stream.Marker(DAT_142c630d0);
}
}   // namespace f4m_141dd4550

// @f4 0x141dd45f0
// bhkCharRigidBodyManager::BetweenPhysicsCollideAndSolve_GenerateGraphImpl   bhkcharrigidbodymanager.cpp:163
namespace f4m_141dd4600 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);

extern uint32_t hkMonitorStream_m_instance;
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern uint8_t hkContainerHeapAllocator_s_alloc;
extern void* DAT_142e45198;

void BSTArray_SetSize(void*, int32_t);
void hkArrayUtil_reserveMore(void*, void*, int32_t);

struct TlsProfileEntry {
    const char* name;
    uint32_t time;
    uint32_t pad;
};

struct TlsProfile {
    void* pad;
    TlsProfileEntry* cur;
    void* pad2;
    TlsProfileEntry* end;
};

struct TlsAlloc {
    void* pad[11];
    struct Allocator {
        virtual void f0() {}
        virtual void* Allocate(int32_t size) { return 0; }
    }* alloc;
};

struct SubObj {
    uint8_t pad0[0xa8];
    uint8_t flag;
};

struct Item {
    uint8_t pad0[0x470];
    SubObj* subObj;
};

struct RefObject {
    void* vtbl;
    union {
        struct {
            uint16_t refCount;
            uint16_t memSizeAndFlags;
        };
        long memSizeAndRefCount;
    };

    RefObject() : memSizeAndRefCount(static_cast<long>(0xffff0001u)) {}
    void Destroy() {
        typedef void (*Fn)(RefObject*);
        ((Fn*)vtbl)[3](this);
    }
};

struct CharRigidBodyBetweenCollideAndSolveTask : RefObject {
    Item* item;
    void* arg4;
    void* field58;
    void* field8;

    CharRigidBodyBetweenCollideAndSolveTask(Item* item_, void* arg4_, void* field58_, void* field8_) {
        ((void**)this)[0] = &DAT_142e45198;
        item = item_;
        arg4 = arg4_;
        field58 = field58_;
        field8 = field8_;
    }
};

struct TaskSlot {
    RefObject* task;
    int32_t priority;
    int32_t pad;

    TaskSlot() : task(0) {}
};

struct TaskArray {
    TaskSlot* data;
    int32_t size;
    int32_t capacityAndFlags;
};

struct Manager {
    void* pad0;
    void* field8;
    Item** items;
    uint32_t capacity;
    uint8_t pad1c[0x4];
    uint32_t count;
    uint8_t pad24[0x34];
    uint8_t field58;

    void bhkCharRigidBodyManager_BetweenPhysicsCollideAndSolve_GenerateGraphImpl(int32_t arg2, TaskArray* arr, void* arg4);
};

void Manager::bhkCharRigidBodyManager_BetweenPhysicsCollideAndSolve_GenerateGraphImpl(int32_t arg2, TaskArray* arr, void* arg4)
{
    TlsProfile* prof = (TlsProfile*)TlsGetValue(hkMonitorStream_m_instance);
    if (prof->cur < prof->end) {
        TlsProfileEntry* cur = prof->cur;
        cur->name = "TtbhkCharRigidBodyManager-BetweenPhysicsCollideAndSolve_GenerateGraph";
        cur->time = (uint32_t)__rdtsc();
        prof->cur = cur + 1;
    }

    BSTArray_SetSize(&this->field58, arg2 + 1);

    for (uint32_t i = 0; i < this->count; ++i) {
        Item* item = this->items[i];
        if (item->subObj->flag != 0) {
            TlsAlloc* tlsAlloc = (TlsAlloc*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
            void* mem = tlsAlloc->alloc->Allocate(0x30);
            CharRigidBodyBetweenCollideAndSolveTask* task = new (mem) CharRigidBodyBetweenCollideAndSolveTask(item, arg4, &this->field58, this->field8);

            if (arr->size == (arr->capacityAndFlags & 0x3fffffff)) {
                hkArrayUtil_reserveMore(&hkContainerHeapAllocator_s_alloc, arr, 0x10);
            }
            new (&arr->data[arr->size]) TaskSlot();
            TaskSlot& elem = arr->data[arr->size++];

            RefObject* old = elem.task;
            if (old && old != task) {
                if (old->memSizeAndFlags != 0) {
                    long oldVal;
                    long newVal;
                    do {
                        oldVal = old->memSizeAndRefCount;
                        newVal = oldVal ^ ((oldVal ^ (oldVal - 1)) & 0xffff);
                    } while (_InterlockedCompareExchange(&old->memSizeAndRefCount, newVal, oldVal) != oldVal);
                    if ((uint16_t)newVal == 0) {
                        old->Destroy();
                    }
                }
            }
            elem.task = task;
            elem.priority = 1;
        }
    }

    if (prof->cur < prof->end) {
        TlsProfileEntry* cur = prof->cur;
        cur->name = "Et";
        cur->time = (uint32_t)__rdtsc();
        prof->cur = cur + 1;
    }
}
}   // namespace f4m_141dd4600

// @f4 0x141dd4800
// bhkCharRigidBodyManager::BetweenPhysicsCollideAndSolve_FinishImpl   bhkcharrigidbodymanager.cpp:189
namespace f4m_141dd4810 {
struct MonitorEvent {
    const char* name;
    uint32_t timestamp;
};

struct MonitorStream {
    MonitorEvent* begin;
    MonitorEvent* head;
    MonitorEvent* limit;
    MonitorEvent* end;

    void Record(const char* name) {
        MonitorEvent* entry = head;
        if (entry < end) {
            entry->name = name;
            entry->timestamp = static_cast<uint32_t>(__rdtsc());
            head = entry + 1;
        }
    }
};

struct Body_141dd4810 {
    void* shape0;           // 0x00
    char pad08[8];
    uint32_t value10;       // 0x10
    char pad14[4];
    void* shape18;          // 0x18
    char pad20[8];
    uint32_t value28;       // 0x28
    char pad2c[4];
    void* shape30;          // 0x30
    char pad38[8];
    uint32_t value40;       // 0x40
    char pad44[4];
};

struct BodyList_141dd4810 {
    Body_141dd4810* data;   // 0x00
    uint32_t capacity;      // 0x08
    char pad0c[4];
    uint32_t size;          // 0x10
};

struct Manager_141dd4810 {
    char pad00[0x58];
    BodyList_141dd4810 bodies;  // 0x58

    void bhkCharRigidBodyManager_BetweenPhysicsCollideAndSolve_FinishImpl();
};

extern uint32_t hkMonitorStream_m_instance;
extern const char DAT_142e452c8[];
extern const char DAT_142c630d0[];
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);

void hknpBSCharacterRigidBody_BetweenPhysicsCollideAndSolve_Finish(BodyList_141dd4810* list);

void Manager_141dd4810::bhkCharRigidBodyManager_BetweenPhysicsCollideAndSolve_FinishImpl() {
    MonitorStream* stream = static_cast<MonitorStream*>(TlsGetValue(hkMonitorStream_m_instance));
    {
        MonitorEvent* entry = stream->head;
        if (entry < stream->end) {
            entry->name = DAT_142e452c8;
            uint32_t t = static_cast<uint32_t>(__rdtsc());
            entry->timestamp = t;
            stream->head = entry + 1;
        }
    }
    hknpBSCharacterRigidBody_BetweenPhysicsCollideAndSolve_Finish(&bodies);
    for (uint32_t i = 0; i < bodies.size; ++i) {
        if (bodies.data[i].shape18 != 0)
            bodies.data[i].value28 = 0;
        if (bodies.data[i].shape0 != 0)
            bodies.data[i].value10 = 0;
        if (bodies.data[i].shape30 != 0)
            bodies.data[i].value40 = 0;
    }
    stream->Record(DAT_142c630d0);
}
}   // namespace f4m_141dd4810

// @f4 0x141dd48e0
// bhkCharRigidBodyManager::AfterWholePhysicsUpdate_GenerateGraphImpl   bhkcharrigidbodymanager.cpp:207
namespace f4m_141dd48f0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern unsigned long hkMonitorStream_m_instance;
extern const char DAT_142e45308[];
extern const char DAT_142c630d0[];

struct hkTaskGraph;
class bhkNPCollisionObject;

template<class T>
class NiPointer;

template<class T, class Allocator>
class BSTArray
{
public:
    T* data;
    uint32_t size;
    uint32_t capacity;
    uint64_t pad10;
};

typedef BSTArray<NiPointer<bhkNPCollisionObject>, BSTArrayHeapAllocator> CollisionArray;

struct ProfileEntry
{
    const char* label;
    uint32_t ticks;
};

struct ProfileStack
{
    uint8_t pad0[8];
    ProfileEntry* top;
    uint8_t pad10[8];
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

class hknpSimulationContext
{
public:
    static int getCurrentThreadNumber();
};

class bhkCharRigidBodyController
{
public:
    void AfterWholePhysicsUpdate(CollisionArray* arrays);
};

struct bhkCharRigidBodyManager
{
    uint8_t pad0[8];
    BSTArray<CollisionArray, BSTArrayHeapAllocator>* graphArrays;
    bhkCharRigidBodyController** controllers;
    uint8_t pad18[8];
    uint32_t size;
};

// src: PC_PDB_2019 0x141dd48f0
void bhkCharRigidBodyManager_AfterWholePhysicsUpdate_GenerateGraphImpl(
    bhkCharRigidBodyManager* manager,
    int __formal,
    hkTaskGraph* taskGraph)
{
    ProfileStack* stack = static_cast<ProfileStack*>(TlsGetValue(hkMonitorStream_m_instance));
    stack->Push(DAT_142e45308);

    uint32_t threadNumber = hknpSimulationContext::getCurrentThreadNumber();

    for (uint32_t index = 0; index < manager->size; ++index) {
        manager->controllers[index]->AfterWholePhysicsUpdate(
            &manager->graphArrays->data[threadNumber]);
    }

    stack->Push(DAT_142c630d0);
}
}   // namespace f4m_141dd48f0

// @f4 0x141dd49b0
// BSCRC32::CRC<bhkCharRigidBodyController *>   bscrc32.h:107
namespace f4m_141dd49c0 {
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
}   // namespace f4m_141dd49c0

// @f4 0x141dd49d0
// BSCRC32::CRC<bhkCharRigidBodyController *>   bscrc32.h:96
namespace f4m_141dd49e0 {
void BSCRC32_GenerateCRC(uint32_t*, uint64_t, uint32_t);

uint32_t BSCRC32_CRC_2(uint64_t* source, uint32_t scale, uint32_t count)
{
    uint32_t value;
    BSCRC32_GenerateCRC(&value, *source, scale);
    return value;
}
}   // namespace f4m_141dd49e0

// @f4 0x141dd49f0
// BSTScatterTableKernel<BSTScatterTableTraits<bhkCharRigidBodyController *,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<bhkCharRigidBodyController *>,BSTScatterTableHeap   bstscattertable.h:606
namespace f4m_141dd4a00 {
struct ScatterTableEntry141dd4a00
{
    uint64_t key;
    uint32_t value;
    ScatterTableEntry141dd4a00* next;
};

struct ScatterTable141dd4a00
{
    uint32_t pad00;
    uint32_t capacity;
    uint32_t free;
    uint32_t good;
    ScatterTableEntry141dd4a00* sentinel;
};

// src: reasoned name (BSTScatterTable remove: finds the key in its bucket chain, hands the value out, unlinks it)
bool ScatterTable_Remove_141dd4a00(ScatterTable141dd4a00* table, ScatterTableEntry141dd4a00* entries, uint32_t hash, const uint64_t* key, uint32_t** value)
{
    bool removed = false;
    if (entries) {
        ScatterTableEntry141dd4a00* entry = &entries[hash & (table->capacity - 1)];
        if (entry->next) {
            ScatterTableEntry141dd4a00* previous = 0;
            do {
                if (entry->key == *key) {
                    removed = true;
                    **value = entry->value;
                    ScatterTableEntry141dd4a00* next = entry->next;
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
}   // namespace f4m_141dd4a00

// @f4 0x141dd4af0
// BSTScatterTableKernel<BSTScatterTableTraits<bhkCharRigidBodyController *,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<bhkCharRigidBodyController *>,BSTScatterTableHeap   bstscattertable.h:342
namespace f4m_141dd4b00 {
struct HashEntry
{
    unsigned long long key;     // 00
    unsigned long long value;   // 08
    HashEntry* next;            // 10
};

struct HashTableHeader_141dd4b00
{
    unsigned int pad00;         // 00
    unsigned int capacity;      // 04
    unsigned long long pad08;   // 08
    HashEntry* sentinel;        // 10
};

bool BSTScatterTableKernel_GetAt(HashTableHeader_141dd4b00* table, HashEntry* entries, unsigned int hash, const unsigned long long* key)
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
}   // namespace f4m_141dd4b00

// @f4 0x141dd4b60
// BSTScatterTableKernel<BSTScatterTableTraits<bhkCharRigidBodyController *,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<bhkCharRigidBodyController *>,BSTScatterTableHeap   bstscattertable.h:438
namespace f4m_141dd4b70 {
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

extern HashEntry* BSTScatterTableKernel_GetNewEntry_2(HashTable* table, HashEntry* entries);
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
                HashEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_2(table, entries);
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
}   // namespace f4m_141dd4b70

// @f4 0x141dd4e40
// BSTScatterTableBase<BSTScatterTableTraits<bhkCharRigidBodyController *,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<bhkCharRigidBodyController *>,BSTScatterTableHeapAl   bstscattertable.h:1098
namespace f4m_141dd4e50 {
void BSCRC32_GenerateCRC(uint32_t* a_hash, uint64_t a_key, uint32_t a_seed);

struct HashMap_140bc0110_141dd4e50
{
    uint32_t unk00;     // 00
    uint32_t capacity;  // 04
    uint64_t unk08;     // 08
    void* sentinel;     // 10
    uint64_t unk18;     // 18
    void* entries;      // 20

    int BSTScatterTableKernel_SetAtIfNotPresent(void* a_entries, uint32_t a_hash, void** a_key, void* a_value, void* a_extra);
    void BSTScatterTableBase_Rehash();
    static uint32_t CalculateHash(void* a_key)
    {
        uint32_t hash;
        BSCRC32_GenerateCRC(&hash, (uint64_t)a_key, 0);
        return hash;
    }

    bool BSTScatterTableBase_SetAtIfNotPresentImpl(void** a_key, void* a_value, void* a_extra);
};

bool HashMap_140bc0110_141dd4e50::BSTScatterTableBase_SetAtIfNotPresentImpl(void** a_key, void* a_value, void* a_extra)
{
    uint32_t hash = CalculateHash(*a_key);
    int result = BSTScatterTableKernel_SetAtIfNotPresent(entries, hash, a_key, a_value, a_extra);
    while (result == 0) {
        BSTScatterTableBase_Rehash();
        result = BSTScatterTableKernel_SetAtIfNotPresent(entries, hash, a_key, a_value, a_extra);
    }
    return result == 1;
}
}   // namespace f4m_141dd4e50

// @f4 0x141dd4ee0
// BSTScatterTableBase<BSTScatterTableTraits<bhkCharRigidBodyController *,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<bhkCharRigidBodyController *>,BSTScatterTableHeapAl   bstscattertable.h:1058
namespace f4m_141dd4ef0 {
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
}   // namespace f4m_141dd4ef0

// @f4 0x141dd4f70
// BSTArray<bhkCharRigidBodyManager::AddConstraintImmediateCmd,BSTAlignedHeapArrayAllocator<16>::Allocator>::BSTArray<bhkCharRigidBodyManager::AddConstraintImmediateCmd,BSTAlignedHeapArrayAllocator<16>::   bstarray.inl:43
namespace f4m_141dd4f80 {
extern "C" {
void BSTAlignedHeapArrayAllocatorBase_ctor(void* self);
void BSTArrayBase_ctor(void* self);
}

// BSTArray_ctor: construct the array allocator and base, then return it.
void* BSTArray_ctor(void* array)
{
    BSTAlignedHeapArrayAllocatorBase_ctor(array);
    BSTArrayBase_ctor((char*)array + 0x10);
    return array;
}
}   // namespace f4m_141dd4f80

// @f4 0x141dd4f90
// BSTArray<bhkCharRigidBodyManager::HandleBumpedCharacterCmd,BSTAlignedHeapArrayAllocator<16>::Allocator>::BSTArray<bhkCharRigidBodyManager::HandleBumpedCharacterCmd,BSTAlignedHeapArrayAllocator<16>::Al   bstarray.inl:43
namespace f4m_141dd4fa0 {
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
}   // namespace f4m_141dd4fa0

// @f4 0x141dd4fb0
// BSTArray<bhkCharRigidBodyManager::SetCharRBLinVelCmd,BSTAlignedHeapArrayAllocator<16>::Allocator>::BSTArray<bhkCharRigidBodyManager::SetCharRBLinVelCmd,BSTAlignedHeapArrayAllocator<16>::Allocator>   bstarray.inl:43
namespace f4m_141dd4fc0 {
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
}   // namespace f4m_141dd4fc0

// @f4 0x141dd5040
// bhkCharRigidBodyManager::ThreadLocalCharRBDeferredCmds::ThreadLocalCharRBDeferredCmds
namespace f4m_141dd5050 {
// The allocator base is not declared in the shared headers yet; declare the layout
// needed to construct the three deferred-command arrays.
// src: PC_PDB_2019 0x141dd5050
struct BSTAlignedHeapArrayAllocatorBase {
    BSTAlignedHeapArrayAllocatorBase();
    char data[0x10];
};

void BSTArrayBase_ctor(BSTArrayBase*);

struct bhkCharRigidBodyManager {
    struct ThreadLocalCharRBDeferredCmds {
        ThreadLocalCharRBDeferredCmds();

        struct ArrayStorage {
            BSTAlignedHeapArrayAllocatorBase allocator;
            BSTArrayBase array;
            char padding[4];
            ArrayStorage() { BSTArrayBase_ctor(&array); }
        };

        ArrayStorage setCharRBLinVelCmdA;
        ArrayStorage addConstraintImmCmdA;
        ArrayStorage handleBumpedCharacterCmdA;
    };
};

// src: PC_PDB_2019 0x141dd5050
bhkCharRigidBodyManager::ThreadLocalCharRBDeferredCmds::ThreadLocalCharRBDeferredCmds() {}
}   // namespace f4m_141dd5050

// @f4 0x141dd50e0
// `anonymous namespace'::CharRigidBodyBetweenCollideAndSolveTask::`scalar deleting destructor'
namespace f4m_141dd50f0 {
extern const void* const DAT_142c4a7c0[];
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
extern unsigned long hkMemoryRouter_s_memoryRouter;
typedef void (*FreePhysicsStorage)(void*, void*, uint32_t);

// src: RTTI CharRigidBodyBetweenCollideAndSolveTask; REASONED destroys the object and conditionally releases its storage.
void* DeleteCharRigidBodyBetweenCollideAndSolveTask(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = DAT_142c4a7c0;
    if (flags & 1) {
        uint16_t storedSize = *reinterpret_cast<uint16_t*>(static_cast<unsigned char*>(object) + 0xA);
        const uint32_t size = storedSize == 0xFFFF ? 48 : storedSize;
        auto context = static_cast<unsigned char*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        void* allocator = *reinterpret_cast<void**>(context + 0x58);
        auto methods = *static_cast<FreePhysicsStorage**>(allocator);
        methods[2](allocator, object, size);
    }
    return object;
}
}   // namespace f4m_141dd50f0

// @f4 0x141dd5140
// BSTArray<bhkCharRigidBodyController *,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_141dd5150 {
struct BhkCharRigidBodyController;  // bhkCharRigidBodyController

// BSTArray<bhkCharRigidBodyController*, BSTArrayHeapAllocator>
struct BhkCharRigidBodyControllerPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(BhkCharRigidBodyController* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BhkCharRigidBodyControllerPtrArray::Add(BhkCharRigidBodyController* const& item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BhkCharRigidBodyController*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BhkCharRigidBodyController**>(data)[index]) BhkCharRigidBodyController*(item);
    }
    return index;
}
}   // namespace f4m_141dd5150

// @f4 0x141dd51a0
// BSTArray<bhkCharRigidBodyController *,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_141dd51b0 {
struct BhkCharRigidBodyController;  // bhkCharRigidBodyController

// BSTArray<bhkCharRigidBodyController*, BSTArrayHeapAllocator>
struct BhkCharRigidBodyControllerPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BhkCharRigidBodyControllerPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BhkCharRigidBodyController*));
}
}   // namespace f4m_141dd51b0

// @f4 0x141dd51e0
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<bhkCharRigidBodyController *,unsigned int,BSTScatterTableDefaultKVStorage> >::Allocate   bstscattertable.h:1665
namespace f4m_141dd51f0 {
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
}   // namespace f4m_141dd51f0

// @f4 0x141dd5260
// BSTArray<bhkCharRigidBodyManager::ThreadLocalCharRBDeferredCmds,BSTAlignedHeapArrayAllocator<16>::Allocator>::ConstructDefaultItems   bstarray.inl:1313
namespace f4m_141dd5270 {
extern "C" void BSTAlignedHeapArrayAllocatorBase_ctor(void* alloc);
extern "C" void BSTArrayBase_ctor(BSTArrayBase* base);

namespace bst_cdi_141dd5270 {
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
};
struct Arr {
    BSTArrayHeapAllocator alloc;
    BSTArrayBase base;
};
} // namespace bst_cdi_141dd5270

extern "C" void BSTArray_ConstructDefaultItems(bst_cdi_141dd5270::Arr* self, uint32_t startIdx, uint32_t count) {
    using namespace bst_cdi_141dd5270;
    Elem* p = static_cast<Elem*>(self->alloc.data) + startIdx;
    for (uint32_t i = 0; i < count; ++i, ++p) {
        if (p) {
            ::new (p) Elem();
        }
    }
}
}   // namespace f4m_141dd5270

// @f4 0x141dd5300
// BSTScatterTableKernel<BSTScatterTableTraits<bhkCharRigidBodyController *,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<bhkCharRigidBodyController *>,BSTScatterTableHeap   bstscattertable.h:301
namespace f4m_141dd5310 {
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
}   // namespace f4m_141dd5310

// @f4 0x141dd5370
// BSTScatterTableKernel<BSTScatterTableTraits<bhkCharRigidBodyController *,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<bhkCharRigidBodyController *>,BSTScatterTableHeap   bstscattertable.h:236
namespace f4m_141dd5380 {
// BSTScatterTableEntry<bhkCharRigidBodyController*, uint>: one slot of the hash table.
struct BhkCharRigidBodyControllerUintEntry {
    void* key;
    uint32_t value;
    BhkCharRigidBodyControllerUintEntry* next;
};

// BSTScatterTableKernel for keys bhkCharRigidBodyController* and values uint: the counts of a hash table.
struct BhkCharRigidBodyControllerUintEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BhkCharRigidBodyControllerUintEntry* GetNewEntry(BhkCharRigidBodyControllerUintEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BhkCharRigidBodyControllerUintEntry* BhkCharRigidBodyControllerUintEntryKernel::GetNewEntry(BhkCharRigidBodyControllerUintEntry* entries)
{
    BhkCharRigidBodyControllerUintEntry* entry = nullptr;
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
}   // namespace f4m_141dd5380

// @f4 0x141dd53d0
// BSTScatterTableDefaultHashPolicy<bhkCharRigidBodyController *>::Hash   bstscattertable.h:1634
namespace f4m_141dd53e0 {
void BSCRC32_GenerateCRC(uint32_t* result, uint64_t value, uint32_t seed);

uint32_t BSTScatterTableDefaultHashPolicy_Hash(void* unused, const uint64_t* value)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *value, 0);
    return hash;
}
}   // namespace f4m_141dd53e0

// @f4 0x141dd5460
// BSTArray<bhkCharRigidBodyController *,BSTArrayHeapAllocator>::MoveItems   bstarray.inl:1478
namespace f4m_141dd5470 {
// src: REASONED moves the requested elements in the array’s allocated storage.
void MoveHeapArrayItemsOfSize8(uint8_t* array, uint32_t dest, uint32_t source, uint32_t count) {
    reinterpret_cast<BSTArrayBase*>(array + 0x10)->MoveItems(reinterpret_cast<BSTArrayHeapAllocator*>(array)->data, dest, source, count, 0x8);
}
}   // namespace f4m_141dd5470

// @f4 0x141dd54b0
// BSTScatterTableKernel<BSTScatterTableTraits<bhkCharRigidBodyController *,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<bhkCharRigidBodyController *>,BSTScatterTableHeap   bstscattertable.h:360
namespace f4m_141dd54c0 {
struct HashEntry
{
    unsigned long long key;     // 00
    unsigned long long value;   // 08
    HashEntry* next;            // 10
};

struct HashTableHeader_141dd54c0
{
    unsigned int pad00;         // 00
    unsigned int capacity;      // 04
    unsigned long long pad08;   // 08
    HashEntry* sentinel;        // 10
};

bool BSTScatterTableKernel_QContainsKey(HashTableHeader_141dd54c0* table, HashEntry* entries, unsigned int hash, const unsigned long long* key)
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
}   // namespace f4m_141dd54c0

// @f4 0x141dd5520
// BSTScatterTableBase<BSTScatterTableTraits<bhkCharRigidBodyController *,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<bhkCharRigidBodyController *>,BSTScatterTableHeapAl   bstscattertable.h:1138
namespace f4m_141dd5530 {
// Folds an eight-byte value into a CRC-32 hash, writing the result.
void BSCRC32_GenerateCRC(unsigned int* a_result, unsigned __int64 a_value, unsigned int a_seed);

// One entry of the scatter table: the key, its value and the next entry of the chain (none marks a free slot).
struct ScatterEntry_141dd5530
{
	unsigned __int64 m_key;           // 00
	unsigned __int64 m_value;         // 08
	ScatterEntry_141dd5530* m_next;   // 10
};

// A scatter (open hash) table keyed by an eight-byte value: the capacity at +4 (a power of two), the chain end marker
// at +0x10 and the entries at +0x20.
struct ScatterTable_141dd5530
{
	unsigned int m_unk00;                  // 00
	unsigned int m_capacity;               // 04
	unsigned int m_free;                   // 08
	unsigned int m_good;                   // 0C
	ScatterEntry_141dd5530* m_sentinel;    // 10
	void* m_unk18;                         // 18
	ScatterEntry_141dd5530* m_entries;     // 20

	bool BSTScatterTableBase_QContainsKeyImpl(const unsigned __int64& a_key) const;
};

// Whether the table holds the key.
bool ScatterTable_141dd5530::BSTScatterTableBase_QContainsKeyImpl(const unsigned __int64& a_key) const
{
	unsigned int hash;
	BSCRC32_GenerateCRC(&hash, a_key, 0);
	ScatterEntry_141dd5530* found = 0;
	if (m_entries)
	{
		ScatterEntry_141dd5530* entry = &m_entries[hash & (m_capacity - 1)];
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
}   // namespace f4m_141dd5530

// @f4 0x141dd55b0
// BSTScatterTableBase<BSTScatterTableTraits<bhkCharRigidBodyController *,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<bhkCharRigidBodyController *>,BSTScatterTableHeapAl   bstscattertable.h:916
namespace f4m_141dd55c0 {
struct MemoryManager
{
	uint8_t unk00[0x10];
};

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
}   // namespace f4m_141dd55c0

// @f4 0x141dd56c0
// BSTHashMapBase<BSTHashMapTraits<bhkCharRigidBodyController *,unsigned int,BSTDefaultScatterTable<bhkCharRigidBodyController *,unsigned int> > >::RemoveAt   bsthashmap.h:228
namespace f4m_141dd56d0 {
// BSTHashMapBase_RemoveAt: hashes a pointer key and inserts (key, value) into the hash table at +0x08.
// src: reasoned (shape of a BSTHashMap insert; name unknown)

void BSCRC32_GenerateCRC(uint32_t* a_out, void* a_data, uint32_t a_seed);  // hashes a pointer-sized key

struct Table_141dd56d0
{
	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	void*    entries;  // 20

	void BSTScatterTableKernel_ConditionalRemoveAt(void* a_entries, uint32_t a_hash, void* const& a_key, void* const& a_value);
};

struct Owner_141dd56d0
{
	void*           vtbl;   // 00
	Table_141dd56d0 table;  // 08

	void BSTHashMapBase_RemoveAt(void* const& a_key, void* a_value);
};
void Owner_141dd56d0::BSTHashMapBase_RemoveAt(void* const& a_key, void* a_value)
{
	Table_141dd56d0* t = &table;
	uint32_t hash;
	BSCRC32_GenerateCRC(&hash, a_key, 0);
	void* value = a_value;
	t->BSTScatterTableKernel_ConditionalRemoveAt(t->entries, hash, a_key, value);
}
}   // namespace f4m_141dd56d0

// @f4 0x141dd5720
// BSTScatterTableKernel<BSTScatterTableTraits<bhkCharRigidBodyController *,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<bhkCharRigidBodyController *>,BSTScatterTableHeap   bstscattertable.h:681
namespace f4m_141dd5730 {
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
}   // namespace f4m_141dd5730

// @f4 0x141dd5750
// BSTScatterTableBase<BSTScatterTableTraits<bhkCharRigidBodyController *,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<bhkCharRigidBodyController *>,BSTScatterTableHeapAl   bstscattertable.h:1150
namespace f4m_141dd5760 {
struct InternedName;
struct NameEntry;

struct RemovedValue
{
    uint32_t* destination;
};

struct NameMap
{
    uint32_t freeCount;
    uint32_t capacity;
    uint32_t freeHint;
    uint32_t entryCount;
    NameEntry* chainEnd;
    void* allocator;
    NameEntry* entries;

    bool BSTScatterTableKernel_ConditionalRemoveAt(NameEntry* entries, uint32_t hash, const InternedName* const& key, RemovedValue& output);
    bool BSTScatterTableBase_RemoveAtImpl(const InternedName* const& key, uint32_t* value);
};

void BSCRC32_GenerateCRC(uint32_t* hash, const InternedName* key, uint32_t seed);

bool NameMap::BSTScatterTableBase_RemoveAtImpl(const InternedName* const& key, uint32_t* value)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, key, 0);
    RemovedValue output = { value };
    return BSTScatterTableKernel_ConditionalRemoveAt(entries, hash, key, output);
}
}   // namespace f4m_141dd5760

// @f4 0x141dd57b0
// BSTArray<bhkCharRigidBodyController *,BSTArrayHeapAllocator>::RemoveFast   bstarray.inl:1146
namespace f4m_141dd57c0 {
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
}   // namespace f4m_141dd57c0

// @f4 0x141dd5820
// BSTScatterTableKernel<BSTScatterTableTraits<bhkCharRigidBodyController *,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<bhkCharRigidBodyController *>,BSTScatterTableHeap   bstscattertable.h:370
namespace f4m_141dd5830 {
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

extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_2(ScatterTable* table, ScatterEntry* entries);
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
            ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_2(table, entries);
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
}   // namespace f4m_141dd5830

// @f4 0x141dd5980
// BSTScatterTableBase<BSTScatterTableTraits<bhkCharRigidBodyController *,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<bhkCharRigidBodyController *>,BSTScatterTableHeapAl   bstscattertable.h:1120
namespace f4m_141dd5990 {
// Folds an eight-byte value into a CRC-32 hash, writing the result.
void BSCRC32_GenerateCRC(unsigned int* a_result, unsigned __int64 a_value, unsigned int a_seed);

// One entry of the scatter table as far as this function needs it: the key and the next entry of the chain.
struct ScatterEntry_141dd5990
{
	unsigned __int64 m_key;           // 00
	ScatterEntry_141dd5990* m_next;   // 08
};

// A scatter (open hash) table keyed by an eight-byte value, its entries at +0x20.
struct ScatterTable_141dd5990
{
	unsigned int m_unk00;                  // 00
	unsigned int m_capacity;               // 04
	unsigned int m_free;                   // 08
	unsigned int m_good;                   // 0C
	ScatterEntry_141dd5990* m_sentinel;    // 10
	void* m_unk18;                         // 18
	ScatterEntry_141dd5990* m_entries;     // 20

	// Places the key in the entries: 0 when the table is full (the table is grown and the call repeated), 1 when
	// inserted, otherwise already present. The value and the flag are not read by this table kind.
	int BSTScatterTableKernel_SetAtIfNotPresent(ScatterEntry_141dd5990* a_entries, unsigned int a_hash, const unsigned __int64& a_key,
		void* a_value, bool* a_inserted);
	void BSTScatterTableBase_Rehash();  // grows the table

	bool BSTScatterTableBase_SetAtIfNotPresentImpl_2(const unsigned __int64& a_key, void* a_value);
};

// The key's CRC-32 hash.
inline unsigned int HashKey(const unsigned __int64& a_key)
{
	unsigned int hash;
	BSCRC32_GenerateCRC(&hash, a_key, 0);
	return hash;
}

// Inserts the key with its value, growing the table while it is full; true when the key was new.
bool ScatterTable_141dd5990::BSTScatterTableBase_SetAtIfNotPresentImpl_2(const unsigned __int64& a_key, void* a_value)
{
	unsigned int hash = HashKey(a_key);
	bool inserted;
	int result;
	while ((result = BSTScatterTableKernel_SetAtIfNotPresent(m_entries, hash, a_key, a_value, &inserted)) == 0)
		BSTScatterTableBase_Rehash();
	return result == 1;
}
}   // namespace f4m_141dd5990

// @f4 0x141dd5a20
// BSTScatterTableBase<BSTScatterTableTraits<bhkCharRigidBodyController *,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<bhkCharRigidBodyController *>,BSTScatterTableHeapAl   bstscattertable.h:1077
namespace f4m_141dd5a30 {
struct HashMap_141dd5a30
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt(HashMap_141dd5a30* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash(HashMap_141dd5a30* map);

void BSTScatterTableBase_SetAtImpl_2(HashMap_141dd5a30* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt(map, map->entries, keyHash, key, value, &result))
        BSTScatterTableBase_Rehash(map);
}
}   // namespace f4m_141dd5a30

// @f4 0x141dd5ab0
// BSTArray<bhkCharRigidBodyManager::ThreadLocalCharRBDeferredCmds,BSTAlignedHeapArrayAllocator<16>::Allocator>::SetSize   bstarray.inl:380
namespace f4m_141dd5ac0 {
struct Element_FUN_141d78870
{
    ~Element_FUN_141d78870() throw();
    char pad[0x48];
};

struct Array_141dd5ac0 : BSTArrayHeapAllocator
{
    BSTArrayBase base;                  // 0x10

    bool BSTArray_SetSize(uint32_t newSize);
};

bool BSTAlignedHeapArrayAllocatorBase_Allocate(Array_141dd5ac0* self, uint8_t alignment, uint32_t count, uint32_t itemSize);
bool BSTAlignedHeapArrayAllocatorBase_Reallocate(Array_141dd5ac0* self, uint8_t alignment, uint32_t count, uint32_t oldCount,
                   uint32_t a, uint32_t b, uint32_t itemSize);
void BSTArray_ConstructDefaultItems(Array_141dd5ac0* self, uint32_t first, uint32_t count);
void BSTArray_DestructItems(Array_141dd5ac0* self, uint32_t first, uint32_t count);

bool Array_141dd5ac0::BSTArray_SetSize(uint32_t newSize)
{
    bool result = true;
    if (newSize == 0)
    {
        Element_FUN_141d78870* e = (Element_FUN_141d78870*)data;
        if (e)
        {
            uint32_t n = base.size;
            for (uint32_t i = 0; i < n; ++i)
                e[i].~Element_FUN_141d78870();
            base.size = 0;
        }
    }
    else if (newSize == base.size)
    {
        result = true;
    }
    else
    {
        if (newSize > capacity)
        {
            if (capacity == 0)
                result = BSTAlignedHeapArrayAllocatorBase_Allocate(this, 0x10, newSize, 0x48);
            else
                result = BSTAlignedHeapArrayAllocatorBase_Reallocate(this, 0x10, newSize, base.size, 0, 0, 0x48);
            if (result)
                BSTArray_ConstructDefaultItems(this, base.size, newSize - base.size);
        }
        else if (newSize < base.size)
            BSTArray_DestructItems(this, newSize, base.size - newSize);
        else
            BSTArray_ConstructDefaultItems(this, base.size, newSize - base.size);
    }
    if (result)
        base.size = newSize;
    return result;
}
}   // namespace f4m_141dd5ac0

// @f4 0x141dd5bd0
// `anonymous namespace'::CharRigidBodyBetweenCollideAndSolveTask::getName   bhkcharrigidbodymanager.cpp:61
namespace f4m_141dd5be0 {
void hkStringBuf_op_assign(void*, const char*);

void CharRigidBodyBetweenCollideAndSolveTask_getName(void* apArg1, void* apArg2)
{
    hkStringBuf_op_assign(apArg2, "Character Rigid Body BetweenCollideAndSolve");
}
}   // namespace f4m_141dd5be0

// @f4 0x141dd5be0
// `anonymous namespace'::CharRigidBodyBetweenCollideAndSolveTask::process   bhkcharrigidbodymanager.cpp:38
namespace f4m_141dd5bf0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);
extern "C" unsigned long hkMonitorStream_m_instance;
extern __declspec(thread) bool bhkAutoWorldMark_UseEmptyMarks;

template <class T>
class NiPointer
{
public:
    T* object;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    T& operator[](uint32_t index)
    {
        return static_cast<T*>(this->data)[index];
    }
};

class hknpSolverData
{
    uint64_t storage[9];
};

class bhkNPCollisionObject;

struct hknpSimulationContext
{
    static int __cdecl getCurrentThreadNumber();
};

struct bhkCharRigidBodyController
{
    uint64_t unk00[0x470 / 8];
    struct ContextData
    {
        uint64_t unk00[0xb0 / 8];
        hknpSolverData* solverData;
    }* contextData;

    void BetweenPhysicsCollideAndSolve(hknpSolverData& solverData, BSTArray<NiPointer<bhkNPCollisionObject>, BSTArrayHeapAllocator>* collisionObjects);
};

struct MonitorStream
{
    struct TimerCommand
    {
        const char* name;
        uint32_t timer;
        uint32_t secondTimer;

        void SetTime() { timer = static_cast<uint32_t>(__rdtsc()); }
    };

    uint8_t* start;
    uint8_t* current;
    uint8_t* capacity;
    uint8_t* capacityMinusCommandSize;

    bool MemoryAvailable() const { return current < capacityMinusCommandSize; }
    TimerCommand* GetCurrentCommand() const { return reinterpret_cast<TimerCommand*>(current); }
    void SetCurrentCommand(TimerCommand* command) { current = reinterpret_cast<uint8_t*>(command); }
};

namespace {

class CharRigidBodyBetweenCollideAndSolveTask
{
public:
    uint64_t unk08;
    bhkCharRigidBodyController* controller;
    hknpSolverData* solverData;
    BSTArray<hknpSolverData>* solverDataArray;
    BSTArray<BSTArray<NiPointer<bhkNPCollisionObject>, BSTArrayHeapAllocator> >* collisionObjectArray;

    virtual void process();
};

// src: PC_PDB_2019 0x141dd5bf0
void CharRigidBodyBetweenCollideAndSolveTask::process()
{
    MonitorStream* stream = static_cast<MonitorStream*>(TlsGetValue(hkMonitorStream_m_instance));
    if (stream->MemoryAvailable()) {
        MonitorStream::TimerCommand* command = stream->GetCurrentCommand();
        command->name = "TtbhkCharRigidBodyManager-CharRigidBodyBetweenCollideAndSolveTask";
        command->SetTime();
        stream->SetCurrentCommand(command + 1);
    }

    bhkAutoWorldMark_UseEmptyMarks = true;

    bhkCharRigidBodyController::ContextData* ctx = controller->contextData;
    uint32_t threadNum = hknpSimulationContext::getCurrentThreadNumber();
    ctx->solverData = &(*solverDataArray)[threadNum];
    controller->BetweenPhysicsCollideAndSolve(*solverData, &(*collisionObjectArray)[threadNum]);
    ctx->solverData = 0;

    bhkAutoWorldMark_UseEmptyMarks = false;

    if (stream->MemoryAvailable()) {
        MonitorStream::TimerCommand* command = stream->GetCurrentCommand();
        command->name = "Et";
        command->SetTime();
        stream->SetCurrentCommand(command + 1);
    }
}

}
}   // namespace f4m_141dd5bf0

// @f4 0x142af92d0
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_142af92e0 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

// Derives one global setting from another at startup.
void bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_142af92e0

// @f4 0x142af92f0
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_142af9300 {
extern float fBS2HkScaleSC_f;
extern float vBS2HkScaleSC_f;
extern float DAT_1465655b4;
extern float DAT_1465655b8;

void bhkConvert_init_vBS2HkScaleSC()
{
	vBS2HkScaleSC_f = fBS2HkScaleSC_f;
	DAT_1465655b4 = fBS2HkScaleSC_f;
	DAT_1465655b8 = fBS2HkScaleSC_f;
}
}   // namespace f4m_142af9300
