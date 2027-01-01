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
