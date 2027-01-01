#include "f4_common.h"
#include "MemoryManager.h"
#include "BSSpinLock.h"
#include "BSUntypedPointerHandle_21_5.h"
#include <Windows.h>
#include <intrin.h>
#include <new>
#include "BSTArray.h"
#include "BSFixedString.h"
#include "NiRefObject.h"
#include "NiPointer.h"
#include <string.h>

// @f4 0x1402adbf0
// BGSDismembermentManager::ProcessQueuedDismemberments   bsdismember.cpp:1167
namespace f4m_1402adc00 {
class TESObjectREFR;
class Actor;

template <class T0, class T1>
class BSPointerHandle : public T1 {
public:
    BSPointerHandle(const BSPointerHandle& other) : T1(other) {}
    bool operator==(const BSPointerHandle& other) const { return this->iBits == other.iBits; }
};

struct FinalizeDismembermentData {
    ~FinalizeDismembermentData();
    static void operator delete(void* p) { MemoryManager::Instance().Deallocate(p, false); }
};

namespace {
    void FinalizeDismembermentForActor(
        BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > actorHandle,
        FinalizeDismembermentData* data);
}

class BSNonReentrantSpinLock {
public:
    struct SpinWait {
        uint32_t count;
        SpinWait() : count(0) {}
        void Wait() {
            if (count < 10000) {
                ++count;
                Sleep(0);
            } else {
                Sleep(1);
            }
        }
    };

    void Lock() {
        SpinWait wait;
        while (_InterlockedCompareExchange(&uiLock, 1, 0) != 0) {
            wait.Wait();
        }
        _mm_mfence();
    }

    void Unlock() {
        _mm_mfence();
        _InterlockedExchange(&uiLock, 0);
    }

    volatile long uiLock;
};

class BGSDismembermentManager {
public:
    typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;

    class DismemberState {
    public:
        char pad00[0x40];
        BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > actorHandle;
    };

    struct DismemberStateRing {
        char pad00[0x7a00];
        DismemberState* states[256];
        char pad8200[0x40];
        volatile uint64_t headIndex;
        char pad82c8[0x38];
        uint64_t processIndex;
        char pad8308[0x38];
        volatile uint64_t tailIndex;
        char pad8348[0xb8];

        bool HasPending() const {
            uint64_t process = processIndex;
            return process != headIndex;
        }
        bool IsIdle() const { return tailIndex == headIndex; }
        DismemberState* GetProcessState() const { return states[processIndex % 256]; }
        DismemberState* GetState(uint64_t index) const { return states[index % 256]; }
    };

    struct FinalizeEntry {
        ObjectRefHandle key;
        uint32_t pad04;
        FinalizeDismembermentData* value;
        FinalizeEntry* next;
    };

    struct FinalizeMap {
        char pad00[0x0c];
        uint32_t size;
        uint32_t freeCount;
        uint32_t lastFree;
        char pad20[0x10];
        FinalizeEntry* entries;

        uint32_t GetCount() const { return size - freeCount; }
    };

    void ProcessQueuedDismemberments();

private:
    void ApplyDismemberment(DismemberState& state);

    char pad00[0x80];
    DismemberStateRing StateRing;
    BSNonReentrantSpinLock FinalizeDismembermentMapLock;
    FinalizeMap FinalizeDismembermentMap;
};

// src: PC_PDB_2019 0x1402adc00
void BGSDismembermentManager::ProcessQueuedDismemberments()
{
    if (StateRing.HasPending())
    {
        DismemberState* current = StateRing.GetProcessState();
        bool bActorInProgress = false;
        for (uint64_t i = StateRing.tailIndex; !bActorInProgress && i != StateRing.processIndex; ++i)
        {
            bActorInProgress = (StateRing.GetState(i)->actorHandle == current->actorHandle);
        }
        if (!bActorInProgress)
        {
            ApplyDismemberment(*current);
            ++StateRing.processIndex;
        }
        return;
    }

    if (StateRing.IsIdle() && FinalizeDismembermentMap.GetCount() != 0)
    {
        BSAutoLock<BSNonReentrantSpinLock> lock(FinalizeDismembermentMapLock);
        auto fn = [](ObjectRefHandle handle, FinalizeDismembermentData* data) {
            FinalizeDismembermentForActor(handle, data);
            delete data;
        };
        FinalizeEntry* entry = FinalizeDismembermentMap.entries;
        if (entry)
        {
            uint32_t remaining = FinalizeDismembermentMap.size;
            while (remaining-- != 0)
            {
                if (entry->next != 0)
                {
                    fn(entry->key, entry->value);
                    entry->next = 0;
                }
                ++entry;
            }
        }
        else
        {
            FinalizeDismembermentMap.size = 0;
        }
        FinalizeDismembermentMap.freeCount = FinalizeDismembermentMap.size;
        FinalizeDismembermentMap.lastFree = FinalizeDismembermentMap.size;
    }
}
}   // namespace f4m_1402adc00

// @f4 0x1402af3f0
// BGSDismembermentManager::AddFinalizeDismembermentObject   bsdismember.cpp:3301
namespace f4m_1402af400 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long);
struct SpinWait {
  unsigned count;
  SpinWait() : count(0) {}
  void wait() {
    if (count < 10000) {
      ++count;
      Sleep(0);
    } else {
      Sleep(1);
    }
  }
};

struct BSNonReentrantSpinLock {
  long value;
  void acquire() {
    SpinWait spin;
    while (_InterlockedCompareExchange(&value, 1, 0) != 0) {
      spin.wait();
    }
    _mm_mfence();
  }
  void release() {
    _mm_mfence();
    _InterlockedExchange(&value, 0);
  }
};

struct QueueGuard {
  BSNonReentrantSpinLock *lock;
  QueueGuard(BSNonReentrantSpinLock &mutex) : lock(&mutex) { lock->acquire(); }
  ~QueueGuard() {
    if (lock) {
      lock->release();
    }
  }
};

class TESObjectREFR;
template <unsigned Bits, unsigned Age> class BSUntypedPointerHandle {
public:
  unsigned value;
};
template <class T, class Handle = BSUntypedPointerHandle<21, 5>>
class BSPointerHandle : public Handle {
public:
  BSPointerHandle(const BSPointerHandle &h) : Handle(h) {}
  bool operator==(const BSPointerHandle &other) const {
    return this->value == other.value;
  }
};
typedef BSPointerHandle<TESObjectREFR> ActorHandle;
class NiAVObject {
public:
  struct Dispatch {
    void (*destructor)(NiAVObject *, unsigned);
    void (*DeleteThis)(NiAVObject *);
    void *other[43];
    void (*setCulled)(NiAVObject *, bool);
  } *vtable;
  long refCount;
  char sceneState[0xfc];
  unsigned __int64 m_uFlags;
  void IncRefCount() { _InterlockedIncrement(&refCount); }
  void DecRefCount() {
    if (!_InterlockedDecrement(&refCount))
      vtable->DeleteThis(this);
  }
};
template <class T> class NiPointer {
public:
  T *object;
  NiPointer() : object(0) {}
  NiPointer(T *value) : object(value) {
    if (object)
      object->IncRefCount();
  }
  NiPointer(const NiPointer &other) : object(other.object) {
    T *incoming = other.object;
    if (incoming)
      incoming->IncRefCount();
    object = incoming;
  }
  ~NiPointer() {
    if (object)
      object->DecRefCount();
  }
  NiPointer &operator=(T *value) {
    if (value != object) {
      if (value)
        value->IncRefCount();
      if (object)
        object->DecRefCount();
      object = value;
    }
    return *this;
  }
};
template <class T, class U> struct BSTTuple {
  T first;
  U second;
};
typedef BSTTuple<NiPointer<NiAVObject>, bool> DetachObject;

struct BSTObjectArenaHeapAlloc {};
template <class T, class A = BSTObjectArenaHeapAlloc, unsigned Count = 16>
class BSTObjectArena {
  struct Page;
  Page *pHead;
  Page **ppTail;
  Page *pCurr, *pAvail;
  char *pCurrAddPos, *pCurrHeadPos;
  unsigned Size;
  void *Reserve();

public:
  BSTObjectArena()
      : pHead(0), ppTail(&pHead), pCurr(0), pAvail(0), pCurrAddPos(0),
        pCurrHeadPos(0), Size(0) {}
  template <class Arg> void Add(const Arg &value) {
    void *slot = Reserve();
    if (slot)
      new (slot) T(value);
  }
};
struct HavokBodySaveLoad;
struct FinalizeDismembermentData {
  BSTObjectArena<DetachObject> DetachObjects;
  BSTObjectArena<NiPointer<NiAVObject>> UncullObjects;
  BSTObjectArena<HavokBodySaveLoad> CachedHavokPhysicsSaveLoadData;
};
extern void BSCRC32_GenerateCRC(unsigned &, unsigned, unsigned);
struct BSTScatterTableDefaultKVStorage {};
template <class K> struct BSTScatterTableDefaultHashPolicy {};
template <class E> struct BSTScatterTableHeapAllocator {};
template <class K, class V, class S> struct BSTScatterTableEntry {
  K key;
  V value;
  BSTScatterTableEntry *next;
  BSTScatterTableEntry(const K &k, const V &v, BSTScatterTableEntry *n)
      : key(k), value(v), next(n) {}
  void Init(const K &k, const V &value, BSTScatterTableEntry *n) {
    new (this) BSTScatterTableEntry(k, value, n);
  }
};
template <class K, class V, class S, class H, class A, unsigned N>
struct BSTScatterTableTraits {
  typedef K Key;
  typedef V Value;
  typedef BSTScatterTableEntry<K, V, S> Entry;
};
template <class Traits> class BSTScatterTableKernel {
public:
  typedef typename Traits::Entry Entry;
  typedef typename Traits::Value V;
  struct NoOpPreviousValueFunctor {};
  unsigned traits, capacity, freeCount, lastFree;
  Entry *sentinel;
  void *allocator;
  Entry *entries;
  static unsigned Hash(const typename Traits::Key &key) {
    unsigned hash;
    BSCRC32_GenerateCRC(hash, key.value, 0);
    return hash;
  }
  Entry *GetNewEntry(Entry *);
  __forceinline Entry *FindEntry(const typename Traits::Key &key) const {
    unsigned hash = Hash(key);
    Entry *match = 0;
    if (entries) {
      Entry *entry = &entries[hash & (capacity - 1)];
      if (entry && entry->next) {
        do {
          if (entry->key == key) {
            match = entry;
            break;
          }
          entry = entry->next;
        } while (entry && entry != sentinel);
      }
    }
    return match;
  }
  __forceinline bool get(const typename Traits::Key &key, V &value) const {
    Entry *result = FindEntry(key);
    if (result)
      value = result->value;
    return result != 0;
  }
  template <class Previous>
  bool SetAt(Entry *table, unsigned hash, const typename Traits::Key &key,
             const V &value, Previous &previous) {
    if (!table)
      return false;
    Entry *target = &table[hash & (capacity - 1)];
    if (!target->next) {
      target->Init(key, value, sentinel);
      --freeCount;
      return true;
    }
    for (Entry *entry = target; entry != sentinel; entry = entry->next) {
      if (entry->key == key) {
        entry->value = value;
        return true;
      }
    }
    Entry *fresh = GetNewEntry(table);
    if (!fresh)
      return false;
    Entry *home = &table[Hash(target->key) & (capacity - 1)];
    if (home == target) {
      fresh->Init(key, value, target->next);
      target->next = fresh;
    } else {
      while (home->next != target)
        home = home->next;
      memcpy_s(fresh, sizeof(*fresh), target, sizeof(*target));
      home->next = fresh;
      target->Init(key, value, sentinel);
    }
    return true;
  }
};
template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits> {
  typedef BSTScatterTableKernel<Traits> Kernel;
  void Rehash();

protected:
  bool QContainsKeyImpl(const typename Traits::Key &) const;

public:
  bool contains(const typename Traits::Key &key) const {
    return QContainsKeyImpl(key);
  }
  __forceinline void set(const typename Traits::Key &key,
                         const typename Traits::Value &value) {
    unsigned hash = Kernel::Hash(key);
    typename Kernel::NoOpPreviousValueFunctor previous;
    while (!this->SetAt(this->entries, hash, key, value, previous))
      Rehash();
  }
};
typedef BSTScatterTableEntry<ActorHandle, FinalizeDismembermentData *,
                             BSTScatterTableDefaultKVStorage>
    MapEntry;
typedef BSTScatterTableTraits<ActorHandle, FinalizeDismembermentData *,
                              BSTScatterTableDefaultKVStorage,
                              BSTScatterTableDefaultHashPolicy<ActorHandle>,
                              BSTScatterTableHeapAllocator<MapEntry>, 8>
    MapTraits;
typedef BSTScatterTableBase<MapTraits> FinalizeTable;
class BGSDismembermentManager {
public:
  char managerState[0x8400];
  BSNonReentrantSpinLock FinalizeDismembermentMapLock;
  struct FinalizeMap {
    void *hashPolicy;
    FinalizeTable table;
  } FinalizeDismembermentMap;
  void AddFinalizeDismembermentObject(ActorHandle, NiAVObject *, bool, bool);
};
class MemoryManager;
extern char DAT_1438cc980[];
extern unsigned DAT_1438cce00;
class BSGeometry : public NiAVObject {};
struct MarkGeometry {
  int operator()(BSGeometry *geometry) const {
    geometry->m_uFlags |= 0x100000;
    return 0;
  }
};
extern int BSVisit_TraverseScenegraphGeometries(NiAVObject *, const MarkGeometry &);

extern void MemoryManager_UpdateInitState(char *apInstanceBuffer, unsigned int *apuiInitFence);
extern void *MemoryManager_Allocate(MemoryManager *self, unsigned __int64 aSize,
                           unsigned int auiAlignment, bool abAlignmentRequired);

// src: PC_PDB_2019 0x1402af400
void BGSDismembermentManager::AddFinalizeDismembermentObject(
    ActorHandle ahActor, NiAVObject *apObject, bool abRetarget3D,
    bool abDetach) {
  FinalizeDismembermentData *pfinalizeData = 0;
  QueueGuard guard(FinalizeDismembermentMapLock);
  FinalizeTable &map = FinalizeDismembermentMap.table;
  if (map.contains(ahActor)) {
    map.get(ahActor, pfinalizeData);
  } else {
    if (DAT_1438cce00 != 2)
      MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    void *mem = MemoryManager_Allocate(reinterpret_cast<MemoryManager *>(DAT_1438cc980),
                              sizeof(FinalizeDismembermentData), 0, false);
    pfinalizeData = mem ? new (mem) FinalizeDismembermentData : 0;
    map.set(ahActor, pfinalizeData);
  }
  if (abDetach) {
    BSVisit_TraverseScenegraphGeometries(apObject, MarkGeometry());
    DetachObject detachObj;
    detachObj.first = apObject;
    detachObj.second = abRetarget3D;
    pfinalizeData->DetachObjects.Add(detachObj);
  } else {
    apObject->vtable->setCulled(apObject, true);
    pfinalizeData->UncullObjects.Add(apObject);
  }
}
}   // namespace f4m_1402af400

// @f4 0x1402af6c0
// BGSDismembermentManager::AddFinalizeDismembermentPhysicsLoad   bsdismember.cpp:3341
namespace f4m_1402af6d0 {
class TESObjectREFR;

struct HavokBodySaveLoad {
    char data[0x38];
};

template <class T0, class T1>
class BSPointerHandle : public T1 {
public:
    BSPointerHandle(const BSPointerHandle& other) : T1(other) {}
    bool operator==(const BSPointerHandle& other) const { return this->iBits == other.iBits; }
};

namespace BSCRC32 {
    void GenerateCRC(uint32_t& out, uint32_t val, uint32_t seed);
}

class BSNonReentrantSpinLock {
public:
    struct SpinWait {
        uint32_t count;
        SpinWait() : count(0) {}
        void Wait() {
            if (count < 10000) {
                ++count;
                Sleep(0);
            } else {
                Sleep(1);
            }
        }
    };

    void Lock() {
        SpinWait wait;
        while (_InterlockedCompareExchange(&uiLock, 1, 0) != 0) {
            wait.Wait();
        }
        _mm_mfence();
    }

    void Unlock() {
        _mm_mfence();
        _InterlockedExchange(&uiLock, 0);
    }

    volatile long uiLock;
};

struct BSTObjectArenaHeapAlloc {
    void Deallocate(void* p) const;
};

struct BSTObjectArenaScrapAlloc {};

template <class T, class Alloc, uint32_t PageSize>
class BSTObjectArena : public Alloc {
public:
    struct Page {
        T items[PageSize];
        Page* next;
    };

    BSTObjectArena()
        : head(0), nextPage(&head), current(0), freePages(0), currAlloc(0), currFront(0), count(0) {}

    void RemoveHeadPage(bool bFreePages) {
        Page* next = head->next;
        if (head == current) {
            currAlloc = 0;
            currFront = 0;
            nextPage = &head;
            current = 0;
        } else {
            currFront = next->items;
        }
        if (bFreePages) {
            Alloc::Deallocate(head);
        } else {
            head->next = freePages;
            freePages = head;
        }
        head = next;
    }

    void ClearFront(bool bFreePages) {
        ++currFront;
        if (currFront >= &head->items[PageSize]) {
            RemoveHeadPage(bFreePages);
        }
        --count;
    }

    void Clear(bool bFreePages) {
        while (count != 0) {
            ClearFront(bFreePages);
        }
        while (head != 0) {
            RemoveHeadPage(bFreePages);
        }
        nextPage = &head;
        current = 0;
        currAlloc = 0;
        currFront = 0;
        if (bFreePages) {
            while (freePages != 0) {
                Page* next = freePages->next;
                Alloc::Deallocate(freePages);
                freePages = next;
            }
        }
    }

    template <class DstAlloc, uint32_t DstPageSize>
    void CopyTo(BSTObjectArena<T, DstAlloc, DstPageSize>& dst) const;

    Page* head;
    Page** nextPage;
    Page* current;
    Page* freePages;
    T* currAlloc;
    T* currFront;
    uint32_t count;
};

struct FinalizeObjectEntry {
    char data[0x10];
};

struct FinalizePartEntry {
    char data[0x08];
};

struct FinalizeDismembermentData {
    static void* operator new(size_t sz) { return MemoryManager::Instance().Allocate(sz, 0, false); }
    BSTObjectArena<FinalizeObjectEntry, BSTObjectArenaHeapAlloc, 16> objects;
    BSTObjectArena<FinalizePartEntry, BSTObjectArenaHeapAlloc, 16> parts;
    BSTObjectArena<HavokBodySaveLoad, BSTObjectArenaHeapAlloc, 16> havokBodies;
};

struct BSTScatterTableDefaultKVStorage {};

template <class Key>
struct BSTScatterTableDefaultHashPolicy {};

template <class Key, class Value, class Storage>
struct BSTScatterTableEntry {
    Key key;
    uint32_t pad04;
    Value value;
    BSTScatterTableEntry* next;
};

template <class Entry>
struct BSTScatterTableHeapAllocator {};

template <class Key, class Value, class Storage, class HashPolicy, class Allocator, uint32_t MinSize>
struct BSTScatterTableTraits {
    typedef Key KeyType;
    typedef Value ValueType;
    typedef BSTScatterTableEntry<Key, Value, Storage> EntryType;
};

template <class Traits>
struct BSTScatterTableKernel {
    struct NoOpPreviousValueFunctor {};

    template <class Functor>
    bool SetAt(
        typename Traits::EntryType* table,
        uint32_t hash,
        const typename Traits::KeyType& key,
        const typename Traits::ValueType& val,
        Functor& prevFunctor);
};

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits> {
public:
    typedef typename Traits::KeyType KeyType;
    typedef typename Traits::ValueType ValueType;
    typedef typename Traits::EntryType EntryType;

    uint32_t pad00;
    uint32_t size;
    uint32_t freeCount;
    uint32_t lastFree;
    EntryType* sentinel;
    uint64_t pad18;
    EntryType* entries;

    static uint32_t ComputeHash(const KeyType& key) {
        uint32_t hash;
        BSCRC32::GenerateCRC(hash, key.iBits, 0);
        return hash;
    }

    EntryType* FindEntry(const KeyType& key, uint32_t hash) const {
        EntryType* found = 0;
        if (entries) {
            EntryType* e = &entries[hash & (size - 1)];
            if (e && e->next) {
                do {
                    if (e->key == key) {
                        found = e;
                        break;
                    }
                    e = e->next;
                } while (e && e != sentinel);
            }
        }
        return found;
    }

    bool GetAt(const KeyType& key, ValueType& outVal) const {
        EntryType* e = FindEntry(key, ComputeHash(key));
        if (e) {
            outVal = e->value;
            return true;
        }
        return false;
    }

    bool SetAt(const KeyType& key, const ValueType& val) {
        uint32_t hash = ComputeHash(key);
        typename BSTScatterTableKernel<Traits>::NoOpPreviousValueFunctor prevFunctor;
        while (!BSTScatterTableKernel<Traits>::SetAt(entries, hash, key, val, prevFunctor)) {
            Rehash();
        }
        return true;
    }

    bool Contains(const KeyType& key) const { return QContainsKeyImpl(key); }

protected:
    bool QContainsKeyImpl(const KeyType& key) const;

private:
    void Rehash();
};

class BGSDismembermentManager {
public:
    typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;
    typedef BSTScatterTableEntry<ObjectRefHandle, FinalizeDismembermentData*, BSTScatterTableDefaultKVStorage> FinalizeEntry;
    typedef BSTScatterTableTraits<
        ObjectRefHandle,
        FinalizeDismembermentData*,
        BSTScatterTableDefaultKVStorage,
        BSTScatterTableDefaultHashPolicy<ObjectRefHandle>,
        BSTScatterTableHeapAllocator<FinalizeEntry>,
        8> FinalizeTraits;

    struct FinalizeMap {
        uint64_t pad00;
        BSTScatterTableBase<FinalizeTraits> table;
    };

    void AddFinalizeDismembermentPhysicsLoad(
        ObjectRefHandle actorHandle,
        BSTObjectArena<HavokBodySaveLoad, BSTObjectArenaScrapAlloc, 32>& havokBodies);

private:
    char pad00[0x8400];
    BSNonReentrantSpinLock FinalizeDismembermentMapLock;
    FinalizeMap FinalizeDismembermentMap;
};

// src: PC_PDB_2019 0x1402af6d0
void BGSDismembermentManager::AddFinalizeDismembermentPhysicsLoad(
    ObjectRefHandle actorHandle,
    BSTObjectArena<HavokBodySaveLoad, BSTObjectArenaScrapAlloc, 32>& havokBodies)
{
    FinalizeDismembermentData* found = 0;
    FinalizeDismembermentData* data;
    BSAutoLock<BSNonReentrantSpinLock> lock(FinalizeDismembermentMapLock);
    if (FinalizeDismembermentMap.table.Contains(actorHandle))
    {
        FinalizeDismembermentMap.table.GetAt(actorHandle, found);
        data = found;
    }
    else
    {
        data = new FinalizeDismembermentData();
        found = data;
        FinalizeDismembermentMap.table.SetAt(actorHandle, found);
    }
    BSTObjectArena<HavokBodySaveLoad, BSTObjectArenaHeapAlloc, 16>& dst = data->havokBodies;
    dst.Clear(true);
    havokBodies.CopyTo(dst);
}
}   // namespace f4m_1402af6d0

// @f4 0x1402afa40
// BGSDismembermentManager::DismemberState::~DismemberState   bsdismember.cpp:823
namespace f4m_1402afa50 {
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

template <class T>
class BSTArray
{
public:
    ~BSTArray()
    {
        if (allocator.data)
        {
            allocator.Deallocate();
            base.size = 0;
        }
        BSTArrayBase_dtor(&base);
        BSTArrayHeapAllocator_dtor(&allocator);
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void DecRefCount()
    {
        long lCount = _InterlockedDecrement(&m_uiRefCount);
        CheckDelete(lCount);
    }

    void CheckDelete(const long& lCount)
    {
        if (lCount == 0)
            DeleteThis();
    }

    volatile long m_uiRefCount;
};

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

class NiNode : public NiRefObject
{
};

class BSSubIndexTriShape;

// BSTArray<NiPointer<BSSubIndexTriShape> >: its destructor is out of line in the game.
class BSSubIndexTriShapePtrArray;
void BSTArray_dtor(BSSubIndexTriShapePtrArray* array);

class BSSubIndexTriShapePtrArray
{
public:
    ~BSSubIndexTriShapePtrArray() { BSTArray_dtor(this); }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

namespace BSDismember {
struct DismemberCSData;
}

struct DISMEMBERMENT_CREATION_DATA
{
    ~DISMEMBERMENT_CREATION_DATA();

    char creationData[0xA0];
};

class BGSDismembermentManager
{
public:
    struct DismemberState
    {
        ~DismemberState();

        DISMEMBERMENT_CREATION_DATA CreationData;
        BSTArray<BSDismember::DismemberCSData*> PostProcessShapeDataArray;
        BSSubIndexTriShapePtrArray PostProcessDecalArray;
        NiPointer<NiNode> spPrevLimb;
        NiNode* pLimbRoot;
    };
};

// src: PC_PDB_2019 0x1402afa50
BGSDismembermentManager::DismemberState::~DismemberState()
{
}
}   // namespace f4m_1402afa50

// @f4 0x1402b0270
// BGSDismembermentManager::HandleLimbReplacement   bsdismember.cpp:1231
namespace f4m_1402b0280 {
// src: PC_PDB_2019 0x1402b0280

class NiExtraData;
class NiNode;
class BGSBodyPart;
class HandleManager;

class NiRefObjectT {
public:
    virtual ~NiRefObjectT();
    virtual void DeleteThis();

    unsigned int m_uiRefCount;
};

class NiAVObject : public NiRefObjectT {
public:
    virtual void V002();
    virtual void V003();
    virtual NiNode* IsNode();
};

class NiObjectNET {
public:
    bool RemoveExtraData(const BSFixedString& arName);
    bool AddExtraData(NiExtraData* apExtraData);
};

class NiNode : public NiObjectNET {
};

template <class T>
class NiPointer {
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

namespace BGSBodyPartDefs {
enum LIMB_ENUM { };
enum CAUSE_OF_DEATH { };
}

class BGSObjectInstance {
public:
    void* pObject;
    void* pInstanceData;
};

class BGSBodyPartData {
public:
    BGSBodyPart* GetBodyPart(BGSBodyPartDefs::LIMB_ENUM aeLimb) const;
};

class TESFormT {
public:
    virtual ~TESFormT();
    virtual void V001();
    virtual void V002();
    virtual void V003();
    virtual void V004();
    virtual void V005();
    virtual void V006();
    virtual void V007();
    virtual void V008();
    virtual void V009();
    virtual void V00a();
    virtual void V00b();
    virtual void V00c();
    virtual void V00d();
    virtual void V00e();
    virtual void V00f();
    virtual void V010();
    virtual void V011();
    virtual void V012();
    virtual void V013();
    virtual void V014();
    virtual void V015();
    virtual void V016();
    virtual void V017();
    virtual void V018();
    virtual void V019();
    virtual void V01a();
    virtual void V01b();
    virtual void V01c();
    virtual void V01d();
    virtual void V01e();
    virtual void V01f();
    virtual void V020();
    virtual void V021();
    virtual void V022();
    virtual void V023();
    virtual void V024();
    virtual void V025();
    virtual void V026();
    virtual void V027();
    virtual void V028();
    virtual void V029();
    virtual void V02a();
    virtual void V02b();
    virtual void V02c();
    virtual void V02d();
    virtual void V02e();
    virtual void V02f();
    virtual void V030();
    virtual void V031();
    virtual void V032();
    virtual void V033();
    virtual void V034();
    virtual void V035();
    virtual void V036();
    virtual void V037();
    virtual void V038();
    virtual void V039();
    virtual void V03a();
    virtual void V03b();
    virtual void V03c();
    virtual void V03d();
    virtual void V03e();
    virtual void V03f();
    virtual void V040();
    virtual void V041();
    virtual void V042();
    virtual void V043();
    virtual void V044();
    virtual void V045();
    virtual void V046();
    virtual void V047();
    virtual void V048();
    virtual void V049();
    virtual void V04a();
    virtual void V04b();
    virtual void V04c();
    virtual void V04d();
    virtual void V04e();
    virtual void V04f();
    virtual void V050();
    virtual void V051();
    virtual void V052();
    virtual void V053();
    virtual void V054();
    virtual void V055();
    virtual void V056();
    virtual void V057();
    virtual void V058();
    virtual void V059();
    virtual void V05a();
    virtual void V05b();
    virtual void V05c();
    virtual void V05d();
    virtual void V05e();
    virtual void V05f();
    virtual void V060();
    virtual void V061();
    virtual void V062();
    virtual void V063();
    virtual void V064();
    virtual void V065();
    virtual void V066();
    virtual void V067();
    virtual void V068();
    virtual void V069();
    virtual void V06a();
    virtual void V06b();
    virtual void V06c();
    virtual void V06d();
    virtual void V06e();
    virtual void V06f();
    virtual void V070();
    virtual void V071();
    virtual void V072();
    virtual void V073();
    virtual void V074();
    virtual void V075();
    virtual void V076();
    virtual void V077();
    virtual void V078();
    virtual void V079();
    virtual void V07a();
    virtual void V07b();
    virtual void V07c();
    virtual void V07d();
    virtual void V07e();
    virtual void V07f();
    virtual void V080();
    virtual void V081();
    virtual void V082();
    virtual void V083();
    virtual void V084();
    virtual void V085();
    virtual void V086();
    virtual void V087();
    virtual void V088();
    virtual void V089();
    virtual void V08a();
    virtual NiAVObject* Get3D(bool abBackground) const;

    unsigned char pad08[0x12];
    unsigned char cFormType;   // 0x1a
    unsigned char pad1b[5];
};

class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    void DecRefCount()
    {
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount)) & 0x3FF) == 0)
            DeleteThis();
    }

    unsigned int uiRefCount;
};

class TESObjectREFR : public TESFormT, public BSHandleRefObject {
public:
    void SetDismembered(BGSBodyPartDefs::LIMB_ENUM aeLimb, const BGSObjectInstance& arObject, BGSBodyPartDefs::CAUSE_OF_DEATH aeCause, BGSBodyPartDefs::LIMB_ENUM aeLimb2, bool abExplode, const BSFixedString& arBoneName, float afCutOffset);
    void SetDismembermentAppliedTo3D(BGSBodyPartDefs::LIMB_ENUM aeLimb);
    void UpdateReference3DStencilRef();
    static bool AddAddonNodes(NiNode* apNode);
    static bool AddMasterParticleAddonNodes(NiNode* apNode, bool abFlag);
};

class Actor : public TESObjectREFR {
public:
    BGSBodyPartData* GetBodyPartData() const;
    void ProcessNonLethalDismemberment(BGSBodyPart* apBodyPart);
};

template <int A, int B> class BSUntypedPointerHandle {
public:
    unsigned int uiHandle;
};

template <class T, class H> class BSPointerHandle : public H {
};

template <class T, class M> class BSPointerHandleManagerInterface {
public:
    __declspec(noalias) static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle, NiPointer<T>& arPointer);
};

class BSUtilities {
public:
    static NiAVObject* GetObjectByName(NiAVObject* apRoot, const BSFixedString& arName, bool abA, bool abB);
};

class NiTransform {
public:
    float m[16];
};

class NiAVObjectNamed {
public:
    unsigned char pad00[0x10];
    BSFixedString m_kName;   // 0x10
};

struct DISMEMBERMENT_CREATION_DATA {
    NiTransform ReferencePose;                                           // 0x0
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hActor;       // 0x40
    NiPointer<NiNode> spModelRoot;                                       // 0x48
    NiPointer<NiAVObjectNamed> spDismemberBone;                          // 0x50
    void* spDismemberTexSet;                                             // 0x58
    void* spMeatCollarTexSet;                                            // 0x60
    BGSObjectInstance DismemberObject;                                   // 0x68
    const void* pDismemberLocation;                                      // 0x78
    float fCutOffset;                                                    // 0x80
    float fCutRadius;                                                    // 0x84
    float fTessellationFactor;                                           // 0x88
    BGSBodyPartDefs::LIMB_ENUM eLimb;                                    // 0x8c
    BGSBodyPartDefs::CAUSE_OF_DEATH eDismemberCause;                     // 0x90
    unsigned int uiSeg;                                                  // 0x94
    bool bAlreadyDismembered;                                            // 0x98
    bool bBodyBloodSpray;                                                // 0x99
    bool bSpawnEffects;                                                  // 0x9a
    bool bExplode;                                                       // 0x9b
    bool bBloodyMess;                                                    // 0x9c
    bool bModelSwapDismemberment;                                        // 0x9d
    bool bNoBodyStump;                                                   // 0x9e
    bool bFindFirstValidChildBone;                                       // 0x9f
};

class BSDismembermentLimbExtraData {
public:
    enum GEOMETRY_TYPE { };

    BSDismembermentLimbExtraData(int aiLimb, GEOMETRY_TYPE aeType);
    static void* operator new(size_t uiSize) { return MemoryManager::Instance().Allocate(uiSize, 0, false); }
    static void operator delete(void* pMemory) { MemoryManager::Instance().Deallocate(pMemory, false); }

    unsigned char pad00[0x20];
};

extern BSFixedString FixedStrings_strLimbNodeName;
extern BSFixedString BSDismembermentLimbExtraData_sTag;

class BGSDismembermentManager {
public:
    void ProcessDismemberedLimb(const DISMEMBERMENT_CREATION_DATA& arInput, NiPointer<NiNode>& arLimbreplacement, NiPointer<NiNode>& aspPrevLimbReplacement);

private:
    void HandleLimbReplacement(const DISMEMBERMENT_CREATION_DATA& arInput, NiPointer<NiNode>& arLimbreplacement, NiPointer<NiNode>& aspPrevLimbReplacement);
};

void BGSDismembermentManager::HandleLimbReplacement(const DISMEMBERMENT_CREATION_DATA& arInput, NiPointer<NiNode>& arLimbreplacement, NiPointer<NiNode>& aspPrevLimbReplacement)
{
    NiPointer<Actor> spactorhandle;
    BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(arInput.hActor, spactorhandle);
    Actor* pActor = spactorhandle->cFormType == 0x41 ? spactorhandle.m_pObject : 0;
    NiAVObject* p3D = pActor->Get3D(false);
    if (arLimbreplacement) {
        NiAVObject* pObject = BSUtilities::GetObjectByName(p3D, FixedStrings_strLimbNodeName, true, true);
        if ((arInput.bExplode && arInput.eLimb == 0) || arLimbreplacement) {
            BGSBodyPartData* pBodyPartData = pActor->GetBodyPartData();
            pActor->ProcessNonLethalDismemberment(pBodyPartData ? pBodyPartData->GetBodyPart(arInput.eLimb) : 0);
            ProcessDismemberedLimb(arInput, arLimbreplacement, aspPrevLimbReplacement);
            if (arLimbreplacement) {
                BSDismembermentLimbExtraData* pExtraData = new BSDismembermentLimbExtraData(arInput.eLimb, (BSDismembermentLimbExtraData::GEOMETRY_TYPE)0);
                arLimbreplacement->RemoveExtraData(BSDismembermentLimbExtraData_sTag);
                arLimbreplacement->AddExtraData(reinterpret_cast<NiExtraData*>(pExtraData));
            }
            pActor->SetDismembered(arInput.eLimb, arInput.DismemberObject, arInput.eDismemberCause, arInput.eLimb, arInput.bExplode, arInput.spDismemberBone->m_kName, arInput.fCutOffset);
            pActor->SetDismembermentAppliedTo3D(arInput.eLimb);
            if (pObject) {
                NiNode* pNode = pObject->IsNode();
                if (pNode) {
                    TESObjectREFR::AddAddonNodes(pNode);
                    TESObjectREFR::AddMasterParticleAddonNodes(pNode, false);
                }
            }
            pActor->UpdateReference3DStencilRef();
        }
    }
}
}   // namespace f4m_1402b0280

// @f4 0x1402b2a60
// `anonymous namespace'::ApplyCachedHavokPhysicsLoadData   bsdismember.cpp:1009
#pragma push_macro("VSLOT")
namespace f4m_1402b2a70 {
class NiAVObject;

class BSUtilities
{
public:
    static NiAVObject* GetObjectByName(NiAVObject* apRoot, const BSFixedString& arName, bool abTestScenegraph, bool abTestCollision);
};

extern BSFixedString FixedStrings_strLimbNodeName;

// stand-in for the Bethesda hknpWorld subclass (only the members used here)
class hknpBSWorld
{
public:
    void hknpBSWorld_markForWrite();   // markForWrite
    void hknpBSWorld_markForRead();   // markForRead
    void hknpBSWorld_unmarkForWrite();   // unmarkForWrite
    void hknpBSWorld_unmarkForRead();   // unmarkForRead
};

class bhkWorld
{
public:
    uint8_t pad00[0x60];
    hknpBSWorld* pWorld;   // 60
};

extern __declspec(thread) bool bhkAutoWorldMark_UseEmptyMarks;

// stand-in for the scoped hknpBSWorld access lock (same form as verified 0x141dc7b90 / 0x141dcb240)
class bhkWorldLock
{
public:
    enum LockType
    {
        kRead = 0,
        kWrite = 1,
        kNone = 2
    };

    void Lock()
    {
        if (eType == kRead)
            pWorld->hknpBSWorld_markForRead();
        else
            pWorld->hknpBSWorld_markForWrite();
    }

    bhkWorldLock(bhkWorld* apWorld, LockType aeType) : eType(aeType)
    {
        if (!bhkAutoWorldMark_UseEmptyMarks)
        {
            if (apWorld)
            {
                pWorld = apWorld->pWorld;
                if (pWorld)
                    Lock();
            }
            else
                pWorld = 0;
        }
        else
        {
            pWorld = 0;
            eType = kNone;
        }
    }

    ~bhkWorldLock()
    {
        if (pWorld)
        {
            if (eType == kRead)
                pWorld->hknpBSWorld_unmarkForRead();
            else
                pWorld->hknpBSWorld_unmarkForWrite();
        }
    }

    hknpBSWorld* pWorld;
    LockType eType;
};

class TESObjectCELL
{
public:
    bhkWorld* TESObjectCELL_GetbhkWorld();   // TESObjectCELL::GetbhkWorld
};

#define VSLOT(n) virtual void VirtualSlot##n();

class TESObjectREFR
{
public:
    VSLOT(000) VSLOT(001) VSLOT(002) VSLOT(003) VSLOT(004) VSLOT(005) VSLOT(006) VSLOT(007) VSLOT(008) VSLOT(009)
    VSLOT(010) VSLOT(011) VSLOT(012) VSLOT(013) VSLOT(014) VSLOT(015) VSLOT(016) VSLOT(017) VSLOT(018) VSLOT(019)
    VSLOT(020) VSLOT(021) VSLOT(022) VSLOT(023) VSLOT(024) VSLOT(025) VSLOT(026) VSLOT(027) VSLOT(028) VSLOT(029)
    VSLOT(030) VSLOT(031) VSLOT(032) VSLOT(033) VSLOT(034) VSLOT(035) VSLOT(036) VSLOT(037) VSLOT(038) VSLOT(039)
    VSLOT(040) VSLOT(041) VSLOT(042) VSLOT(043) VSLOT(044) VSLOT(045) VSLOT(046) VSLOT(047) VSLOT(048) VSLOT(049)
    VSLOT(050) VSLOT(051) VSLOT(052) VSLOT(053) VSLOT(054) VSLOT(055) VSLOT(056) VSLOT(057) VSLOT(058) VSLOT(059)
    VSLOT(060) VSLOT(061) VSLOT(062) VSLOT(063) VSLOT(064) VSLOT(065) VSLOT(066) VSLOT(067) VSLOT(068) VSLOT(069)
    VSLOT(070) VSLOT(071) VSLOT(072) VSLOT(073) VSLOT(074) VSLOT(075) VSLOT(076) VSLOT(077) VSLOT(078) VSLOT(079)
    VSLOT(080) VSLOT(081) VSLOT(082) VSLOT(083) VSLOT(084) VSLOT(085) VSLOT(086) VSLOT(087) VSLOT(088) VSLOT(089)
    VSLOT(090) VSLOT(091) VSLOT(092) VSLOT(093) VSLOT(094) VSLOT(095) VSLOT(096) VSLOT(097) VSLOT(098) VSLOT(099)
    VSLOT(100) VSLOT(101) VSLOT(102) VSLOT(103) VSLOT(104) VSLOT(105) VSLOT(106) VSLOT(107) VSLOT(108) VSLOT(109)
    VSLOT(110) VSLOT(111) VSLOT(112) VSLOT(113) VSLOT(114) VSLOT(115) VSLOT(116) VSLOT(117) VSLOT(118) VSLOT(119)
    VSLOT(120) VSLOT(121) VSLOT(122) VSLOT(123) VSLOT(124) VSLOT(125) VSLOT(126) VSLOT(127) VSLOT(128) VSLOT(129)
    VSLOT(130) VSLOT(131) VSLOT(132) VSLOT(133) VSLOT(134) VSLOT(135) VSLOT(136) VSLOT(137) VSLOT(138) VSLOT(139)
    virtual NiAVObject* Get3D() const;   // slot 140 (+0x460)

    uint8_t pad008[0xb8 - 0x8];
    TESObjectCELL* pParentCell;   // B8
};

struct HavokBodySaveLoad
{
    uint8_t data[0x38];
};

struct BSTObjectArenaHeapAlloc
{
};

template <class T, class Allocator, unsigned int N>
class BSTObjectArena : public Allocator
{
public:
    struct Page
    {
        char Buffer[sizeof(T) * N];
        Page* pNext;
    };

    class iterator
    {
    public:
        iterator(char* apPos, Page* apPage) : pPos(apPos), pPage(apPage) {}
        iterator() {}
        iterator& operator=(const iterator& arRHS) { pPos = arRHS.pPos; pPage = arRHS.pPage; return *this; }
        bool operator!=(const iterator& arRHS) const { return pPos != arRHS.pPos; }

        char* pPos;
        Page* pPage;
    };

    char* GetEndPos() const
    {
        char* pPos = pCurrAddPos;
        if (pCurr && pPos >= (char*)&pCurr->pNext && pCurr->pNext)
            pPos = (char*)pCurr->pNext;
        return pPos;
    }

    iterator begin()
    {
        return (pCurrHeadPos == pCurrAddPos) ? end() : iterator(pHead ? pCurrHeadPos : 0, pHead);
    }

    iterator end() { return iterator(GetEndPos(), 0); }

    Page* pHead;          // 00
    Page** ppTail;        // 08
    Page* pCurr;          // 10
    Page* pAvail;         // 18
    char* pCurrAddPos;    // 20
    char* pCurrHeadPos;   // 28
    unsigned int Size;    // 30
};

typedef BSTObjectArena<HavokBodySaveLoad, BSTObjectArenaHeapAlloc, 16> LimbPhysicsArena;

// stand-in for the lambda passed to BSVisit::TraverseScenegraphNPCollision (captures by reference)
struct ApplyLimbLoadDataFunctor
{
    ApplyLimbLoadDataFunctor(LimbPhysicsArena::iterator& arIter, bool& arApplied, LimbPhysicsArena& arArena)
        : rIter(arIter), rApplied(arApplied), rArena(arArena) {}

    LimbPhysicsArena::iterator& rIter;
    bool& rApplied;
    LimbPhysicsArena& rArena;
};

namespace BSVisit
{
    void BSVisit_TraverseScenegraphNPCollision(NiAVObject* apObject, const ApplyLimbLoadDataFunctor& afFunctor);   // TraverseScenegraphNPCollision<lambda>
}

namespace
{
    // src: PC_PDB_2019 0x1402b2a70
    bool ApplyCachedHavokPhysicsLoadData(TESObjectREFR& arRefr, LimbPhysicsArena& arLimbPhysicsLoadData)
    {
        bool appliedData = false;
        if (arLimbPhysicsLoadData.Size)
        {
            NiAVObject* p3D = arRefr.Get3D();
            if (p3D)
            {
                NiAVObject* pObject = BSUtilities::GetObjectByName(p3D, FixedStrings_strLimbNodeName, true, true);
                if (pObject)
                {
                    bhkWorldLock lock(arRefr.pParentCell ? arRefr.pParentCell->TESObjectCELL_GetbhkWorld() : 0, bhkWorldLock::kWrite);
                    LimbPhysicsArena::iterator limbPhysicsLoadDataIter = arLimbPhysicsLoadData.begin();
                    if (limbPhysicsLoadDataIter != arLimbPhysicsLoadData.end())
                        BSVisit::BSVisit_TraverseScenegraphNPCollision(pObject, ApplyLimbLoadDataFunctor(limbPhysicsLoadDataIter, appliedData, arLimbPhysicsLoadData));
                }
            }
        }
        return appliedData;
    }
}
}   // namespace f4m_1402b2a70
#pragma pop_macro("VSLOT")

// @f4 0x1402b7280
// <lambda_a925fb6c9c8d1d0d6a2672260aca5094>::operator()   bsdismember.cpp:2771
namespace f4m_1402b7290 {
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    class iterator {
    public:
        iterator(T* apEntry) : pEntry(apEntry) {}
        T& operator*() const { return *pEntry; }
        iterator& operator++() { ++pEntry; return *this; }
        bool operator!=(const iterator& arOther) const { return pEntry != arOther.pEntry; }
        T* pEntry;
    };
    iterator begin() { return iterator(this->size == 0 ? 0 : static_cast<T*>(this->data)); }
    iterator end() { return iterator(this->size == 0 ? 0 : static_cast<T*>(this->data) + this->size); }
};

namespace BSContainer {
enum ForEachResult {
    kStop = 0,
    kContinue = 1
};
}

class Unknown1402b7290Element;
class Unknown1402b7290Decal;

class Unknown1402b7290Manager {
public:
    uint8_t auiData00[0xF8];
    BSTArray<Unknown1402b7290Element*, BSTArrayHeapAllocator> kArray;  // +0xF8
    BSSpinLock kLock;  // +0x110
};

extern Unknown1402b7290Manager* DAT_1458cee98;

struct Unknown1402b7380Lambda {
    BSContainer::ForEachResult lambda_5a24c1c7_op_call(Unknown1402b7290Element*& arElement) const;

    Unknown1402b7290Decal* pDecal;
    uint64_t uiCapture08;
    uint64_t uiCapture10;
};

struct Unknown1402b7290Lambda {
    BSContainer::ForEachResult operator()(Unknown1402b7290Decal& arDecal) const;

    uint64_t uiCapture00;
    uint64_t uiCapture08;
};

// src: PC_PDB_2019 0x1402b7290
BSContainer::ForEachResult Unknown1402b7290Lambda::operator()(Unknown1402b7290Decal& arDecal) const
{
    Unknown1402b7380Lambda kFunctor = { &arDecal, uiCapture00, uiCapture08 };
    Unknown1402b7290Manager* pManager = DAT_1458cee98;
    BSAutoLock<BSSpinLock> kAutoLock(pManager->kLock);
    for (Unknown1402b7290Element*& rElement : pManager->kArray) {
        if (kFunctor.lambda_5a24c1c7_op_call(rElement) != BSContainer::kContinue)
            break;
    }
    return BSContainer::kContinue;
}
}   // namespace f4m_1402b7290

// @f4 0x1402b92c0
// NiExtraDataContainer::GetOrCreate<<lambda_d2df51ce9537fbecbbfdb845f8fa2967> >   niextradata.h:166
namespace f4m_1402b92d0 {
// src: PC_PDB_2019 0x1402b92d0

struct BSReadWriteLock {
    void LockForWrite();
    void UnlockWrite();
};

template <class T>
struct BSAutoWriteLockPolicy {
    static void Lock(T& lock) { lock.LockForWrite(); }
    static void Unlock(T& lock) { lock.UnlockWrite(); }
};

class BSFixedString;
class NiExtraData;

class BSDismembermentExtraData;

class NiExtraDataContainer;

class MemoryManager {
    friend class NiExtraDataContainer;
public:
    void* Allocate(unsigned long long size, unsigned int align, bool zero);
protected:
    static void UpdateInitState(char* mgr, unsigned int* state);
};

class BSDismembermentExtraData {
public:
    BSDismembermentExtraData();
};

template <class T>
class NiPointer {};

template <class T, class Alloc>
class BSTArray {
public:
    template <class U>
    unsigned int Add(U item);
};

extern unsigned int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;

inline void* operator new(unsigned long long, void* ptr) { return ptr; }
inline void operator delete(void*, void*) {}

class NiExtraDataContainer {
public:
    NiExtraData** data;
    char unk08[0x10];
    BSReadWriteLock lock;

    NiExtraData* GetOrCreate(const BSFixedString& name);
protected:
    int FindIndex(const BSFixedString& name) const;
private:
    void CheckLargeSize() const;
};

NiExtraData* NiExtraDataContainer::GetOrCreate(const BSFixedString& name) {
    BSAutoLock<BSReadWriteLock, BSAutoWriteLockPolicy> guard(lock);
    int idx = FindIndex(name);
    if (idx >= 0) {
        return data[static_cast<unsigned int>(idx)];
    }

    if (DAT_1438cce00 != 2) {
        MemoryManager::UpdateInitState(reinterpret_cast<char*>(&DAT_1438cc980), &DAT_1438cce00);
    }
    void* mem = DAT_1438cc980.Allocate(0x198, 0, false);
    BSDismembermentExtraData* created = mem ? new (mem) BSDismembermentExtraData() : 0;
    if (created) {
        reinterpret_cast<BSTArray<NiPointer<NiExtraData>, BSTArrayHeapAllocator>*>(this)->Add(
            reinterpret_cast<NiExtraData*>(created));
        CheckLargeSize();
    }
    return reinterpret_cast<NiExtraData*>(created);
}
}   // namespace f4m_1402b92d0

// @f4 0x1402b9410
// NiExtraDataContainer::GetOrCreate<<lambda_fef31736fd0079ba2887beabe31d8ba2> >   niextradata.h:166
namespace f4m_1402b9420 {
extern int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;

void MemoryManager_UpdateInitState(MemoryManager* a_manager, int* a_state);

class BSReadWriteLock
{
public:
	void UnlockWrite();

	volatile long writerThread;
	volatile long lockCount;
};

void BSReadWriteLock_LockForWrite(BSReadWriteLock* a_lock);

// Holds a lock for writing while it lives.
struct WriteLockGuard
{
	BSReadWriteLock* lock;

	WriteLockGuard(BSReadWriteLock* a_lock) : lock(a_lock) { BSReadWriteLock_LockForWrite(lock); }
	~WriteLockGuard()
	{
		if (lock)
			lock->UnlockWrite();
	}
};

// A 0x38-byte entry of the registry.
struct RegistryEntry
{
	void* unk00;
	void* unk08;
	void* unk10;
	void* unk18;
	void* unk20;
	void* unk28;
	void* unk30;
};

RegistryEntry* BSDismember_BSShaderDismembermentExtraData_ctor(void* a_memory, void* a_arg);

// A sorted BSTArray of entries guarded by a read-write lock.
struct EntryRegistry
{
	BSTArrayHeapAllocator allocator;  // 00
	BSTArrayBase base;                // 10
	uint32_t unk14;
	BSReadWriteLock lock;             // 18

	RegistryEntry* NiExtraDataContainer_GetOrCreate(void* a_key);
};

int NiExtraDataContainer_FindIndex(EntryRegistry* a_registry, void* a_key);
void BSTArray_Add(EntryRegistry* a_registry, RegistryEntry* a_entry);
void NiExtraDataContainer_CheckLargeSize(EntryRegistry* a_registry);

// Under the write lock: returns the entry found for the key or, when there is none, a new one from the game's memory
// manager, added to the array, which is then put back in order.
RegistryEntry* EntryRegistry::NiExtraDataContainer_GetOrCreate(void* a_key)
{
	WriteLockGuard guard(&lock);
	int index = NiExtraDataContainer_FindIndex(this, a_key);
	if (index >= 0)
		return static_cast<RegistryEntry**>(allocator.data)[static_cast<uint32_t>(index)];
	if (DAT_1438cce00 != 2)
		MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
	void* memory = DAT_1438cc980.Allocate(sizeof(RegistryEntry), 0, false);
	RegistryEntry* entry = memory ? BSDismember_BSShaderDismembermentExtraData_ctor(memory, 0) : 0;
	if (entry)
	{
		BSTArray_Add(this, entry);
		NiExtraDataContainer_CheckLargeSize(this);
	}
	return entry;
}
}   // namespace f4m_1402b9420

// @f4 0x1402b98d0
// BSTBTreePolicy<NiPointer<bhkNPCollisionObject>,NiPointer<bhkNPCollisionObject>,BSTScrapSet<NiPointer<bhkNPCollisionObject> >::Entry,BSTObjectArenaScrapAlloc,128,0>::InsertEntry<BSTBTreePolicy<NiPointe   bstbtree.h:531
namespace f4m_1402b98e0 {
class bhkNPCollisionObject : public NiRefObject
{
};
typedef NiPointer<bhkNPCollisionObject> CollisionPtr;
struct BSTObjectArenaScrapAlloc;
template <class Key> struct BSTScrapSet
{
    struct Entry
    {
        Key key;
        Entry() {}
        Entry(const Entry& other) : key(other.key) {}
    };
};
template <class Key, class Value, class Entry, class Allocator, unsigned PageBytes, bool IsMap>
class BSTBTreePolicy;

typedef BSTBTreePolicy<CollisionPtr, CollisionPtr, BSTScrapSet<CollisionPtr>::Entry, BSTObjectArenaScrapAlloc,
                       128, false>
    CollisionScrapTree;

template <>
class BSTBTreePolicy<CollisionPtr, CollisionPtr, BSTScrapSet<CollisionPtr>::Entry, BSTObjectArenaScrapAlloc,
                     128, false>
{
    typedef CollisionPtr Key;
    typedef BSTScrapSet<Key>::Entry Entry;
    enum
    {
        Half = 3,
        Capacity = 2 * Half
    };
    struct Node
    {
        Entry keys[Capacity];
        Node* children[Capacity + 1];
        unsigned size;
    };
    static void ShiftRight(Node*, unsigned, unsigned);
    static void MoveToNode(Node*, unsigned, Node*, unsigned, unsigned);
    struct EntryAccum
    {
        Entry entry;
        Node* right;
        void AdoptNodeEntry(Node*, unsigned);
    };
    struct NoOpFunctor
    {
    };
    template <class Functor> struct PreviousValueInvokedDetect
    {
        Functor* visitor;
        unsigned countAdded;
    };
    Node* NewNode();
    template <class Visitor>
    bool InsertEntry(Node*, unsigned&, EntryAccum&, const Key&, const Key&, Visitor&, bool);
};

// src: PC_PDB_2019 0x1402b98e0
template <>
bool CollisionScrapTree::InsertEntry(Node* apNode, unsigned& aruiHeightModified, EntryAccum& arAccum,
                                     const Key& arKey, const Key& arValue,
                                     PreviousValueInvokedDetect<NoOpFunctor>& arPreviousValue,
                                     bool abRequireUnique)
{
    bool success;
    const unsigned size = apNode->size;
    unsigned lo = 0, hi = size;
    while (lo < hi)
    {
        const unsigned mid = (lo + hi) >> 1;
        if (arKey <= apNode->keys[mid].key)
            hi = mid;
        else
            lo = mid + 1;
    }
    if (hi < size && apNode->keys[hi].key == arKey)
    {
        success = false;
        arPreviousValue.countAdded = 0;
        if (!abRequireUnique)
            success = true;
    }
    else
    {
        Node* child = apNode->children[hi];
        EntryAccum accum;
        accum.right = 0;
        if (child)
        {
            success = InsertEntry(child, aruiHeightModified, accum, arKey, arValue, arPreviousValue,
                                  abRequireUnique);
        }
        else
        {
            accum.entry.key = arKey;
            aruiHeightModified = 1;
        }
        if (aruiHeightModified)
        {
            if (size < Capacity)
            {
                ShiftRight(apNode, hi, size);
                new (apNode->keys + hi) Entry(accum.entry);
                apNode->children[hi + 1] = accum.right;
                apNode->size = size + 1;
                aruiHeightModified = 0;
            }
            else
            {
                Node* right = NewNode();
                if (hi < Half)
                {
                    arAccum.AdoptNodeEntry(apNode, Half - 1);
                    const unsigned moveCount = Half - 1 - hi;
                    if (moveCount)
                    {
                        Entry* firstKey = apNode->keys + hi;
                        size_t bytes = moveCount * sizeof(Entry);
                        memmove_s(firstKey + 1, bytes, firstKey, bytes);
                        bytes = moveCount * sizeof(Node*);
                        memmove_s(apNode->children + 2 + hi, bytes, apNode->children + 1 + hi, bytes);
                    }
                    new (apNode->keys + hi) Entry(accum.entry);
                    apNode->children[hi + 1] = accum.right;
                    memcpy_s(right->keys, Half * sizeof(Entry), apNode->keys + Half, Half * sizeof(Entry));
                    memcpy_s(right->children + 1, Half * sizeof(Node*), apNode->children + Half + 1,
                             Half * sizeof(Node*));
                }
                else
                {
                    unsigned dest = 0;
                    const unsigned shift = hi - Half;
                    if (shift)
                    {
                        arAccum.AdoptNodeEntry(apNode, Half);
                        const unsigned prefix = shift - 1;
                        MoveToNode(right, 0, apNode, Half + 1, prefix);
                        new (right->keys + prefix) Entry(accum.entry);
                        right->children[prefix + 1] = accum.right;
                        dest = shift;
                    }
                    else
                    {
                        arAccum.entry.key = accum.entry.key;
                        arAccum.right = accum.right;
                    }
                    if (dest < Half)
                        MoveToNode(right, dest, apNode, Half + dest, Half - dest);
                }
                apNode->size = Half;
                right->size = Half;
                right->children[0] = arAccum.right;
                arAccum.right = right;
            }
            success = true;
        }
    }
    return success;
}
}   // namespace f4m_1402b98e0

// @f4 0x1402b9c40
// BSTBTreePolicy<BSFixedString,unsigned int,BSDismember::BoneMapEntry,BSTObjectArenaScrapAlloc,128,0>::InsertEntry<BSTBTreePolicy<BSFixedString,unsigned int,BSDismember::BoneMapEntry,BSTObjectArenaScrap   bstbtree.h:531
namespace f4m_1402b9c50 {
class BSFixedString {
public:
  const void *entry;
  BSFixedString(const char *);
  BSFixedString(const BSFixedString &);
  ~BSFixedString();
  BSFixedString &operator=(const BSFixedString &);
  const char *QString() const;
  bool operator<=(const BSFixedString &rhs) const {
    const char *key = QString();
    return key <= rhs.QString();
  }
  bool operator==(const BSFixedString &rhs) const { return entry == rhs.entry; }
};
struct BSTObjectArenaScrapAlloc;
struct BSDismember {
  struct BoneMapEntry {
    BSFixedString key;
    BoneMapEntry() : key(0) {}
    BoneMapEntry(const BoneMapEntry &rhs) : key(rhs.key) {}
  };
};
template <class Key, class Value, class Entry, class Allocator,
          unsigned PageBytes, bool IsMap>
class BSTBTreePolicy;

typedef BSTBTreePolicy<BSFixedString, unsigned, BSDismember::BoneMapEntry,
                       BSTObjectArenaScrapAlloc, 128, false>
    BoneMapTree;

template <>
class BSTBTreePolicy<BSFixedString, unsigned, BSDismember::BoneMapEntry,
                     BSTObjectArenaScrapAlloc, 128, false> {
  typedef BSFixedString Key;
  typedef BSDismember::BoneMapEntry Entry;
  enum { Half = 3, Capacity = 2 * Half };
  struct Node {
    Entry keys[Capacity];
    Node *children[Capacity + 1];
    unsigned size;
  };
  static void ShiftRight(Node *, unsigned, unsigned);
  static void MoveToNode(Node *, unsigned, Node *, unsigned, unsigned);
  struct EntryAccum {
    Entry entry;
    Node *right;
    void AdoptNodeEntry(Node *, unsigned);
  };
  struct NoOpFunctor {};
  template <class Functor> struct PreviousValueInvokedDetect {
    Functor *visitor;
    unsigned countAdded;
  };
  Node *NewNode();
  template <class Visitor>
  bool InsertEntry(Node *, unsigned &, EntryAccum &, const Key &,
                   const unsigned &, Visitor &, bool);
};

// src: PC_PDB_2019 0x1402b9c50
template <>
bool BoneMapTree::InsertEntry(
    Node *apNode, unsigned &aruiHeightModified, EntryAccum &arAccum,
    const Key &arKey, const unsigned &arValue,
    PreviousValueInvokedDetect<NoOpFunctor> &arPreviousValue,
    bool abRequireUnique) {
  const unsigned size = apNode->size;
  unsigned lo = 0, hi = size;
  while (lo < hi) {
    const unsigned mid = (lo + hi) >> 1;
    if (arKey <= apNode->keys[mid].key)
      hi = mid;
    else
      lo = mid + 1;
  }
  if (hi < size && apNode->keys[hi].key == arKey) {
    if (!abRequireUnique) {
      arPreviousValue.countAdded = 0;
      return true;
    }
    arPreviousValue.countAdded = 0;
    return false;
  }
  bool ok;
  {
    Node *child = apNode->children[hi];
    EntryAccum accum;
    accum.right = 0;
    if (child) {
      ok = InsertEntry(child, aruiHeightModified, accum, arKey, arValue,
                       arPreviousValue, abRequireUnique);
    } else {
      accum.entry.key = arKey;
      aruiHeightModified = 1;
    }
    if (aruiHeightModified) {
      if (size < Capacity) {
        ShiftRight(apNode, hi, size);
        new (apNode->keys + hi) Entry(accum.entry);
        apNode->children[hi + 1] = accum.right;
        apNode->size = size + 1;
        aruiHeightModified = 0;
      } else {
        Node *right = NewNode();
        if (hi < Half) {
          const unsigned moveCount = Half - 1 - hi;
          arAccum.AdoptNodeEntry(apNode, Half - 1);
          if (moveCount) {
            const size_t bytes = moveCount * sizeof(Entry);
            memmove_s(apNode->keys + hi + 1, bytes, apNode->keys + hi, bytes);

            memmove_s(apNode->children + 2 + hi, bytes,
                      apNode->children + 1 + hi, bytes);
          }
          new (apNode->keys + hi) Entry(accum.entry);
          apNode->children[hi + 1] = accum.right;
          memcpy_s(right->keys, Half * sizeof(Entry), apNode->keys + Half,
                   Half * sizeof(Entry));
          memcpy_s(right->children + 1, Half * sizeof(Node *),
                   apNode->children + Half + 1, Half * sizeof(Node *));
        } else {
          unsigned dest = 0;
          const unsigned shift = hi - Half;
          if (shift) {
            arAccum.AdoptNodeEntry(apNode, Half);
            const unsigned prefix = shift - 1;
            MoveToNode(right, 0, apNode, Half + 1, prefix);
            new (right->keys + prefix) Entry(accum.entry);
            right->children[prefix + 1] = accum.right;
            dest = shift;
          } else {
            arAccum.entry.key = accum.entry.key;
            arAccum.right = accum.right;
          }
          if (dest < Half)
            MoveToNode(right, dest, apNode, Half + dest, Half - dest);
        }
        apNode->size = Half;
        right->size = Half;
        right->children[0] = arAccum.right;
        arAccum.right = right;
      }
      ok = true;
    }
  }
  return ok;
}
}   // namespace f4m_1402b9c50

// @f4 0x1402b9fb0
// BSTBTreePolicy<NiPointer<bhkNPCollisionObject>,NiPointer<bhkNPCollisionObject>,BSTScrapSet<NiPointer<bhkNPCollisionObject> >::Entry,BSTObjectArenaScrapAlloc,128,0>::InsertEntry<BSTBTreePolicy<NiPointe   bstbtree.h:461
namespace f4m_1402b9fc0 {
// src: PC_PDB_2019 0x1402b9fc0

// The engine's reference-counted base: vtable first, the count at +8, and
// DeleteThis on vtable slot 1 (the destructor holds slot 0).
class NiRefObject
{
public:
    NiRefObject() : m_uiRefCount(0) {}
    virtual ~NiRefObject();
    virtual void DeleteThis();
    void IncRefCount() { _InterlockedIncrement((long*)&m_uiRefCount); }
    unsigned int DecRefCount() { return (unsigned int)_InterlockedDecrement((long*)&m_uiRefCount); }
private:
    unsigned int m_uiRefCount;
};

class bhkNPCollisionObject : public NiRefObject
{
};

// A pointer that keeps the object alive (the shape the PDB calls NiPointer).
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(NULL) {}
    NiPointer(const NiPointer& arRHS) : m_pObject(arRHS.m_pObject)
    {
        if (m_pObject)
            m_pObject->IncRefCount();
    }
    NiPointer& operator=(const NiPointer& arRHS)
    {
        m_pObject = arRHS.m_pObject;
        T* pObject = arRHS.m_pObject;
        if (pObject)
            pObject->IncRefCount();
        m_pObject = pObject;
        return *this;
    }
    ~NiPointer()
    {
        T* pObject = m_pObject;
        if (pObject && pObject->DecRefCount() == 0)
            pObject->DeleteThis();
    }
    T* m_pObject;
};

// The scrap arena allocator the policy is built on.
struct BSTObjectArenaScrapAlloc
{
    void* Allocate(unsigned int auiSize) const;

    void* m_pArena;
};

// src: RTTI (class key); the set the collision objects are kept in.
template <class T>
struct BSTScrapSet
{
    struct Entry
    {
        T m_Value;
    };
};

template <class T_Key, class T_Value, class T_Entry, class T_Allocator, unsigned int N, bool B>
class BSTBTreePolicy : public T_Allocator
{
public:
    struct Node
    {
        T_Entry Entries[6];
        Node* pNodes[7];
        unsigned int uiUsedEntries;
    };

    // The entry handed up to a parent after an insert, plus the node that was
    // split off to the right of it.
    struct EntryAccum
    {
        EntryAccum() : m_pNode(NULL) {}
        T_Entry m_Entry;
        Node* m_pNode;
    };

    struct NoOpFunctor
    {
    };

    // Wraps the caller's previous-value functor and counts the entries the
    // insert really added (cleared when a duplicate was found).
    template <class T_Functor>
    struct PreviousValueInvokedDetect
    {
        PreviousValueInvokedDetect(T_Functor& arFunctor) : pFunctor(&arFunctor), uiNewEntries(1) {}
        T_Functor* pFunctor;
        unsigned int uiNewEntries;
    };

private:
    template <class T_Functor>
    bool InsertEntry(Node*& arpNode, const T_Key& arKey, const T_Value& arValue, T_Functor& arFunctor, bool abRequireUnique);

    // The walk itself, which reports through aruiheightModified whether the tree
    // grew and hands any split-off entry up through arAccum.
    template <class T_Functor>
    bool InsertEntry(Node* apNode, unsigned int& aruiheightModified, EntryAccum& arAccum, const T_Key& arKey, const T_Value& arValue, T_Functor& arFunctor, bool abRequireUnique);

public:
    unsigned int uiActiveEntry;
    unsigned int uiAllocatedSize;
    Node* pRoot;
    Node* pAvailNodes;
};


// The insert that grows the tree: a fresh root above the old one, holding one
// entry, the old root on its left and the node split off on its right.
template <class T_Key, class T_Value, class T_Entry, class T_Allocator, unsigned int N, bool B>
template <class T_Functor>
bool BSTBTreePolicy<T_Key, T_Value, T_Entry, T_Allocator, N, B>::InsertEntry(Node*& arpNode, const T_Key& arKey, const T_Value& arValue, T_Functor& arFunctor, bool abRequireUnique)
{
    EntryAccum accum;
    unsigned int uiheightModified = 0;
    PreviousValueInvokedDetect<T_Functor> pvhid(arFunctor);

    Node* pOldRoot = arpNode;
    bool bInserted = this->template InsertEntry<PreviousValueInvokedDetect<T_Functor> >(pOldRoot, uiheightModified, accum, arKey, arValue, pvhid, abRequireUnique);
    if (uiheightModified)
    {
        Node* pNewRoot = pAvailNodes;
        if (pNewRoot)
        {
            pAvailNodes = pNewRoot->pNodes[0];
        }
        else
        {
            pNewRoot = (Node*)Allocate(128);
            uiAllocatedSize += 6;
        }
        pNewRoot->uiUsedEntries = 1;
        pNewRoot->pNodes[0] = pOldRoot;
        pNewRoot->Entries[0] = accum.m_Entry;
        pNewRoot->pNodes[1] = accum.m_pNode;
        arpNode = pNewRoot;
    }
    uiActiveEntry += pvhid.uiNewEntries;
    return bInserted;
}

template bool BSTBTreePolicy<NiPointer<bhkNPCollisionObject>, NiPointer<bhkNPCollisionObject>, BSTScrapSet<NiPointer<bhkNPCollisionObject> >::Entry, BSTObjectArenaScrapAlloc, 128, false>::InsertEntry<BSTBTreePolicy<NiPointer<bhkNPCollisionObject>, NiPointer<bhkNPCollisionObject>, BSTScrapSet<NiPointer<bhkNPCollisionObject> >::Entry, BSTObjectArenaScrapAlloc, 128, false>::NoOpFunctor>(Node*& arpNode, const NiPointer<bhkNPCollisionObject>& arKey, const NiPointer<bhkNPCollisionObject>& arValue, NoOpFunctor& arFunctor, bool abRequireUnique);
}   // namespace f4m_1402b9fc0

// @f4 0x1402ba0c0
// BSTBTreePolicy<BSFixedString,unsigned int,BSDismember::BoneMapEntry,BSTObjectArenaScrapAlloc,128,0>::InsertEntry<BSTBTreePolicy<BSFixedString,unsigned int,BSDismember::BoneMapEntry,BSTObjectArenaScrap   bstbtree.h:461
namespace f4m_1402ba0d0 {

// Inserts a key into a B-tree; when the root splits, a new root holding the promoted entry is made.

class BSFixedString
{
public:
    BSFixedString(const char* str);
    BSFixedString(const BSFixedString& other);
    ~BSFixedString();

    const char* data;
};

struct BSTObjectArenaScrapAlloc
{
    void* Allocate(unsigned int size) const;

    void* unk00;
};

namespace BSDismember
{
    struct BoneMapEntry
    {
        BoneMapEntry() : name(0) {}

        BSFixedString name;
    };
}

template <class Key, class Value, class Entry, class Allocator, unsigned int NodeSize, unsigned int Flags>
class BSTBTreePolicy : public Allocator
{
public:
    struct Node
    {
        Entry entries[6];
        Node* children[7];
        uint32_t count;
    };

    struct EntryAccum
    {
        EntryAccum() : right(0) {}

        Entry entry;
        Node* right;
    };

    struct NoOpFunctor
    {
    };

    template <class Functor>
    struct PreviousValueInvokedDetect
    {
        PreviousValueInvokedDetect(Functor& f) : functor(f), added(1) {}

        Functor& functor;
        uint32_t added;
    };

private:
    Node* NewNode()
    {
        Node* node = freeList;
        if (node)
        {
            freeList = node->children[0];
        }
        else
        {
            node = static_cast<Node*>(this->Allocate(NodeSize));
            capacity += 6;
        }
        node->children[0] = 0;
        node->count = 0;
        return node;
    }

    template <class Functor>
    bool InsertEntry(Node*& root, const Key& key, const Value& value, Functor& functor, bool replace);

    template <class Functor>
    bool InsertEntry(Node* node, unsigned int& promoted, EntryAccum& accum, const Key& key, const Value& value, Functor& functor, bool replace);

    uint32_t size;
    uint32_t capacity;
    Node* root;
    Node* freeList;
};

// src: PC_PDB_2019 0x1402ba0d0
template <class Key, class Value, class Entry, class Allocator, unsigned int NodeSize, unsigned int Flags>
template <class Functor>
bool BSTBTreePolicy<Key, Value, Entry, Allocator, NodeSize, Flags>::InsertEntry(Node*& root, const Key& key, const Value& value, Functor& functor, bool replace)
{
    EntryAccum accum;
    unsigned int promoted = 0;
    Node* oldRoot = root;
    PreviousValueInvokedDetect<Functor> detect(functor);
    bool result = InsertEntry(oldRoot, promoted, accum, key, value, detect, replace);
    if (promoted)
    {
        Node* newRoot = NewNode();
        newRoot->count = 1;
        newRoot->children[0] = oldRoot;
        new (&newRoot->entries[0]) Entry(accum.entry);
        newRoot->children[1] = accum.right;
        root = newRoot;
    }
    size += detect.added;
    return result;
}

typedef BSTBTreePolicy<BSFixedString, uint32_t, BSDismember::BoneMapEntry, BSTObjectArenaScrapAlloc, 128, 0> BoneMapTreePolicy;

template bool BoneMapTreePolicy::InsertEntry<BoneMapTreePolicy::NoOpFunctor>(BoneMapTreePolicy::Node*&, const BSFixedString&, const uint32_t&, BoneMapTreePolicy::NoOpFunctor&, bool);
}   // namespace f4m_1402ba0d0

// @f4 0x1402bc5b0
// BSTBTreePolicy<NiPointer<bhkNPCollisionObject>,NiPointer<bhkNPCollisionObject>,BSTScrapSet<NiPointer<bhkNPCollisionObject> >::Entry,BSTObjectArenaScrapAlloc,128,0>::~BSTBTreePolicy<NiPointer<bhkNPColl   bstbtree.h:237
namespace f4m_1402bc5c0 {
// Reference-counted pointer to an engine object: releasing it deletes the object when the
// count reaches zero through its virtual DeleteThis.
class bhkNPCollisionObject
{
public:
    virtual ~bhkNPCollisionObject();
    virtual void DeleteThis();

    void DecRefCount()
    {
        long result = _InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount));
        if (result == 0)
            DeleteThis();
    }

    uint32_t m_uiRefCount; // 08
};

template <class T>
class NiPointer
{
public:
    T* m_pObject; // 00

    void Release()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }

    ~NiPointer()
    {
        Release();
    }
};

template <class T>
struct BSTScrapSet
{
    struct Entry
    {
        T m_key; // 00
    };
};

// Arena allocator state shared by the B-tree policies.
struct BSTObjectArenaScrapAllocBase
{
    void* pArena; // 00
    ~BSTObjectArenaScrapAllocBase();
};

struct BSTObjectArenaScrapAlloc
{
};

void BSTObjectArenaScrapAlloc_Deallocate(const BSTObjectArenaScrapAllocBase* allocator, void* pMemory);

template <class Key, class Value, class Entry, class Alloc, uint32_t PageSize, bool Unique>
class BSTBTreePolicy
{
public:
    struct Node
    {
        Entry aEntries[6];      // 00
        Node* aChildren[7];     // 30
        uint32_t uiActiveEntry; // 68
        uint32_t unk6C;         // 6C
        uint64_t unk70;         // 70
        uint64_t unk78;         // 78
    };

    struct NoOpFunctor
    {
    };

    ~BSTBTreePolicy(); // src: PC_PDB_2019 0x1402bc5c0

    BSTObjectArenaScrapAllocBase m_allocator; // 00
    uint32_t uiActiveEntry;                   // 08
    uint32_t uiAllocatedSize;                 // 0C
    Node* volatile pRoot;                     // 10
    Node* volatile pAvailNodes;               // 18

private:
    template <class Functor>
    void ClearNode(Node** ppNode, Functor& functor, bool bDeallocate);
};

template <class Key, class Value, class Entry, class Alloc, uint32_t PageSize, bool Unique>
BSTBTreePolicy<Key, Value, Entry, Alloc, PageSize, Unique>::~BSTBTreePolicy()
{
    Node* pNode = pRoot;
    if (pNode)
    {
        if (pNode->uiActiveEntry)
        {
            NoOpFunctor functor;
            Entry* pEntry = pNode->aEntries;
            Node** ppChild = pNode->aChildren;
            uint32_t uiCount = pNode->uiActiveEntry;
            do
            {
                ClearNode(ppChild, functor, true);
                pEntry->m_key.Release();
                ++pEntry;
                ++ppChild;
            } while (--uiCount);
            ClearNode(ppChild, functor, true);
        }
        BSTObjectArenaScrapAlloc_Deallocate(&m_allocator, pNode);
        uiAllocatedSize -= 6;
    }
    pRoot = nullptr;
    Node* pAvail = pAvailNodes;
    while (pAvail)
    {
        Node* pCurrent = pAvail;
        pAvail = pAvail->aChildren[0];
        BSTObjectArenaScrapAlloc_Deallocate(&m_allocator, pCurrent);
    }
    uiActiveEntry = 0;
}

template class BSTBTreePolicy<NiPointer<bhkNPCollisionObject>, NiPointer<bhkNPCollisionObject>, BSTScrapSet<NiPointer<bhkNPCollisionObject> >::Entry, BSTObjectArenaScrapAlloc, 128, 0>;
}   // namespace f4m_1402bc5c0

// @f4 0x1402bce00
// FinalizeDismembermentData::~FinalizeDismembermentData   bsdismember.cpp:167
namespace f4m_1402bce10 {

// A counted reference to a Gamebryo object.
template <class T>
class NiPointer
{
public:
	~NiPointer()
	{
		if (m_pObject)
			m_pObject->DecRefCount();
	}

	T* m_pObject;   // 00
};

class NiAVObject : public NiRefObject
{
};

template <class T1, class T2>
struct BSTTuple
{
	T1 first;    // 00
	T2 second;   // 08
};

struct HavokBodySaveLoad
{
	char data[0x38];
};

// The heap behind a BSTObjectArena's pages.
struct BSTObjectArenaHeapAlloc
{
	void Deallocate(void* apPage) const;
};

// A queue of objects kept in pages of N; objects are read from the head page and written to the tail page.
template <class T, class Allocator, unsigned int N>
class BSTObjectArena : public Allocator
{
public:
	struct Page
	{
		T Items[N];
		Page* pNext;
	};

	~BSTObjectArena();

	__forceinline void PopPage(Page* pPage, Page* pNext)
	{
		if (pPage == pTail)
		{
			pWrite = 0;
			pRead = 0;
			ppTailLink = &pHead;
			pTail = 0;
		}
		else
			pRead = pNext->Items;
		Allocator::Deallocate(pPage);
		pHead = pNext;
	}
	__forceinline void Clear()
	{
		while (uiSize)
		{
			pRead->~T();
			++pRead;
			Page* pPage = pHead;
			T* pEnd = pPage->Items + N;
			if (pRead >= pEnd)
				PopPage(pPage, *reinterpret_cast<Page**>(pEnd));
			--uiSize;
		}
		while (pHead)
			PopPage(pHead, pHead->pNext);
		ppTailLink = &pHead;
		pTail = 0;
		pWrite = 0;
		pRead = 0;
		while (pFree)
		{
			Page* pNext = pFree->pNext;
			Allocator::Deallocate(pFree);
			pFree = pNext;
		}
	}

	Page* pHead;          // 00
	Page** ppTailLink;    // 08
	Page* pTail;          // 10
	Page* pFree;          // 18
	T* pWrite;            // 20
	T* pRead;             // 28
	unsigned int uiSize;  // 30
};

class FinalizeDismembermentData
{
public:
	~FinalizeDismembermentData();

	BSTObjectArena<BSTTuple<NiPointer<NiAVObject>, bool>, BSTObjectArenaHeapAlloc, 16> DetachObjects;   // 00
	BSTObjectArena<NiPointer<NiAVObject>, BSTObjectArenaHeapAlloc, 16> UncullObjects;                     // 38
	BSTObjectArena<HavokBodySaveLoad, BSTObjectArenaHeapAlloc, 16> CachedHavokPhysicsSaveLoadData;        // 70
};

// src: PC_PDB_2019 0x1402bce10
// Empties the three queues, releasing the objects still in them, before the queues themselves are destroyed.
FinalizeDismembermentData::~FinalizeDismembermentData()
{
	DetachObjects.Clear();
	UncullObjects.Clear();
	CachedHavokPhysicsSaveLoadData.Clear();
}
}   // namespace f4m_1402bce10

// @f4 0x1402bec30
// BSDismember::CloneBoneFunctor::DoClone   bsdismember.cpp:450
namespace f4m_1402bec40 {
class BSFixedString {
public:
  const char *data;
};
extern const char *FixedStrings_strLimbNodeName;
class BSCloningProcess;
struct NodeMethods;
class NiNode {
public:
  NodeMethods *methods;
  long refs;
  BSFixedString name;
  char sceneData[232];
  void *collision;
  unsigned __int64 flags;
  bool testFlag(unsigned bit) const {
    return static_cast<unsigned char>(flags >> bit) & 1;
  }
};
struct NodeMethods {
  void *typeChecks[6];
  NiNode *(*asFadeNode)(NiNode *);
  void *sceneMethods[51];
  void (*attachChild)(NiNode *, NiNode *, bool);
};
class BSScrapArrayAllocator {
public:
  void *heap;
  NiNode **data;
  unsigned capacity;
};
extern void BSScrapArrayAllocator_Deallocate(BSScrapArrayAllocator *);
extern void BSTArrayBase_ctor(BSTArrayBase *);
extern void BSTArrayBase_dtor(BSTArrayBase *);
struct CloneIterator {
  NiNode **pos;
  explicit CloneIterator(NiNode **p) : pos(p) {}
  NiNode *operator*() const { return *pos; }
  void operator++() { ++pos; }
  bool operator!=(const CloneIterator &other) const { return pos != other.pos; }
};
struct ChildClones : BSScrapArrayAllocator, BSTArrayBase {
  ChildClones() {
    heap = 0;
    data = 0;
    capacity = 0;
    BSTArrayBase_ctor(this);
  }
  ~ChildClones() {
    if (data) {
      BSScrapArrayAllocator_Deallocate(this);
      size = 0;
    }
    BSTArrayBase_dtor(this);
  }
  CloneIterator begin() const {
    NiNode **p = data;
    if (!size)
      p = 0;
    return CloneIterator(p);
  }
  CloneIterator end() const { return CloneIterator(!size ? 0 : data + size); }
};
struct BoneMap {
  char tree[16];
  void *root;
};
struct DismemberInput {
  char state[80];
  NiNode *hitBone;
};
extern bool BSTBTreePolicy_Search(void *, const BSFixedString &, void *);
extern NiNode *BSDismember_CloneBone(NiNode *, BSCloningProcess &, bool);
namespace BSDismember {
class CloneBoneFunctor {
  BoneMap &rMap;
  const DismemberInput &rInput;
  BSCloningProcess &rProc;
  NiNode *pRoot, *pHitBone;
  bool bStopCloning, bFoundHavok;

private:
  NiNode *DoClone(NiNode *, bool, bool);
};
struct ChildVisitor {
  CloneBoneFunctor &operation;
  bool &cloneNeeded;
  bool &parentNeedsClone;
  bool &collisionNeeded;
  ChildClones &out;
};
} // namespace BSDismember
extern void NiNode_ForEachChild(NiNode *, BSDismember::ChildVisitor &);
namespace BSDismember {
// src: PC_PDB_2019 0x1402bec40
NiNode *CloneBoneFunctor::DoClone(NiNode *apNode, bool abParentNeedsClone,
                                  bool abNeedCollision) {
  NiNode *result = 0;
  if (apNode && apNode->name.data != FixedStrings_strLimbNodeName) {
    ChildClones childCloneA;
    bool bcloneNeeded = false, bcollisionNeeded = false;
    if (abNeedCollision || apNode->name.data == rInput.hitBone->name.data)
      bcollisionNeeded = true;
    struct NoOpFunctor {
    } visitor;
    if (rMap.root && BSTBTreePolicy_Search(rMap.root, apNode->name, &visitor))
      bcloneNeeded = true;
    ChildVisitor collect = {*this, bcloneNeeded, abParentNeedsClone,
                            bcollisionNeeded, childCloneA};
    NiNode_ForEachChild(apNode, collect);
    if (childCloneA.size &&
        !(apNode->testFlag(14) && apNode->methods->asFadeNode(apNode))) {
      if (!bStopCloning)
        bcloneNeeded = true;
      for (auto child : childCloneA) {
        if (child->collision) {
          bFoundHavok = true;
          break;
        }
      }
      if (!bFoundHavok)
        bcloneNeeded = true;
    }
    if (apNode == pRoot)
      bStopCloning = true;
    if (bcloneNeeded || (abParentNeedsClone && childCloneA.size) ||
        childCloneA.size > 1) {
      result = BSDismember_CloneBone(apNode, rProc, bcollisionNeeded);
      if (apNode->name.data == rInput.hitBone->name.data)
        pHitBone = result;
      for (auto child : childCloneA)
        result->methods->attachChild(result, child, true);
    } else if (childCloneA.size == 1)
      result = childCloneA.data[0];
  }
  return result;
}
} // namespace BSDismember
}   // namespace f4m_1402bec40
