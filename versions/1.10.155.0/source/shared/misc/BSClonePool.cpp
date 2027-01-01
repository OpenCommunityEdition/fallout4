#include "f4_common.h"
#include "NiPoint3.h"
#include <intrin.h>
#include "BSNonReentrantSpinLock.h"
#include "BSSpinLock.h"
#include "BSTArray_inst.h"
#include "NiRefObject.h"
#include <algorithm>
#include <windows.h>
#include "BSTArray.h"
#include <new>
#include <string.h>
#include <stdint.h>
#include <cstring>
#include "BSFixedString.h"

// @f4 0x1401c9f60
// BSClonePools::BSClonePools   bsclonepool.cpp:42
namespace f4m_1401c9f70 {
extern int DAT_1438cce00;
extern char DAT_1438cc980;
extern char DAT_1436d99cc;
void MemoryManager_UpdateInitState(void *manager, int *state) throw();

class MemoryManager {
public:
  void *Allocate(size_t size, uint32_t alignment, bool aligned) throw();
};

struct Entry {
  char data[0x10];
  Entry *next;
};

struct BSClonePools {
  char pad[0x14];
  uint32_t capacity;
  uint32_t freeCount;
  uint32_t mask;
  void *sentinel;
  char pad2[0x8];
  Entry *entries;
  uint32_t lock;
  BSClonePools();
};

extern BSClonePools *DAT_1458d4bf0;

// src: PC_PDB_2019 0x1401c9f70
BSClonePools::BSClonePools() {
  DAT_1458d4bf0 = this;
  uint32_t n = 1;
  uint32_t c = 31;
  do {
    if (c-- == 0)
      break;
    n += n;
  } while (n < 32);
  capacity = n;
  freeCount = n;
  sentinel = &DAT_1436d99cc;
  mask = n;
  if (DAT_1438cce00 != 2)
    MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
  entries = (Entry *)((MemoryManager *)&DAT_1438cc980)->Allocate((size_t)n * 24, 0, false);
  if (entries && capacity) {
    Entry *e = entries;
    uint32_t c = capacity;
    do {
      e->next = 0;
      --c;
      ++e;
    } while (c);
  }
  lock = 0;
}
}   // namespace f4m_1401c9f70

// @f4 0x1401ca030
// BSClonePools::~BSClonePools   bsclonepool.cpp:47
namespace f4m_1401ca040 {
extern uint8_t BSTScatterTableKernel_NoOpFunctor;
extern void* DAT_1458d4bf0;

void BSTScatterTableBase_KillTable(void* arg0, void* arg1, bool arg2);

void BSClonePools_dtor(uint8_t* object)
{
    BSTScatterTableBase_KillTable(object + 0x10, &BSTScatterTableKernel_NoOpFunctor, true);
    DAT_1458d4bf0 = 0;
}
}   // namespace f4m_1401ca040

// @f4 0x1401ca400
// BSClonePools::KillClones   bsclonepool.cpp:98
#pragma push_macro("NOMINMAX")
namespace f4m_1401ca410 {
#define NOMINMAX

class NiAVObject; // src: PC_PDB_2019 0x1401ca410

namespace BSCRC32 { // src: PC_PDB_2019 0x141b10830
void GenerateCRC(unsigned int& crc, unsigned __int64 key, unsigned int seed) throw(); // Q14: The hash operation does not throw.
}

// src: reasoned from the non-reentrant lock's acquire and release operations
template <>
struct BSAutoLockDefaultPolicy<BSNonReentrantSpinLock> {
    static void Lock(BSNonReentrantSpinLock& lock)
    {
        unsigned int attempts = 0;
        while (_InterlockedCompareExchange(reinterpret_cast<long*>(&lock.uiLock), 1, 0) != 0) {
            if (attempts < 10000) {
                ++attempts;
                Sleep(0);
            } else {
                Sleep(1);
            }
        }
        _mm_mfence();
    }

    static void Unlock(BSNonReentrantSpinLock& lock)
    {
        _mm_mfence();
        _InterlockedExchange(reinterpret_cast<long*>(&lock.uiLock), 0);
    }
};

// src: reasoned from the clone pool table's key and collision chain
struct ClonePoolEntry;
class ClonePoolPtr;

struct ClonePoolTable {
    unsigned int freeEntries;
    unsigned int capacity;
    unsigned int freeIndex;
    ClonePoolEntry* end;
    uintptr_t allocatorContext;
    ClonePoolEntry* entries;

    ClonePoolEntry* Find(const uint64_t& key) const;
    bool GetAt(const uint64_t& key, ClonePoolPtr& pool) const;
    void RemoveAt(const uint64_t& key, unsigned int hash);
};

// src: PC_PDB_2019 0x1401ca410 for BSClonePools and ClonePool.
// Names of unmapped fields describe their use in looking up and trimming pools.
class BSClonePools {
public:
    class ClonePool {
    public:
        unsigned int refCount;
        BSTArray<NiRefObject*, BSTArrayHeapAllocator> primaryClones;
        BSTArray<NiRefObject*, BSTArrayHeapAllocator> secondaryClones;
        NiAVObject* source;
        unsigned int cloneLimit;

    };

    void KillClones(NiAVObject* apKey, unsigned int auiCloneRemoveCount);

private:
    uintptr_t singletonStorage;
    struct {
        uintptr_t allocatorState;
        ClonePoolTable table;
    } Pools;
    BSNonReentrantSpinLock Lock;
};

// src: PC_PDB_2019 0x1401cacd0 for the table's key and value types
struct ClonePoolEntry {
    uint64_t key;
    BSClonePools::ClonePool* pool;
    ClonePoolEntry* next;
};

inline ClonePoolEntry* ClonePoolTable::Find(const uint64_t& key) const
{
    unsigned int hash;
    BSCRC32::GenerateCRC(hash, key, 0);
    ClonePoolEntry* entry = entries ? &entries[(capacity - 1) & static_cast<uint64_t>(hash)] : nullptr;
    ClonePoolEntry* found = entry;
    if (entry && entry->next) {
        found = nullptr;
        do {
            if (entry->key == key) {
                found = entry;
                break;
            }
            entry = entry->next;
        } while (entry && entry != end);
    } else {
        found = nullptr;
    }
    return found;
}

// src: PC_PDB_2019 0x1401cacd0
struct AlwaysMatchFunctor {};
bool BSTScatterTableKernel_ConditionalRemoveAt(ClonePoolTable* table, ClonePoolEntry* entries, unsigned int hash,
                   const uint64_t& key, AlwaysMatchFunctor& match) throw(); // Q14: Pool removal does not throw.

// src: PC_PDB_2019 0x1401cc0a0
template <class T>
struct BSTSmartPointerIntrusiveRefCount;
template <>
struct BSTSmartPointerIntrusiveRefCount<BSClonePools::ClonePool> {
    static void Release(BSClonePools::ClonePool* pointer) throw(); // Q14: Reference release does not throw.
};

// src: reasoned from the pool's intrusive ownership operations
class ClonePoolPtr {
public:
    ClonePoolPtr() : pointer(nullptr) {}
    ~ClonePoolPtr() { BSTSmartPointerIntrusiveRefCount<BSClonePools::ClonePool>::Release(pointer); }

    void Assign(BSClonePools::ClonePool* const& pool)
    {
        if (pool != pointer) {
            BSClonePools::ClonePool* previous = pointer;
            pointer = pool;
            if (pointer) {
                _InterlockedIncrement(reinterpret_cast<long*>(&pointer->refCount));
            }
            BSTSmartPointerIntrusiveRefCount<BSClonePools::ClonePool>::Release(previous);
        }
    }

    BSClonePools::ClonePool* operator->() const { return pointer; }
    operator bool() const { return pointer != nullptr; }

private:
    BSClonePools::ClonePool* pointer;
};

// src: reasoned from the array's destruction of its last object reference
inline void RemoveLastClone(BSTArray<NiRefObject*, BSTArrayHeapAllocator>& clones) throw() // Q14: Releasing a clone does not throw.
{
    NiRefObject* clone = static_cast<NiRefObject**>(clones.data)[clones.size - 1];
    if (clone) {
        clone->DecRefCount();
    }
    --clones.size;
}

inline bool ClonePoolTable::GetAt(const uint64_t& key, ClonePoolPtr& pool) const
{
    const ClonePoolEntry* entry = Find(key);
    if (!entry) {
        return false;
    }
    pool.Assign(entry->pool);
    return true;
}

inline void ClonePoolTable::RemoveAt(const uint64_t& key, unsigned int hash)
{
    AlwaysMatchFunctor match;
    BSTScatterTableKernel_ConditionalRemoveAt(this, entries, hash, key, match);
}

// src: reasoned from the bound on the number of clones that can be removed
inline unsigned int LimitRemovalCount(unsigned int limit, unsigned int requested)
{
    return limit < requested ? limit : requested;
}

// src: PC_PDB_2019 0x1401ca410
void BSClonePools::KillClones(NiAVObject* apKey, unsigned int auiCloneRemoveCount)
{
    if (apKey) {
        BSAutoLock<BSNonReentrantSpinLock> lock(Lock);
        const uint64_t lookupKey = reinterpret_cast<uint64_t>(apKey);
        const uint64_t poolKey = lookupKey;
        ClonePoolPtr pool;
        if (Pools.table.GetAt(lookupKey, pool) && pool) {
            pool->cloneLimit -= LimitRemovalCount(pool->cloneLimit, auiCloneRemoveCount);

            unsigned int cloneCount = pool->primaryClones.size + pool->secondaryClones.size;
            while (pool->primaryClones.size && cloneCount > pool->cloneLimit) {
                RemoveLastClone(pool->primaryClones);
                --cloneCount;
            }
            while (pool->secondaryClones.size && cloneCount > pool->cloneLimit) {
                RemoveLastClone(pool->secondaryClones);
                --cloneCount;
            }
            if (!pool->cloneLimit) {
                unsigned int hash;
                BSCRC32::GenerateCRC(hash, lookupKey, 0);
                Pools.table.RemoveAt(poolKey, hash);
            }
        }
    }
}
}   // namespace f4m_1401ca410
#pragma pop_macro("NOMINMAX")

// @f4 0x1401ca5f0
// BSClonePools::RequestClone   bsclonepool.cpp:145
namespace f4m_1401ca600 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);

namespace BSCRC32
{
// src: PC_PDB_2019 0x141b10830
void GenerateCRC(unsigned int& crc, unsigned __int64 key, unsigned int seed);
}

// src: PC_PDB_2019 (BSNonReentrantSpinLock)
class BSNonReentrantSpinLock
{
public:
    bool TryLock(long& expected)
    {
        const long previous = _InterlockedCompareExchange(&state, 1, expected);
        if (previous == expected)
            return true;
        expected = previous;
        return false;
    }

    void Lock()
    {
        unsigned int spins = 0;
        long expected = 0;
        if (_InterlockedCompareExchange(&state, 1, 0) != 0) {
            do {
                if (spins < 10000) {
                    ++spins;
                    Sleep(0);
                } else {
                    Sleep(1);
                }
                expected = 0;
            } while (!TryLock(expected));
        }
        _mm_mfence();
    }

    void Unlock()
    {
        _mm_mfence();
        _InterlockedExchange(&state, 0);
    }

private:
    volatile long state; // src: reasoned from the lock state transitions
};

// src: RTTI (NiRefObject and NiAVObject)
class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(&m_uiRefCount); }

    void DecRefCount()
    {
        if (_InterlockedDecrement(&m_uiRefCount) == 0)
            DeleteThis();
    }

private:
    volatile long m_uiRefCount; // src: reasoned from the intrusive reference count
};

class NiAVObject : public NiRefObject
{
};

// src: PC_PDB_2019 (NiPointer layout)
template <class T>
class NiPointer
{
public:
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }

    NiPointer& operator=(const NiPointer& rhs)
    {
        T* oldObject = m_pObject;
        T* newObject = rhs.m_pObject;
        if (oldObject != newObject) {
            if (newObject)
                newObject->IncRefCount();
            m_pObject = newObject;
            if (oldObject)
                oldObject->DecRefCount();
        }
        return *this;
    }

    operator T*() const { return m_pObject; }

private:
    T* m_pObject;
};

// src: PC_PDB_2019 (NiAVObjectNiPtrArray::Add)
class NiAVObjectNiPtrArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    bool Empty() const { return size == 0; }

    NiPointer<NiAVObject>& Back()
    {
        return static_cast<NiPointer<NiAVObject>*>(data)[size - 1];
    }

    void PopBack()
    {
        Back().~NiPointer();
        --size;
    }

    unsigned int Add(const NiPointer<NiAVObject>& object);
};

// src: PC_PDB_2019 (BSTSmartPointerIntrusiveRefCount and BSTSmartPointer)
template <class T>
struct BSTSmartPointerIntrusiveRefCount
{
    static void Acquire(T* object) { _InterlockedIncrement(&object->refCount); }
    static void Release(T* object);
};

template <class T, template <class> class RefCount = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : object(nullptr) {}
    void Release() { RefCount<T>::Release(object); }

    BSTSmartPointer& operator=(const BSTSmartPointer& rhs)
    {
        T* previous = object;
        if (previous != rhs.object) {
            object = rhs.object;
            if (object)
                RefCount<T>::Acquire(object);
            RefCount<T>::Release(previous);
        }
        return *this;
    }

    T* operator->() const { return object; }

private:
    T* object;
};

// src: reasoned from the bucket mask and the collision chain
template <class Key, class Value>
class ClonePoolMap
{
    struct Entry
    {
        Key key;
        Value value;
        Entry* next;
    };

    const Entry* Find(Key key, unsigned int hash) const
    {
        const Entry* found = nullptr;
        if (const Entry* buckets = entries) {
            const Entry* entry = buckets + ((capacity - 1) & hash);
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

public:
    bool GetAt(Key key, unsigned int hash, Value& value) const
    {
        const Entry* entry = Find(key, hash);
        const bool found = entry != nullptr;
        if (found)
            value = entry->value;
        return found;
    }

private:
    uint64_t tableState;
    unsigned int length;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int freeIndex;
    const Entry* sentinel;
    void* allocator;
    Entry* entries;
};

// src: PC_PDB_2019 (BSClonePools layout and ClonePool constructor)
class BSClonePools
{
public:
    class ClonePool
    {
    public:
        volatile long refCount; // src: reasoned from intrusive acquisition
        NiAVObjectNiPtrArray availableClones; // src: reasoned from removal at the end of the array
        NiAVObjectNiPtrArray activeClones; // src: reasoned from the array receiving requested clones
    };

    bool RequestClone(NiAVObject* apKey, NiPointer<NiAVObject>& aspClone);

private:
    bool singletonInitialized;
    ClonePoolMap<unsigned __int64, BSTSmartPointer<ClonePool>> Pools;
    BSNonReentrantSpinLock Lock;
};

bool BSClonePools::RequestClone(NiAVObject* apKey, NiPointer<NiAVObject>& aspClone) // src: PC_PDB_2019 0x1401ca600
{
    unsigned int hash;
    BSNonReentrantSpinLock* lock = &Lock;
    lock->Lock();
    BSTSmartPointer<ClonePool> pool;
    const unsigned __int64 key = reinterpret_cast<unsigned __int64>(apKey);
    BSCRC32::GenerateCRC(hash, key, 0);
    if (Pools.GetAt(key, hash, pool) && !pool->availableClones.Empty()) {
        aspClone = pool->availableClones.Back();
        pool->availableClones.PopBack();
        pool->activeClones.Add(aspClone);
    }
    const bool hasClone = aspClone != nullptr;
    pool.Release();
    if (lock)
        lock->Unlock();
    return hasClone;
}
}   // namespace f4m_1401ca600

// @f4 0x1401ca780
// BSClonePools::ReleaseClone   bsclonepool.cpp:164
namespace f4m_1401ca790 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long);
struct SpinWait {
  unsigned count;
  SpinWait() : count(0) {}
  void wait() throw() {
    if (count < 10000) {
      ++count;
      Sleep(0);
    } else {
      Sleep(1);
    }
  }
};

struct BSNonReentrantSpinLock {
  long uiLock;
  void acquire() throw() {
    SpinWait spin;
    while (_InterlockedCompareExchange(&uiLock, 1, 0) != 0) {
      spin.wait();
    }
    _mm_mfence();
  }
  void release() throw() {
    _mm_mfence();
    _InterlockedExchange(&uiLock, 0);
  }
};

struct QueueGuard {
  BSNonReentrantSpinLock *lock;
  QueueGuard(BSNonReentrantSpinLock &mutex) throw() : lock(&mutex) {
    lock->acquire();
  }
  ~QueueGuard() throw() {
    if (lock) {
      lock->release();
    }
  }
};

extern void BSCRC32_GenerateCRC(unsigned int &aiCRC, unsigned __int64 auiData,
                          unsigned int aInitialValue) throw();
template <class T> struct BSTSmartPointerIntrusiveRefCount {
  static void Release(T *) throw();
};
class NiAVObject : public NiRefObject {};
template <class T> class NiPointer {
public:
  T *ptr;
  void Attach(T *object) throw() {
    if (object)
      object->IncRefCount();
    ptr = object;
  }
  NiPointer(const NiPointer &rhs) throw() : ptr(rhs.ptr) { Attach(ptr); }
  ~NiPointer() throw() {
    if (ptr)
      ptr->DecRefCount();
  }
};
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
  T &operator[](unsigned i) const { return static_cast<T *>(data)[i]; }
  unsigned Find(NiAVObject *clone) const {
    unsigned index = ~0u;
    for (unsigned i = 0; i < size && index == ~0u; ++i)
      if ((*this)[i].ptr == clone)
        index = i;
    return index;
  }
  __forceinline void RemoveAt(unsigned i) throw() {
    unsigned remaining = size - i - 1;
    unsigned count = remaining < 1 ? remaining : 1;
    (*this)[i].~T();
    MoveItems(data, i, size - count, count, sizeof(T));
    --size;
  }
  void Add(const T &item) throw() {
    BSTArrayAllocatorFunctor<Allocator> functor(this);
    unsigned i = AddUninitialized(functor, capacity, sizeof(T));
    if (i != ~0u)
      new (&(*this)[i]) T(item);
  }
};

template <class T, template <class> class Policy> class BSTSmartPointer {
public:
  T *ptr;
  BSTSmartPointer() : ptr(0) {}
  BSTSmartPointer(const BSTSmartPointer &p) throw() : ptr(p.ptr) {
    if (ptr)
      _InterlockedIncrement(&ptr->refCount);
  }
  ~BSTSmartPointer() throw() { Policy<T>::Release(ptr); }
  BSTSmartPointer &operator=(const BSTSmartPointer &p) throw() {
    if (ptr != p.ptr) {
      BSTSmartPointer copy(p);
      T *old = ptr;
      ptr = copy.ptr;
      copy.ptr = old;
    }
    return *this;
  }
  T *operator->() const { return ptr; }
};

struct BSTScatterTableDefaultKVStorage {};
template <class K> struct BSTScatterTableDefaultHashPolicy {};
template <class E> struct BSTScatterTableHeapAllocator {};
template <class K, class V, class S> struct BSTScatterTableEntry {
  K key;
  V pool;
  BSTScatterTableEntry *next;
};
template <class K, class V, class S, class H, class A, unsigned N>
struct BSTScatterTableTraits {
  typedef V Value;
  typedef BSTScatterTableEntry<K, V, S> Entry;
};
template <class Traits> class BSTScatterTableKernel {
public:
  typedef typename Traits::Entry Entry;
  typedef typename Traits::Value V;
  unsigned traits, capacity, freeCount, lastFree;
  Entry *sentinel;
  void *allocator;
  Entry *entries;
  static unsigned Hash(size_t key) {
    unsigned hash;
    BSCRC32_GenerateCRC(hash, key, 0);
    return hash;
  }
  bool find(size_t key, Entry *&found) const {
    unsigned hash = Hash(key);
    found = 0;
    if (entries) {
      Entry *entry = &entries[hash & (capacity - 1)];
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
    return found != 0;
  }
  bool get(const size_t &key, V &pool) const {
    Entry *entry;
    bool found = find(key, entry);
    if (found)
      pool = entry->pool;
    return found;
  }
};
template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits> {};
class BSClonePools {
public:
  class ClonePool;
  typedef BSTSmartPointer<ClonePool, BSTSmartPointerIntrusiveRefCount> PoolPtr;
  typedef BSTScatterTableEntry<size_t, PoolPtr, BSTScatterTableDefaultKVStorage>
      Entry;
  typedef BSTScatterTableTraits<size_t, PoolPtr,
                                BSTScatterTableDefaultKVStorage,
                                BSTScatterTableDefaultHashPolicy<size_t>,
                                BSTScatterTableHeapAllocator<Entry>, 8>
      Traits;
  typedef BSTScatterTableBase<Traits> Table;
  char singleton[8];
  struct {
    char policy[8];
    Table table;
  } Pools;
  BSNonReentrantSpinLock Lock;
  void ReleaseClone(NiAVObject *apKey, NiAVObject *apClone);
};
class BSClonePools::ClonePool {
public:
  long refCount;
  BSTArray<NiPointer<NiAVObject>, BSTArrayHeapAllocator> AvailableClones,
      UsedClones;
  NiPointer<NiAVObject> spBaseObject;
  unsigned uiDesiredClones;
};

// src: PC_PDB_2019 0x1401ca790
void BSClonePools::ReleaseClone(NiAVObject *apKey, NiAVObject *apClone) {
  QueueGuard guard(Lock);
  PoolPtr sppool;
  if (Pools.table.get(reinterpret_cast<size_t>(apKey), sppool)) {
    unsigned index = sppool->UsedClones.Find(apClone);
    if (index != ~0u) {
      NiPointer<NiAVObject> clone = sppool->UsedClones[index];
      sppool->UsedClones.RemoveAt(index);
      sppool->AvailableClones.Add(clone);
    }
  }
}
}   // namespace f4m_1401ca790

// @f4 0x1401ca9b0
// BSCloneReserver::BSCloneReserver   bsclonepool.cpp:193
namespace f4m_1401ca9c0 {
extern const void* DAT_142c4cc38[];
extern const void* DAT_142c5de38[];
extern long NiRefObject_ms_uiObjects;

struct CloneRegistry;
extern CloneRegistry* DAT_1458d4bf0;

struct CloneSource
{
    const void** vtable;
    long referenceCount;

    CloneSource(const void** finalVtable) : referenceCount(0)
    {
        vtable = DAT_142c4cc38;
        _InterlockedIncrement(&NiRefObject_ms_uiObjects);
        vtable = finalVtable;
    }
};

void BSClonePools_MakeClones(CloneRegistry* registry, CloneSource* source, uint32_t count);

struct CloneSourcePointer
{
    CloneSource* object;

    CloneSourcePointer(CloneSource* source) : object(source)
    {
        if (source)
            _InterlockedIncrement(&source->referenceCount);
    }
};

struct CloneReserver
{
    CloneSource header;
    CloneSourcePointer source;
    uint32_t count;

    CloneReserver(CloneSource* object, uint32_t reserveCount)
        : header(DAT_142c5de38), source(object)
    {
        CloneSource* reservedSource = source.object;
        count = reserveCount;
        if (reservedSource && reserveCount)
            BSClonePools_MakeClones(DAT_1458d4bf0, reservedSource, reserveCount);
    }

    CloneReserver* BSCloneReserver_ctor(CloneSource* object, uint32_t reserveCount);
};

CloneReserver* CloneReserver::BSCloneReserver_ctor(CloneSource* object, uint32_t reserveCount)
{
    this->CloneReserver::CloneReserver(object, reserveCount);
    return this;
}
}   // namespace f4m_1401ca9c0

// @f4 0x1401caa20
// BSCloneReserver::~BSCloneReserver   bsclonepool.cpp:202
namespace f4m_1401caa30 {
struct ClonePool;
struct CloneData
{
    virtual void Destroy();
    virtual void Delete();

    long references;

    void Release()
    {
        if (_InterlockedDecrement(&references) == 0)
        {
            Delete();
        }
    }
};

struct CloneReservation
{
    const void* virtualFunctions;
    long references;
    CloneData* data;
    uint32_t reservedCount;

    void BSCloneReserver_dtor();
};

extern const char DAT_142c5de38;
extern const char DAT_142c4cc38;
extern ClonePool* DAT_1458d4bf0;
extern long NiRefObject_ms_uiObjects;

void BSClonePools_KillClones(ClonePool* pool, CloneData* data, uint32_t count);

void CloneReservation::BSCloneReserver_dtor()
{
    CloneData* reserved = data;
    virtualFunctions = &DAT_142c5de38;
    if (reserved && reservedCount && DAT_1458d4bf0)
    {
        BSClonePools_KillClones(DAT_1458d4bf0, reserved, reservedCount);
    }

    if (data)
    {
        data->Release();
    }
    virtualFunctions = &DAT_142c4cc38;
    _InterlockedDecrement(&NiRefObject_ms_uiObjects);
}
}   // namespace f4m_1401caa30

// @f4 0x1401cac50
// BSTArray<NiPointer<NiAVObject>,BSTArrayHeapAllocator>::Add<NiAVObject *>   bstarray.inl:629
namespace f4m_1401cac60 {
struct RefCounted {
    void* field_00;
    unsigned int refCount;
};

struct RefPointer {
    RefPointer(RefCounted* source) : object(source)
    {
        if (object) {
            _InterlockedIncrement(reinterpret_cast<long*>(&object->refCount));
        }
    }
    RefCounted* object;
};

struct RefArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends a reference-counted pointer to an array, taking a reference, and returns its index.
unsigned int BSTArray_Add(RefArray* array, RefCounted* item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    unsigned int index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xFFFFFFFF) {
        new (&static_cast<RefPointer*>(array->allocator.data)[index]) RefPointer(item);
    }
    return index;
}
}   // namespace f4m_1401cac60

// @f4 0x1401cacc0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned __int64,BSTSmartPointer<BSClonePools::ClonePool,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<   bstscattertable.h:606
namespace f4m_1401cacd0 {
// Releases the entry's value object.  src: reasoned (call on removal)
extern void BSTSmartPointerIntrusiveRefCount_Release(void* value);

struct ScatterTableEntry1401cacd0
{
    uint64_t key;
    void* value;
    ScatterTableEntry1401cacd0* next;
};

struct ScatterTable1401cacd0
{
    uint32_t pad00;
    uint32_t capacity;
    uint32_t free;
    uint32_t good;
    ScatterTableEntry1401cacd0* sentinel;
};

// src: reasoned name (BSTScatterTable remove: finds the key in its bucket chain, unlinks and destroys the entry)
bool ScatterTable_Remove_1401cacd0(ScatterTable1401cacd0* table, ScatterTableEntry1401cacd0* entries, uint32_t hash, const uint64_t* key)
{
    bool removed = false;
    if (entries) {
        ScatterTableEntry1401cacd0* entry = &entries[hash & (table->capacity - 1)];
        if (entry->next) {
            ScatterTableEntry1401cacd0* previous = 0;
            do {
                if (entry->key == *key) {
                    removed = true;
                    ScatterTableEntry1401cacd0* next = entry->next;
                    if (next == table->sentinel) {
                        if (previous)
                            previous->next = table->sentinel;
                        entry->next = 0;
                        BSTSmartPointerIntrusiveRefCount_Release(entry->value);
                    } else {
                        entry->next = 0;
                        BSTSmartPointerIntrusiveRefCount_Release(entry->value);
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
}   // namespace f4m_1401cacd0

// @f4 0x1401cadf0
// Find<NiPointer<NiAVObject>,ArrayEqualFunctor<NiPointer<NiAVObject>,NiAVObject *>,BSTArrayHeapAllocator,NiAVObject *>   bstarrayalg.h:197
namespace f4m_1401cae00 {
struct Resource;
struct ResourceArray
{
    Resource** entries;
    uint32_t capacity;
    uint32_t growth;
    uint32_t count;

    int32_t Find_f(Resource* const& resource, uint32_t start) const;
};

int32_t ResourceArray::Find_f(Resource* const& resource, uint32_t start) const
{
    int32_t found = -1;
    for (uint32_t index = start; index < count && found == -1; ++index)
    {
        if (entries[index] == resource)
            found = index;
    }
    return found;
}
}   // namespace f4m_1401cae00

// @f4 0x1401cae40
// Find<NiPointer<NiAVObject>,BSTArrayHeapAllocator,NiAVObject *>   bstarrayalg.h:220
namespace f4m_1401cae50 {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t Find_2(PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (array->elements[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_1401cae50

// @f4 0x1401caea0
// BSTScatterTableBase<BSTScatterTableTraits<unsigned __int64,BSTSmartPointer<BSClonePools::ClonePool,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<un   bstscattertable.h:1505
namespace f4m_1401caeb0 {
// The game's heap.  src: modding community (Buffout 4 PDB)
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
    void Deallocate(void* memory, bool aligned);
};

// The MemoryManager singleton.  src: reasoned
extern MemoryManager DAT_1438cc980;
// Its init state (2 when ready).  src: reasoned
extern uint32_t DAT_1438cce00;

inline MemoryManager& GetMemoryManager()
{
    if (DAT_1438cce00 != 2) {
        MemoryManager::MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980;
}

namespace BSContainer {
// What a functor tells a walk over a container.  src: modding community (Buffout 4 PDB, name); values src: reasoned
enum ForEachResult {
    kStop,
    kContinue
};

// A functor that deletes every item of an array of pointers.  src: modding community (Buffout 4 PDB)
template <class T>
struct ArrayElementDeleter {
    ForEachResult operator()(T*& item) const
    {
        delete item;
        return kContinue;
    }
};
}

// The engine's dynamic array: its allocator, then the element count.  src: modding community (Buffout 4 PDB, name);
// layout src: shared header
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    bool empty() const { return size == 0; }
    T* begin() { return empty() ? 0 : static_cast<T*>(this->data); }
    T* end() { return empty() ? 0 : static_cast<T*>(this->data) + size; }

    // Calls the functor on each item until it says to stop.  src: modding community (Buffout 4 PDB)
    template <class F>
    BSContainer::ForEachResult ForEach(F& functor);
};

// The reference count policy of a smart pointer.  src: modding community (Buffout 4 PDB, name)
struct BSTSmartPointerIntrusiveRefCount;

// A pointer that holds a reference on its object.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    T* get() const { return ptr; }
    T* operator->() const { return ptr; }

    T* ptr;
};

namespace BSClonePools {
// A pool of cloned objects.  src: modding community (Buffout 4 PDB, name)
class ClonePool;
}

// A hash table: ids to clone pools.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (capacity at +4,
// entries at +0x20; an empty entry has no next)
class ClonePoolTable {
public:
    struct Entry {
        uint64_t key;
        BSTSmartPointer<BSClonePools::ClonePool> value;
        Entry* next;
    };

    // BSTScatterTableBase<...>::ForEachImpl<_lambda_0c6397cbc4d2c12be73796856fea242b_>  // src: modding community (Buffout 4 PDB)
    template <class F>
    void BSTScatterTableBase_ForEachImpl(F& functor);

    uint32_t pad00;
    uint32_t capacity;
    uint8_t pad08[0x18];
    Entry* entries;
};

// _lambda_0c6397cbc4d2c12be73796856fea242b_: the work done on each entry (its type has no name in C++).
struct Work0c6397cb {
    // _lambda_0c6397cbc4d2c12be73796856fea242b_::operator()  // src: modding community (Buffout 4 PDB)
    BSContainer::ForEachResult lambda_0c6397cb_op_call(uint64_t key, BSTSmartPointer<BSClonePools::ClonePool>& value);

    BSContainer::ForEachResult operator()(uint64_t& key, BSTSmartPointer<BSClonePools::ClonePool>& value) { return lambda_0c6397cb_op_call(key, value); }
};

// Calls the functor on each used entry until it says to stop.
template <>
void ClonePoolTable::BSTScatterTableBase_ForEachImpl<Work0c6397cb>(Work0c6397cb& functor)
{
    Entry* entry = 0;
    Entry* last = 0;
    if (entries) {
        last = entries + capacity;
        entry = entries;
        bool found = false;
        while (!found && entry < last) {
            if (entry->next) {
                found = true;
            } else {
                ++entry;
            }
        }
    }
    Entry* stop = entries ? entries + capacity : 0;
    BSContainer::ForEachResult result = BSContainer::kContinue;
    while (entry != stop && result == BSContainer::kContinue) {
        result = functor(entry->key, entry->value);
        do {
            ++entry;
        } while (entry < last && !entry->next);
    }
}
}   // namespace f4m_1401caeb0

// @f4 0x1401caf40
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned __int64,BSTSmartPointer<BSClonePools::ClonePool,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<   bstscattertable.h:342
namespace f4m_1401caf50 {
struct Entry_1401caf50
{
    uint64_t key;                     // 0x00
    struct Obj_1401caf50* value;      // 0x08
    Entry_1401caf50* next;            // 0x10: null when the slot is empty
};

struct Obj_1401caf50
{
    volatile long refCount;
};

struct Table_1401caf50
{
    uint32_t pad00;
    uint32_t capacity;                // 0x04
    char pad08[0x8];
    Entry_1401caf50* sentinel;        // 0x10
};

void BSTSmartPointerIntrusiveRefCount_Release(Obj_1401caf50* old);

static inline Entry_1401caf50* Find_1401caf50(Table_1401caf50* table, Entry_1401caf50* entries, uint32_t hash, const uint64_t* key)
{
    Entry_1401caf50* result = 0;
    if (entries)
    {
        Entry_1401caf50* entry = &entries[hash & (table->capacity - 1)];
        if (entry && entry->next)
        {
            do
            {
                if (entry->key == *key)
                {
                    result = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != table->sentinel);
        }
    }
    return result;
}

bool BSTScatterTableKernel_GetAt(Table_1401caf50* table, Entry_1401caf50* entries, uint32_t hash, const uint64_t* key, Obj_1401caf50** out)
{
    Entry_1401caf50* entry = Find_1401caf50(table, entries, hash, key);
    bool found = entry ? true : false;
    if (found)
    {
        Obj_1401caf50* obj = entry->value;
        Obj_1401caf50* old = *out;
        if (obj != old)
        {
            if (obj)
                _InterlockedIncrement(&obj->refCount);
            *out = obj;
            BSTSmartPointerIntrusiveRefCount_Release(old);
        }
    }
    return found;
}
}   // namespace f4m_1401caf50

// @f4 0x1401cb100
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned __int64,BSTSmartPointer<BSClonePools::ClonePool,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<   bstscattertable.h:438
namespace f4m_1401cb110 {
struct RefObj_1401cb110 {
    volatile long refCount;
};

struct SmartPtr_1401cb110;
extern "C" {
void BSTSmartPointerIntrusiveRefCount_Release(RefObj_1401cb110* obj);
}

struct SmartPtr_1401cb110 {
    RefObj_1401cb110* ptr;
    __forceinline SmartPtr_1401cb110& operator=(const SmartPtr_1401cb110& other) {
        RefObj_1401cb110* p = other.ptr;
        RefObj_1401cb110* old = ptr;
        if (p != old) {
            if (p) { _InterlockedIncrement(&p->refCount); }
            ptr = p;
            BSTSmartPointerIntrusiveRefCount_Release(old);
        }
        return *this;
    }
    SmartPtr_1401cb110(const SmartPtr_1401cb110& other) : ptr(other.ptr) {
        if (other.ptr) {
            _InterlockedIncrement(&other.ptr->refCount);
        }
    }
};

struct ScatterEntry_1401cb110 {
    uint64_t key;
    SmartPtr_1401cb110 value;
    ScatterEntry_1401cb110* next;
    ScatterEntry_1401cb110(const uint64_t& newKey, const SmartPtr_1401cb110& newValue, ScatterEntry_1401cb110* nextEntry)
        : key(newKey), value(newValue), next(nextEntry) {}
};

struct ScatterTable_1401cb110;
extern ScatterEntry_1401cb110* BSTScatterTableKernel_GetNewEntry(ScatterTable_1401cb110* table, ScatterEntry_1401cb110* entries);
extern void BSCRC32_GenerateCRC(uint32_t* outHash, uint64_t key, uint32_t seed);

struct ScatterTable_1401cb110 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_1401cb110* sentinel;
    bool SetAt(ScatterEntry_1401cb110* entries, uint32_t hash, const uint64_t* key, const SmartPtr_1401cb110* value);
};

// src: PC_PDB_2019 0x1401cb110
bool ScatterTable_1401cb110::SetAt(ScatterEntry_1401cb110* entries, uint32_t hash, const uint64_t* key, const SmartPtr_1401cb110* value) {
    bool result = false;
    if (entries) {
        ScatterEntry_1401cb110* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry_1401cb110(*key, *value, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterEntry_1401cb110* cur = entry;
            do {
                if (cur->key == *key) {
                    cur->value = *value;
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);
            if (!result) {
                ScatterEntry_1401cb110* freeEntry = BSTScatterTableKernel_GetNewEntry(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC(&existingHash, entry->key, 0);
                    ScatterEntry_1401cb110* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        new (freeEntry) ScatterEntry_1401cb110(*key, *value, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry_1401cb110), entry, sizeof(ScatterEntry_1401cb110));
                        home->next = freeEntry;
                        new (entry) ScatterEntry_1401cb110(*key, *value, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_1401cb110

// @f4 0x1401cb2c0
// BSTScatterTableBase<BSTScatterTableTraits<unsigned __int64,BSTSmartPointer<BSClonePools::ClonePool,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<un   bstscattertable.h:1058
namespace f4m_1401cb2d0 {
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
}   // namespace f4m_1401cb2d0

// @f4 0x1401cb350
// BSTArray<NiPointer<NiAVObject>,BSTArrayHeapAllocator>::BSTArray<NiPointer<NiAVObject>,BSTArrayHeapAllocator>   bstarray.inl:56
namespace f4m_1401cb360 {
// One element of the pointer array: a single word.  src: reasoned name
struct PointerEntry
{
    void* value;
};

// BSTArray<PointerEntry, BSTArrayHeapAllocator>
struct PointerEntryArray : BSTArrayHeapAllocator
{
    BSTArrayBase count;
};

void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* count);
bool BSTArrayBase_InitialReserve(BSTArrayBase* count, BSTArrayBase::IAllocatorFunctor* reserve,
                   uint32_t capacity, uint32_t elementSize);

// Builds an empty array of pointers with room for capacity elements.
PointerEntryArray* BSTArray_ctor(PointerEntryArray* array, uint32_t capacity)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor(&array->count);
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> reserve(array);
    BSTArrayBase_InitialReserve(&array->count, &reserve, capacity, sizeof(PointerEntry));
    return array;
}
}   // namespace f4m_1401cb360

// @f4 0x1401cb3b0
// BSTDefaultScatterTable<unsigned __int64,BSTSmartPointer<BSClonePools::ClonePool,BSTSmartPointerIntrusiveRefCount> >::BSTDefaultScatterTable<unsigned __int64,BSTSmartPointer<BSClonePools::ClonePool,BST   bstscattertable.h:1679
namespace f4m_1401cb3c0 {
void BSTScatterTableBase_ctor(void* apThis);

void* BSTDefaultScatterTable_ctor(void* apThis)
{
	BSTScatterTableBase_ctor(apThis);
	return apThis;
}
}   // namespace f4m_1401cb3c0

// @f4 0x1401cb3d0
// BSTHashMap<unsigned __int64,BSTSmartPointer<BSClonePools::ClonePool,BSTSmartPointerIntrusiveRefCount>,BSTDefaultScatterTable>::BSTHashMap<unsigned __int64,BSTSmartPointer<BSClonePools::ClonePool,BSTSm   bsthashmap.h:455
namespace f4m_1401cb3e0 {
void BSTScatterTableBase_ctor(void*);

void* BSTHashMap_ctor(void* apArg1)
{
    void* ptr = reinterpret_cast<uint8_t*>(apArg1) + 8;
    BSTScatterTableBase_ctor(ptr);
    return apArg1;
}
}   // namespace f4m_1401cb3e0

// @f4 0x1401cb3f0
// BSTHashMapBase<BSTHashMapTraits<unsigned __int64,BSTSmartPointer<BSClonePools::ClonePool,BSTSmartPointerIntrusiveRefCount>,BSTDefaultScatterTable<unsigned __int64,BSTSmartPointer<BSClonePools::ClonePo   bsthashmap.h:153
namespace f4m_1401cb400 {
void BSTScatterTableBase_ctor(void*);

void* BSTHashMapBase_ctor(void* apArg1)
{
    void* ptr = reinterpret_cast<uint8_t*>(apArg1) + 8;
    BSTScatterTableBase_ctor(ptr);
    return apArg1;
}
}   // namespace f4m_1401cb400

// @f4 0x1401cb410
// BSTScatterTable<unsigned __int64,BSTSmartPointer<BSClonePools::ClonePool,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy,BSTScatterTableHeapAllocator   bstscattertable.h:1593
namespace f4m_1401cb420 {
void BSTScatterTableBase_ctor(void* apThis);

void* BSTScatterTable_ctor(void* apThis)
{
	BSTScatterTableBase_ctor(apThis);
	return apThis;
}
}   // namespace f4m_1401cb420

// @f4 0x1401cb430
// BSTScatterTableBase<BSTScatterTableTraits<unsigned __int64,BSTSmartPointer<BSClonePools::ClonePool,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<un   bstscattertable.h:1012
namespace f4m_1401cb440 {
extern char DAT_1436d99cc;
extern int DAT_1438cce00;
extern char DAT_1438cc980;
void MemoryManager_UpdateInitState(void* manager, void* state);
void* MemoryManager_Allocate(void* manager, size_t size, uint32_t alignment, bool aligned);

struct Entry {
    uint64_t field_00;
    uint64_t field_08;
    void* field_10;
};

struct Table {
    uint32_t field_00;
    uint32_t count;
    uint32_t capacity;
    uint32_t mask;
    void* field_10;
    uint64_t field_18;
    Entry* entries;
};

// Constructs a table with a power-of-two capacity and an entry array.
Table* BSTScatterTableBase_ctor(Table* table, uint32_t requested)
{
    uint32_t capacity;
    if (requested != 0) {
        capacity = 1;
        uint32_t steps = 31;
        while (capacity < requested) {
            if (steps-- == 0)
                break;
            capacity += capacity;
        }
    } else {
        capacity = 0;
    }
    table->count = capacity;
    table->capacity = capacity;
    table->mask = capacity;
    table->field_10 = &DAT_1436d99cc;
    Entry* entries;
    if (requested != 0) {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        entries = static_cast<Entry*>(MemoryManager_Allocate(&DAT_1438cc980, capacity * sizeof(Entry), 0, false));
    } else {
        entries = 0;
    }
    table->entries = entries;
    if (requested != 0 && entries != 0) {
        uint32_t remaining = table->count;
        if (remaining != 0) {
            Entry* entry = entries;
            do {
                entry->field_10 = 0;
                --remaining;
                ++entry;
            } while (remaining != 0);
        }
    }
    return table;
}
}   // namespace f4m_1401cb440

// @f4 0x1401cb610
// BSClonePools::ClonePool::ClonePool   bsclonepool.cpp:31
namespace f4m_1401cb620 {
// BSClonePools_ClonePool_ctor: constructs an object owning two 8-byte-element BSTArrays and
// a strong reference to a ref-counted provider (src: the allocator functor
// vtable and the inlined lock-add on the provider's +8 refcount).
extern "C" long _InterlockedIncrement(volatile long* addend);

void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);
void BSTArrayBase_InitialReserve(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor* functor, uint32_t count, uint32_t itemSize);

// One array: heap block plus element count (src: shared BSTArray layout).
struct OwnedArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
    uint32_t pad;
};

// Ref-counted provider: vtable at +0, refcount at +8 (src: lock inc [reg+8]).
struct RefProvider {
    void* vftable;
    volatile long refCount;
};

struct TwoArrayOwner {
    uint32_t initialized;               // +0x00
    OwnedArray array1;                   // +0x08
    OwnedArray array2;                   // +0x20
    RefProvider* provider;               // +0x38
    uint32_t count;                      // +0x40
};

extern "C" TwoArrayOwner* BSClonePools_ClonePool_ctor(TwoArrayOwner* self, RefProvider* provider, uint32_t count)
{
    self->initialized = 0;

    OwnedArray* a1 = &self->array1;
    BSTArrayHeapAllocator_ctor(&a1->allocator);
    BSTArrayBase_ctor(&a1->base);
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor1(&a1->allocator);
    BSTArrayBase_InitialReserve(&a1->base, &functor1, count, sizeof(void*));

    OwnedArray* a2 = &self->array2;
    BSTArrayHeapAllocator_ctor(&a2->allocator);
    BSTArrayBase_ctor(&a2->base);
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor2(&a2->allocator);
    BSTArrayBase_InitialReserve(&a2->base, &functor2, count, sizeof(void*));

    self->provider = provider;
    if (provider)
        _InterlockedIncrement(&provider->refCount);
    self->count = count;
    return self;
}
}   // namespace f4m_1401cb620

// @f4 0x1401cb7f0
// BSClonePools::ClonePool::~ClonePool
namespace f4m_1401cb800 {
extern "C" void BSTArray_dtor(void* self);

struct FUN_1401cb800_Ref {
    void* vtable;
    volatile long refCount;
};

struct FUN_1401cb800_Struct {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    FUN_1401cb800_Ref* unk38;
};

extern "C" void BSClonePools_ClonePool_dtor(FUN_1401cb800_Struct* self)
{
    FUN_1401cb800_Ref* ref = self->unk38;
    if (ref != nullptr) {
        if (_InterlockedDecrement(&ref->refCount) == 0) {
            typedef void (*ReleaseFunc)(FUN_1401cb800_Ref*);
            ReleaseFunc func = *reinterpret_cast<ReleaseFunc*>(reinterpret_cast<uint8_t*>(ref->vtable) + 8);
            func(ref);
        }
    }
    BSTArray_dtor(reinterpret_cast<uint8_t*>(self) + 0x20);
    BSTArray_dtor(reinterpret_cast<uint8_t*>(self) + 8);
}
}   // namespace f4m_1401cb800

// @f4 0x1401cb840
// BSTSmartPointer<BSClonePools::ClonePool,BSTSmartPointerIntrusiveRefCount>::operator=   bstsmartpointer.h:194
namespace f4m_1401cb850 {
struct RefObject
{
    long refCount;
};

struct RefPtr
{
    RefObject* object;
};

void BSTSmartPointerIntrusiveRefCount_Release(RefObject* object);

RefPtr* BSTSmartPointer_op_assign(RefPtr* self, RefPtr* source)
{
    RefObject* newObject = source->object;
    RefObject* oldObject = self->object;
    if (newObject != oldObject)
    {
        if (newObject != NULL)
            _InterlockedIncrement(&newObject->refCount);
        self->object = newObject;
        BSTSmartPointerIntrusiveRefCount_Release(oldObject);
    }
    return self;
}
}   // namespace f4m_1401cb850

// @f4 0x1401cb870
// BSTSmartPointer<BSClonePools::ClonePool,BSTSmartPointerIntrusiveRefCount>::operator=   bstsmartpointer.h:175
namespace f4m_1401cb880 {
struct RefObject
{
    long refCount;
};

struct RefPtr
{
    RefObject* object;
};

void BSTSmartPointerIntrusiveRefCount_Release(RefObject* object);

RefPtr* BSTSmartPointer_op_assign_2(RefPtr* self, RefObject* source)
{
    RefObject* previous = self->object;
    if (source != previous)
    {
        if (source != NULL)
            _InterlockedIncrement(&source->refCount);
        self->object = source;
        BSTSmartPointerIntrusiveRefCount_Release(previous);
    }
    return self;
}
}   // namespace f4m_1401cb880

// @f4 0x1401cb950
// BSTScatterTableEntry<unsigned __int64,BSTSmartPointer<BSClonePools::ClonePool,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage>::`scalar deleting destructor'
namespace f4m_1401cb960 {
// Allocator instance used for the block and the lock word that guards it.
extern uint8_t DAT_1438cc980;
extern int DAT_1438cce00;

void MemoryManager_UpdateInitState(void* allocator, int* lockState);
void MemoryManager_Deallocate(void* allocator, void* block, bool aligned);

// The object being destroyed: a link at +8 that is released, and a field at +0x10 that is cleared first.
struct ReleasedObject_1401cb960
{
    void* unk00;
    void* link;
    uint64_t unk10;
};

void BSTSmartPointerIntrusiveRefCount_Release(void* link);

// Clears the field, releases the link and frees the object through the default
// allocator when the low flag bit is set.
ReleasedObject_1401cb960* BSTScatterTableEntry_scalar_deleting_destructor(ReleasedObject_1401cb960* object, int flags)
{
    object->unk10 = 0;
    BSTSmartPointerIntrusiveRefCount_Release(object->link);

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

        MemoryManager_Deallocate(&DAT_1438cc980, object, false);
    }

    return object;
}
}   // namespace f4m_1401cb960

// @f4 0x1401cba70
// BSClonePools::ClonePool::`scalar deleting destructor'
namespace f4m_1401cba80 {
extern int DAT_1438cce00;
extern BSSpinLock DAT_1438cc980;
extern void MemoryManager_UpdateInitState(BSSpinLock*, int*);
extern void MemoryManager_Deallocate(BSSpinLock*, void*, int);

// Stand-ins (Q5 flagged until include/ has the classes).
class Rel1401cba80 {
public:
    virtual void Slot0();
    virtual void Slot1();
    long refc;          // +0x08
};

class Cls1401cba80 {
public:
    void* unk00;        // +0x00
    uint64_t f08;       // +0x08
    uint64_t u10;       // +0x10
    uint64_t u18;       // +0x18
    uint64_t f20;       // +0x20
    uint64_t u28;       // +0x28
    uint64_t u30;       // +0x30
    void* f38;          // +0x38

    Cls1401cba80* BSClonePools_ClonePool_scalar_deleting_destructor(int flags);
};

extern void BSTArray_dtor(void*);

Cls1401cba80* Cls1401cba80::BSClonePools_ClonePool_scalar_deleting_destructor(int flags)
{
    void* p = f38;
    if (p != 0) {
        if (_InterlockedDecrement(&((Rel1401cba80*)p)->refc) == 0) {
            ((Rel1401cba80*)p)->Slot1();
        }
    }
    BSTArray_dtor(&f20);
    BSTArray_dtor(&f08);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, this, 0);
    }
    return this;
}
}   // namespace f4m_1401cba80

// @f4 0x1401cbb00
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned __int64,BSTSmartPointer<BSClonePools::ClonePool,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage> >::Allocate   bstscattertable.h:1665
namespace f4m_1401cbb10 {
// MemoryManager: the game's heap.
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(char* object, uint32_t* state);
    // MemoryManager::Allocate  // src: modding community (Buffout 4 PDB)
    void* MemoryManager_Allocate(size_t size, uint32_t alignment, bool aligned);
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

// BSTScatterTableEntry<unsigned___int64, BSTSmartPointer<BSClonePools::ClonePool,BSTSmartPointerIntrusiveRefCount>>: one slot of the hash table.
struct Unsigned___int64BSTSmartPointerBSClonePools_ClonePoolBSTSmartPointerIntrusiveRefCountEntry {
    uint64_t key;
    void* value;
    Unsigned___int64BSTSmartPointerBSClonePools_ClonePoolBSTSmartPointerIntrusiveRefCountEntry* next;
};

// BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned___int64, BSTSmartPointer<BSClonePools::ClonePool,BSTSmartPointerIntrusiveRefCount>>>
struct Unsigned___int64BSTSmartPointerBSClonePools_ClonePoolBSTSmartPointerIntrusiveRefCountEntryAllocator {
    // BSTScatterTableHeapAllocator::Allocate  // src: modding community (Buffout 4 PDB)
    void* BSTScatterTableHeapAllocator_Allocate(uint32_t count);
};

// Allocates the entry block for count entries.
void* Unsigned___int64BSTSmartPointerBSClonePools_ClonePoolBSTSmartPointerIntrusiveRefCountEntryAllocator::BSTScatterTableHeapAllocator_Allocate(uint32_t count)
{
    return GetMemoryManager().MemoryManager_Allocate(count * sizeof(Unsigned___int64BSTSmartPointerBSClonePools_ClonePoolBSTSmartPointerIntrusiveRefCountEntry), 0, false);
}
}   // namespace f4m_1401cbb10

// @f4 0x1401cbbc0
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned __int64,BSTSmartPointer<BSClonePools::ClonePool,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage> >::Deallocate   bstscattertable.h:1666
namespace f4m_1401cbbd0 {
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
}   // namespace f4m_1401cbbd0

// @f4 0x1401cbc50
// BSTHashMapBase<BSTHashMapTraits<unsigned __int64,BSTSmartPointer<BSClonePools::ClonePool,BSTSmartPointerIntrusiveRefCount>,BSTDefaultScatterTable<unsigned __int64,BSTSmartPointer<BSClonePools::ClonePo   bsthashmap.h:211
namespace f4m_1401cbc60 {
struct HashTable;

void BSCRC32_GenerateCRC(uint32_t& hash, void* key, uint32_t seed);  // CalculateCRC32_64 (src: F4SE 0.6.23 GameUtilities.cpp)
bool BSTScatterTableKernel_GetAt(HashTable* table, void* entries, uint32_t hash, void* const& key, void*& value);

struct HashTable
{
    bool Lookup(void* const& key, void*& value)
    {
        uint32_t hash;
        BSCRC32_GenerateCRC(hash, key, 0);
        return BSTScatterTableKernel_GetAt(this, entries, hash, key, value);
    }

    uint8_t unknown000[0x20];
    void* entries;
};

struct TableOwner
{
    uint8_t unknown000[0x8];
    HashTable table;
};

// Looks a key up in the owner's table and returns whether it was found.
bool BSTHashMapBase_GetAt(TableOwner* owner, void* const& key, void*& value)
{
    return owner->table.Lookup(key, value);
}
}   // namespace f4m_1401cbc60

// @f4 0x1401cbcb0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned __int64,BSTSmartPointer<BSClonePools::ClonePool,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<   bstscattertable.h:301
namespace f4m_1401cbcc0 {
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
}   // namespace f4m_1401cbcc0

// @f4 0x1401cbd10
// BSTScatterTableBase<BSTScatterTableTraits<unsigned __int64,BSTSmartPointer<BSClonePools::ClonePool,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<un   bstscattertable.h:1133
namespace f4m_1401cbd20 {
struct MapEntry;
struct MapValue;

void BSCRC32_GenerateCRC(uint32_t* hash, void* key, uint32_t seed);

// CRC of a pointer key.
inline uint32_t HashKey(void* key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, key, 0);
    return hash;
}

// Hash map keyed by pointer; entries at 0x20.
struct PointerMap
{
    uint8_t headerData[0x20];
    MapEntry* entries;  // 0x20

    bool BSTScatterTableBase_GetAtImpl(void* const* key, MapValue** value);
};

bool BSTScatterTableKernel_GetAt(PointerMap* map, MapEntry* entries, uint32_t hash, void* const* key, MapValue** value);

// Looks the key up, storing its value when found; returns whether it was.
bool PointerMap::BSTScatterTableBase_GetAtImpl(void* const* key, MapValue** value)
{
    return BSTScatterTableKernel_GetAt(this, entries, HashKey(*key), key, value);
}
}   // namespace f4m_1401cbd20

// @f4 0x1401cbd80
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned __int64,BSTSmartPointer<BSClonePools::ClonePool,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<   bstscattertable.h:236
namespace f4m_1401cbd90 {
// BSTScatterTableEntry<unsigned___int64, BSTSmartPointer<BSClonePools::ClonePool,BSTSmartPointerIntrusiveRefCount>>: one slot of the hash table.
struct Unsigned___int64BSTSmartPointerBSClonePools_ClonePoolBSTSmartPointerIntrusiveRefCountEntry {
    uint64_t key;
    void* value;
    Unsigned___int64BSTSmartPointerBSClonePools_ClonePoolBSTSmartPointerIntrusiveRefCountEntry* next;
};

// BSTScatterTableKernel for keys unsigned___int64 and values BSTSmartPointer<BSClonePools::ClonePool,BSTSmartPointerIntrusiveRefCount>: the counts of a hash table.
struct Unsigned___int64BSTSmartPointerBSClonePools_ClonePoolBSTSmartPointerIntrusiveRefCountEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    Unsigned___int64BSTSmartPointerBSClonePools_ClonePoolBSTSmartPointerIntrusiveRefCountEntry* BSTScatterTableKernel_GetNewEntry(Unsigned___int64BSTSmartPointerBSClonePools_ClonePoolBSTSmartPointerIntrusiveRefCountEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
Unsigned___int64BSTSmartPointerBSClonePools_ClonePoolBSTSmartPointerIntrusiveRefCountEntry* Unsigned___int64BSTSmartPointerBSClonePools_ClonePoolBSTSmartPointerIntrusiveRefCountEntryKernel::BSTScatterTableKernel_GetNewEntry(Unsigned___int64BSTSmartPointerBSClonePools_ClonePoolBSTSmartPointerIntrusiveRefCountEntry* entries)
{
    Unsigned___int64BSTSmartPointerBSClonePools_ClonePoolBSTSmartPointerIntrusiveRefCountEntry* entry = nullptr;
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
}   // namespace f4m_1401cbd90

// @f4 0x1401cbe50
// BSTArray<NiPointer<NiAVObject>,BSTArrayHeapAllocator>::InitialReserve   bstarray.inl:1486
namespace f4m_1401cbe60 {
struct DispatchView1401cbe60 { const void* dispatch; void* receiver; };
extern const char DAT_142c4a948[];
void BSTArrayBase_InitialReserve(void* storage, const DispatchView1401cbe60* view, uint32_t index, uint32_t width);

void BSTArray_InitialReserve(void* self, uint32_t index)
{
    DispatchView1401cbe60 view = { DAT_142c4a948, self };
    BSTArrayBase_InitialReserve(static_cast<unsigned char*>(self) + 0x10, &view, index, 8);
}
}   // namespace f4m_1401cbe60

// @f4 0x1401cbeb0
// BSTArray<NiPointer<NiAVObject>,BSTArrayHeapAllocator>::MoveItems   bstarray.inl:1478
namespace f4m_1401cbec0 {
// BSTArray<char*, BSTArrayHeapAllocator>
struct CharPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTArray_MoveItems(CharPtrArray* array, uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    array->MoveItems(array->data, destIndex, srcIndex, count, sizeof(char*));
}
}   // namespace f4m_1401cbec0

// @f4 0x1401cbee0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned __int64,BSTSmartPointer<BSClonePools::ClonePool,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<   bstscattertable.h:148
namespace f4m_1401cbef0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void BSTScatterTableKernel_NoOpFunctor_2()
{
}
}   // namespace f4m_1401cbef0

// @f4 0x1401cbf80
// BSTScatterTableBase<BSTScatterTableTraits<unsigned __int64,BSTSmartPointer<BSClonePools::ClonePool,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<un   bstscattertable.h:916
#pragma push_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma push_macro("SCATTER_TABLE_COUNTS_DECLARED")
namespace f4m_1401cbf90 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void* MemoryManager_Allocate(void* manager, uint64_t size, uint32_t alignment, bool aligned);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void BSCRC32_GenerateCRC(uint32_t* hash, uint64_t key, uint32_t seed);
extern bool BSTScatterTableKernel_SetAt_2(unsigned char* table, void* entries, uint32_t hash, const void* item);

#ifndef SCATTER_TABLE_COUNTS_DECLARED
#define SCATTER_TABLE_COUNTS_DECLARED
struct ScatterTableCounts {
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeOffset;
};
#endif

#ifndef F4_SCATTER_GROW_SLOT_DEFINED
#define F4_SCATTER_GROW_SLOT_DEFINED
template <class Key, size_t PayloadSize>
struct ScatterGrowSlot {
    union {
        Key key;
        unsigned char item[PayloadSize];
    };
    ScatterGrowSlot* next;
};
#endif

void BSTScatterTableBase_Rehash(unsigned char* table)
{
    typedef ScatterGrowSlot<uint64_t, 16> Slot;
    ScatterTableCounts& counts = *reinterpret_cast<ScatterTableCounts*>(table + 4);
    Slot*& entries = *reinterpret_cast<Slot**>(table + 0x20);
    Slot* oldEntries = entries;
    uint32_t oldCapacity = counts.capacity;
    uint32_t capacity = oldCapacity ? oldCapacity * 2 : 8;
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    Slot* allocated = static_cast<Slot*>(MemoryManager_Allocate(DAT_1438cc980, sizeof(Slot) * capacity, 0, false));
    counts.capacity = capacity;
    counts.freeCount = capacity;
    entries = allocated;
    counts.freeOffset = capacity;
    if (allocated) {
        Slot* slot = allocated;
        for (uint32_t remaining = capacity; remaining--; ++slot) {
            slot->next = 0;
        }
    }
    if (oldEntries) {
        Slot* slot = oldEntries;
        for (uint32_t remaining = oldCapacity; remaining--; ++slot) {
            if (slot->next) {
                uint32_t hash;
                BSCRC32_GenerateCRC(&hash, slot->key, 0);
                BSTScatterTableKernel_SetAt_2(table, entries, hash, slot->item);
            }
        }
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, oldEntries, false);
    }
}
}   // namespace f4m_1401cbf90
#pragma pop_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma pop_macro("SCATTER_TABLE_COUNTS_DECLARED")

// @f4 0x1401cc090
// BSTSmartPointerIntrusiveRefCount<BSClonePools::ClonePool>::Release   bstsmartpointer.h:428
namespace f4m_1401cc0a0 {
extern "C" void BSTArray_dtor(void* self);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" int DAT_1438cce00;
extern "C" uint8_t DAT_1438cc980;

struct RefCounted_1401cc0a0 {
    uint8_t unk00[8];
    volatile long refCount;
};

struct Cls_1401cc0a0 {
    volatile long refCount;
    uint8_t unk04[4];
    uint8_t unk08[0x18];
    uint8_t unk20[0x18];
    void* unk38;
};

extern "C" void BSTSmartPointerIntrusiveRefCount_Release(Cls_1401cc0a0* self)
{
    if (self == nullptr) {
        return;
    }
    long old = _InterlockedDecrement(&self->refCount);
    if (old != 0) {
        return;
    }
    void* p = self->unk38;
    if (p != nullptr) {
        RefCounted_1401cc0a0* rc = static_cast<RefCounted_1401cc0a0*>(p);
        long o2 = _InterlockedDecrement(&rc->refCount);
        if (o2 == 0) {
            void** vtbl = *reinterpret_cast<void***>(rc);
            reinterpret_cast<void(*)(void*)>(vtbl[1])(rc);
        }
    }
    BSTArray_dtor(&self->unk20);
    BSTArray_dtor(&self->unk08);
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(&DAT_1438cc980, self, false);
}
}   // namespace f4m_1401cc0a0

// @f4 0x1401cc100
// BSTHashMapBase<BSTHashMapTraits<unsigned __int64,BSTSmartPointer<BSClonePools::ClonePool,BSTSmartPointerIntrusiveRefCount>,BSTDefaultScatterTable<unsigned __int64,BSTSmartPointer<BSClonePools::ClonePo   bsthashmap.h:238
namespace f4m_1401cc110 {
struct UnkTable_1401cc110
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* unk20;
};

struct UnkOwner_1401cc110
{
    uint64_t unk00;
    UnkTable_1401cc110 table;
};

void BSCRC32_GenerateCRC(uint32_t* hash, uint64_t key, uint32_t seed);
void BSTScatterTableKernel_ConditionalRemoveAt(UnkTable_1401cc110* table, void* entries, uint32_t hash, uint64_t* key, bool* result);

void BSTHashMapBase_Remove(UnkOwner_1401cc110* owner, uint64_t* key)
{
    UnkTable_1401cc110* table = &owner->table;
    uint32_t hash;
    bool result;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    BSTScatterTableKernel_ConditionalRemoveAt(table, table->unk20, hash, key, &result);
}
}   // namespace f4m_1401cc110

// @f4 0x1401cc150
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned __int64,BSTSmartPointer<BSClonePools::ClonePool,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<   bstscattertable.h:691
namespace f4m_1401cc160 {
uintptr_t BSTScatterTableKernel_ConditionalRemoveAt(void* self, void* a, void* b, void* c, void* scratch);

uintptr_t BSTScatterTableKernel_Remove(void* self, void* a, void* b, void* c)
{
    uintptr_t scratch[1];
    return BSTScatterTableKernel_ConditionalRemoveAt(self, a, b, c, scratch);
}
}   // namespace f4m_1401cc160

// @f4 0x1401cc170
// BSTArray<NiPointer<NiAVObject>,BSTArrayHeapAllocator>::RemoveFast   bstarray.inl:1146
namespace f4m_1401cc180 {
// Reference-counted object: the count at +8, deletion through the second virtual; DecRefCount returns the new count.
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();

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
	void Release()
	{
		if (m_object) {
			m_object->DecRefCount();
		}
	}

	T* m_object;
};

// A BSTArray of counted pointers.
struct PointerArray_1401cc180 : public BSTArrayHeapAllocator, public BSTArrayBase
{
	void BSTArray_RemoveFast(uint32_t a_index, uint32_t a_count);
};

// Removes a_count elements from a_index: releases them, then moves the last elements of the array into the gap.
void PointerArray_1401cc180::BSTArray_RemoveFast(uint32_t a_index, uint32_t a_count)
{
	uint32_t tail = size - a_index - a_count;
	uint32_t moveCount = tail < a_count ? tail : a_count;
	NiPointer<NiRefObject>* items = static_cast<NiPointer<NiRefObject>*>(data) + a_index;
	for (uint32_t i = 0; i < a_count; ++i)
		items[i].Release();
	MoveItems(data, a_index, size - moveCount, moveCount, sizeof(NiPointer<NiRefObject>));
	size -= a_count;
}
}   // namespace f4m_1401cc180

// @f4 0x1401cc210
// BSTScatterTableBase<BSTScatterTableTraits<unsigned __int64,BSTSmartPointer<BSClonePools::ClonePool,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<un   bstscattertable.h:1159
namespace f4m_1401cc220 {
struct HashEntry;
struct HashRemovalContext {};

struct HashTable
{
    uint32_t size;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t nextFree;
    HashEntry* endOfChain;
    void* allocator;
    HashEntry* entries;
};

void BSCRC32_GenerateCRC(uint32_t* hash, uint64_t key, uint32_t seed);
bool BSTScatterTableKernel_ConditionalRemoveAt(HashTable* table, HashEntry* entries, uint32_t hash,
                   const uint64_t* key, HashRemovalContext* context);

bool BSTScatterTableBase_RemoveImpl(HashTable* table, const uint64_t* key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    HashRemovalContext context;
    return BSTScatterTableKernel_ConditionalRemoveAt(table, table->entries, hash, key, &context);
}
}   // namespace f4m_1401cc220

// @f4 0x1401cc260
// BSTArray<NiPointer<NiAVObject>,BSTArrayHeapAllocator>::RemoveLast   bstarray.inl:1173
namespace f4m_1401cc270 {
struct Element
{
    virtual void unknown000();
    virtual void unknown008();
    long refCount;
};

struct Container
{
    Element** elements;
    uint8_t unknown008[8];
    uint32_t count;
};

void BSTArray_RemoveLast(Container* container)
{
    uint32_t index = container->count - 1;
    Element* element = container->elements[index];
    if (element != NULL)
    {
        if (_InterlockedDecrement(&element->refCount) == 0)
            element->unknown008();
    }
    --container->count;
}
}   // namespace f4m_1401cc270

// @f4 0x1401cc2d0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned __int64,BSTSmartPointer<BSClonePools::ClonePool,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<   bstscattertable.h:370
namespace f4m_1401cc2e0 {
struct HashEntry
{
    uint64_t key;
    uint64_t value;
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
}   // namespace f4m_1401cc2e0

// @f4 0x1401cc420
// BSTScatterTableBase<BSTScatterTableTraits<unsigned __int64,BSTSmartPointer<BSClonePools::ClonePool,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<un   bstscattertable.h:1077
namespace f4m_1401cc430 {
struct HashMap_1401cc430
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt(HashMap_1401cc430* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash(HashMap_1401cc430* map);

void BSTScatterTableBase_SetAtImpl_2(HashMap_1401cc430* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt(map, map->entries, keyHash, key, value, &result))
        BSTScatterTableBase_Rehash(map);
}
}   // namespace f4m_1401cc430
