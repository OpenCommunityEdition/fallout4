#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <intrin.h>
#include <string.h>
#include "BSTArray.h"
#include <stdint.h>
#include <windows.h>
#include "BSPointerHandle.h"
#include "MemoryManager.h"
#include "TESObjectREFR.h"
#include <memory>
#include <new>
#include "NiRefObject.h"
#include "BSUntypedPointerHandle_21_5.h"
#include "BSSpinLock.h"
#include "Setting.h"
#include <type_traits>
#include <atomic>
#include "BSSimpleList.h"

// @f4 0x1403df490
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1403df4a0 {
extern void* DAT_1458cd0a0;

void BSResource_Streamer_RescheduleEntry(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_3917b636_op_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry(static_cast<char*>(DAT_1458cd0a0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_1403df4a0

// @f4 0x1403df4e0
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1403df4f0 {
// Handles a record whose kind field is 0x10000000 or 0x20000000 by passing it to the
// dispatcher's sink, then reports success.

struct Record {
    uint32_t field_00;
    uint32_t field_04;
    uint32_t field_08;
    volatile uint32_t flags;
};

struct DispatchSink {
    uint32_t field_00;
};

struct Dispatcher {
    uint64_t field_00[0x20];
    DispatchSink sink;
};

extern Dispatcher* DAT_1458cd0a0;

void BSResource_EntryDBBase_ForceLoadEntry(DispatchSink* sink, Record* record);

bool lambda_4b841932_op_call(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = DAT_1458cd0a0;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace f4m_1403df4f0

// @f4 0x1403df530
// TESObjectCELL::HasUndeletedReferences   tesobjectcell_reference.cpp:2766
namespace f4m_1403df540 {
struct Cls_1403df540 {
    uint8_t unk00[0x70];
    void** items;
    uint8_t unk78[0x8];
    uint32_t count;
};

extern "C" uint8_t TESObjectCELL_HasUndeletedReferences(Cls_1403df540* self)
{
    uint32_t n = self->count;
    uint8_t result = 0;
    uint32_t i = 0;
    uint32_t one = 1;
    do {
        if (i >= n) {
            break;
        }
        void* item = self->items[i];
        if (item != nullptr) {
            uint32_t flags = *reinterpret_cast<uint32_t*>(static_cast<uint8_t*>(item) + 0x10);
            uint8_t bit = static_cast<uint8_t>(flags >> 5);
            if ((static_cast<uint8_t>(one) & bit) == 0) {
                result = static_cast<uint8_t>(one);
            }
        }
        ++i;
    } while (result == 0);
    return result;
}
}   // namespace f4m_1403df540

// @f4 0x1403df590
// TESObjectCELL::CollectRefCounts   tesobjectcell_reference.cpp:632
namespace f4m_1403df5a0 {
class TESObjectREFR;

struct HandleRefObject_1403df5a0
{
    virtual void Unk00();
    virtual void DeleteThis();
    volatile long refCount;         // 0x08

    void DecRef()
    {
        if (((_InterlockedExchangeAdd(&refCount, -1) - 1) & 0x3ff) == 0)
            DeleteThis();
    }
};

struct TESObject
{
    char pad00[0x1a];
    uint8_t formType;               // 0x1a
};

class TESObjectREFR
{
public:
    char pad00[0x10];
    uint32_t flags;                 // 0x10
    char pad14[0x20 - 0x14];
    HandleRefObject_1403df5a0 handleRef;   // 0x20
    char pad30[0xe0 - 0x30];
    TESObject* pBaseObject;         // 0xe0

    bool IsDeleted() const { return (flags >> 5) & 1; }
    void IncRef() { _InterlockedIncrement(&handleRef.refCount); }
    void DecRef() { handleRef.DecRef(); }
};

void TESObjectCELL_CellRefLockEnter(void* cell) throw();
void TESObjectCELL_CellRefLockLeave(void* cell) throw();

class TESObjectCELL
{
public:
    char pad00[0x70];
    TESObjectREFR** items;              // 0x70
    char pad78[0x80 - 0x78];
    int count;                          // 0x80

    void CollectRefCounts(bool abCountDeleted, unsigned int& aiOutAll, unsigned int* const apOutCounts);
};

// src: PC_PDB_2019 0x1403df5a0
void TESObjectCELL::CollectRefCounts(bool abCountDeleted, unsigned int& aiOutAll, unsigned int* const apOutCounts)
{
    TESObjectCELL_CellRefLockEnter(this);
    aiOutAll = 0;
    memset(apOutCounts, 0, 0x27c);
    for (int i = count - 1; i >= 0; --i)
    {
        TESObjectREFR* ref = items[i];
        if (ref)
        {
            ref->IncRef();
            if (!ref->IsDeleted() || abCountDeleted)
            {
                ++aiOutAll;
                ++apOutCounts[ref->pBaseObject->formType];
            }
            ref->DecRef();
        }
    }
    TESObjectCELL_CellRefLockLeave(this);
}
}   // namespace f4m_1403df5a0

// @f4 0x1403dfff0
// TESObjectCELL::AddReference   tesobjectcell_reference.cpp:838
namespace f4m_1403e0000 {
// src: modding community (handle reference count: low 10 bits count references)
struct BSHandleRefObject
{
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    volatile long refCount; // 0x08
};

// src: reasoned
struct Reference_1403e0000
{
    uint8_t           unk000[0x20];
    BSHandleRefObject handleRef; // 0x20
    uint8_t           unk030[0xB0];
    void*             parentCell; // 0xE0
};

bool BSPointerHandleManagerInterface_GetSmartPointer(const uint32_t* handle, Reference_1403e0000** reference); // looks a handle up

// src: reasoned
struct Owner_1403e0000
{
    void TESObjectCELL_AddReference(const uint32_t* handle, bool flag);
    void TESObjectCELL_AddReference_2(Reference_1403e0000* reference, bool flag);
};

// Processes the handle's reference when it is in a cell.
void Owner_1403e0000::TESObjectCELL_AddReference(const uint32_t* handle, bool flag)
{
    Reference_1403e0000* found = NULL;
    BSPointerHandleManagerInterface_GetSmartPointer(handle, &found);
    Reference_1403e0000* reference = found;
    if (reference)
    {
        if (reference->parentCell)
            TESObjectCELL_AddReference_2(reference, flag);
        BSHandleRefObject* counted = &reference->handleRef;
        if (((_InterlockedExchangeAdd(&counted->refCount, -1) - 1) & 0x3FF) == 0)
        {
            counted->DeleteThis();
        }
    }
}
}   // namespace f4m_1403e0000

// @f4 0x1403e1140
// TESObjectCELL::PerformQueuedChildAttaches   tesobjectcell_reference.cpp:1908
namespace f4m_1403e1150 {
extern unsigned __int64 DAT_1459d6e70;
extern __declspec(thread) unsigned int etMemContextS;
extern char TESObjectCELL_PerformCellNodeAttachHelper[];
void QueuedCellAttachManager_PerformAttaches(unsigned __int64, void*);

void TESObjectCELL_PerformQueuedChildAttaches()
{
	unsigned __int64 v0 = DAT_1459d6e70;
	unsigned int v1 = etMemContextS;
	etMemContextS = 0x67;
	QueuedCellAttachManager_PerformAttaches(v0, TESObjectCELL_PerformCellNodeAttachHelper);
	etMemContextS = v1;
}
}   // namespace f4m_1403e1150

// @f4 0x1403e11a0
// TESObjectCELL::DispatchQueuedChildAttachesToJobs   tesobjectcell_reference.cpp:1918
namespace f4m_1403e11b0 {
struct DispatchQueue;
struct DispatchRequest;
struct DispatchHandler;

extern __declspec(thread) int32_t etMemContextS;
extern DispatchQueue* DAT_1459d6e70;
extern DispatchHandler TESObjectCELL_PerformCellNodeAttachHelper;

void QueuedCellAttachManager_DispatchToJobs(DispatchQueue* queue, const DispatchHandler* handler, const DispatchRequest* request);

void TESObjectCELL_DispatchQueuedChildAttachesToJobs(const DispatchRequest* request)
{
    int32_t* context = &etMemContextS;
    int32_t previous = etMemContextS;
    etMemContextS = 0x67;
    QueuedCellAttachManager_DispatchToJobs(DAT_1459d6e70, &TESObjectCELL_PerformCellNodeAttachHelper, request);
    *context = previous;
}
}   // namespace f4m_1403e11b0

// @f4 0x1403e1200
// TESObjectCELL::QueueAnimatedRefOperation   tesobjectcell_reference.cpp:1945
namespace f4m_1403e1210 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long);

struct SpinWait {
  unsigned count;
  SpinWait() throw() : count(0) {}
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
  volatile long value;
  void Lock() throw() {
    SpinWait spin;
    while (_InterlockedCompareExchange(&value, 1, 0) != 0)
      spin.wait();
    _mm_mfence();
  }
  void Unlock() throw() {
    _mm_mfence();
    _InterlockedExchange(&value, 0);
  }
};

struct BSNonReentrantAutoLock {
  BSNonReentrantSpinLock *pLock;
  BSNonReentrantAutoLock(BSNonReentrantSpinLock &lock) throw() : pLock(&lock) { pLock->Lock(); }
  ~BSNonReentrantAutoLock() throw() { pLock->Unlock(); }
};

template <int A, int B> class BSUntypedPointerHandle {
public:
  unsigned handle;
};

template <class T, class Handle> class BSPointerHandle {
public:
  Handle handle;
  BSPointerHandle(const BSPointerHandle &r) throw() : handle(r.handle) {}
  bool operator==(const BSPointerHandle &r) const throw() { return handle.handle == r.handle.handle; }
};

class TESObjectREFR;
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > RefHandle;

class TESObjectCELL {
public:
  char formData[0x14];
  unsigned formID;
  static void QueueAnimatedRefOperation(TESObjectREFR *apRef, bool abAdd);
};

class TESObjectREFR {
public:
  char refData[0xb8];
  TESObjectCELL *parentCell;
  RefHandle TESObjectREFR_GetHandle() throw();
};

template <class A, class B> struct BSTTuple {
  A first;
  B second;
  BSTTuple(const A &aFirst, B aSecond) throw() : first(aFirst), second(aSecond) {}
  bool operator==(const BSTTuple &r) const throw() { return first == r.first && second == r.second; }
};

struct BSTScatterTableDefaultKVStorage {};
template <class T> struct BSTScatterTableDefaultHashPolicy {};
template <class K, class V, class S> struct BSTScatterTableEntry {
  K key;
  V value;
  BSTScatterTableEntry *next;
};
template <class E> struct BSTScatterTableHeapAllocator {};
template <class K, class V, class S, class H, class A, int N> struct BSTScatterTableTraits {
  typedef K key_type;
  typedef V mapped_type;
  typedef BSTScatterTableEntry<K, V, S> entry_type;
};

extern void BSCRC32_GenerateCRC(unsigned &aiCRC, unsigned __int64 auiData, unsigned aInitialValue) throw();
extern void *BSTScatterTableKernel_GetNewEntry(void *self, void *apTable) throw();
extern void BSTScatterTableBase_Rehash(void *self) throw();

template <class Traits> class BSTScatterTableKernel {
public:
  typedef typename Traits::key_type Key;
  typedef typename Traits::mapped_type Value;
  typedef typename Traits::entry_type Entry;
  struct NoOpPreviousValueFunctor {};

  static unsigned Hash(const Key &key) throw() {
    unsigned hash;
    BSCRC32_GenerateCRC(hash, *reinterpret_cast<const unsigned __int64 *>(&key), 0);
    return hash;
  }
  template <class F> bool SetAt(Entry *apTable, unsigned auiHashValue, const Key &aKey, const Value &aValue, F &arPrev);

  unsigned flags, capacity, freeCount, lastFree;
  Entry *sentinel;
  void *allocator;
  Entry *entries;
};

template <class Traits>
template <class F>
bool BSTScatterTableKernel<Traits>::SetAt(Entry *apTable, unsigned auiHashValue, const Key &aKey, const Value &aValue, F &arPrev) {
  if (!apTable)
    return false;
  Entry *entry = &apTable[auiHashValue & (capacity - 1)];
  if (!entry->next) {
    entry->key = aKey;
    entry->value = aValue;
    entry->next = sentinel;
    --freeCount;
    return true;
  }
  Entry *probe = entry;
  do {
    if (probe->key == aKey) {
      probe->value = aValue;
      return true;
    }
    probe = probe->next;
  } while (probe != sentinel);
  Entry *freeEntry = static_cast<Entry *>(BSTScatterTableKernel_GetNewEntry(this, apTable));
  if (!freeEntry)
    return false;
  Entry *home = &apTable[Hash(entry->key) & (capacity - 1)];
  if (home == entry) {
    freeEntry->key = aKey;
    freeEntry->value = aValue;
    freeEntry->next = entry->next;
    entry->next = freeEntry;
  } else {
    while (home->next != entry)
      home = home->next;
    memcpy(freeEntry, entry, sizeof(Entry));
    home->next = freeEntry;
    entry->key = aKey;
    entry->value = aValue;
    entry->next = sentinel;
  }
  return true;
}

template <class Traits> class BSTHashMap : public BSTScatterTableKernel<Traits> {
public:
  typedef BSTScatterTableKernel<Traits> Kernel;
  typedef typename Kernel::Key Key;
  typedef typename Kernel::Value Value;
  typedef typename Kernel::Entry Entry;

  __forceinline Entry *Find(const Key &key) const throw() {
    unsigned hash = Kernel::Hash(key);
    Entry *found = 0;
    if (this->entries) {
      Entry *entry = this->entries + (hash & (this->capacity - 1));
      if (entry && entry->next) {
        do {
          if (entry->key == key) {
            found = entry;
            break;
          }
          entry = entry->next;
        } while (entry && entry != this->sentinel);
      }
    }
    return found;
  }
  __forceinline bool GetAt(const Key &key, Value &value) const throw() {
    Entry *entry = Find(key);
    bool valid = entry != 0;
    if (valid)
      value = entry->value;
    return valid;
  }
  __forceinline void SetAt(const Key &key, Value value) throw() {
    typename Kernel::NoOpPreviousValueFunctor prev;
    unsigned hash = Kernel::Hash(key);
    while (!Kernel::SetAt(this->entries, hash, key, value, prev))
      BSTScatterTableBase_Rehash(this);
  }
};

typedef BSTTuple<RefHandle, unsigned> MovingRefKey;
typedef BSTScatterTableTraits<MovingRefKey, unsigned, BSTScatterTableDefaultKVStorage,
                              BSTScatterTableDefaultHashPolicy<MovingRefKey>,
                              BSTScatterTableHeapAllocator<BSTScatterTableEntry<MovingRefKey, unsigned, BSTScatterTableDefaultKVStorage> >, 8>
    MovingRefTraits;

extern BSNonReentrantSpinLock DAT_1459d6e48;
extern BSTHashMap<MovingRefTraits> DAT_1436ea028;

// src: PC_PDB_2019 0x1403e1210 (the animated-ref bits of the shared queue; sibling 0x1403e14d0 queues moving refs)
void TESObjectCELL::QueueAnimatedRefOperation(TESObjectREFR *apRef, bool abAdd) {
  if (!apRef || !apRef->parentCell)
    return;
  BSNonReentrantAutoLock lock(DAT_1459d6e48);
  MovingRefKey op(apRef->TESObjectREFR_GetHandle(), apRef->parentCell->formID);
  unsigned refdata = 0;
  DAT_1436ea028.GetAt(op, refdata);
  if (abAdd)
    refdata = (refdata & ~2u) | 1;
  else
    refdata = (refdata & ~1u) | 2;
  DAT_1436ea028.SetAt(op, refdata);
}
}   // namespace f4m_1403e1210

// @f4 0x1403e13f0
// TESObjectCELL::PerformQueuedLoadedRefArrayOperations   tesobjectcell_reference.cpp:1993
namespace f4m_1403e1400 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);

struct AliasUpdateKey
{
    uint32_t referenceHandle;
    uint32_t questFormId;
};

struct Quest;

struct AliasUpdate
{
    AliasUpdateKey key;
    uint32_t flags;
    Quest* pendingQuest;
};

struct AliasManager {};

extern long DAT_1459d6e48; // lock for the pending alias updates
extern AliasUpdate* DAT_1436ea048;
extern uint32_t DAT_1436ea02c; // pending update count
extern uint32_t DAT_1436ea030;
extern uint32_t DAT_1436ea034;

void lambda_929c5b2e_op_call(AliasManager* manager, const AliasUpdateKey* key, uint32_t flags);

void TESObjectCELL_PerformQueuedLoadedRefArrayOperations()
{
    uint32_t spins = 0;
    while (_InterlockedCompareExchange(&DAT_1459d6e48, 1, 0) != 0)
    {
        if (spins < 10000)
        {
            ++spins;
            Sleep(0);
        }
        else
        {
            Sleep(1);
        }
    }
    _mm_mfence();

    AliasUpdate* update = DAT_1436ea048;
    if (update)
    {
        uint32_t remaining = DAT_1436ea02c;
        while (remaining)
        {
            --remaining;
            if (update->pendingQuest)
            {
                AliasManager manager;
                AliasUpdateKey key = { update->key.referenceHandle, update->key.questFormId };
                lambda_929c5b2e_op_call(&manager, &key, update->flags);
                update->pendingQuest = 0;
            }
            ++update;
        }
    }
    else
    {
        DAT_1436ea02c = 0;
    }
    DAT_1436ea030 = DAT_1436ea02c;
    DAT_1436ea034 = DAT_1436ea02c;

    _mm_mfence();
    _InterlockedExchange(&DAT_1459d6e48, 0);
}
}   // namespace f4m_1403e1400

// @f4 0x1403e14c0
// TESObjectCELL::QueueMovingRefOperation   tesobjectcell_reference.cpp:1970
namespace f4m_1403e14d0 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long);

struct SpinWait {
  unsigned count;
  SpinWait() throw() : count(0) {}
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
  volatile long value;
  void Lock() throw() {
    SpinWait spin;
    while (_InterlockedCompareExchange(&value, 1, 0) != 0)
      spin.wait();
    _mm_mfence();
  }
  void Unlock() throw() {
    _mm_mfence();
    _InterlockedExchange(&value, 0);
  }
};

struct BSNonReentrantAutoLock {
  BSNonReentrantSpinLock *pLock;
  BSNonReentrantAutoLock(BSNonReentrantSpinLock &lock) throw() : pLock(&lock) { pLock->Lock(); }
  ~BSNonReentrantAutoLock() throw() { pLock->Unlock(); }
};

template <int A, int B> class BSUntypedPointerHandle {
public:
  unsigned handle;
};

template <class T, class Handle> class BSPointerHandle {
public:
  Handle handle;
  BSPointerHandle(const BSPointerHandle &r) throw() : handle(r.handle) {}
  bool operator==(const BSPointerHandle &r) const throw() { return handle.handle == r.handle.handle; }
};

class TESObjectREFR;
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > RefHandle;

class TESObjectCELL {
public:
  char formData[0x14];
  unsigned formID;
  static void QueueMovingRefOperation(TESObjectREFR *apRef, bool abAdd);
};

class TESObjectREFR {
public:
  char refData[0xb8];
  TESObjectCELL *parentCell;
  RefHandle TESObjectREFR_GetHandle() throw();
};

template <class A, class B> struct BSTTuple {
  A first;
  B second;
  BSTTuple(const A &aFirst, B aSecond) throw() : first(aFirst), second(aSecond) {}
  bool operator==(const BSTTuple &r) const throw() { return first == r.first && second == r.second; }
};

struct BSTScatterTableDefaultKVStorage {};
template <class T> struct BSTScatterTableDefaultHashPolicy {};
template <class K, class V, class S> struct BSTScatterTableEntry {
  K key;
  V value;
  BSTScatterTableEntry *next;
};
template <class E> struct BSTScatterTableHeapAllocator {};
template <class K, class V, class S, class H, class A, int N> struct BSTScatterTableTraits {
  typedef K key_type;
  typedef V mapped_type;
  typedef BSTScatterTableEntry<K, V, S> entry_type;
};

extern void BSCRC32_GenerateCRC(unsigned &aiCRC, unsigned __int64 auiData, unsigned aInitialValue) throw();
extern void *BSTScatterTableKernel_GetNewEntry(void *self, void *apTable) throw();
extern void BSTScatterTableBase_Rehash(void *self) throw();

template <class Traits> class BSTScatterTableKernel {
public:
  typedef typename Traits::key_type Key;
  typedef typename Traits::mapped_type Value;
  typedef typename Traits::entry_type Entry;
  struct NoOpPreviousValueFunctor {};

  static unsigned Hash(const Key &key) throw() {
    unsigned hash;
    BSCRC32_GenerateCRC(hash, *reinterpret_cast<const unsigned __int64 *>(&key), 0);
    return hash;
  }
  template <class F> bool SetAt(Entry *apTable, unsigned auiHashValue, const Key &aKey, const Value &aValue, F &arPrev);

  unsigned flags, capacity, freeCount, lastFree;
  Entry *sentinel;
  void *allocator;
  Entry *entries;
};

template <class Traits>
template <class F>
bool BSTScatterTableKernel<Traits>::SetAt(Entry *apTable, unsigned auiHashValue, const Key &aKey, const Value &aValue, F &arPrev) {
  if (!apTable)
    return false;
  Entry *entry = &apTable[auiHashValue & (capacity - 1)];
  if (!entry->next) {
    entry->key = aKey;
    entry->value = aValue;
    entry->next = sentinel;
    --freeCount;
    return true;
  }
  Entry *probe = entry;
  do {
    if (probe->key == aKey) {
      probe->value = aValue;
      return true;
    }
    probe = probe->next;
  } while (probe != sentinel);
  Entry *freeEntry = static_cast<Entry *>(BSTScatterTableKernel_GetNewEntry(this, apTable));
  if (!freeEntry)
    return false;
  Entry *home = &apTable[Hash(entry->key) & (capacity - 1)];
  if (home == entry) {
    freeEntry->key = aKey;
    freeEntry->value = aValue;
    freeEntry->next = entry->next;
    entry->next = freeEntry;
  } else {
    while (home->next != entry)
      home = home->next;
    memcpy(freeEntry, entry, sizeof(Entry));
    home->next = freeEntry;
    entry->key = aKey;
    entry->value = aValue;
    entry->next = sentinel;
  }
  return true;
}

template <class Traits> class BSTHashMap : public BSTScatterTableKernel<Traits> {
public:
  typedef BSTScatterTableKernel<Traits> Kernel;
  typedef typename Kernel::Key Key;
  typedef typename Kernel::Value Value;
  typedef typename Kernel::Entry Entry;

  __forceinline Entry *Find(const Key &key) const throw() {
    unsigned hash = Kernel::Hash(key);
    Entry *found = 0;
    if (this->entries) {
      Entry *entry = this->entries + (hash & (this->capacity - 1));
      if (entry && entry->next) {
        do {
          if (entry->key == key) {
            found = entry;
            break;
          }
          entry = entry->next;
        } while (entry && entry != this->sentinel);
      }
    }
    return found;
  }
  __forceinline bool GetAt(const Key &key, Value &value) const throw() {
    Entry *entry = Find(key);
    bool valid = entry != 0;
    if (valid)
      value = entry->value;
    return valid;
  }
  __forceinline void SetAt(const Key &key, Value value) throw() {
    typename Kernel::NoOpPreviousValueFunctor prev;
    unsigned hash = Kernel::Hash(key);
    while (!Kernel::SetAt(this->entries, hash, key, value, prev))
      BSTScatterTableBase_Rehash(this);
  }
};

typedef BSTTuple<RefHandle, unsigned> MovingRefKey;
typedef BSTScatterTableTraits<MovingRefKey, unsigned, BSTScatterTableDefaultKVStorage,
                              BSTScatterTableDefaultHashPolicy<MovingRefKey>,
                              BSTScatterTableHeapAllocator<BSTScatterTableEntry<MovingRefKey, unsigned, BSTScatterTableDefaultKVStorage> >, 8>
    MovingRefTraits;

extern BSNonReentrantSpinLock DAT_1459d6e48;
extern BSTHashMap<MovingRefTraits> DAT_1436ea028;

// src: PC_PDB_2019 0x1403e14d0
void TESObjectCELL::QueueMovingRefOperation(TESObjectREFR *apRef, bool abAdd) {
  if (!apRef || !apRef->parentCell)
    return;
  BSNonReentrantAutoLock lock(DAT_1459d6e48);
  MovingRefKey op(apRef->TESObjectREFR_GetHandle(), apRef->parentCell->formID);
  unsigned refdata = 0;
  DAT_1436ea028.GetAt(op, refdata);
  if (abAdd)
    refdata = (refdata & ~8u) | 4;
  else
    refdata = (refdata & ~4u) | 8;
  DAT_1436ea028.SetAt(op, refdata);
}
}   // namespace f4m_1403e14d0

// @f4 0x1403e16b0
// TESObjectCELL::AddAnimatedRef   tesobjectcell_reference.cpp:2064
namespace f4m_1403e16c0 {
extern __declspec(thread) uint32_t etMemContextS;

struct ContextSlot {
    uint32_t old;
    explicit ContextSlot(uint32_t context) : old(etMemContextS) { etMemContextS = context; }
    void Restore() { etMemContextS = old; }
};

struct Ref {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v40();
    virtual void v41();
    virtual void v42();
    virtual void v43();
    virtual void v44();
    virtual void v45();
    virtual void v46();
    virtual void v47();
    virtual void v48();
    virtual void v49();
    virtual void v50();
    virtual void v51();
    virtual void v52();
    virtual void v53();
    virtual void v54();
    virtual void v55();
    virtual void v56();
    virtual void v57();
    virtual void v58();
    virtual void v59();
    virtual void v60();
    virtual void v61();
    virtual void v62();
    virtual void v63();
    virtual void v64();
    virtual void v65();
    virtual void v66();
    virtual void v67();
    virtual void v68();
    virtual void v69();
    virtual void v70();
    virtual void v71();
    virtual void v72();
    virtual void v73();
    virtual void v74();
    virtual void v75();
    virtual void v76();
    virtual void v77();
    virtual void v78();
    virtual void v79();
    virtual void v80();
    virtual void v81();
    virtual void v82();
    virtual void v83();
    virtual void v84();
    virtual void v85();
    virtual void v86();
    virtual void v87();
    virtual void v88();
    virtual void v89();
    virtual void v90();
    virtual void v91();
    virtual void v92();
    virtual void v93();
    virtual void v94();
    virtual void v95();
    virtual void v96();
    virtual void v97();
    virtual void v98();
    virtual void v99();
    virtual void v100();
    virtual void v101();
    virtual void v102();
    virtual void v103();
    virtual void v104();
    virtual void v105();
    virtual void v106();
    virtual void v107();
    virtual void v108();
    virtual void v109();
    virtual void v110();
    virtual void v111();
    virtual void v112();
    virtual void v113();
    virtual void v114();
    virtual void v115();
    virtual void v116();
    virtual void v117();
    virtual void v118();
    virtual void v119();
    virtual void v120();
    virtual void v121();
    virtual void v122();
    virtual void v123();
    virtual void v124();
    virtual void v125();
    virtual void v126();
    virtual void v127();
    virtual void v128();
    virtual void v129();
    virtual void v130();
    virtual void v131();
    virtual void v132();
    virtual void v133();
    virtual void v134();
    virtual void v135();
    virtual void v136();
    virtual void v137();
    virtual void v138();
    virtual void v139();
    virtual void* v140();
};

struct Inner {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void* v4();
};

struct Target {
    uint64_t pad[0x1a];
    uint8_t* data;
};

struct Key {
    uint32_t value;
    uint32_t extra;
};

Key* TESObjectREFR_GetHandle(Ref* obj, void* out);
void AddUnique_f(void* table, const Key* key);

void TESObjectCELL_AddAnimatedRef(Target* self, Ref* apRef)
{
    ContextSlot context(0x67);
    if (self->data && apRef) {
        Inner* first = (Inner*)apRef->v140();
        if (first) {
            Key key;
            uint32_t handle = TESObjectREFR_GetHandle(apRef, &key)->value;
            key.extra = 0;
            key.value = handle;
            Inner* other = (Inner*)apRef->v140();
            void* obj = other->v4();
            if (obj) {
                AddUnique_f(self->data + 0xf0, &key);
            }
        }
    }
    context.Restore();
}
}   // namespace f4m_1403e16c0

// @f4 0x1403e18d0
// TESObjectCELL::KillRefVelocities   tesobjectcell_reference.cpp:2136
namespace f4m_1403e18e0 {
struct Object;
struct Object2;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf40();
    virtual void vf41();
    virtual void vf42();
    virtual void vf43();
    virtual void vf44();
    virtual void vf45();
    virtual void vf46();
    virtual void vf47();
    virtual void vf48();
    virtual void vf49();
    virtual void vf50();
    virtual void vf51();
    virtual void vf52();
    virtual void vf53();
    virtual void vf54();
    virtual void vf55();
    virtual void vf56();
    virtual void vf57();
    virtual void vf58();
    virtual void vf59();
    virtual void vf60();
    virtual void vf61();
    virtual void vf62();
    virtual void vf63();
    virtual void vf64();
    virtual void vf65();
    virtual void vf66();
    virtual void vf67();
    virtual void vf68();
    virtual void vf69();
    virtual void vf70();
    virtual void vf71();
    virtual void vf72();
    virtual void vf73();
    virtual void vf74();
    virtual void vf75();
    virtual void vf76();
    virtual void vf77();
    virtual void vf78();
    virtual void vf79();
    virtual void vf80();
    virtual void vf81();
    virtual void vf82();
    virtual void vf83();
    virtual void vf84();
    virtual void vf85();
    virtual void vf86();
    virtual void vf87();
    virtual void vf88();
    virtual void vf89();
    virtual void vf90();
    virtual void vf91();
    virtual void vf92();
    virtual void vf93();
    virtual void vf94();
    virtual void vf95();
    virtual void vf96();
    virtual void vf97();
    virtual void vf98();
    virtual void vf99();
    virtual void vf100();
    virtual void vf101();
    virtual void vf102();
    virtual void vf103();
    virtual void vf104();
    virtual void vf105();
    virtual void vf106();
    virtual void vf107();
    virtual void vf108();
    virtual void vf109();
    virtual void vf110();
    virtual void vf111();
    virtual void vf112();
    virtual void vf113();
    virtual void vf114();
    virtual void vf115();
    virtual void vf116();
    virtual void vf117();
    virtual void vf118();
    virtual void vf119();
    virtual void vf120();
    virtual void vf121();
    virtual void vf122();
    virtual void vf123();
    virtual void vf124();
    virtual void vf125();
    virtual void vf126();
    virtual void vf127();
    virtual void vf128();
    virtual void vf129();
    virtual void vf130();
    virtual void vf131();
    virtual void vf132();
    virtual void vf133();
    virtual void vf134();
    virtual void vf135();
    virtual void vf136();
    virtual void vf137();
    virtual void vf138();
    virtual void vf139();
    virtual void* vf140();
    uint8_t pad8[0xe8];
    void* mf0; // +0xf0
};

struct Object2
{
    uint8_t pad0[0x60];
    void* m60; // +0x60
};

struct StackObj30
{
    void* m0; // +0x0
    void* m8; // +0x8
};

struct StackObj20
{
    void* m0; // +0x0
    int m8; // +0x8
};

extern __declspec(thread) unsigned char bhkAutoWorldMark_UseEmptyMarks;
Object2* TESObjectCELL_GetbhkWorld(void*);
void* BSVisit_TraverseScenegraphNPCollision(void*, void*);
void* hknpBSWorld_markForWrite(void*);
void* hknpBSWorld_unmarkForWrite(void*);
void* hknpBSWorld_unmarkForRead(void*);

void TESObjectCELL_KillRefVelocities(void* apThis, Object* arRef)
{
    StackObj20 tmp;
    StackObj30 tmp2;
    void* value10;
    Object2* result;
    Object2* result2;
    void* result3;
    void* result4;
    void* result5;
    void* result6;
    void* result7;
    value10 = apThis;
    if (arRef->mf0 != 0)
    {
        result = (Object2*)TESObjectCELL_GetbhkWorld(apThis);
        void* value4;
        if (result != 0)
        {
            result2 = (Object2*)TESObjectCELL_GetbhkWorld(apThis);
            value4 = result2->m60;
        }
        else
        {
            value4 = 0;
        }
        tmp.m0 = value4;
        tmp.m8 = 1;
        if (bhkAutoWorldMark_UseEmptyMarks == 0)
        {
            if (value4 == 0)
            {
                goto L_83;
            }
            result3 = hknpBSWorld_markForWrite(value4);
        }
        else
        {
            tmp.m0 = 0;
            tmp.m8 = 2;
        }
        L_83: ;
        tmp2.m8 = value4;
        tmp2.m0 = &tmp;
        result4 = arRef->vf140();
        result5 = BSVisit_TraverseScenegraphNPCollision(result4, &tmp2);
        if (tmp.m0 != 0)
        {
            if (tmp.m8 == 0)
            {
                result6 = hknpBSWorld_unmarkForRead(tmp.m0);
                return;
            }
            result7 = hknpBSWorld_unmarkForWrite(tmp.m0);
        }
        value10 = value4;
    }
}
}   // namespace f4m_1403e18e0

// @f4 0x1403e1e70
// TESObjectCELL::AddSkyActorRef   tesobjectcell_reference.cpp:2262
namespace f4m_1403e1e80 {
struct ObjectReference;

struct ObjectHandle
{
    uint32_t value;
};

struct HandleArray
{
    ObjectHandle* entries;
    uint32_t capacity;
    uint32_t reserved0c;
    uint32_t count;
};

struct ReferenceSet
{
    uint64_t reserved00;
    uint64_t reserved08;
    uint64_t reserved10;
    uint64_t reserved18;
    uint64_t reserved20;
    uint64_t reserved28;
    uint64_t reserved30;
    uint64_t reserved38;
    uint64_t reserved40;
    uint64_t reserved48;
    uint64_t reserved50;
    uint64_t reserved58;
    uint64_t reserved60;
    uint64_t reserved68;
    uint64_t reserved70;
    uint64_t reserved78;
    uint64_t reserved80;
    uint64_t reserved88;
    uint64_t reserved90;
    uint64_t reserved98;
    uint64_t reserveda0;
    uint64_t reserveda8;
    uint64_t reservedb0;
    uint64_t reservedb8;
    uint64_t reservedc0;
    uint64_t reservedc8;
    uint64_t reservedd0;
    uint64_t reservedd8;
    uint64_t reservede0;
    uint64_t reservede8;
    uint64_t reservedf0;
    uint64_t reservedf8;
    uint64_t reserved100;
    uint64_t reserved108;
    uint64_t reserved110;
    uint64_t reserved118;
    uint64_t reserved120;
    uint64_t reserved128;
    uint64_t reserved130;
    uint64_t reserved138;
    uint64_t reserved140;
    uint64_t reserved148;
    HandleArray handles;
};

struct ReferenceTracker
{
    uint64_t reserved00;
    uint64_t reserved08;
    uint64_t reserved10;
    uint64_t reserved18;
    uint64_t reserved20;
    uint64_t reserved28;
    uint64_t reserved30;
    uint64_t reserved38;
    uint64_t reserved40;
    uint64_t reserved48;
    uint64_t reserved50;
    uint64_t reserved58;
    uint64_t reserved60;
    uint64_t reserved68;
    uint64_t reserved70;
    uint64_t reserved78;
    uint64_t reserved80;
    uint64_t reserved88;
    uint64_t reserved90;
    uint64_t reserved98;
    uint64_t reserveda0;
    uint64_t reserveda8;
    uint64_t reservedb0;
    uint64_t reservedb8;
    uint32_t lockOwner;
    uint32_t lockDepth;
    uint64_t reservedc8;
    ReferenceSet* set;
};

extern __declspec(thread) int32_t etMemContextS;

void TESObjectCELL_CellRefLockEnter(ReferenceTracker* tracker);
void TESObjectCELL_CellRefLockLeave(ReferenceTracker* tracker);
ObjectHandle* TESObjectREFR_GetHandle(ObjectReference* reference, ObjectHandle* handle);

uint32_t AddUnique_2(HandleArray* handles, const ObjectHandle* handle);

struct AllocationContext
{
    int32_t previous;

    void Enter(int32_t context)
    {
        previous = etMemContextS;
        etMemContextS = context;
    }

    void Leave() { etMemContextS = previous; }
};

void TESObjectCELL_AddSkyActorRef(ReferenceTracker* tracker, ObjectReference* reference)
{
    AllocationContext scope;
    scope.Enter(0x67);
    if (tracker->set && reference)
    {
        TESObjectCELL_CellRefLockEnter(tracker);
        ObjectHandle handle;
        ObjectHandle* newHandle = TESObjectREFR_GetHandle(reference, &handle);
        AddUnique_2(&tracker->set->handles, newHandle);
        TESObjectCELL_CellRefLockLeave(tracker);
    }
    scope.Leave();
}
}   // namespace f4m_1403e1e80

// @f4 0x1403e1f10
// TESObjectCELL::RemoveSkyActorRef   tesobjectcell_reference.cpp:2276
namespace f4m_1403e1f20 {
struct ObjectReference;
struct ReferenceSet;

extern __declspec(thread) int32_t etMemContextS; // current allocation context of this thread

// Remembers the thread's allocation context while another one is active.
struct AllocationContextScope
{
    int32_t previous;

    void Enter(int32_t context)
    {
        previous = etMemContextS;
        etMemContextS = context;
    }
    void Leave() { etMemContextS = previous; }
};

struct ProcessData
{
    uint8_t reserved000[0x150];
    ReferenceSet* trackedReferences;
};

const uint32_t* TESObjectREFR_GetHandle(ObjectReference* reference, uint32_t* handle);
void RemoveFirstEqual_f(ReferenceSet** set, const uint32_t* handle);

struct ReferenceOwner
{
    uint8_t reserved000[0xd0];
    ProcessData* process;

    void TESObjectCELL_CellRefLockEnter();
    void TESObjectCELL_CellRefLockLeave();
    void TESObjectCELL_RemoveSkyActorRef(ObjectReference* reference);
};

// Adds the reference's handle to the tracked set of the process data, under the owner's lock.
void ReferenceOwner::TESObjectCELL_RemoveSkyActorRef(ObjectReference* reference)
{
    AllocationContextScope scope;
    scope.Enter(0x67);
    if (process && reference)
    {
        TESObjectCELL_CellRefLockEnter();
        uint32_t handle;
        RemoveFirstEqual_f(&process->trackedReferences, TESObjectREFR_GetHandle(reference, &handle));
        TESObjectCELL_CellRefLockLeave();
    }
    scope.Leave();
}
}   // namespace f4m_1403e1f20

// @f4 0x1403e2210
// TESObjectCELL::RemoveFlightAvoidArea   tesobjectcell_reference.cpp:2335
namespace f4m_1403e2220 {
extern "C" {
    extern void RemoveFirstEqual_f(void* rcx);
}

extern "C" void TESObjectCELL_RemoveFlightAvoidArea(void* rcx)
{
    void* unk_d0 = *(void**)((uint8_t*)rcx + 0xD0);

    if (unk_d0 != nullptr)
    {
        void* adjusted_ptr = (uint8_t*)unk_d0 + 0x168;
        RemoveFirstEqual_f(adjusted_ptr);
    }
}
}   // namespace f4m_1403e2220

// @f4 0x1403e23f0
// TESObjectCELL::AddDecalRef   tesobjectcell_reference.cpp:2718
namespace f4m_1403e2400 {
// src: PC_PDB_2019 0x1403e2400

extern "C" __declspec(thread) unsigned int etMemContextS;

struct NiRefObject {
    volatile long m_refCount;
    virtual void ReleaseRef();
    virtual void DecRef();
};

class TESObjectREFR {
public:
    void** m_vtable;
};
struct PrefHolder {
    TESObjectREFR* p;
    operator TESObjectREFR*() const { return p; }
    TESObjectREFR* operator->() const { return p; }
};
class HandleManager;

template <unsigned int IndexBits, unsigned int GenerationBits>
class BSUntypedPointerHandle {
public:
    unsigned int m_handle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {
public:
    BSPointerHandle(BSPointerHandle const&);
};

template <class T>
class NiPointer {
public:
    T* m_pObject;
    NiPointer() throw() : m_pObject(0) {}
    operator T*() const { return m_pObject; }
    ~NiPointer() throw() {}
};

static inline void releaseRefr(TESObjectREFR* p) throw() {
    NiRefObject* rc = (NiRefObject*)((char*)p + 0x20);
    long old = _InterlockedExchangeAdd(&rc->m_refCount, -1);
    if (((old - 1) & 0x3ff) == 0)
        rc->DecRef();
}

template <class T, class M = HandleManager>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(
        BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle,
        NiPointer<T>& aOut) throw();
};

class TESObjectCELL {
public:
    char pad0[0xd0];
    struct LoadedCellData* m_pLoadedData;
    bool AddDecalRef(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahRef) throw();
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
};

struct LoadedCellData {
    char pad0[0x138];
    BSTArray<uint32_t, BSTArrayHeapAllocator> ReferencesA;
};

struct AutoAllocContext {
    unsigned int prev;
    explicit AutoAllocContext(unsigned int value) : prev(etMemContextS) {
        etMemContextS = value;
    }
    ~AutoAllocContext() { etMemContextS = prev; }
};

bool TESObjectCELL::AddDecalRef(
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahRef)
{
    AutoAllocContext context(0x67);
    NiPointer<TESObjectREFR> spref;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(ahRef, spref);
    PrefHolder pref = { spref.m_pObject };

    bool result;
    if (m_pLoadedData && pref.p &&
        ((void* (__thiscall *)(TESObjectREFR*))pref.p->m_vtable[140])(pref.p)) {
        result = true;
        BSTArray<uint32_t, BSTArrayHeapAllocator>* refs = &m_pLoadedData->ReferencesA;
        BSTArrayBase* pbase = (BSTArrayBase*)((char*)refs + 0x10);
        uint32_t cap = refs->capacity;
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor((BSTArrayHeapAllocator*)refs);
        uint32_t index = pbase->AddUninitialized(functor, cap, 4);
        if (index != (uint32_t)-1) {
            uint32_t* p = (uint32_t*)refs->data + index;
            if (p) *p = ahRef.m_handle;
        }
    } else result = false;
    if (pref.p) releaseRefr(pref.p);
    return result;
}
}   // namespace f4m_1403e2400

// @f4 0x1403e2510
// TESObjectCELL::RemoveDecalRef   tesobjectcell_reference.cpp:2732
namespace f4m_1403e2520 {
extern __declspec(thread) int32_t etMemContextS;

struct MemoryContextScope
{
    int32_t previousContext;

    void Enter(int32_t aiContext)
    {
        previousContext = etMemContextS;
        etMemContextS = aiContext;
    }

    void Leave()
    {
        etMemContextS = previousContext;
    }
};

template <int Bits, int Gen>
class BSUntypedPointerHandle
{
public:
    uint32_t m_handle;
};

class TESObjectREFR;

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& arOther)
    {
        this->m_handle = arOther.m_handle;
    }

    bool operator==(const BSPointerHandle& arOther) const
    {
        return this->m_handle == arOther.m_handle;
    }
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    T* QData() { return static_cast<T*>(this->data); }
    const T* QData() const { return static_cast<const T*>(this->data); }

    uint32_t Find(const T& arItem) const
    {
        uint32_t uiCount = this->size;
        uint32_t uiFound = 0xFFFFFFFF;
        for (uint32_t i = 0; i < uiCount && uiFound == 0xFFFFFFFF; ++i)
        {
            if (QData()[i] == arItem)
            {
                uiFound = i;
            }
        }
        return uiFound;
    }

    void RemoveFast(uint32_t auiIndex)
    {
        uint32_t uiTrailing = this->size - auiIndex - 1;
        uint32_t uiMoveCount = uiTrailing < 1 ? uiTrailing : 1;
        this->MoveItems(QData(), auiIndex, this->size - uiMoveCount, uiMoveCount, sizeof(T));
        --this->size;
    }
};

struct LOADED_CELL_DATA
{
    uint64_t cellDataHeader[0x138 / 8];
    BSTArray<BSPointerHandle<TESObjectREFR>, BSTArrayHeapAllocator> DecalRefsA;
};

class TESObjectCELL
{
public:
    uint64_t cellHeader[0xd0 / 8];
    LOADED_CELL_DATA* pLoadedData;

    void RemoveDecalRef(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahRef);
};

// src: PC_PDB_2019 0x1403e2520
void TESObjectCELL::RemoveDecalRef(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahRef)
{
    MemoryContextScope contextScope;
    contextScope.Enter(0x67);
    if (pLoadedData)
    {
        uint32_t uiIndex = pLoadedData->DecalRefsA.Find(ahRef);
        if (uiIndex != 0xFFFFFFFF)
        {
            pLoadedData->DecalRefsA.RemoveFast(uiIndex);
        }
    }
    contextScope.Leave();
}
}   // namespace f4m_1403e2520

// @f4 0x1403e25f0
// TESObjectCELL::UpdateAllDecals   tesobjectcell_reference.cpp:2745
namespace f4m_1403e2600 {
uint64_t TESObjectCELL_ForEachDecalRef(uint64_t, uint64_t);
uint64_t TESObjectCELL_IDecalRefFunctor_dtor(uint64_t);

extern unsigned char DAT_142c876b8[];

uint64_t TESObjectCELL_UpdateAllDecals(uint64_t arg1)
{
    uint64_t outputValue1;
    outputValue1 = reinterpret_cast<uintptr_t>(DAT_142c876b8);
    TESObjectCELL_ForEachDecalRef(arg1, reinterpret_cast<uintptr_t>(&outputValue1));
    const uint64_t callResult2 = TESObjectCELL_IDecalRefFunctor_dtor(reinterpret_cast<uintptr_t>(&outputValue1));
    return callResult2;
}
}   // namespace f4m_1403e2600

// @f4 0x1403e2620
// TESObjectCELL::ApplyAllDecals   tesobjectcell_reference.cpp:2752
namespace f4m_1403e2630 {
struct TESObjectCELL;

struct DecalReferenceFunctor
{
    const void** vtable;
};

extern const void* DAT_142c876d0[];
extern bool bhkWorld_bPickCountOverride;

void bhkWorld_SetPickCountOverride(bool enabled);
void TESObjectCELL_ForEachDecalRef(TESObjectCELL* cell, DecalReferenceFunctor* visitor);
void TESObjectCELL_IDecalRefFunctor_dtor(DecalReferenceFunctor* visitor);

void TESObjectCELL_ApplyAllDecals(TESObjectCELL* cell)
{
    const bool previous = bhkWorld_bPickCountOverride;
    bhkWorld_SetPickCountOverride(true);

    DecalReferenceFunctor applyAllDecals = { DAT_142c876d0 };
    TESObjectCELL_ForEachDecalRef(cell, &applyAllDecals);

    bhkWorld_SetPickCountOverride(previous);
    TESObjectCELL_IDecalRefFunctor_dtor(&applyAllDecals);
}
}   // namespace f4m_1403e2630

// @f4 0x1403e2680
// TESObjectCELL::GetWaterRefList   tesobjectcell_reference.cpp:2390
namespace f4m_1403e2690 {
// src: reasoned name
struct Member {
    char unknown000[1];
};

// The part's member at +0x1a8.  src: reasoned name
struct Part {
    char unknown000[0x1a8];
    Member member;
};

// An object with an optional part at +0xd0.  src: reasoned name
struct Owner {
    char unknown000[0xd0];
    Part* part;

    Member* TESObjectCELL_GetWaterRefList() const;
};

// The part's member, or the default when there is no part.
Member* Owner::TESObjectCELL_GetWaterRefList() const
{
    return part ? &part->member : 0;
}
}   // namespace f4m_1403e2690

// @f4 0x1403e3260
// TESObjectCELL::GetFirstRefr   tesobjectcell_reference.cpp:734
namespace f4m_1403e3270 {
struct TargetStruct
{
    uint8_t unk00[0x70];
    void* vtable;
    uint8_t unk78[8];
    uint32_t unk80;
};

extern "C" void* TESObjectCELL_GetFirstRefr(TargetStruct* self)
{
    if (self->unk80 > 0)
    {
        void** vtable_ptr = (void**)self->vtable;
        return vtable_ptr[0];
    }

    return nullptr;
}
}   // namespace f4m_1403e3270

// @f4 0x1403e3280
// TESObjectCELL::GetFirstRefr   tesobjectcell_reference.cpp:751
namespace f4m_1403e3290 {
extern unsigned char DAT_1436cb140[], DAT_1436cece0[];
extern "C" void* TESForm_GetFormByEditorID(const void*);
extern "C" void* TESObjectCELL_GetFirstRefr_2(void*, void*, bool);
void* TESObjectCELL_GetFirstRefr_3(void* self, const char* id, bool skipDeleted) {

    void* form = TESForm_GetFormByEditorID(id);
    void* obj = __RTDynamicCast(form, 0, DAT_1436cb140, DAT_1436cece0, 0);
    if (!obj) return 0;
    return TESObjectCELL_GetFirstRefr_2(self, obj, skipDeleted);
}
}   // namespace f4m_1403e3290

// @f4 0x1403e33f0
// TESObjectCELL::GetFirstRefrType   tesobjectcell_reference.cpp:807
namespace f4m_1403e3400 {
struct Form
{
    const void* vtable;
    void* sourceFiles;
    uint32_t flags;
    uint32_t formId;
    uint16_t inGameFlags;
    uint8_t type;
};

struct ReferenceHandle
{
    virtual ~ReferenceHandle();
    virtual void DeleteThis();

    long references;

    void Retain()
    {
        _InterlockedIncrement(&references);
    }

    void Release()
    {
        const long countMask = 0x3ff;
        if (((_InterlockedExchangeAdd(&references, -1) - 1) & countMask) == 0)
            DeleteThis();
    }
};

struct ObjectReference
{
    Form form;
    ReferenceHandle handle;
    uint64_t referenceStorage30;
    uint64_t referenceStorage38;
    uint64_t referenceStorage40;
    uint64_t referenceStorage48;
    uint64_t referenceStorage50;
    uint64_t referenceStorage58;
    uint64_t referenceStorage60;
    uint64_t referenceStorage68;
    uint64_t referenceStorage70;
    uint64_t referenceStorage78;
    uint64_t referenceStorage80;
    uint64_t referenceStorage88;
    uint64_t referenceStorage90;
    uint64_t referenceStorage98;
    uint64_t referenceStorageA0;
    uint64_t referenceStorageA8;
    uint64_t referenceStorageB0;
    uint64_t referenceStorageB8;
    uint64_t referenceStorageC0;
    uint64_t referenceStorageC8;
    uint64_t referenceStorageD0;
    uint64_t referenceStorageD8;
    Form* baseForm;

    bool IsDeleted() const
    {
        return (static_cast<uint8_t>(form.flags >> 5) & uint8_t(1)) != 0;
    }
};

struct ObjectReferencePtr
{
    ObjectReference* reference;

    void Retain(ObjectReference* object)
    {
        if (object)
            object->handle.Retain();
        reference = object;
    }

    void Release()
    {
        if (reference)
            reference->handle.Release();
    }
};

struct ReferenceCollection
{
    uint64_t collectionStorage00;
    uint64_t collectionStorage08;
    uint64_t collectionStorage10;
    uint64_t collectionStorage18;
    uint64_t collectionStorage20;
    uint64_t collectionStorage28;
    uint64_t collectionStorage30;
    uint64_t collectionStorage38;
    uint64_t collectionStorage40;
    uint64_t collectionStorage48;
    uint64_t collectionStorage50;
    uint64_t collectionStorage58;
    uint64_t collectionStorage60;
    uint64_t collectionStorage68;
    ObjectReferencePtr* references;
    uint32_t capacity;
    uint32_t allocationState;
    int32_t count;
};

void TESObjectCELL_CellRefLockEnter(ReferenceCollection* collection);
void TESObjectCELL_CellRefLockLeave(ReferenceCollection* collection);

ObjectReference* TESObjectCELL_GetFirstRefrType(ReferenceCollection* collection, uint8_t type, bool skipDeleted)
{
    TESObjectCELL_CellRefLockEnter(collection);
    ObjectReferencePtr result = {nullptr};
    for (ptrdiff_t index = collection->count - 1; index >= 0 && !result.reference; --index)
    {
        ObjectReferencePtr entry = collection->references[index];
        ObjectReference* reference = entry.reference;
        if (reference)
        {
            reference->handle.Retain();
            const Form* baseForm = reference->baseForm;
            if (baseForm && (!skipDeleted || !reference->IsDeleted()) && baseForm->type == type)
                result.Retain(reference);
            entry.Release();
        }
    }
    TESObjectCELL_CellRefLockLeave(collection);
    ObjectReference* reference = result.reference;
    result.Release();
    return reference;
}
}   // namespace f4m_1403e3400

// @f4 0x1403e34f0
// TESObjectCELL::RemoveDuplicateReferences   tesobjectcell_reference.cpp:2692
namespace f4m_1403e3500 {
struct RefCountBlock_1403e3500 {
    virtual void unk00();
    virtual void unk08();
    long refCount;              
};

struct Object_1403e3500 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    RefCountBlock_1403e3500 refBlock;   
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    Object_1403e3500** array;   
    uint64_t unk78;
    uint32_t count;             
    uint32_t unk84;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    uint64_t unkb8;
    uint64_t unkc0;
    uint64_t unkc8;
    uint64_t unkd0;
    uint64_t unkd8;
    void* typeInfo;             
    uint64_t unke8;
    uint64_t unkf0;
    uint64_t unkf8;
    void* unk100;
};

struct TypeInfo_1403e3500 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint8_t unk18;
    uint8_t unk19;
    uint8_t unk1a;
};

extern void* pDoorMarker;
extern void* pTravelMarker;
extern void* pSplineEndpointMarker;

void TESObjectCELL_CellRefLockEnter(Object_1403e3500* obj);
void TESObjectCELL_CellRefLockLeave(Object_1403e3500* obj);
void ExtraDataList_GetPrimitive(void* ptr);

int TESObjectCELL_RemoveDuplicateReferences(Object_1403e3500* obj)
{
    TESObjectCELL_CellRefLockEnter(obj);

    int index = (int)obj->count - 1;
    for (; index >= 0; --index) {
        Object_1403e3500* item = obj->array[index];
        if (item) {
            _InterlockedIncrement(&item->refBlock.refCount);

            void* typeInfo = item->typeInfo;
            if (typeInfo != pDoorMarker &&
                typeInfo != pTravelMarker &&
                typeInfo != pSplineEndpointMarker &&
                ((TypeInfo_1403e3500*)typeInfo)->unk1a != 0x35) {
                ExtraDataList_GetPrimitive(item->unk100);
            }

            RefCountBlock_1403e3500* refBlock = &item->refBlock;
            long remaining = _InterlockedDecrement(&refBlock->refCount);
            if ((remaining & 0x3ff) == 0) {
                refBlock->unk08();
            }
        }
    }

    TESObjectCELL_CellRefLockLeave(obj);
    return 0;
}
}   // namespace f4m_1403e3500

// @f4 0x1403e3a30
// TESObjectCELL::PerformCellNodeAttachHelper   tesobjectcell_reference.cpp:1850
namespace f4m_1403e3a40 {
// generated by the f4d team's rule-based decompiler (v53), checked and named by kylechoidev

struct Object_1403e3a40;

struct Object_1403e3a40
{
    uint8_t pad0[0xb8];
    void* mb8; // +0xb8
};

void* TESObjectCELL_PerformCellNodeAttach(void*, Object_1403e3a40*, void*, int);

void* TESObjectCELL_PerformCellNodeAttachHelper_2(Object_1403e3a40* apArg1, void* apArg2, unsigned char apArg3)
{
    if (apArg1->mb8 != 0)
    {
        return TESObjectCELL_PerformCellNodeAttach(apArg1->mb8, apArg1, apArg2, apArg3);
    }
    return apArg1->mb8;
}
}   // namespace f4m_1403e3a40

// @f4 0x1403e3ac0
// TESObjectCELL::RemoveMovingRef   tesobjectcell_reference.cpp:2038
namespace f4m_1403e3ad0 {
// One tracked reference handle.
struct ReferenceHandle_1403e3ad0
{
    uint32_t value;
};

struct ReferenceSet_1403e3ad0
{
    uint8_t unk00[0x120];
    BSTArrayHeapAllocator pendingHeap;   // +0x120
    BSTArrayBase pending;                // +0x130

    uint32_t FindPending(const ReferenceHandle_1403e3ad0& handle) const
    {
        const uint32_t count = pending.size;
        uint32_t found = UINT32_MAX;
        for (uint32_t index = 0; index < count; ++index)
        {
            if (found != UINT32_MAX)
                break;
            if (static_cast<const ReferenceHandle_1403e3ad0*>(pendingHeap.data)[index].value == handle.value)
                found = index;
        }
        return found;
    }

    void RemovePendingAt(uint32_t index)
    {
        uint32_t following = pending.size - index - 1;
        uint32_t moveCount = following < 1 ? following : 1;
        pending.MoveItems(pendingHeap.data, index, pending.size - moveCount, moveCount, sizeof(ReferenceHandle_1403e3ad0));
        --pending.size;
    }
};

struct ReferenceTracker_1403e3ad0
{
    uint8_t unk00[0xd0];
    ReferenceSet_1403e3ad0* set;
};

extern __declspec(thread) int32_t etMemContextS;

// Remembers the thread's allocation context while another one is in force.
struct AllocationContext_1403e3ad0
{
    int32_t previous;

    void Enter(int32_t context)
    {
        previous = etMemContextS;
        etMemContextS = context;
    }

    void Leave() { etMemContextS = previous; }
};

void TESObjectCELL_RemoveMovingRef(ReferenceTracker_1403e3ad0* tracker, const ReferenceHandle_1403e3ad0& handle)
{
    AllocationContext_1403e3ad0 scope;
    scope.Enter(0x67);
    uint32_t index = tracker->set->FindPending(handle);
    if (index != UINT32_MAX)
        tracker->set->RemovePendingAt(index);
    scope.Leave();
}
}   // namespace f4m_1403e3ad0

// @f4 0x1403e3bf0
// TESObjectCELL::KillQueuedAttachSystem   tesobjectcell_reference.cpp:621
namespace f4m_1403e3c00 {
extern "C" {
    extern __declspec(thread) uint32_t etMemContextS;
    void BSTScatterTableBase_dtor(void* p);
    void BSTArray_Clear(void* p, bool freeMem);
    void BSTArrayBase_dtor(void* p);
    void BSTArrayHeapAllocator_dtor(void* p);
}

struct ScopedContextGuard {
    uint32_t prev;
    ScopedContextGuard(uint32_t ctx) : prev(etMemContextS) {
        etMemContextS = ctx;
    }
    ~ScopedContextGuard() {
        etMemContextS = prev;
    }
};

struct ArrayAllocDtor {
    BSTArrayHeapAllocator alloc;
    ~ArrayAllocDtor() {
        BSTArrayHeapAllocator_dtor(&alloc);
    }
};

struct ArrayBaseDtor {
    BSTArrayBase base;
    ~ArrayBaseDtor() {
        BSTArrayBase_dtor(&base);
    }
};

struct QueuedArray {
    ArrayAllocDtor alloc;
    ArrayBaseDtor base;
    ~QueuedArray() {
        BSTArray_Clear(this, true);
    }
};

struct QueuedScatterTable {
    uint8_t data[0x30];
    ~QueuedScatterTable() {
        BSTScatterTableBase_dtor(this);
    }
};

struct QueuedCellAttaches {
    uint8_t pad00[0x08];
    QueuedArray attaches;
    uint8_t pad20[0x08];
    QueuedScatterTable table;
};

extern "C" QueuedCellAttaches* DAT_1459d6e70;

class TESObjectCELL {
private:
    static void KillQueuedAttachSystem();
};

// src: PC_PDB_2019 0x1403e3c00
void TESObjectCELL::KillQueuedAttachSystem() {
    ScopedContextGuard guard(0x67);
    if (DAT_1459d6e70) {
        DAT_1459d6e70->~QueuedCellAttaches();
        DAT_1459d6e70 = 0;
    }
}
}   // namespace f4m_1403e3c00

// @f4 0x1403e3d20
// `anonymous namespace'::QueuedNodeAttaches::QueueAttach   tesobjectcell_reference.cpp:352
namespace f4m_1403e3d30 {
// Handle to a reference (ObjectRefHandle).
struct RefHandle
{
    RefHandle() : value(0) {}

    uint32_t value;
};

class Actor;

// One tracked actor: its handle and a flag.
struct TrackedActor
{
    TrackedActor(Actor* actor, bool flag);

    RefHandle handle;  // 0x00
    bool flag;         // 0x04
};

// The actor's process data; 0x28 holds its middle-high part.
struct ActorProcess
{
    uint8_t pad00[0x28];
    void* middleHigh;  // 0x28
};

// An actor: slot 140 returns its process data.
class Actor
{
public:
    virtual void Function000();
    virtual void Function001();
    virtual void Function002();
    virtual void Function003();
    virtual void Function004();
    virtual void Function005();
    virtual void Function006();
    virtual void Function007();
    virtual void Function008();
    virtual void Function009();
    virtual void Function010();
    virtual void Function011();
    virtual void Function012();
    virtual void Function013();
    virtual void Function014();
    virtual void Function015();
    virtual void Function016();
    virtual void Function017();
    virtual void Function018();
    virtual void Function019();
    virtual void Function020();
    virtual void Function021();
    virtual void Function022();
    virtual void Function023();
    virtual void Function024();
    virtual void Function025();
    virtual void Function026();
    virtual void Function027();
    virtual void Function028();
    virtual void Function029();
    virtual void Function030();
    virtual void Function031();
    virtual void Function032();
    virtual void Function033();
    virtual void Function034();
    virtual void Function035();
    virtual void Function036();
    virtual void Function037();
    virtual void Function038();
    virtual void Function039();
    virtual void Function040();
    virtual void Function041();
    virtual void Function042();
    virtual void Function043();
    virtual void Function044();
    virtual void Function045();
    virtual void Function046();
    virtual void Function047();
    virtual void Function048();
    virtual void Function049();
    virtual void Function050();
    virtual void Function051();
    virtual void Function052();
    virtual void Function053();
    virtual void Function054();
    virtual void Function055();
    virtual void Function056();
    virtual void Function057();
    virtual void Function058();
    virtual void Function059();
    virtual void Function060();
    virtual void Function061();
    virtual void Function062();
    virtual void Function063();
    virtual void Function064();
    virtual void Function065();
    virtual void Function066();
    virtual void Function067();
    virtual void Function068();
    virtual void Function069();
    virtual void Function070();
    virtual void Function071();
    virtual void Function072();
    virtual void Function073();
    virtual void Function074();
    virtual void Function075();
    virtual void Function076();
    virtual void Function077();
    virtual void Function078();
    virtual void Function079();
    virtual void Function080();
    virtual void Function081();
    virtual void Function082();
    virtual void Function083();
    virtual void Function084();
    virtual void Function085();
    virtual void Function086();
    virtual void Function087();
    virtual void Function088();
    virtual void Function089();
    virtual void Function090();
    virtual void Function091();
    virtual void Function092();
    virtual void Function093();
    virtual void Function094();
    virtual void Function095();
    virtual void Function096();
    virtual void Function097();
    virtual void Function098();
    virtual void Function099();
    virtual void Function100();
    virtual void Function101();
    virtual void Function102();
    virtual void Function103();
    virtual void Function104();
    virtual void Function105();
    virtual void Function106();
    virtual void Function107();
    virtual void Function108();
    virtual void Function109();
    virtual void Function110();
    virtual void Function111();
    virtual void Function112();
    virtual void Function113();
    virtual void Function114();
    virtual void Function115();
    virtual void Function116();
    virtual void Function117();
    virtual void Function118();
    virtual void Function119();
    virtual void Function120();
    virtual void Function121();
    virtual void Function122();
    virtual void Function123();
    virtual void Function124();
    virtual void Function125();
    virtual void Function126();
    virtual void Function127();
    virtual void Function128();
    virtual void Function129();
    virtual void Function130();
    virtual void Function131();
    virtual void Function132();
    virtual void Function133();
    virtual void Function134();
    virtual void Function135();
    virtual void Function136();
    virtual void Function137();
    virtual void Function138();
    virtual void Function139();
    virtual ActorProcess* GetProcess();

    RefHandle TESObjectREFR_GetHandle();
};

inline TrackedActor::TrackedActor(Actor* actor, bool flag) : handle(actor->TESObjectREFR_GetHandle()), flag(flag)
{
}

// Array of tracked actors.
struct TrackedActorArray
{
    void* data;
    uint32_t capacity;
    uint32_t size;
};

int Find_f(TrackedActorArray* array, const RefHandle& handle, bool (*matches)(const TrackedActor&, const RefHandle&));
TrackedActor* BSTObjectArena_Reserve(TrackedActorArray* array);
void LockChildAccess(void* middleHigh);
bool QueuedNodeAttaches_FindAttachData(const TrackedActor& entry, const RefHandle& handle);

// Keeps a list of tracked actors at 0x10.
struct ActorTracker
{
    uint8_t pad00[0x10];
    TrackedActorArray actors;  // 0x10

    void QueuedNodeAttaches_QueueAttach(Actor* actor, bool flag);
};

// Starts tracking an actor unless it is already in the list.
void ActorTracker::QueuedNodeAttaches_QueueAttach(Actor* actor, bool flag)
{
    if (Find_f(&actors, actor->TESObjectREFR_GetHandle(), QueuedNodeAttaches_FindAttachData) == -1)
    {
        TrackedActor entry(actor, flag);
        ActorProcess* process = actor->GetProcess();
        if (process->middleHigh)
        {
            LockChildAccess(process->middleHigh);
        }
        TrackedActor* slot = BSTObjectArena_Reserve(&actors);
        if (slot)
        {
            slot->handle = entry.handle;
            slot->flag = entry.flag;
        }
    }
}
}   // namespace f4m_1403e3d30

// @f4 0x1403e3dc0
// `anonymous namespace'::QueuedNodeAttaches::UnqueueAttach   tesobjectcell_reference.cpp:363
namespace f4m_1403e3dd0 {
// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>, BSPointerHandle; the copy keeps the handle out of registers as in the game)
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

class TESObjectREFR
{
public:
    BSPointerHandle<TESObjectREFR> GetHandle();
};

extern const BSPointerHandle<TESObjectREFR> BSUntypedPointerHandle_hNull;   // the invalid reference handle

struct BSTObjectArenaScrapAlloc
{
    void* pAllocator;
};

// Objects stored in pages of PAGE_SIZE, each page ending with the link to the next.
// src: PC_PDB_2019 (BSTObjectArena<T, Allocator, PAGE_SIZE>)
template <class T, class Allocator, int PAGE_SIZE>
class BSTObjectArena : public Allocator
{
public:
    struct Page
    {
        char* Begin() { return kItems; }
        char* End() { return kItems + sizeof(T) * PAGE_SIZE; }

        char kItems[sizeof(T) * PAGE_SIZE];
        Page* pNext;
    };

    class iterator
    {
    public:
        iterator(char* apPos, Page* apPage) : pPos(apPos), pPage(apPage) {}
        iterator(const iterator& arRhs) : pPos(arRhs.pPos), pPage(arRhs.pPage) {}

        bool operator!=(const iterator& arRhs) const { return pPos != arRhs.pPos; }
        T& operator*() const { return *reinterpret_cast<T*>(pPos); }
        iterator& operator++()
        {
            pPos += sizeof(T);
            if (pPos >= pPage->End())
            {
                pPage = pPage->pNext;
                if (pPage)
                    pPos = pPage->Begin();
            }
            return *this;
        }

        char* pPos;
        Page* pPage;
    };

    // The add position, moved to the next page when the current one is full.
    char* QAddPos() const
    {
        char* pPos = pCurrAddPos;
        if (pCurr && pPos >= pCurr->End() && pCurr->pNext)
            pPos = pCurr->pNext->Begin();
        return pPos;
    }

    iterator begin() const { return pCurrHeadPos == pCurrAddPos ? end() : iterator(pHead ? pCurrHeadPos : 0, pHead); }
    iterator end() const { return iterator(QAddPos(), 0); }

    Page* pHead;
    Page** ppTail;
    Page* pCurr;
    Page* pAvail;
    char* pCurrAddPos;
    char* pCurrHeadPos;
    unsigned int Size;
};

namespace
{
    // A node attach waiting for its reference: the reference's handle and the attach data.
    struct QueuedAttach
    {
        BSPointerHandle<TESObjectREFR> hRef;    // 00
        unsigned int uiData;                    // 04
    };

    // src: PC_PDB_2019 (QueuedNodeAttaches, in TESObjectCELL_Reference.cpp)
    class QueuedNodeAttaches
    {
    public:
        void UnqueueAttach(TESObjectREFR& aChildRef);

        void* pVtable;                                                          // 00
        BSTObjectArena<QueuedAttach, BSTObjectArenaScrapAlloc, 128> kQueue;     // 08
    };

    // Drops the queued attach of a reference: its handle becomes the invalid handle.
    // src: PC_PDB_2019 0x1403e3dd0
    void QueuedNodeAttaches::UnqueueAttach(TESObjectREFR& aChildRef)
    {
        const BSPointerHandle<TESObjectREFR> handle = aChildRef.GetHandle();
        BSTObjectArena<QueuedAttach, BSTObjectArenaScrapAlloc, 128>::iterator it = kQueue.begin();
        const BSTObjectArena<QueuedAttach, BSTObjectArenaScrapAlloc, 128>::iterator itEnd = kQueue.end();
        for (; it != itEnd; ++it)
        {
            if ((*it).hRef.kHandle.uiBits == handle.kHandle.uiBits)
            {
                (*it).hRef = BSUntypedPointerHandle_hNull;
                return;
            }
        }
    }
}
}   // namespace f4m_1403e3dd0

// @f4 0x1403e3ea0
// `anonymous namespace'::QueuedNodeAttaches::FindAttachData   tesobjectcell_reference.cpp:379
namespace f4m_1403e3eb0 {
// Same code as 0x1400be580 (matched). Original name unknown.
bool QueuedNodeAttaches_FindAttachData_2(const unsigned int* left, const unsigned int* right)
{
    return *left == *right;
}
}   // namespace f4m_1403e3eb0

// @f4 0x1403e3eb0
// `anonymous namespace'::QueuedCellAttachManager::QueuedCellAttachManager   tesobjectcell_reference.cpp:418
namespace f4m_1403e3ec0 {
class BSTArrayHeapAllocator_FUN_141b10fd0 : public BSTArrayHeapAllocator
{
public:
    BSTArrayHeapAllocator_FUN_141b10fd0() throw();
};

struct BSTArrayBase_FUN_141b10d00 : public BSTArrayBase
{
    BSTArrayBase_FUN_141b10d00() throw();
};

template <class T>
class BSTArray_1403e3ec0 : public BSTArrayHeapAllocator_FUN_141b10fd0, public BSTArrayBase_FUN_141b10d00
{
public:
    BSTArray_1403e3ec0() throw() {}
};

class Singleton_1403e3ec0;
extern Singleton_1403e3ec0* DAT_1459d6e70;
extern char DAT_1436e8db8[];

struct Registrar_1403e3ec0
{
    explicit Registrar_1403e3ec0(Singleton_1403e3ec0* self) throw() { DAT_1459d6e70 = self; }

    char pad00[8];
};

class Singleton_1403e3ec0 : public Registrar_1403e3ec0
{
public:
    Singleton_1403e3ec0() throw();

    BSTArray_1403e3ec0<void*> array;    // 0x08
    char pad20[0xc];
    uint32_t value2c[2];                // 0x2c
    uint32_t value34;                   // 0x34
    void* table;                        // 0x38
    char pad40[8];
    uint64_t value48;                   // 0x48
    uint32_t value50;                   // 0x50
};

Singleton_1403e3ec0::Singleton_1403e3ec0() throw() : Registrar_1403e3ec0(this)
{
    value2c[0] = value2c[1] = 0;
    value34 = 0;
    table = DAT_1436e8db8;
    value48 = 0;
    value50 = 0;
}
}   // namespace f4m_1403e3ec0

// @f4 0x1403e3f10
// `anonymous namespace'::QueuedCellAttachManager::Clear   tesobjectcell_reference.cpp:426
namespace f4m_1403e3f20 {
struct ClearableTable_1403e4660;

struct Object_1403e3f20 {
    void* unk00;                    
    void* unk08;                    
    void* unk10;                    
    void* unk18;                    
    void* unk20;                    
    void* unk28;                    
    void* unk30;                    
    void* unk38;                    
    void* unk40;                    
    void* unk48;                    
    uint32_t lock;                  
};
void QueuedCellAttachManager_ClearImpl(ClearableTable_1403e4660*);

void QueuedCellAttachManager_Clear(Object_1403e3f20* object)
{
    uint32_t* spinLock = &object->lock;
    uint32_t spinCount = 0;
    while (_InterlockedCompareExchange((long*)spinLock, 1, 0) != 0)
    {
        if (spinCount < 10000)
        {
            ++spinCount;
            Sleep(0);
        }
        else
        {
            Sleep(1);
        }
    }
    _mm_mfence();
    QueuedCellAttachManager_ClearImpl(reinterpret_cast<ClearableTable_1403e4660*>(object));
    if (spinLock != 0)
    {
        _mm_mfence();
        _InterlockedExchange((long*)spinLock, 0);
    }
}
}   // namespace f4m_1403e3f20

// @f4 0x1403e4130
// `anonymous namespace'::QueuedCellAttachManager::UnqueueAttach   tesobjectcell_reference.cpp:457
namespace f4m_1403e4140 {
struct State_1403e4140 {
    uint64_t unk00;                 
    uint64_t unk08;                 
    uint64_t unk10;                 
    uint64_t unk18;                 
    uint64_t unk20;                 
    uint64_t unk28;                 
    uint64_t unk30;                 
    uint64_t unk38;                 
    uint64_t unk40;                 
    uint64_t unk48;                 
    long lock;                      
};

void QueuedCellAttachManager_UnqueueAttachImpl(State_1403e4140* object, void* arg2, void* arg3);

void QueuedCellAttachManager_UnqueueAttach(State_1403e4140* object, void* arg2, void* arg3)
{
    long* lock = &object->lock;
    uint32_t spinCount = 0;
    while (_InterlockedCompareExchange(lock, 1, 0) != 0) {
        if (spinCount < 10000) {
            ++spinCount;
            Sleep(0);
        } else {
            Sleep(1);
        }
    }
    _mm_mfence();

    QueuedCellAttachManager_UnqueueAttachImpl(object, arg2, arg3);

    if (lock) {
        _mm_mfence();
        _InterlockedExchange(lock, 0);
    }
}
}   // namespace f4m_1403e4140

// @f4 0x1403e4650
// `anonymous namespace'::QueuedCellAttachManager::ClearImpl   tesobjectcell_reference.cpp:538
namespace f4m_1403e4660 {
struct ClearEntry_1403e4660 {
    uint32_t key;    
    uint32_t unk04;  
    void* value;     
};

struct ClearableTable_1403e4660 {
    uint8_t unk00[0x08];
    uint8_t unk08[0x24];
    uint32_t count;          
    uint32_t unk30;          
    uint32_t unk34;          
    uint8_t unk38[0x10];     
    ClearEntry_1403e4660* buckets; 
};

void BSTArray_Clear(void* obj, bool flag);
void BSTScatterTableKernel_NoOpFunctor(uint32_t* key, uint32_t* value);

void QueuedCellAttachManager_ClearImpl(ClearableTable_1403e4660* table)
{
    BSTArray_Clear(&table->unk08, true);

    ClearEntry_1403e4660* entry = table->buckets;
    uint32_t remaining;
    if (entry != 0) {
        remaining = table->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (entry->value != 0) {
                    uint32_t key = entry->key;
                    BSTScatterTableKernel_NoOpFunctor(&key, &entry->unk04);
                    entry->value = 0;
                }
                ++entry;
            } while (remaining != 0);
        }
    } else {
        remaining = 0;
        table->count = 0;
    }
    table->unk30 = table->count;
    table->unk34 = table->count;
}
}   // namespace f4m_1403e4660

// @f4 0x1403e46e0
// `anonymous namespace'::QueuedCellAttachManager::QueueAttachImpl   tesobjectcell_reference.cpp:548
namespace f4m_1403e46f0 {
class NiNode : public NiRefObject {
public:
  void Release() {
    if (!_InterlockedDecrement(reinterpret_cast<long *>(&m_uiRefCount)))
      DeleteThis();
  }
};
template <class T> class NiPointer {
public:
  T *ptr;
  NiPointer(const NiPointer &other) : ptr(other.ptr) {
    T *object = other.ptr;
    if (object)
      object->IncRefCount();
    ptr = object;
  }
  ~NiPointer() {
    if (ptr)
      ptr->Release();
  }
};
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> RefHandle;
extern RefHandle *TESObjectREFR_GetHandle(TESObjectREFR *, RefHandle *) throw();
extern void BSCRC32_GenerateCRC_2(unsigned &, unsigned, unsigned) throw();
extern void BSTObjectArena_dtor(void *) throw();
extern void LockChildAccess(NiNode &) throw();

namespace {
class QueuedAttachData;
struct AttachArena {
  struct Page;
  Page *firstPage;
  Page **nextPage;
  Page *currentPage;
  QueuedAttachData *nextItem;
  QueuedAttachData *end;
  QueuedAttachData *freeList;
  unsigned count;
  AttachArena()
      : firstPage(0), nextPage(&firstPage), currentPage(0), nextItem(0), end(0),
        freeList(0), count(0) {}
  ~AttachArena() { BSTObjectArena_dtor(this); }
};
class QueuedNodeAttaches {
  NiPointer<NiNode> parent;
  QueuedAttachData *firstAttach;
  AttachArena attaches;

public:
  explicit QueuedNodeAttaches(const NiPointer<NiNode> &node)
      : parent(node), firstAttach(0) {}
  static void *operator new(size_t size) throw() {
    return MemoryManager::Instance().Allocate(size, 0, false);
  }
  static void operator delete(void *storage) {
    MemoryManager::Instance().Deallocate(storage, false);
  }
  void QueueAttach(TESObjectREFR &, bool) throw();
};
typedef std::unique_ptr<QueuedNodeAttaches> Attachment;
struct AttachArray : BSTArrayHeapAllocator, BSTArrayBase {
  Attachment &operator[](unsigned i) const {
    return static_cast<Attachment *>(data)[i];
  }
  const Attachment *items() const {
    return static_cast<const Attachment *>(data);
  }
  template <class Predicate>
  unsigned find(const NiPointer<NiNode> &node, Predicate &predicate) const {
    unsigned uilistIndex = ~0u;
    const unsigned count = size;
    for (unsigned i = 0; i < count && uilistIndex == ~0u; ++i) {
      if (predicate(items()[i], node))
        uilistIndex = i;
    }
    return uilistIndex;
  }
  void append(Attachment &&value) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    unsigned index = AddUninitialized(allocator, capacity, sizeof(Attachment));
    new (static_cast<Attachment *>(data) + index) Attachment(std::move(value));
  }
};
class CellIndex {
  unsigned allocatorState[8];
  void *entries;
  struct NoOpPreviousValueFunctor {};
  bool BSTScatterTableKernel_SetAt(void *, unsigned, const RefHandle &, const unsigned &,
                     NoOpPreviousValueFunctor &) throw();
  void BSTScatterTableBase_Rehash_2() throw();

public:
  static unsigned Hash(const RefHandle &key) {
    unsigned hash;
    BSCRC32_GenerateCRC_2(hash, key.iBits, 0);
    return hash;
  }
  void set(const RefHandle &key, const unsigned &value) {
    unsigned crc = Hash(key);
    NoOpPreviousValueFunctor previous;
    while (!BSTScatterTableKernel_SetAt(entries, crc, key, value, previous))
      BSTScatterTableBase_Rehash_2();
  }
};
class QueuedCellAttachManager {
  void *queueState;
  AttachArray lists;
  void *pendingState;
  CellIndex byChild;
  static bool FindAttachList(const Attachment &,
                             const NiPointer<NiNode> &) throw();
  void QueueAttachImpl(const NiPointer<NiNode> &apParentNode,
                       TESObjectREFR &aChildRef,
                       bool aRunMultiboundTest) throw();
};
// src: PC_PDB_2019 0x1403e46f0
void QueuedCellAttachManager::QueueAttachImpl(
    const NiPointer<NiNode> &apParentNode, TESObjectREFR &aChildRef,
    bool aRunMultiboundTest) throw() {
  unsigned uilistIndex = lists.find(apParentNode, FindAttachList);
  if (uilistIndex == ~0u) {
    Attachment list(new QueuedNodeAttaches(apParentNode));
    uilistIndex = lists.size;
    lists.append(std::move(list));
    if (apParentNode.ptr)
      LockChildAccess(*apParentNode.ptr);
  }
  lists[uilistIndex]->QueueAttach(aChildRef, aRunMultiboundTest);
  RefHandle handle;
  byChild.set(*TESObjectREFR_GetHandle(&aChildRef, &handle), uilistIndex);
}
} // namespace
}   // namespace f4m_1403e46f0

// @f4 0x1403e4930
// `anonymous namespace'::QueuedCellAttachManager::UnqueueAttachImpl   tesobjectcell_reference.cpp:568
namespace f4m_1403e4940 {
// src: Gamebryo (NiPointer)
template <class T>
class NiPointer
{
public:
    NiPointer& operator=(T* apObject)
    {
        T* pOld = m_pObject;
        if (pOld != apObject)
        {
            if (apObject)
                apObject->IncRefCount();
            m_pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
    NiPointer& operator=(const NiPointer& arPointer) { return *this = arPointer.m_pObject; }

    T* m_pObject;
};

// src: PC_PDB_2019 (class NiNode)
class NiNode : public NiRefObject
{
};

class TESObjectREFR;
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;

// src: PC_PDB_2019 (class TESObjectREFR)
class TESObjectREFR
{
public:
    ObjectRefHandle GetHandle();
};

namespace BSCRC32
{
    void GenerateCRC(unsigned int& aruiCRC, unsigned int auiData, unsigned int auiSeed);
}

// src: PC_PDB_2019 (BSTHashMap<ObjectRefHandle, unsigned int>: the capacity at 0x0c, the free count at 0x10,
// the end-of-chain entry at 0x18, the entries at 0x28)
class RefIndexMap
{
public:
    struct Entry
    {
        ObjectRefHandle kKey;
        unsigned int uiValue;
        Entry* pNext;
    };

    // The entry of the key, or null.
    __forceinline Entry* Find(const ObjectRefHandle& arKey) const
    {
        unsigned int uiCRC;
        BSCRC32::GenerateCRC(uiCRC, arKey.iBits, 0);
        Entry* pFound = 0;
        if (pEntries)
        {
            Entry* pEntry = &pEntries[uiCRC & (uiCapacity - 1)];
            if (pEntry && pEntry->pNext)
            {
                do
                {
                    if (pEntry->kKey.iBits == arKey.iBits)
                    {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                } while (pEntry && pEntry != pSentinel);
            }
        }
        return pFound;
    }

    // Copies the key's value to aruiValue; whether the key is in the map.
    __forceinline bool GetAt(const ObjectRefHandle& arKey, unsigned int& aruiValue) const
    {
        Entry* pEntry = Find(arKey);
        const bool bFound = pEntry != 0;
        if (bFound)
            aruiValue = pEntry->uiValue;
        return bFound;
    }

    // Removes the key's entry; the next entry of its chain moves into its place.
    __forceinline void Remove(const ObjectRefHandle& arKey)
    {
        unsigned int uiCRC;
        BSCRC32::GenerateCRC(uiCRC, arKey.iBits, 0);
        if (!pEntries)
            return;
        Entry* pEntry = &pEntries[uiCRC & (uiCapacity - 1)];
        if (!pEntry->pNext)
            return;
        Entry* pPrevious = 0;
        do
        {
            if (pEntry->kKey.iBits == arKey.iBits)
            {
                Entry* pNext = pEntry->pNext;
                if (pNext == pSentinel)
                {
                    if (pPrevious)
                        pPrevious->pNext = pSentinel;
                    pEntry->pNext = 0;
                }
                else
                {
                    pEntry->pNext = 0;
                    memcpy_s(pEntry, sizeof(Entry), pNext, sizeof(Entry));
                    pNext->pNext = 0;
                }
                ++uiFree;
                return;
            }
            pPrevious = pEntry;
            pEntry = pEntry->pNext;
        } while (pEntry != pSentinel);
    }

    char cData00[0x0c];
    unsigned int uiCapacity;   // 0x0c
    unsigned int uiFree;       // 0x10
    char cData14[0x04];
    Entry* pSentinel;          // 0x18
    char cData20[0x08];
    Entry* pEntries;           // 0x28
};

namespace
{
    // src: PC_PDB_2019 (class QueuedNodeAttaches: the node the queued references attach to)
    class QueuedNodeAttaches
    {
    public:
        void UnqueueAttach(TESObjectREFR& arRef);

        NiPointer<NiNode> spNode;   // 0x00
    };

    // src: PC_PDB_2019 (class QueuedCellAttachManager)
    class QueuedCellAttachManager
    {
    private:
        void UnqueueAttachImpl(TESObjectREFR& aChildRef, NiPointer<NiNode>& arspTargetParent);

        void* pUnknown00;
        std::unique_ptr<QueuedNodeAttaches>* pAttachLists;  // 0x08: BSTArray<std::unique_ptr<QueuedNodeAttaches>>
        unsigned int uiAttachCapacity;       // 0x10
        char cData14[0x04];
        unsigned int uiAttachCount;          // 0x18
        char cData1C[0x04];
        RefIndexMap kRefIndexMap;            // 0x20: each reference's index in the attach lists
    };
}

// Takes a reference out of its queued attach list and hands back the node it was to attach to.
// src: PC_PDB_2019 0x1403e4940
void QueuedCellAttachManager::UnqueueAttachImpl(TESObjectREFR& aChildRef, NiPointer<NiNode>& arspTargetParent)
{
    arspTargetParent = 0;
    const ObjectRefHandle refHandle = aChildRef.GetHandle();
    unsigned int uiIndex;
    if (kRefIndexMap.GetAt(refHandle, uiIndex) && uiIndex <= uiAttachCount)
    {
        const std::unique_ptr<QueuedNodeAttaches>& rpAttaches = pAttachLists[uiIndex];
        arspTargetParent = rpAttaches->spNode;
        rpAttaches->UnqueueAttach(aChildRef);
        kRefIndexMap.Remove(refHandle);
    }
}
}   // namespace f4m_1403e4940

// @f4 0x1403e4ae0
// `anonymous namespace'::QueuedCellAttachManager::FindAttachList   tesobjectcell_reference.cpp:592
namespace f4m_1403e4af0 {
struct RefCounted_1403e4af0 {
    void* vtable;
    long refCount;
};

extern "C" bool QueuedCellAttachManager_FindAttachList(void** self, void** other)
{
    RefCounted_1403e4af0* obj = *reinterpret_cast<RefCounted_1403e4af0**>(*self);
    RefCounted_1403e4af0* acquired = nullptr;
    if (obj != nullptr) {
        acquired = obj;
        _InterlockedIncrement(&acquired->refCount);
    }
    bool equal = (*other == acquired);
    if (acquired != nullptr) {
        if (_InterlockedDecrement(&acquired->refCount) == 0) {
            void** vtbl = *reinterpret_cast<void***>(acquired);
            reinterpret_cast<void(*)(RefCounted_1403e4af0*)>(vtbl[1])(acquired);
        }
    }
    return equal;
}
}   // namespace f4m_1403e4af0

// @f4 0x1403e4b30
// `anonymous namespace'::QueuedCellAttachManager::RunCellAttachJob   tesobjectcell_reference.cpp:601
namespace f4m_1403e4b40 {
extern char DAT_1438cc980;
extern int DAT_1438cce00;

void MemoryManager_UpdateInitState(void* manager, int* state) throw();

class RefCounted_1403e4b40
{
public:
    virtual void Unk00();
    virtual void DeleteThis();      // 0x08

    volatile long refCount;
};

inline long AtomicDecrement(volatile long* v) { long count = _InterlockedDecrement(v); return count; }

struct Member_FUN_1403e7410
{
    char pad[0x10];
    ~Member_FUN_1403e7410() throw();
};

struct Ptr_1403e4b40
{
    RefCounted_1403e4b40* object;

    ~Ptr_1403e4b40() throw()
    {
        RefCounted_1403e4b40* p = object;
        if (p && AtomicDecrement(&p->refCount) == 0)
            p->DeleteThis();
    }
};

struct Node_1403e4b40
{
    Ptr_1403e4b40 object;           // 0x00
    char pad08[8];
    Member_FUN_1403e7410 member;    // 0x10

    static void operator delete(void* p) throw()
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        ((MemoryManager*)&DAT_1438cc980)->Deallocate(p, false);
    }
};

void QueuedNodeAttaches_PerformAttaches(Node_1403e4b40* node) throw();

void QueuedCellAttachManager_RunCellAttachJob(Node_1403e4b40* node)
{
    QueuedNodeAttaches_PerformAttaches(node);
    delete node;
}
}   // namespace f4m_1403e4b40

// @f4 0x1403e4ba0
// <lambda_929c5b2e1b883dbb36249079f2634e4e>::operator()   tesobjectcell_reference.cpp:1996
namespace f4m_1403e4bb0 {
struct RefCounted_1403e4bb0 {
    void** vtable;
    long refCount;
};

struct Target_1403e4bb0 {
    void** vtable;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    RefCounted_1403e4bb0 ref;
};

struct Secondary_1403e4bb0 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint8_t unk18;
    uint8_t unk19;
    uint8_t kind;
};

struct Block_1403e4bb0 {
    uint32_t value;
    uint32_t code;
};
struct RefrRef { Target_1403e4bb0* p0; };

extern "C" void* tes_f;

extern "C" bool BSPointerHandleManagerInterface_GetSmartPointer(Block_1403e4bb0* block, RefrRef* result);
extern "C" Secondary_1403e4bb0* TESForm_GetFormByNumericID(uint32_t code);
extern "C" bool TES_IsCellLoaded(void* global, Secondary_1403e4bb0* cell, int zero);
extern "C" void TESObjectCELL_AddAnimatedRef(Secondary_1403e4bb0* cell, Target_1403e4bb0* refr);
extern "C" void TESObjectCELL_RemoveAnimatedRef(Secondary_1403e4bb0* cell, uint32_t* value, Target_1403e4bb0* refr, int zero);
extern "C" void TESObjectCELL_AddMovingRef(Secondary_1403e4bb0* cell, uint32_t* value);
extern "C" void TESObjectCELL_RemoveMovingRef(Secondary_1403e4bb0* cell, uint32_t* value);

int lambda_929c5b2e_op_call(void* unused, Block_1403e4bb0* block, uint32_t flags)
{
    RefrRef targetSlot;
    targetSlot.p0 = 0;
    BSPointerHandleManagerInterface_GetSmartPointer(block, &targetSlot);
    Secondary_1403e4bb0* cell = TESForm_GetFormByNumericID(block->code);
        Secondary_1403e4bb0* valid = cell;
    if (cell == 0 || cell->kind != 0x3f)
        valid = 0;

    RefrRef target = targetSlot;
    if (target.p0 != 0)
    {
        if (TES_IsCellLoaded(tes_f, valid, 0))
        {
            if (((void* (*)(Target_1403e4bb0*))target.p0->vtable[140])(target.p0) != 0)
            {
                if (flags & 1)
                    TESObjectCELL_AddAnimatedRef(valid, target.p0);
                if (flags & 2)
                {
                    uint32_t value = block->value;
                    TESObjectCELL_RemoveAnimatedRef(valid, &value, target.p0, 0);
                }
                if (flags & 4)
                {
                    uint32_t value = block->value;
                    TESObjectCELL_AddMovingRef(valid, &value);
                }
                if (flags & 8)
                {
                    uint32_t value = block->value;
                    TESObjectCELL_RemoveMovingRef(valid, &value);
                }
            }
        }

        RefCounted_1403e4bb0* ref = &target.p0->ref;
        if ((_InterlockedDecrement(&ref->refCount) & 0x3ff) == 0)
            ((void (*)(RefCounted_1403e4bb0*))ref->vtable[1])(ref);
    }

    return 1;
}
}   // namespace f4m_1403e4bb0

// @f4 0x1403e4cb0
// <lambda_929c5b2e1b883dbb36249079f2634e4e>::<helper_func_cdecl>   tesobjectcell_reference.cpp:2013
namespace f4m_1403e4cc0 {
uint64_t lambda_929c5b2e_op_call(uint32_t, uint64_t, uint32_t);

uint64_t lambda_929c5b2e(uint64_t arg1, uint64_t arg2)
{
    struct LocalHelperState1 {
        uint32_t value1;
        uint32_t value2;
    };
    LocalHelperState1 localState1;
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg1);
    localState1.value1 = value1;
    const uint32_t value3 = *reinterpret_cast<const uint32_t*>(arg1 + 0x4);
    localState1.value2 = value3;
    const uint64_t callResult1 = lambda_929c5b2e_op_call(0, reinterpret_cast<uintptr_t>(&localState1), static_cast<uint32_t>(arg2));
    return callResult1;
}
}   // namespace f4m_1403e4cc0

// @f4 0x1403e4cf0
// `anonymous namespace'::IsValidAnimRef   tesobjectcell_reference.cpp:2054
namespace f4m_1403e4d00 {
class Arg1;

class Arg1
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual void V7();
	virtual void V8();
	virtual void V9();
	virtual void V10();
	virtual void V11();
	virtual void V12();
	virtual void V13();
	virtual void V14();
	virtual void V15();
	virtual void V16();
	virtual void V17();
	virtual void V18();
	virtual void V19();
	virtual void V20();
	virtual void V21();
	virtual void V22();
	virtual void V23();
	virtual void V24();
	virtual void V25();
	virtual void V26();
	virtual void V27();
	virtual void V28();
	virtual void V29();
	virtual void V30();
	virtual void V31();
	virtual void V32();
	virtual void V33();
	virtual void V34();
	virtual void V35();
	virtual void V36();
	virtual void V37();
	virtual void V38();
	virtual void V39();
	virtual void V40();
	virtual void V41();
	virtual void V42();
	virtual void V43();
	virtual void V44();
	virtual void V45();
	virtual void V46();
	virtual void V47();
	virtual void V48();
	virtual void V49();
	virtual void V50();
	virtual void V51();
	virtual void V52();
	virtual void V53();
	virtual void V54();
	virtual void V55();
	virtual void V56();
	virtual void V57();
	virtual void V58();
	virtual void V59();
	virtual void V60();
	virtual void V61();
	virtual void V62();
	virtual void V63();
	virtual void V64();
	virtual void V65();
	virtual void V66();
	virtual void V67();
	virtual void V68();
	virtual void V69();
	virtual void V70();
	virtual void V71();
	virtual void V72();
	virtual void V73();
	virtual void V74();
	virtual void V75();
	virtual void V76();
	virtual void V77();
	virtual void V78();
	virtual void V79();
	virtual void V80();
	virtual void V81();
	virtual void V82();
	virtual void V83();
	virtual void V84();
	virtual void V85();
	virtual void V86();
	virtual void V87();
	virtual void V88();
	virtual void V89();
	virtual void V90();
	virtual void V91();
	virtual void V92();
	virtual void V93();
	virtual void V94();
	virtual void V95();
	virtual void V96();
	virtual void V97();
	virtual void V98();
	virtual void V99();
	virtual void V100();
	virtual void V101();
	virtual void V102();
	virtual void V103();
	virtual void V104();
	virtual void V105();
	virtual void V106();
	virtual void V107();
	virtual void V108();
	virtual void V109();
	virtual void V110();
	virtual void V111();
	virtual void V112();
	virtual void V113();
	virtual void V114();
	virtual void V115();
	virtual void V116();
	virtual void V117();
	virtual void V118();
	virtual void V119();
	virtual void V120();
	virtual void V121();
	virtual void V122();
	virtual void V123();
	virtual void V124();
	virtual void V125();
	virtual void V126();
	virtual void V127();
	virtual void V128();
	virtual void V129();
	virtual void V130();
	virtual void V131();
	virtual void V132();
	virtual void V133();
	virtual void V134();
	virtual void V135();
	virtual void V136();
	virtual void V137();
	virtual void V138();
	virtual void V139();
	virtual unsigned __int64 V140();
};



unsigned char IsValidAnimRef_f(unsigned __int64 auiArg0, Arg1* apArg1)
{
	if (auiArg0)
	{
	if (apArg1)
	{
	unsigned __int64 r0 = apArg1->V140();
	unsigned __int64 v0 = r0;
	if (v0)
	{
	return 1;
	}
	}
	}
	return 0;
}
}   // namespace f4m_1403e4d00

// @f4 0x1403e4e80
// <lambda_da515d7c4c46e07452444f51411f56e3>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1403e4e90 {
extern void* DAT_1438ccfd0;

void BSResource_Streamer_RescheduleEntry_2(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_da515d7c_op_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_2(static_cast<char*>(DAT_1438ccfd0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_1403e4e90

// @f4 0x1403e4f00
// <lambda_1ae13d19840f6d06bc1a45f8a926ef65>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1403e4f10 {
extern void* DAT_1438ccfd8;

void BSResource_Streamer_RescheduleEntry_3(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_1ae13d19_op_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_3(static_cast<char*>(DAT_1438ccfd8) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_1403e4f10

// @f4 0x1403e4f80
// <lambda_4a3854ac01cea06b48c6fe9a28587c46>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1403e4f90 {
extern void* DAT_1458d08a8;

void BSResource_Streamer_RescheduleEntry_4(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_4a3854ac_op_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_4(static_cast<char*>(DAT_1458d08a8) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_1403e4f90

// @f4 0x1403e5010
// <lambda_21f6861956b71727fb6118eb7f17459a>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1403e5020 {
// Handles a record whose kind field is 0x10000000 or 0x20000000 by passing it to the
// dispatcher's sink, then reports success.

struct Record {
    uint32_t field_00;
    uint32_t field_04;
    uint32_t field_08;
    volatile uint32_t flags;
};

struct DispatchSink {
    uint32_t field_00;
};

struct Dispatcher {
    uint64_t field_00[0x20];
    DispatchSink sink;
};

extern Dispatcher* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(DispatchSink* sink, Record* record);

bool lambda_21f68619_op_call(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = DAT_1438ccfd0;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_2(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace f4m_1403e5020

// @f4 0x1403e5060
// <lambda_21f6861956b71727fb6118eb7f17459a>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1403e5070 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_21f68619(ManagedObject* const& object)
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
}   // namespace f4m_1403e5070

// @f4 0x1403e5100
// <lambda_8b1690be83d121edb1d3b451d3eabf66>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1403e5110 {
extern void* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* context, void* entry);

bool lambda_8b1690be_op_call(void*, void* entry)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_1403e5110

// @f4 0x1403e5120
// <lambda_8b1690be83d121edb1d3b451d3eabf66>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1403e5130 {
extern void* DAT_1438ccfd8;

void BSResource_EntryDB_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool lambda_8b1690be(void* const& item)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_1403e5130

// @f4 0x1403e51b0
// <lambda_ba57f66f6db4b4221e8966e9fa57003e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1403e51c0 {
// Handles a record whose kind field is 0x10000000 or 0x20000000 by passing it to the
// dispatcher's sink, then reports success.

struct Record {
    uint32_t field_00;
    uint32_t field_04;
    uint32_t field_08;
    volatile uint32_t flags;
};

struct DispatchSink {
    uint32_t field_00;
};

struct Dispatcher {
    uint64_t field_00[0x20];
    DispatchSink sink;
};

extern Dispatcher* DAT_1458d08a8;

void BSResource_EntryDBBase_ForceLoadEntry_3(DispatchSink* sink, Record* record);

bool lambda_ba57f66f_op_call(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = DAT_1458d08a8;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_3(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace f4m_1403e51c0

// @f4 0x1403e5200
// <lambda_ba57f66f6db4b4221e8966e9fa57003e>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1403e5210 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458d08a8;

void BSResource_EntryDBBase_ForceLoadEntry_3(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_ba57f66f(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458d08a8);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_3(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_1403e5210

// @f4 0x1403e5350
// BSTArray<NiPointer<TESObjectREFR>,BSTArrayHeapAllocator>::Add<TESObjectREFR *>   bstarray.inl:629
namespace f4m_1403e5360 {
// A reference-counted object the array keeps pointers to.
struct ReferencedObject_1403e5360 {
    void* dispatch;
    uint64_t unk08[4];
    long referenceCount;
};

// The array's element: keeps its object alive for as long as it is stored.
struct ObjectPointer_1403e5360 {
    ReferencedObject_1403e5360* object;

    explicit ObjectPointer_1403e5360(ReferencedObject_1403e5360* value) : object(value)
    {
        if (value)
            _InterlockedIncrement(&value->referenceCount);
    }
};

// A BSTArray of ObjectPointer on the heap allocator.
struct ObjectPointerArray_1403e5360 : BSTArrayHeapAllocator {
    BSTArrayBase base;
};

// Appends an object pointer, growing the block when needed; returns its index, or -1.
uint32_t BSTArray_Add(ObjectPointerArray_1403e5360* array, ReferencedObject_1403e5360* object)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(array);
    uint32_t index = array->base.AddUninitialized(allocator, array->capacity, sizeof(ObjectPointer_1403e5360));
    if (index != uint32_t(-1))
        new (static_cast<ObjectPointer_1403e5360*>(array->data) + index) ObjectPointer_1403e5360(object);
    return index;
}
}   // namespace f4m_1403e5360

// @f4 0x1403e53c0
// AddUnique<LOADED_CELL_DATA::AnimatedRefObject,BSTArrayHeapAllocator>   bstarrayalg.h:351
namespace f4m_1403e53d0 {
// One entry: a key and its value.
struct KeyedEntry
{
    uint32_t key;
    uint32_t value;
};

// BSTArray<KeyedEntry> laid out as allocator then count.
struct KeyedEntryArray
{
    BSTArrayHeapAllocator allocator;  // 0x00
    BSTArrayBase base;                // 0x10

    // Index of the entry with the same key, or -1.
    uint32_t Find(const KeyedEntry& entry) const
    {
        uint32_t index = (uint32_t)-1;
        uint32_t size = base.size;
        for (uint32_t i = 0; i < size && index == (uint32_t)-1; ++i)
        {
            if (static_cast<KeyedEntry*>(allocator.data)[i].key == entry.key)
                index = i;
        }
        return index;
    }

    // Appends a copy of the entry; returns its index, or -1 when the array cannot grow.
    uint32_t Append(const KeyedEntry& entry)
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
        uint32_t index = base.AddUninitialized(functor, allocator.capacity, sizeof(KeyedEntry));
        if (index != (uint32_t)-1)
        {
            KeyedEntry* slot = static_cast<KeyedEntry*>(allocator.data) + index;
            if (slot)
            {
                slot->key = entry.key;
                slot->value = entry.value;
            }
        }
        return index;
    }

    uint32_t AddUnique_f(const KeyedEntry& entry);
};

// Returns the index of the entry with the same key, appending a copy when there is none (-1 on failure).
uint32_t KeyedEntryArray::AddUnique_f(const KeyedEntry& entry)
{
    uint32_t index = Find(entry);
    if (index == (uint32_t)-1)
    {
        index = Append(entry);
    }
    return index;
}
}   // namespace f4m_1403e53d0

// @f4 0x1403e5460
// BSCRC32::CRC<BSMultiBoundNode *>   bscrc32.h:107
namespace f4m_1403e5470 {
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
}   // namespace f4m_1403e5470

// @f4 0x1403e5480
// BSCRC32::CRC<BSMultiBoundNode *>   bscrc32.h:96
namespace f4m_1403e5490 {
void BSCRC32_GenerateCRC(uint32_t*, uint64_t, uint32_t);

uint32_t BSCRC32_CRC_2(uint64_t* source, uint32_t scale, uint32_t count)
{
    uint32_t value;
    BSCRC32_GenerateCRC(&value, *source, scale);
    return value;
}
}   // namespace f4m_1403e5490

// @f4 0x1403e54a0
// BSCRC32::CRC<BSTTuple<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,unsigned int> >   bscrc32.h:107
namespace f4m_1403e54b0 {
extern "C" {
void BSCRC32_GenerateCRC(uint32_t* out, uint64_t value, uint32_t seed);
}

// BSCRC32_CRC_3: hash a 64-bit value with the supplied seed.
uint32_t BSCRC32_CRC_3(uint64_t* value, uint32_t seed)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *value, seed);
    return hash;
}
}   // namespace f4m_1403e54b0

// @f4 0x1403e54c0
// BSCRC32::CRC<BSTTuple<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,unsigned int> >   bscrc32.h:96
namespace f4m_1403e54d0 {
void BSCRC32_GenerateCRC(uint32_t*, uint64_t, uint32_t);

uint32_t BSCRC32_CRC_4(uint64_t* source, uint32_t scale, uint32_t count)
{
    uint32_t value;
    BSCRC32_GenerateCRC(&value, *source, scale);
    return value;
}
}   // namespace f4m_1403e54d0

// @f4 0x1403e5500
// BSTScatterTableKernel<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,NiNode *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSPointerHandle<TESOb   bstscattertable.h:606
namespace f4m_1403e5510 {
struct ScatterTableEntry1403e5510
{
    uint32_t key;
    uint64_t value;
    ScatterTableEntry1403e5510* next;
};

struct ScatterTable1403e5510
{
    uint32_t pad00;
    uint32_t capacity;
    uint32_t free;
    uint32_t good;
    ScatterTableEntry1403e5510* sentinel;
};

// src: reasoned name (BSTScatterTable remove: finds the key in its bucket chain and unlinks it)
bool ScatterTable_Remove_1403e5510(ScatterTable1403e5510* table, ScatterTableEntry1403e5510* entries, uint32_t hash, const uint32_t* key)
{
    bool removed = false;
    if (entries) {
        ScatterTableEntry1403e5510* entry = &entries[hash & (table->capacity - 1)];
        if (entry->next) {
            ScatterTableEntry1403e5510* previous = 0;
            do {
                if (entry->key == *key) {
                    removed = true;
                    ScatterTableEntry1403e5510* next = entry->next;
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
}   // namespace f4m_1403e5510

// @f4 0x1403e55d0
// BSTScatterTableKernel<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,TESForm *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSPointerHandle<TESO   bstscattertable.h:606
namespace f4m_1403e55e0 {
struct ScatterTableEntry1403e55e0
{
    uint32_t key;
    uint64_t value;
    ScatterTableEntry1403e55e0* next;
};

struct ScatterTable1403e55e0
{
    uint32_t pad00;
    uint32_t capacity;
    uint32_t free;
    uint32_t good;
    ScatterTableEntry1403e55e0* sentinel;
};

// src: reasoned name (BSTScatterTable remove: finds the key in its bucket chain and unlinks it)
bool ScatterTable_Remove_1403e55e0(ScatterTable1403e55e0* table, ScatterTableEntry1403e55e0* entries, uint32_t hash, const uint32_t* key)
{
    bool removed = false;
    if (entries) {
        ScatterTableEntry1403e55e0* entry = &entries[hash & (table->capacity - 1)];
        if (entry->next) {
            ScatterTableEntry1403e55e0* previous = 0;
            do {
                if (entry->key == *key) {
                    removed = true;
                    ScatterTableEntry1403e55e0* next = entry->next;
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
}   // namespace f4m_1403e55e0

// @f4 0x1403e5700
// Find<LOADED_CELL_DATA::AnimatedRefObject,ArrayEqualFunctor<LOADED_CELL_DATA::AnimatedRefObject,LOADED_CELL_DATA::AnimatedRefObject>,BSTArrayHeapAllocator,LOADED_CELL_DATA::AnimatedRefObject>   bstarrayalg.h:197
namespace f4m_1403e5710 {
struct Entry_1403e5710
{
    uint32_t id;                // 0x00
    uint32_t value;             // 0x04
};

struct EntryArray_1403e5710
{
    Entry_1403e5710* data;      // 0x00
    uint32_t capacity;          // 0x08
    uint32_t pad0C;
    uint32_t size;              // 0x10
};

// Returns the index (from start on) of the entry with the given id, or -1.
int Find_2(EntryArray_1403e5710* array, const uint32_t* id, uint32_t start)
{
    int index = -1;
    uint32_t count = array->size;
    for (uint32_t i = start; i < count; ++i)
    {
        if (index != -1)
            break;
        if (array->data[i].id == *id)
            index = i;
    }
    return index;
}
}   // namespace f4m_1403e5710

// @f4 0x1403e5750
// Find<LOADED_CELL_DATA::AnimatedRefObject,BSTArrayHeapAllocator,LOADED_CELL_DATA::AnimatedRefObject>   bstarrayalg.h:220
namespace f4m_1403e5760 {
// src: REASONED returns the first index with a matching key, or UINT32_MAX when absent.
uint32_t FindDwordKeyAt0Stride8(const BSTArrayHeapAllocator* entries, const uint32_t* key) {
    const auto* base = reinterpret_cast<const BSTArrayBase*>(entries + 1);
    uint32_t result = UINT32_MAX;
    for (uint32_t i = 0; i < base->size && result == UINT32_MAX; ++i) {
        const uint32_t* data = static_cast<const uint32_t*>(entries->data);
        if (data[static_cast<size_t>(i) * 2 + 0] == *key) {
            result = i;
        }
    }
    return result;
}
}   // namespace f4m_1403e5760

// @f4 0x1403e57a0
// Find<std::unique_ptr<`anonymous namespace'::QueuedNodeAttaches,std::default_delete<`anonymous namespace'::QueuedNodeAttaches> >,bool __cdecl(std::unique_ptr<`anonymous namespace'::QueuedNodeAttaches,s   bstarrayalg.h:197
namespace f4m_1403e57b0 {
namespace {
class QueuedNodeAttaches;
}

class NiNode;
template <class T>
class NiPointer {
    T* ptr;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {};

template <class T, class Predicate, class Allocator, class Value>
unsigned Find(const BSTArray<T, Allocator>&, const Value&, unsigned, Predicate&);

typedef std::unique_ptr<QueuedNodeAttaches> Attachment;
typedef NiPointer<NiNode> NodePointer;
typedef bool AttachmentPredicate(const Attachment&, const NodePointer&);

// src: PC_PDB_2019 0x1403e57b0
template <>
unsigned Find<Attachment, AttachmentPredicate, BSTArrayHeapAllocator, NodePointer>(
    const BSTArray<Attachment, BSTArrayHeapAllocator>& arArray, const NodePointer& arValue,
    unsigned aiStartIndex, AttachmentPredicate& arFunctor)
{
    unsigned found = ~0u;
    const unsigned size = arArray.size;
    for (unsigned i = aiStartIndex; i < size && found == ~0u; ++i) {
        if (arFunctor(static_cast<const Attachment*>(arArray.data)[i], arValue))
            found = i;
    }
    return found;
}
}   // namespace f4m_1403e57b0

// @f4 0x1403e5810
// Find<`anonymous namespace'::QueuedAttachData,bool __cdecl(A0x7639c49a::QueuedAttachData const &,BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> > const &),BSTObjectArenaHeapAlloc,BSPointerH   bstarrayalg.h:226
namespace f4m_1403e5820 {
struct QueueRecord
{
    void* payload;
};

struct QueuePage
{
    QueueRecord records[128];
    QueuePage* next;
};

struct QueueIterator
{
    QueueRecord* record;
    QueuePage* page;

    QueueIterator(QueueRecord* position, QueuePage* owner)
        : record(owner ? position : 0), page(owner) {}

    explicit QueueIterator(QueueRecord* finish) : record(finish), page(0) {}

    void Advance()
    {
        ++record;
        if (record >= page->records + 128)
        {
            page = page->next;
            if (page)
            {
                record = page->records;
            }
        }
    }

    bool operator!=(const QueueIterator& other) const
    {
        return record != other.record;
    }
};

struct PagedQueue
{
    QueuePage* firstPage;
    QueuePage** appendLink;
    QueuePage* lastPage;
    QueuePage* freePages;
    QueueRecord* writeCursor;
    QueueRecord* readCursor;

    QueueIterator End() const
    {
        QueueRecord* finish = writeCursor;
        if (lastPage && finish >= lastPage->records + 128 && lastPage->next)
        {
            finish = lastPage->next->records;
        }
        return QueueIterator(finish);
    }

    QueueIterator Begin() const
    {
        return readCursor == writeCursor
            ? End()
            : QueueIterator(readCursor, firstPage);
    }
};

typedef bool (*QueuePredicate)(const QueueRecord* record, void* context);

int32_t Find_f(const PagedQueue* queue, void* context, QueuePredicate predicate)
{
    int32_t index = 0;
    QueueIterator current = queue->Begin();
    const QueueIterator end = queue->End();
    for (; current != end; ++index, current.Advance())
    {
        if (predicate(current.record, context))
        {
            return index;
        }
    }
    return -1;
}
}   // namespace f4m_1403e5820

// @f4 0x1403e5910
// BSAnimationGraphManager::ForEachAnimationGraph<AnimationSystemUtils::VisithkbGraphFunctor<`anonymous namespace'::FindUserControlledClipGenerator> >   bsanimationgraphmanager.h:157
namespace f4m_1403e5920 {
// src: reasoned partial layouts for the graph state accessed by the visitor
struct AnimationGraphRuntimeState {
    std::aligned_storage<0x190, 8>::type graphData;
    bool hasUserControlledClip;
};

class BShkbAnimationGraph {
public:
    std::aligned_storage<0x370, 8>::type graphData;
    AnimationGraphRuntimeState* runtimeState;
};

extern const char* const* BShkbAnimationGraph_GetGraphTypeImpl(BShkbAnimationGraph* graph) throw(); // Q14: The graph getter performs no throwing work.
extern const char* BShkbAnimationGraph_GraphTypeName;

// src: PC_PDB_2019 (manager layout and graph functor)
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {};

template <class T, unsigned int InlineCount>
class BSTSmallArray;

template <>
class BSTSmallArray<BShkbAnimationGraph*, 1> {
public:
    uint32_t capacityAndFlags;
    union {
        BShkbAnimationGraph* inlineGraph;
        BShkbAnimationGraph** heapGraphs;
    };
    uint32_t size;

    BShkbAnimationGraph*& operator[](uint32_t index)
    {
        const uint32_t inlineStorageFlag = 0x80000000;
        return (capacityAndFlags & inlineStorageFlag ? &inlineGraph : heapGraphs)[index];
    }
};

class BSAnimationGraphChannel;
struct BSAnimationGraphEvent;

template <class T>
class BSTEventSink {
public:
    virtual ~BSTEventSink();
};

class BSIntrusiveRefCounted {
    uint32_t refCount;
};

struct BSAnimationGraphVariableCache {
    std::aligned_storage<0x40, 8>::type variables;
};

struct BSAnimationGraphEventQueueEntry {
    const char* eventName;
    const char* eventPayload;
};

namespace BSContainer {
    // src: reasoned iteration results
    enum ForEachResult {
        kStop,
        kContinue
    };
}

namespace {
    // src: PC_PDB_2019 (functor name)
    struct FindUserControlledClipGenerator {
        bool found;

        BSContainer::ForEachResult operator()(BShkbAnimationGraph& graph)
        {
            BSContainer::ForEachResult result = BSContainer::kContinue;
            AnimationGraphRuntimeState* state = graph.runtimeState;
            const bool hasUserControlledClip = state && state->hasUserControlledClip;
            if (hasUserControlledClip) {
                found = hasUserControlledClip;
                result = BSContainer::kStop;
            }
            return result;
        }
    };
}

namespace AnimationSystemUtils {
    template <class Functor>
    struct VisithkbGraphFunctor {
        Functor& rFunctor;

        BSContainer::ForEachResult operator()(BShkbAnimationGraph* const& graph) const
        {
            BSContainer::ForEachResult result = BSContainer::kContinue;
            if (graph && *BShkbAnimationGraph_GetGraphTypeImpl(graph) == BShkbAnimationGraph_GraphTypeName) {
                result = rFunctor(*graph);
            }
            return result;
        }
    };
}

class BSAnimationGraphManager : public BSTEventSink<BSAnimationGraphEvent>, public BSIntrusiveRefCounted {
public:
    template <class Functor>
    void ForEachAnimationGraph(Functor& arFunctor);

private:
    BSTArray<BSAnimationGraphChannel*> spBoundChannelA;
    BSTArray<BSAnimationGraphChannel*> spBumpedChannelA;
    BSTSmallArray<BShkbAnimationGraph*, 1> spGraphA;
    BSTArray<BSAnimationGraphManager*> spSubManagersA;
    BSTArray<BSAnimationGraphEventQueueEntry> EventQueueA;
    BSAnimationGraphVariableCache VariableCache;
    BSSpinLock slUpdateLock;
    BSSpinLock slDependentManagerLock;
    uint32_t uiActiveGraph;
    uint32_t uiGenerateDepth;
};

// src: PC_PDB_2019 (scope for the thread's allocation context)
class AutoMemContext {
    uint32_t previousContext;

public:
    explicit AutoMemContext(uint32_t context) : previousContext(etMemContextS)
    {
        etMemContextS = context;
    }

    void Restore() const
    {
        etMemContextS = previousContext;
    }
};

// src: PC_PDB_2019 0x1403e5920
template <>
void BSAnimationGraphManager::ForEachAnimationGraph(
    AnimationSystemUtils::VisithkbGraphFunctor<FindUserControlledClipGenerator>& arFunctor)
{
    // src: reasoned allocation context for animation graph traversal
    const uint32_t animationGraphContext = 0x73;
    // Q14: Save the context in the constructor and restore it after the lock scope.
    const AutoMemContext context(animationGraphContext);
    {
        BSAutoLock<BSSpinLock> lock(slUpdateLock);

        BSContainer::ForEachResult result = BSContainer::kContinue;
        for (uint32_t index = 0; index < spGraphA.size; ++index) {
            if (result != BSContainer::kContinue) {
                break;
            }

            result = arFunctor(spGraphA[index]);
        }
    }
    context.Restore();
}
}   // namespace f4m_1403e5920

// @f4 0x1403e5a40
// BSTScatterTableKernel<BSTScatterTableTraits<BSTTuple<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,unsigned int>,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashP   bstscattertable.h:342
namespace f4m_1403e5a50 {
// One bucket-chain entry: key (handle bits + tag), value, and the next entry.
// src: PDB 1.10.155
struct ScatterEntry
{
    unsigned int handleBits; // Key.First.iBits
    unsigned int keyTag;     // Key.Second
    unsigned int value;      // Value
    unsigned int reserved;   // aligns next to its natural boundary
    ScatterEntry* next;      // pNext
};

// Per-table kernel state. src: PDB 1.10.155
struct ScatterKernel
{
    unsigned int reserved0;
    unsigned int uiSize; // number of buckets, a power of two
    unsigned int reserved1;
    unsigned int reserved2;
    ScatterEntry* terminator; // pTerminator
};

// Finds a key in a scatter-table bucket chain and returns its value.
bool BSTScatterTableKernel_GetAt(ScatterKernel* table, const ScatterEntry* buckets,
                   unsigned int hashValue, const ScatterEntry* key,
                   unsigned int* outValue)
{
    const ScatterEntry* found = nullptr;
    if (buckets != nullptr)
    {
        const ScatterEntry* entry =
            &buckets[hashValue & (table->uiSize - 1)];
        if (entry != nullptr && entry->next != nullptr)
        {
            while (entry->handleBits != key->handleBits ||
                   entry->keyTag != key->keyTag)
            {
                entry = entry->next;
                if (entry == nullptr || entry == table->terminator)
                    goto finish;
            }
            found = entry;
        }
    }
finish:
    bool result = found != nullptr;
    if (result)
        *outValue = found->value;
    return result;
}
}   // namespace f4m_1403e5a50

// @f4 0x1403e5b40
// NiObjectNET::GetOrCreateExtraData<<lambda_0655501c8aed3d3d4b90103adca46176> >   niobjectnet.h:107
namespace f4m_1403e5b50 {
struct SubMap_1403e5b50 {
    uint64_t unk00[3];
    uint64_t lock;
};

extern "C" uint8_t DAT_1438cc980;
extern "C" uint32_t DAT_1438cce00;
extern "C" void MemoryManager_UpdateInitState(void* mgr, uint32_t* state);
extern "C" void* MemoryManager_Allocate(void* mgr, size_t size, uint32_t align, bool zero);
extern "C" void MemoryManager_Deallocate(void* mgr, void* ptr, bool zero);
extern "C" SubMap_1403e5b50* NiExtraDataContainer_ctor(void* ptr, uint32_t arg);
extern "C" void BSTArray_dtor(SubMap_1403e5b50* sub);
extern "C" void BSReadWriteLock_LockForWrite(void* lock);
extern "C" void BSReadWriteLock_UnlockWrite(void* lock);
extern "C" void NiExtraDataContainer_GetOrCreate(SubMap_1403e5b50* sub, void* a2, void* a3);
extern "C" __declspec(thread) uint32_t etMemContextS;

static inline void* GetMemMgr_1403e5b50() {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    return &DAT_1438cc980;
}

struct AutoWriteLock_1403e5b50 {
    void* lock;
    AutoWriteLock_1403e5b50(void* l) : lock(l) {
        BSReadWriteLock_LockForWrite(l);
    }
    ~AutoWriteLock_1403e5b50() {
        if (lock) {
            BSReadWriteLock_UnlockWrite(lock);
        }
    }
};

struct AutoTag_1403e5b50 {
    uint32_t prev;
    AutoTag_1403e5b50(uint32_t v) { prev = etMemContextS; etMemContextS = v; }
    ~AutoTag_1403e5b50() { etMemContextS = prev; }
};

struct Handler_1403e5b50 {
    uint64_t unk00[4];
    SubMap_1403e5b50* subMap;

    void Dispatch(void* a2, void* a3);
};

// Lazily initializes the sub-map under a TLS memory context and dispatches to it.
// src: reasoned name
void Handler_1403e5b50::Dispatch(void* a2, void* a3) {
    AutoTag_1403e5b50 tag(0x3c);
    if (!subMap) {
        void* mem = MemoryManager_Allocate(GetMemMgr_1403e5b50(), sizeof(SubMap_1403e5b50), 0, false);
        SubMap_1403e5b50* created = mem ? NiExtraDataContainer_ctor(mem, 1) : NULL;
        if (_InterlockedCompareExchange64((long long*)&subMap, (long long)created, 0) != 0 && created) {
            {
                AutoWriteLock_1403e5b50 guard(&created->lock);
            }
            BSTArray_dtor(created);
            MemoryManager_Deallocate(GetMemMgr_1403e5b50(), created, false);
        }
    }
    NiExtraDataContainer_GetOrCreate(subMap, a2, a3);
}
}   // namespace f4m_1403e5b50

// @f4 0x1403e5c90
// BSTScatterTableBase<BSTScatterTableTraits<BSTTuple<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,unsigned int>,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPol   bstscattertable.h:962
#pragma push_macro("SCATTER_TABLE_COUNTS_DECLARED")
namespace f4m_1403e5ca0 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);

#ifndef SCATTER_TABLE_COUNTS_DECLARED
#define SCATTER_TABLE_COUNTS_DECLARED
struct ScatterTableCounts {
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeOffset;
};
#endif

void BSTScatterTableBase_KillTable(unsigned char* table, void (*destroy)(void* key, void* value), bool releaseStorage)
{
    ScatterTableCounts& counts = *reinterpret_cast<ScatterTableCounts*>(table + 4);
    unsigned char*& entries = *reinterpret_cast<unsigned char**>(table + 32);
    if (entries) {
        unsigned char* entry = entries;
        for (uint32_t remaining = counts.capacity; remaining--; entry += 24) {
            void*& next = *reinterpret_cast<void**>(entry + 16);
            if (next) {
                destroy(entry, entry + 8);
                next = nullptr;
            }
        }
        if (releaseStorage) {
            unsigned char* storage = entries;
            if (DAT_1438cce00 != 2) {
                MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
            }
            MemoryManager_Deallocate(DAT_1438cc980, storage, false);
            counts.capacity = 0;
            entries = nullptr;
        }
    } else {
        counts.capacity = 0;
    }
    counts.freeCount = counts.capacity;
    counts.freeOffset = counts.capacity;
}
}   // namespace f4m_1403e5ca0
#pragma pop_macro("SCATTER_TABLE_COUNTS_DECLARED")

// @f4 0x1403e5d50
// BSTScatterTableBase<BSTScatterTableTraits<BSTTuple<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,unsigned int>,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPol   bstscattertable.h:962
namespace f4m_1403e5d60 {
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);

// Returns the memory manager, initialising it on first use.
inline MemoryManager* GetMemoryManager() {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    return &DAT_1438cc980;
}

struct MapKey {
    __forceinline MapKey(const MapKey& other) : first(other.first), second(other.second) {}

    uint32_t first;
    uint32_t second;
};

struct MapEntry {
    MapKey key;
    uint32_t value;
    uint32_t unk0c;
    MapEntry* next;
};

struct MapVisitor;
void lambda_929c5b2e_op_call(MapVisitor* visitor, MapKey* key, uint32_t value);

struct KeyMap {
    void BSTScatterTableBase_KillTable_2(MapVisitor* visitor, bool release);

    uint32_t unk00;
    uint32_t capacity;
    uint32_t free;
    uint32_t freeIndex;
    uint8_t unk10[0x10];
    MapEntry* entries;
};

// Reports and clears every used entry, optionally freeing the table.
void KeyMap::BSTScatterTableBase_KillTable_2(MapVisitor* visitor, bool release) {
    MapEntry* entry = entries;
    if (entry) {
        uint32_t remaining = capacity;
        while (remaining) {
            --remaining;
            if (entry->next) {
                MapKey key = entry->key;
                lambda_929c5b2e_op_call(visitor, &key, entry->value);
                entry->next = 0;
            }
            ++entry;
        }
        if (release) {
            MapEntry* block = entries;
            GetMemoryManager()->Deallocate(block, false);
            capacity = 0;
            entries = 0;
        }
    } else {
        capacity = 0;
    }
    free = capacity;
    freeIndex = capacity;
}
}   // namespace f4m_1403e5d60

// @f4 0x1403e5e20
// RemoveFirstEqual<LOADED_CELL_DATA::AnimatedRefObject,ArrayEqualFunctor<LOADED_CELL_DATA::AnimatedRefObject,LOADED_CELL_DATA::AnimatedRefObject>,BSTArrayHeapAllocator,LOADED_CELL_DATA::AnimatedRefObjec   bstarrayalg.h:409
namespace f4m_1403e5e30 {
// An animated reference stored in a loaded cell; its handle bits identify the object.  // src: PDB 1.10.155
struct AnimatedRefObject
{
    uint32_t handleBits;
    uint32_t reserved;
};

// Array of animated references held by a loaded cell.  // src: PDB 1.10.155
struct AnimatedRefArray : BSTArrayHeapAllocator, BSTArrayBase
{
};

// RemoveFirstEqual<LOADED_CELL_DATA::AnimatedRefObject, ArrayEqualFunctor<...>, BSTArrayHeapAllocator, ...>  // src: PDB 1.10.155
bool RemoveFirstEqual(AnimatedRefArray* arArray, const AnimatedRefObject* arValue, const void* arFunctor)
{
    uint32_t iSize = arArray->size;
    uint32_t iFound = 0xFFFFFFFFu;
    uint32_t i = 0;
    if (iSize != 0) {
        do {
            if (iFound != 0xFFFFFFFFu)
                break;
            if (((const AnimatedRefObject*)arArray->data)[i].handleBits == arValue->handleBits)
                iFound = i;
            ++i;
        } while (i < iSize);
        if (iFound != 0xFFFFFFFFu) {
            if (iSize == 1) {
                if (arArray->data != nullptr)
                    arArray->size = 0;
            } else {
                arArray->MoveItems(arArray->data, iFound, iFound + 1, iSize - iFound - 1, 8);
                --arArray->size;
            }
        }
    }
    return iFound != 0xFFFFFFFFu;
}
}   // namespace f4m_1403e5e30

// @f4 0x1403e5ec0
// RemoveFirstEqual<LOADED_CELL_DATA::AnimatedRefObject,BSTArrayHeapAllocator,LOADED_CELL_DATA::AnimatedRefObject>   bstarrayalg.h:417
namespace f4m_1403e5ed0 {
struct KeyEntry_1403e5ed0 {
    uint32_t unk00;                  
    uint32_t unk04;                  
};

struct KeyList_1403e5ed0 {
    BSTArrayHeapAllocator allocator; 
    BSTArrayBase base;               
};

bool RemoveFirstEqual_2(KeyList_1403e5ed0* list, uint32_t* value)
{
    uint32_t count = list->base.size;
    uint32_t index = ~0u;
    for (uint32_t i = 0; i < count && index == ~0u; ++i) {
        if (static_cast<KeyEntry_1403e5ed0*>(list->allocator.data)[i].unk00 == *value)
            index = i;
    }

    if (index != ~0u) {
        if (list->base.size == 1) {
            if (list->allocator.data != 0)
                list->base.size = 0;
        } else {
            list->base.MoveItems(list->allocator.data, index, index + 1,
                                 list->base.size - index - 1, sizeof(KeyEntry_1403e5ed0));
            --list->base.size;
        }
    }

    return index != ~0u;
}
}   // namespace f4m_1403e5ed0

// @f4 0x1403e5f60
// RemoveFirstEqual<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,ArrayEqualFunctor<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,BSPointerHandle<TESObjectREFR,BSUntypedPoin   bstarrayalg.h:409
namespace f4m_1403e5f70 {
// RemoveFirstEqual_3: removes the given value from an array of 32-bit values and says whether it was there: the first
// equal element is found, and the elements after it move down one place (an array of one element is just emptied).
// The array uses include/ BSTArray.h; the owning struct is a private stand-in in own words.

struct ValueArray
{
    bool RemoveFirstEqual_3(const uint32_t& value);

    uint32_t Find(const uint32_t& value) const
    {
        uint32_t index = 0xFFFFFFFF;
        uint32_t size = base.size;
        for (uint32_t i = 0; i < size && index == 0xFFFFFFFF; ++i)
        {
            if (static_cast<uint32_t*>(allocator.data)[i] == value)
                index = i;
        }
        return index;
    }

    void Clear()
    {
        if (allocator.data)
            base.size = 0;
    }

    void RemoveAt(uint32_t index)
    {
        if (base.size == 1)
            Clear();
        else
        {
            base.MoveItems(allocator.data, index, index + 1, base.size - index - 1, sizeof(uint32_t));
            --base.size;
        }
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

bool ValueArray::RemoveFirstEqual_3(const uint32_t& value)
{
    uint32_t index = Find(value);
    if (index != 0xFFFFFFFF)
        RemoveAt(index);
    return index != 0xFFFFFFFF;
}
}   // namespace f4m_1403e5f70

// @f4 0x1403e6000
// RemoveFirstEqual<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,BSTArrayHeapAllocator,BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> > >   bstarrayalg.h:417
namespace f4m_1403e6010 {
// RemoveFirstEqual_f: removes the given value from an array of 32-bit values and says whether it was there: the first
// equal element is found, and the elements after it move down one place (an array of one element is just emptied).
// The array uses include/ BSTArray.h; the owning struct is a private stand-in in own words.

struct ValueArray
{
    bool RemoveFirstEqual_f(const uint32_t& value);

    uint32_t Find(const uint32_t& value) const
    {
        uint32_t index = 0xFFFFFFFF;
        uint32_t size = base.size;
        for (uint32_t i = 0; i < size && index == 0xFFFFFFFF; ++i)
        {
            if (static_cast<uint32_t*>(allocator.data)[i] == value)
                index = i;
        }
        return index;
    }

    void Clear()
    {
        if (allocator.data)
            base.size = 0;
    }

    void RemoveAt(uint32_t index)
    {
        if (base.size == 1)
            Clear();
        else
        {
            base.MoveItems(allocator.data, index, index + 1, base.size - index - 1, sizeof(uint32_t));
            --base.size;
        }
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

bool ValueArray::RemoveFirstEqual_f(const uint32_t& value)
{
    uint32_t index = Find(value);
    if (index != 0xFFFFFFFF)
        RemoveAt(index);
    return index != 0xFFFFFFFF;
}
}   // namespace f4m_1403e6010

// @f4 0x1403e60a0
// BSTScatterTableKernel<BSTScatterTableTraits<BSMultiBoundNode *,BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSMultiBoun   bstscattertable.h:438
namespace f4m_1403e60b0 {
namespace BSCRC32 {
void GenerateCRC(unsigned int& arCRC, unsigned __int64 auiKey, unsigned int auiSeed);
}

struct BSMultiBoundNode;

struct PtrHandle { unsigned int uiBits; PtrHandle& operator=(const PtrHandle& arOther) { uiBits = arOther.uiBits; return *this; } };
struct HandleEntry {
    BSMultiBoundNode* key;
    PtrHandle value;
    HandleEntry* next;
};

struct NoOpFunctor {};

class HandleKernel {
public:
    char pad00[4];
    unsigned int uiCapacity;
    unsigned int uiFreeCount;
    unsigned int uiFreeIndex;
    HandleEntry* pSentinel;

    HandleEntry* BSTScatterTableKernel_GetNewEntry_2(HandleEntry* apEntries);
    bool BSTScatterTableKernel_SetAt_2(HandleEntry* apTable, unsigned int auiHashValue, BSMultiBoundNode* const& aKey, const PtrHandle& aValue, NoOpFunctor& arFunctor);
};

// src: PC_PDB_2019 0x1403e60b0
bool HandleKernel::BSTScatterTableKernel_SetAt_2(HandleEntry* apTable, unsigned int auiHashValue, BSMultiBoundNode* const& aKey, const PtrHandle& aValue, NoOpFunctor&)
{
    bool bResult = false;
    if (apTable) {
        HandleEntry* pEntry = &apTable[auiHashValue & (uiCapacity - 1)];
        if (!pEntry->next) {
            HandleEntry* pSent = pSentinel;
            pEntry->key = aKey;
            pEntry->value = aValue;
            pEntry->next = pSent;
            --uiFreeCount;
            bResult = true;
        } else {
            HandleEntry* pIter = pEntry;
            bool bFound = false;
            do {
                if (pIter->key == aKey) {
                    pIter->value = aValue;
                    bFound = true;
                    break;
                }
                pIter = pIter->next;
            } while (pIter != pSentinel);
            if (bFound) {
                bResult = true;
            } else {
                HandleEntry* pFree = BSTScatterTableKernel_GetNewEntry_2(apTable);
                if (pFree) {
                    unsigned int uiHash;
                    BSCRC32::GenerateCRC(uiHash, reinterpret_cast<unsigned __int64>(pEntry->key), 0);
                    HandleEntry* pHome = &apTable[uiHash & (uiCapacity - 1)];
                    if (pEntry == pHome) {
                        HandleEntry* pNext = pEntry->next;
                        pFree->key = aKey;
                        pFree->value = aValue;
                        pFree->next = pNext;
                        pEntry->next = pFree;
                    } else {
                        HandleEntry* pPrev = pHome;
                        while (pPrev->next != pEntry)
                            pPrev = pPrev->next;
                        memcpy_s(pFree, sizeof(HandleEntry), pEntry, sizeof(HandleEntry));
                        pPrev->next = pFree;
                        HandleEntry* pSent = pSentinel;
                        pEntry->key = aKey;
                        pEntry->value = aValue;
                        pEntry->next = pSent;
                    }
                    bResult = true;
                }
            }
        }
    }
    return bResult;
}
}   // namespace f4m_1403e60b0

// @f4 0x1403e6210
// BSTScatterTableKernel<BSTScatterTableTraits<TESObjectREFR *,TESObjectREFR *,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<TESObjectREFR *>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<TES   bstscattertable.h:438
namespace f4m_1403e6220 {
struct ScatterEntry_1403e6220 {
    uint64_t key;
    ScatterEntry_1403e6220* next;

    ScatterEntry_1403e6220(const uint64_t& newKey, ScatterEntry_1403e6220* nextEntry)
        : key(newKey), next(nextEntry) {}
};

struct ScatterTable_1403e6220;
extern ScatterEntry_1403e6220* BSTScatterTableKernel_GetNewEntry_3(ScatterTable_1403e6220* table, ScatterEntry_1403e6220* entries);
extern void BSCRC32_GenerateCRC(uint32_t* outHash, uint64_t key, uint32_t seed);

struct ScatterTable_1403e6220 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_1403e6220* sentinel;

    bool SetAt(ScatterEntry_1403e6220* entries, uint32_t hash, const uint64_t* key, const uint64_t* unusedVal);
};

// src: PC_PDB_2019 0x1403e6220
bool ScatterTable_1403e6220::SetAt(ScatterEntry_1403e6220* entries, uint32_t hash, const uint64_t* key, const uint64_t* unusedVal) {
    bool result = false;
    if (entries) {
        ScatterEntry_1403e6220* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry_1403e6220(*key, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterEntry_1403e6220* cur = entry;
            do {
                if (cur->key == *key) {
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);
            if (!result) {
                ScatterEntry_1403e6220* freeEntry = BSTScatterTableKernel_GetNewEntry_3(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC(&existingHash, entry->key, 0);
                    ScatterEntry_1403e6220* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        new (freeEntry) ScatterEntry_1403e6220(*key, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry_1403e6220), entry, sizeof(ScatterEntry_1403e6220));
                        home->next = freeEntry;
                        new (entry) ScatterEntry_1403e6220(*key, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_1403e6220

// @f4 0x1403e6340
// BSTScatterTableKernel<BSTScatterTableTraits<BSTTuple<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,unsigned int>,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashP   bstscattertable.h:438
namespace f4m_1403e6350 {
namespace BSCRC32 {
void GenerateCRC(unsigned int& arCRC, unsigned __int64 auiKey, unsigned int auiSeed);
}

struct HandleKey {
    unsigned int uiHandle;
    unsigned int uiIndex;
    bool operator==(const HandleKey& arOther) const { return uiHandle == arOther.uiHandle && uiIndex == arOther.uiIndex; }
    HandleKey& operator=(const HandleKey& arOther) { uiHandle = arOther.uiHandle; uiIndex = arOther.uiIndex; return *this; }
};
struct HandleEntry {
    HandleKey key;
    unsigned int value;
    HandleEntry* next;
};
struct NoOpFunctor {};

class HandleKernel {
public:
    char pad00[4];
    unsigned int uiCapacity;
    unsigned int uiFreeCount;
    unsigned int uiFreeIndex;
    HandleEntry* pSentinel;

    HandleEntry* BSTScatterTableKernel_GetNewEntry(HandleEntry* apEntries);
    bool BSTScatterTableKernel_SetAt_3(HandleEntry* apTable, unsigned int auiHashValue, const HandleKey& aKey, const unsigned int& aValue, NoOpFunctor& arFunctor);
};

// src: PC_PDB_2019 0x1403e6350
bool HandleKernel::BSTScatterTableKernel_SetAt_3(HandleEntry* apTable, unsigned int auiHashValue, const HandleKey& aKey, const unsigned int& aValue, NoOpFunctor&)
{
    bool bResult = false;
    if (apTable) {
        HandleEntry* pEntry = &apTable[auiHashValue & (uiCapacity - 1)];
        if (!pEntry->next) {
            HandleEntry* pSent = pSentinel;
            pEntry->key = aKey;
            pEntry->value = aValue;
            pEntry->next = pSent;
            --uiFreeCount;
            bResult = true;
        } else {
            HandleEntry* pIter = pEntry;
            bool bFound = false;
            do {
                if (pIter->key == aKey) {
                    pIter->value = aValue;
                    bFound = true;
                    break;
                }
                pIter = pIter->next;
            } while (pIter != pSentinel);
            if (bFound) {
                bResult = true;
            } else {
                HandleEntry* pFree = BSTScatterTableKernel_GetNewEntry(apTable);
                if (pFree) {
                    unsigned int uiHash;
                    BSCRC32::GenerateCRC(uiHash, *reinterpret_cast<const unsigned __int64*>(&pEntry->key), 0);
                    HandleEntry* pHome = &apTable[uiHash & (uiCapacity - 1)];
                    if (pEntry == pHome) {
                        HandleEntry* pNext = pEntry->next;
                        pFree->key = aKey;
                        pFree->value = aValue;
                        pFree->next = pNext;
                        pEntry->next = pFree;
                    } else {
                        HandleEntry* pPrev = pHome;
                        while (pPrev->next != pEntry)
                            pPrev = pPrev->next;
                        memcpy_s(pFree, sizeof(HandleEntry), pEntry, sizeof(HandleEntry));
                        pPrev->next = pFree;
                        HandleEntry* pSent = pSentinel;
                        pEntry->key = aKey;
                        pEntry->value = aValue;
                        pEntry->next = pSent;
                    }
                    bResult = true;
                }
            }
        }
    }
    return bResult;
}
}   // namespace f4m_1403e6350

// @f4 0x1403e64d0
// BSTScatterTableKernel<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,NiNode *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSPointerHandle<TESOb   bstscattertable.h:438
namespace f4m_1403e64e0 {
struct ScatterEntry_1403e64e0 {
    uint32_t key;
    uint64_t value;
    ScatterEntry_1403e64e0* next;

    ScatterEntry_1403e64e0(const uint32_t& newKey, const uint64_t& newValue, ScatterEntry_1403e64e0* nextEntry)
        : key(newKey), value(newValue), next(nextEntry) {}
};

struct ScatterTable_1403e64e0;
extern ScatterEntry_1403e64e0* BSTScatterTableKernel_GetNewEntry_4(ScatterTable_1403e64e0* table, ScatterEntry_1403e64e0* entries);
extern void BSCRC32_GenerateCRC_2(uint32_t* outHash, uint32_t key, uint32_t seed);

struct ScatterTable_1403e64e0 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_1403e64e0* sentinel;

    // src: reasoned name (insert key-value entry into scatter table without growing)
    bool InsertEntry(ScatterEntry_1403e64e0* entries, uint32_t hash, const uint32_t* key, const uint64_t* value);
};

bool ScatterTable_1403e64e0::InsertEntry(ScatterEntry_1403e64e0* entries, uint32_t hash, const uint32_t* key, const uint64_t* value) {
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
                ScatterEntry_1403e64e0* freeEntry = BSTScatterTableKernel_GetNewEntry_4(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC_2(&existingHash, entry->key, 0);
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
}   // namespace f4m_1403e64e0

// @f4 0x1403e6640
// BSTScatterTableKernel<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,TESForm *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSPointerHandle<TESO   bstscattertable.h:438
namespace f4m_1403e6650 {
struct ScatterEntry_1403e6650 {
    uint32_t key;
    uint64_t value;
    ScatterEntry_1403e6650* next;

    ScatterEntry_1403e6650(const uint32_t& newKey, const uint64_t& newValue, ScatterEntry_1403e6650* nextEntry)
        : key(newKey), value(newValue), next(nextEntry) {}
};

struct ScatterTable_1403e6650;
extern ScatterEntry_1403e6650* BSTScatterTableKernel_GetNewEntry_5(ScatterTable_1403e6650* table, ScatterEntry_1403e6650* entries);
extern void BSCRC32_GenerateCRC_2(uint32_t* outHash, uint32_t key, uint32_t seed);

struct ScatterTable_1403e6650 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_1403e6650* sentinel;

    // src: reasoned name (insert key-value entry into scatter table without growing)
    bool BSTScatterTableKernel_SetAt_4(ScatterEntry_1403e6650* entries, uint32_t hash, const uint32_t* key, const uint64_t* value);
};

bool ScatterTable_1403e6650::BSTScatterTableKernel_SetAt_4(ScatterEntry_1403e6650* entries, uint32_t hash, const uint32_t* key, const uint64_t* value) {
    bool result = false;
    if (entries) {
        ScatterEntry_1403e6650* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry_1403e6650(*key, *value, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterEntry_1403e6650* cur = entry;
            do {
                if (cur->key == *key) {
                    cur->value = *value;
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);

            if (!result) {
                ScatterEntry_1403e6650* freeEntry = BSTScatterTableKernel_GetNewEntry_5(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC_2(&existingHash, entry->key, 0);
                    ScatterEntry_1403e6650* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        new (freeEntry) ScatterEntry_1403e6650(*key, *value, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry_1403e6650), entry, sizeof(ScatterEntry_1403e6650));
                        home->next = freeEntry;
                        new (entry) ScatterEntry_1403e6650(*key, *value, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_1403e6650

// @f4 0x1403e67b0
// BSTScatterTableKernel<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,NiPointer<BSMultiBoundNode>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BS   bstscattertable.h:438
namespace f4m_1403e67c0 {
struct NiRefObj_1403e67c0 {
    virtual ~NiRefObj_1403e67c0();
    virtual void DeleteThis();
    volatile long refCount;
};

struct NiPtr_1403e67c0 {
    NiRefObj_1403e67c0* ptr;

    __forceinline NiPtr_1403e67c0& operator=(const NiPtr_1403e67c0& other) {
        NiRefObj_1403e67c0* old = ptr;
        NiRefObj_1403e67c0* p = other.ptr;
        if (old != p) {
            if (p) {
                _InterlockedIncrement(&p->refCount);
            }
            ptr = p;
            if (old && _InterlockedDecrement(&old->refCount) == 0) {
                old->DeleteThis();
            }
        }
        return *this;
    }

    NiPtr_1403e67c0(const NiPtr_1403e67c0& other) : ptr(other.ptr) {
        NiRefObj_1403e67c0* p = other.ptr;
        if (p) {
            _InterlockedIncrement(&p->refCount);
        }
        ptr = p;
    }
};

struct ScatterEntry_1403e67c0 {
    uint32_t key;
    NiPtr_1403e67c0 value;
    ScatterEntry_1403e67c0* next;

    ScatterEntry_1403e67c0(const uint32_t& newKey, const NiPtr_1403e67c0& newValue, ScatterEntry_1403e67c0* nextEntry)
        : key(newKey), value(newValue), next(nextEntry) {}
};

struct ScatterTable_1403e67c0;
extern ScatterEntry_1403e67c0* BSTScatterTableKernel_GetNewEntry_6(ScatterTable_1403e67c0* table, ScatterEntry_1403e67c0* entries);
extern void BSCRC32_GenerateCRC_2(uint32_t* outHash, uint32_t key, uint32_t seed);

struct ScatterTable_1403e67c0 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_1403e67c0* sentinel;

    bool SetAt(ScatterEntry_1403e67c0* entries, uint32_t hash, const uint32_t* key, const NiPtr_1403e67c0* value);
};

// src: PC_PDB_2019 0x1403e67c0
bool ScatterTable_1403e67c0::SetAt(ScatterEntry_1403e67c0* entries, uint32_t hash, const uint32_t* key, const NiPtr_1403e67c0* value) {
    bool result = false;
    if (entries) {
        ScatterEntry_1403e67c0* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry_1403e67c0(*key, *value, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterEntry_1403e67c0* cur = entry;
            do {
                if (cur->key == *key) {
                    cur->value = *value;
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);

            if (!result) {
                ScatterEntry_1403e67c0* freeEntry = BSTScatterTableKernel_GetNewEntry_6(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC_2(&existingHash, entry->key, 0);
                    ScatterEntry_1403e67c0* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        new (freeEntry) ScatterEntry_1403e67c0(*key, *value, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry_1403e67c0), entry, sizeof(ScatterEntry_1403e67c0));
                        home->next = freeEntry;
                        new (entry) ScatterEntry_1403e67c0(*key, *value, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_1403e67c0

// @f4 0x1403e6980
// BSTScatterTableBase<BSTScatterTableTraits<BSMultiBoundNode *,BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSMultiBoundN   bstscattertable.h:1058
namespace f4m_1403e6990 {
struct ScatterTable {
    uint64_t state;
    uint64_t count;
    uint64_t capacity;
    uint64_t flags;
    void* entries;
};

void BSTScatterTableBase_Rehash_3(ScatterTable* table);
void BSCRC32_GenerateCRC(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt_2(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_2(table, table->entries, keyHash, key, value, extra)) {
        BSTScatterTableBase_Rehash_3(table);
    }
}
}   // namespace f4m_1403e6990

// @f4 0x1403e6a10
// BSTScatterTableBase<BSTScatterTableTraits<TESObjectREFR *,TESObjectREFR *,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<TESObjectREFR *>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESOb   bstscattertable.h:1058
namespace f4m_1403e6a20 {
struct Entry
{
    const void* key;
    Entry* next;
};

struct PointerTable
{
    uint32_t state;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeHint;
    Entry* chainEnd;
    void* allocator;
    Entry* entries;
};

struct KeyPolicy;
struct InsertPolicy;

void BSCRC32_GenerateCRC(uint32_t* hash, const void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_5(PointerTable* table, Entry* entries, uint32_t hash,
                   const void* const* key, const KeyPolicy* keyPolicy,
                   const InsertPolicy* insertPolicy);
void BSTScatterTableBase_Rehash_4(PointerTable* table);

void BSTScatterTableBase_SetAtImpl_2(PointerTable* table, const void* const* key,
                   const KeyPolicy* keyPolicy, const InsertPolicy* insertPolicy)
{
    uint32_t computedHash;
    BSCRC32_GenerateCRC(&computedHash, *key, 0);
    const uint32_t hash = computedHash;
    while (!BSTScatterTableKernel_SetAt_5(table, table->entries, hash, key, keyPolicy, insertPolicy))
        BSTScatterTableBase_Rehash_4(table);
}
}   // namespace f4m_1403e6a20

// @f4 0x1403e6aa0
// BSTScatterTableBase<BSTScatterTableTraits<BSTTuple<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,unsigned int>,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPol   bstscattertable.h:1058
namespace f4m_1403e6ab0 {
struct ScatterTable {
    uint64_t state;
    uint64_t count;
    uint64_t capacity;
    uint64_t flags;
    void* entries;
};

void BSTScatterTableBase_Rehash(ScatterTable* table);
void BSCRC32_GenerateCRC(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt_3(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl_3(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_3(table, table->entries, keyHash, key, value, extra)) {
        BSTScatterTableBase_Rehash(table);
    }
}
}   // namespace f4m_1403e6ab0

// @f4 0x1403e6b30
// BSTScatterTableBase<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,NiNode *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSPointerHandle<TESObje   bstscattertable.h:1058
namespace f4m_1403e6b40 {
struct Key {
    uint32_t value;
};

struct Object {
    char field_00[0x20];
    void* field_20;
};

void BSCRC32_GenerateCRC_2(Key* key, uint32_t id, uint32_t flag);
bool BSTScatterTableKernel_SetAt_6(Object* object, void* first, uint32_t key, uint32_t* id, void* arg, void* extra);
void BSTScatterTableBase_Rehash_5(Object* object);

// Retries an operation until it succeeds.
void BSTScatterTableBase_SetAtImpl_4(Object* object, uint32_t* id, void* arg, void* extra)
{
    Key key;
    BSCRC32_GenerateCRC_2(&key, *id, 0);
    uint32_t value = key.value;
    while (!BSTScatterTableKernel_SetAt_6(object, object->field_20, value, id, arg, extra))
        BSTScatterTableBase_Rehash_5(object);
}
}   // namespace f4m_1403e6b40

// @f4 0x1403e6bc0
// BSTScatterTableBase<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,TESForm *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSPointerHandle<TESObj   bstscattertable.h:1058
namespace f4m_1403e6bd0 {
struct Key {
    uint32_t value;
};

struct Object {
    char field_00[0x20];
    void* field_20;
};

void BSCRC32_GenerateCRC_2(Key* key, uint32_t id, uint32_t flag);
bool BSTScatterTableKernel_SetAt_4(Object* object, void* first, uint32_t key, uint32_t* id, void* arg, void* extra);
void BSTScatterTableBase_Rehash_6(Object* object);

// Retries an operation until it succeeds.
void BSTScatterTableBase_SetAtImpl_5(Object* object, uint32_t* id, void* arg, void* extra)
{
    Key key;
    BSCRC32_GenerateCRC_2(&key, *id, 0);
    uint32_t value = key.value;
    while (!BSTScatterTableKernel_SetAt_4(object, object->field_20, value, id, arg, extra))
        BSTScatterTableBase_Rehash_6(object);
}
}   // namespace f4m_1403e6bd0

// @f4 0x1403e6c50
// BSTScatterTableBase<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,NiPointer<BSMultiBoundNode>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSPo   bstscattertable.h:1058
namespace f4m_1403e6c60 {
struct Key {
    uint32_t value;
};

struct Object {
    char field_00[0x20];
    void* field_20;
};

void BSCRC32_GenerateCRC_2(Key* key, uint32_t id, uint32_t flag);
bool BSTScatterTableKernel_SetAt_7(Object* object, void* first, uint32_t key, uint32_t* id, void* arg, void* extra);
void BSTScatterTableBase_Rehash_7(Object* object);

// Retries an operation until it succeeds.
void BSTScatterTableBase_SetAtImpl_6(Object* object, uint32_t* id, void* arg, void* extra)
{
    Key key;
    BSCRC32_GenerateCRC_2(&key, *id, 0);
    uint32_t value = key.value;
    while (!BSTScatterTableKernel_SetAt_7(object, object->field_20, value, id, arg, extra))
        BSTScatterTableBase_Rehash_7(object);
}
}   // namespace f4m_1403e6c60

// @f4 0x1403e6ce0
// BSVisit::TraverseScenegraphNPCollision<<lambda_35d787848a093e942668eb13e44efbab> >   bsnodevisitation.h:241
namespace f4m_1403e6cf0 {
struct Node;
struct Context;

struct NodeVtable {
    void* slots_00_1f[4];
    Node* (*getOwner)(Node* self);
    void* slots_28_c7[20];
    void* (*queryChild)(Node* self);
};

struct Node {
    NodeVtable* vtable;
    char pad_08[0xf8];
    Node* child;
    char pad_108[0x20];
    Node** items;
    char pad_130[2];
    unsigned short itemCount;
};

int lambda_35d78784_op_call(Context* context, Node* node);

// Visits a node's child, then recurses through the items of its owner.
int BSVisit_TraverseScenegraphNPCollision(Node* node, Context* context)
{
    unsigned int index = 0;
    int result = 0;
    if (node) {
        Node* child = node->child;
        if (child && child->vtable->queryChild(child)) {
            result = lambda_35d78784_op_call(context, child);
        }
        if (result == 2) {
            result = 0;
        } else {
            Node* owner = node->vtable->getOwner(node);
            if (owner) {
                unsigned int count = owner->itemCount;
                for (; index < count && result != 1; ++index) {
                    Node* item = owner->items[index];
                    result = BSVisit_TraverseScenegraphNPCollision(item, context);
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_1403e6cf0

// @f4 0x1403e6e40
// BSTArray<std::unique_ptr<`anonymous namespace'::QueuedNodeAttaches,std::default_delete<`anonymous namespace'::QueuedNodeAttaches> >,BSTArrayHeapAllocator>::BSTArray<std::unique_ptr<`anonymous namespac   bstarray.inl:43
namespace f4m_1403e6e50 {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace f4m_1403e6e50

// @f4 0x1403e71c0
// `anonymous namespace'::BSChildLockExtra::AutoLock::AutoLock   tesobjectcell_reference.cpp:160
namespace f4m_1403e71d0 {
// The type info for the lookup.  src: data in the executable
extern "C" char NodeChildLockTag_f[];

// The typed-object lookup.  src: traced callee
extern "C" void* NiObjectNET_GetExtraData(void* a2, void* p);

// The reference lock init.  src: traced callee
extern "C" void BSSpinLock_Lock(void* p, uint32_t v);

// The owner.  src: reasoned name
struct Obj {
    uint8_t m_pad000[0x108];
    uint64_t m_uField108;   // +0x108
};

// Looks the object up when the high flag is set.  src: reasoned name
void** BSChildLockExtra_AutoLock_ctor(void** out, Obj* a2)
{
    *out = 0;

    uint8_t bit = (uint8_t)(a2->m_uField108 >> 47) & 1;
    if (bit)
    {
        void* r = NiObjectNET_GetExtraData(a2, NodeChildLockTag_f);
        *out = r;

        if (r)
            BSSpinLock_Lock((char*)r + 0x18, 0);
    }

    return out;
}
}   // namespace f4m_1403e71d0

// @f4 0x1403e7210
// `anonymous namespace'::BSChildLockExtra::BSChildLockExtra   tesobjectcell_reference.cpp:145
namespace f4m_1403e7220 {
extern uint8_t DAT_142c876f8[];
extern uint8_t NodeChildLockTag_f[];
extern void NiExtraData_ctor(void* self);
extern void NiExtraData_SetName(void* self, void* name);

struct ChildLockExtra {
    void* vtbl;
    uint64_t pad[2];
    BSSpinLock lock;
};

ChildLockExtra* BSChildLockExtra_ctor(ChildLockExtra* p)
{
    NiExtraData_ctor(p);
    p->vtbl = DAT_142c876f8;
    p->lock.owningThread = 0;
    p->lock.lockCount = 0;
    p->lock;
    NiExtraData_SetName(p, NodeChildLockTag_f);
    return p;
}
}   // namespace f4m_1403e7220

// @f4 0x1403e72c0
// `anonymous namespace'::QueuedAttachData::QueuedAttachData   tesobjectcell_reference.cpp:217
namespace f4m_1403e72d0 {
extern "C" void TESObjectREFR_GetHandle(void* self, void* other);
extern "C" void LockChildAccess(void* self);

struct Cls_1403e72d0 {
    uint32_t unk00;
    uint8_t b04;
};

extern "C" Cls_1403e72d0* QueuedAttachData_ctor(Cls_1403e72d0* self, void* obj, uint8_t flag)
{
    TESObjectREFR_GetHandle(obj, self);
    self->b04 = flag;
    void** vtable = *reinterpret_cast<void***>(obj);
    typedef void* (*Fn)(void*);
    void* result = reinterpret_cast<Fn>(vtable[0x8C])(obj);
    void* p = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(result) + 0x28);
    if (p != nullptr) {
        LockChildAccess(p);
    }
    return self;
}
}   // namespace f4m_1403e72d0

// @f4 0x1403e7380
// BSTArray<std::unique_ptr<`anonymous namespace'::QueuedNodeAttaches,std::default_delete<`anonymous namespace'::QueuedNodeAttaches> >,BSTArrayHeapAllocator>::~BSTArray<std::unique_ptr<`anonymous namespa   bstarray.inl:155
namespace f4m_1403e7390 {
void BSTArray_Clear(void*, unsigned char);
void BSTArrayBase_dtor(unsigned char*);
void BSTArrayHeapAllocator_dtor(void*);

void BSTArray_dtor_2(void* apArg1)
{
    BSTArray_Clear(apArg1, 1);
    BSTArrayBase_dtor(reinterpret_cast<unsigned char*>(apArg1) + 0x10);
    BSTArrayHeapAllocator_dtor(apArg1);
}
}   // namespace f4m_1403e7390

// @f4 0x1403e7400
// BSTObjectArena<`anonymous namespace'::QueuedAttachData,BSTObjectArenaHeapAlloc,128>::~BSTObjectArena<`anonymous namespace'::QueuedAttachData,BSTObjectArenaHeapAlloc,128>   bstobjectarena.h:149
namespace f4m_1403e7410 {
struct Slot_1403e7410 {
    uint64_t f0;
};

struct Block_1403e7410 {
    Slot_1403e7410 slots[128];
    Block_1403e7410* next;
};

struct BlockQueue_1403e7410 {
    Block_1403e7410* head;
    Block_1403e7410** tailPtr;
    Block_1403e7410* tail;
    Block_1403e7410* freeList;
    Slot_1403e7410* writeCur;
    Slot_1403e7410* readCur;
    uint32_t count;

    void BSTObjectArenaHeapAlloc_Deallocate(Block_1403e7410* blk);
    void BSTObjectArena_dtor();
};

// src: reasoned name (BlockQueue destructor)
void BlockQueue_1403e7410::BSTObjectArena_dtor() {
    while (count != 0) {
        ++readCur;
        Slot_1403e7410* end = reinterpret_cast<Slot_1403e7410*>(&head->next);
        if (readCur >= end) {
            Block_1403e7410* next = *reinterpret_cast<Block_1403e7410**>(end);
            if (head == tail) {
                writeCur = 0;
                readCur = 0;
                tailPtr = &head;
                tail = 0;
            } else {
                readCur = next->slots;
            }
            BSTObjectArenaHeapAlloc_Deallocate(head);
            head = next;
        }
        --count;
    }
    while (head) {
        Block_1403e7410* next = head->next;
        if (head == tail) {
            writeCur = 0;
            readCur = 0;
            tailPtr = &head;
            tail = 0;
        } else {
            readCur = next->slots;
        }
        BSTObjectArenaHeapAlloc_Deallocate(head);
        head = next;
    }
    tail = 0;
    writeCur = 0;
    readCur = 0;
    tailPtr = &head;
    while (freeList) {
        Block_1403e7410* next = freeList->next;
        BSTObjectArenaHeapAlloc_Deallocate(freeList);
        freeList = next;
    }
}
}   // namespace f4m_1403e7410

// @f4 0x1403e7510
// BSTScatterTableBase<BSTScatterTableTraits<BSTTuple<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,unsigned int>,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPol   bstscattertable.h:1024
namespace f4m_1403e7520 {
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
}   // namespace f4m_1403e7520

// @f4 0x1403e7640
// std::unique_ptr<`anonymous namespace'::QueuedNodeAttaches,std::default_delete<`anonymous namespace'::QueuedNodeAttaches> >::~unique_ptr<`anonymous namespace'::QueuedNodeAttaches,std::default_delete<`a   memory:1398
namespace f4m_1403e7650 {
extern char DAT_1438cc980;
extern int DAT_1438cce00;

void MemoryManager_UpdateInitState(void* manager, int* state) throw();
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned) throw();

class Counted_1403e7650
{
public:
    virtual void v0();
    virtual void Destroy();
    volatile long refCount;     // 0x08
};

struct Member_1403e7650;
void BSTObjectArena_dtor(Member_1403e7650* member) throw();

struct Node_1403e7650
{
    Counted_1403e7650* owner;   // 0x00
    char pad08[8];
    char member[1];             // 0x10
};

void std_unique_ptr_dtor(Node_1403e7650** holder)
{
    Node_1403e7650* node = *holder;
    if (node)
    {
        BSTObjectArena_dtor((Member_1403e7650*)node->member);
        Counted_1403e7650* o = node->owner;
        if (o && _InterlockedDecrement(&o->refCount) == 0)
            o->Destroy();
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, node, false);
    }
}
}   // namespace f4m_1403e7650

// @f4 0x1403e7740
// `anonymous namespace'::QueuedNodeAttaches::~QueuedNodeAttaches
namespace f4m_1403e7750 {
uint64_t BSTObjectArena_dtor(uint64_t);
class DispatchInterface1403e7750_28 {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke() = 0;
};

uint64_t QueuedNodeAttaches_dtor(uint64_t arg1)
{
    const uint64_t callResult1 = BSTObjectArena_dtor((arg1 + 16));
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1);
    if (value2 == 0) {
        return callResult1;
    }
    const uint32_t atomicValue3 = static_cast<uint32_t>(reinterpret_cast<std::atomic<uint32_t>*>(value2 + 0x8)->fetch_sub(1) - 1);
    if (atomicValue3 != 0) {
        return callResult1;
    }
    return reinterpret_cast<DispatchInterface1403e7750_28*>(value2)->Invoke();
}
}   // namespace f4m_1403e7750

// @f4 0x1403e7790
// NiPointer<BSMultiBound>::operator=   nismartpointer.h:143
namespace f4m_1403e77a0 {
class OwnedRef {
public:
    virtual ~OwnedRef();
    virtual void OnLastReference();
    volatile long referenceCount;
};

// src: REASONED; Retains the new reference before releasing the old one.
OwnedRef** NiPointer_op_assign(OwnedRef** destination, OwnedRef* const* source) {
    auto next = *source;
    auto previous = *destination;
    if (previous != next) {
        if (next) {
            _InterlockedIncrement(&next->referenceCount);
        }
        *destination = next;
        if (previous && _InterlockedDecrement(&previous->referenceCount) == 0) {
            previous->OnLastReference();
        }
    }
    return destination;
}
}   // namespace f4m_1403e77a0

// @f4 0x1403e77d0
// NiPointer<BSMultiBoundNode>::operator=   nismartpointer.h:155
namespace f4m_1403e77e0 {
// Private stand-ins (Q5 debt): reference-counted objects with the count at
// +0x08 and the scalar-deleting entry at vft slot 1 (insights R1400: called
// with 1 in edx to free).
struct RefCounted42a {
    virtual void reset();
    virtual void deleteSelf(unsigned long flags);
    long count;                       // 0x08
};

struct RefCell42a {
    RefCounted42a* held;              // 0x00
};

// Replaces the held pointer: raises the newcomer's count, stores it, then
// drops the predecessor, freeing it when the count reaches zero.
RefCell42a* NiPointer_op_assign_2(RefCell42a* self, RefCounted42a* next)
{
    RefCounted42a* prev = self->held;

    if (prev != next) {
        if (next != NULL) {
            _InterlockedIncrement(&next->count);
        }
        self->held = next;
        if (prev != NULL) {
            if (_InterlockedDecrement(&prev->count) == 0) {
                prev->deleteSelf(reinterpret_cast<unsigned long>(next));
            }
        }
    }

    return self;
}
}   // namespace f4m_1403e77e0

// @f4 0x1403e79e0
// AnimationSystemUtils::VisithkbGraphFunctor<`anonymous namespace'::FindUserControlledClipGenerator>::operator()   animationsystemutils_visitor.h:28
namespace f4m_1403e79f0 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;

struct Object
{
    Object4* m0; // +0x0
};

struct Object2
{
    void* m0; // +0x0
};

struct Object3
{
    Object6* volatile m0; // +0x0
};

struct Object4
{
    uint8_t pad0[0x370];
    Object5* m370; // +0x370
};

struct Object5
{
    uint8_t pad0[0x190];
    unsigned char m190; // +0x190
};

struct Object6
{
    unsigned char m0; // +0x0
};

extern void* BShkbAnimationGraph_GraphTypeName;
Object2* BShkbAnimationGraph_GetGraphTypeImpl(void*, Object*);

int AnimationSystemUtils_VisithkbGraphFunctor_op_call(Object3* apArg1, Object* apArg2)
{
    int value7 = 1;
    if (apArg2->m0 != 0)
    {
        int value6 = 1;
        if ((BShkbAnimationGraph_GetGraphTypeImpl(apArg2->m0, apArg2))->m0 == BShkbAnimationGraph_GraphTypeName)
        {
            int value5 = 1;
            Object4* graph = (&apArg2->m0)[0];
            Object6* out = apArg1->m0;
            if (graph->m370 != 0)
            {
                int value4 = 1;
                if (graph->m370->m190 != 0)
                {
                    out->m0 = 1;
                    value4 = 0;
                }
                value5 = value4;
            }
            value6 = value5;
        }
        value7 = value6;
    }
    return value7;
}
}   // namespace f4m_1403e79f0

// @f4 0x1403e7a50
// std::default_delete<`anonymous namespace'::QueuedNodeAttaches>::operator()   memory:1149
namespace f4m_1403e7a60 {
struct Arg1;
class Type1_0;

struct Member10_Arg1
{
	char data[0x8];
};

struct Arg1
{
	Type1_0* p0;
	char pad08[0x8];
	Member10_Arg1 k10;
};

class Type1_0
{

public:
	virtual void V0();
	virtual void V1();
	volatile long u8;
};

extern unsigned int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
void BSTObjectArena_dtor(void*);
void MemoryManager_UpdateInitState(void*, void*);

void std_default_delete_op_call(void*, Arg1* apArg1)
{
	if (apArg1)
	{
	BSTObjectArena_dtor(&apArg1->k10);
	Type1_0* v0 = apArg1->p0;
	if (v0)
	{
	if (!_InterlockedDecrement(&v0->u8))
	{
	v0->V1();
	}
	}
	if (DAT_1438cce00 != 2)
	{
	MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
	}
	DAT_1438cc980.Deallocate(apArg1, false);
	}
}
}   // namespace f4m_1403e7a60

// @f4 0x1403e7ad0
// `anonymous namespace'::ApplyAllDecalsRefFunctor::operator()   tesobjectcell_reference.cpp:130
namespace f4m_1403e7ae0 {
void TESObjectREFR_ApplyDecal(void*, void*);

int ApplyAllDecalsRefFunctor_op_call(void* apArg1, void* apArg2)
{
    if (apArg2 != 0)
    {
        TESObjectREFR_ApplyDecal(apArg2, apArg2);
    }
    return 1;
}
}   // namespace f4m_1403e7ae0

// @f4 0x1403e7b20
// `anonymous namespace'::UpdateAllDecalsRefFunctor::operator()   tesobjectcell_reference.cpp:115
namespace f4m_1403e7b30 {
void TESObjectREFR_UpdateDecal(void*, void*);

int UpdateAllDecalsRefFunctor_op_call(void* apArg1, void* apArg2)
{
    if (apArg2 != 0)
    {
        TESObjectREFR_UpdateDecal(apArg2, apArg2);
    }
    return 1;
}
}   // namespace f4m_1403e7b30

// @f4 0x1403e7b40
// BSTScatterTableEntry<BSTTuple<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,unsigned int>,unsigned int,BSTScatterTableDefaultKVStorage>::`scalar deleting destructor'
namespace f4m_1403e7b50 {
extern int DAT_1438cce00;
extern uint64_t DAT_1438cc980;

struct OwnedObject
{
    uint64_t unk00;
    uint64_t unk08;
    void* payload;             // 0x10
};

void MemoryManager_UpdateInitState(uint64_t* heap, int* state);
void MemoryManager_Deallocate(uint64_t* heap, OwnedObject* object, int mode);

void* BSTScatterTableEntry_scalar_deleting_destructor(OwnedObject* object, uint32_t flags)
{
    object->payload = 0;

    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_1403e7b50

// @f4 0x1403e7b90
// std::unique_ptr<`anonymous namespace'::QueuedNodeAttaches,std::default_delete<`anonymous namespace'::QueuedNodeAttaches> >::`scalar deleting destructor'
namespace f4m_1403e7ba0 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    Object2* m0; // +0x0
};

struct Object2
{
    Object3* m0; // +0x0
    uint8_t pad8[0x8];
    unsigned char m10; // +0x10
};

struct Object3
{
    virtual void vf0();
    virtual void* vf1();
    int m8; // +0x8
};


extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void* BSTObjectArena_dtor(void*, int);
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);

Object* std_unique_ptr_scalar_deleting_destructor(Object* apArg1, int apArg2)
{
    void* value7 = apArg1->m0;
    if (apArg1->m0 != 0)
    {
        Object2* value = apArg1->m0;
        BSTObjectArena_dtor(&apArg1->m0->m10, apArg2);
        if (value->m0 != 0)
        {
            Object3* value3 = value->m0;
            long count0 = _InterlockedDecrement((long*)&value->m0->m8);
            if (count0 == 0)
            {
                value3->vf1();
            }
        }
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, value, 0);
        value7 = value;
    }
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
}   // namespace f4m_1403e7ba0

// @f4 0x1403e7c40
// `anonymous namespace'::ApplyAllDecalsRefFunctor::`scalar deleting destructor'
namespace f4m_1403e7c50 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void TESObjectCELL_IDecalRefFunctor_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* ApplyAllDecalsRefFunctor_scalar_deleting_destructor(void* object, uint32_t flags)
{
    TESObjectCELL_IDecalRefFunctor_dtor(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_1403e7c50

// @f4 0x1403e7ca0
// `anonymous namespace'::BSChildLockExtra::`scalar deleting destructor'
namespace f4m_1403e7cb0 {
struct ChildLockExtraVTable;
struct MemoryManager;

struct BSChildLockExtra
{
    const ChildLockExtraVTable* vtable;
};

extern const ChildLockExtraVTable DAT_142c876f8;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void NiExtraData_dtor(BSChildLockExtra* extra);
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

BSChildLockExtra* BSChildLockExtra_scalar_deleting_destructor(BSChildLockExtra* extra, uint32_t flags)
{
    extra->vtable = &DAT_142c876f8;
    NiExtraData_dtor(extra);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

        MemoryManager_Deallocate(&DAT_1438cc980, extra, false);
    }
    return extra;
}
}   // namespace f4m_1403e7cb0

// @f4 0x1403e7d00
// `anonymous namespace'::QueuedCellAttachManager::`scalar deleting destructor'
namespace f4m_1403e7d10 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
    uint8_t pad9[0xf];
    unsigned char m18; // +0x18
    uint8_t pad19[0xf];
    unsigned char m28; // +0x28
};

extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
extern void* DAT_1459d6e70;
void* BSTScatterTableBase_dtor(void*, int);
void* BSTArray_Clear(void*, unsigned char);
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);
void* BSTArrayBase_dtor(void*);
void* BSTArrayHeapAllocator_dtor(void*);

void* QueuedCellAttachManager_scalar_deleting_destructor(Object* apArg1, int apArg2)
{
    BSTScatterTableBase_dtor(&apArg1->m28, apArg2);
    BSTArray_Clear(&apArg1->m8, 1);
    BSTArrayBase_dtor(&apArg1->m18);
    BSTArrayHeapAllocator_dtor(&apArg1->m8);
    DAT_1459d6e70 = 0;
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
}   // namespace f4m_1403e7d10

// @f4 0x1403e7d90
// `anonymous namespace'::QueuedNodeAttaches::`scalar deleting destructor'
namespace f4m_1403e7da0 {
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

struct SharedObject;
struct SharedObjectMethods
{
    void (*Destroy)(SharedObject*);
    void (*DeleteThis)(SharedObject*);
};

struct SharedObject
{
    SharedObjectMethods* methods;
    long references;
};

struct EntryList
{
    void* entries;
};

void BSTObjectArena_dtor(EntryList* list);

struct EntryOwner
{
    SharedObject* shared;
    void* owner;
    EntryList list;
    EntryOwner* QueuedNodeAttaches_scalar_deleting_destructor(uint32_t flags);
};

EntryOwner* EntryOwner::QueuedNodeAttaches_scalar_deleting_destructor(uint32_t flags)
{
    BSTObjectArena_dtor(&list);
    SharedObject* object = shared;
    if (object && !_InterlockedDecrement(&object->references))
        object->methods->DeleteThis(object);

    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, this, false);
    }

    return this;
}
}   // namespace f4m_1403e7da0

// @f4 0x1403e7e00
// `anonymous namespace'::UpdateAllDecalsRefFunctor::`scalar deleting destructor'
namespace f4m_1403e7e10 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void TESObjectCELL_IDecalRefFunctor_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* UpdateAllDecalsRefFunctor_scalar_deleting_destructor(void* object, uint32_t flags)
{
    TESObjectCELL_IDecalRefFunctor_dtor(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_1403e7e10

// @f4 0x1403e7e60
// BSTArray<LOADED_CELL_DATA::AnimatedRefObject,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_1403e7e70 {
// LOADED_CELL_DATA::AnimatedRefObject
struct LOADED_CELL_DATA_AnimatedRefObject {
    LOADED_CELL_DATA_AnimatedRefObject(const LOADED_CELL_DATA_AnimatedRefObject& other)
    {
        value0 = other.value0;
        value1 = other.value1;
    }

    uint32_t value0;
    uint32_t value1;
};

// BSTArray<LOADED_CELL_DATA::AnimatedRefObject, BSTArrayHeapAllocator>
struct LOADED_CELL_DATA_AnimatedRefObjectArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(const LOADED_CELL_DATA_AnimatedRefObject& item);  // BSTArray::Add  // src: modding community (Buffout 4 PDB)
};

// Adds a copy of item at the end; returns its index, or -1 when the block could not grow.
uint32_t LOADED_CELL_DATA_AnimatedRefObjectArray::Add(const LOADED_CELL_DATA_AnimatedRefObject& item)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(LOADED_CELL_DATA_AnimatedRefObject));
    if (index != (uint32_t)-1) {
        new (&static_cast<LOADED_CELL_DATA_AnimatedRefObject*>(data)[index]) LOADED_CELL_DATA_AnimatedRefObject(item);
    }
    return index;
}
}   // namespace f4m_1403e7e70

// @f4 0x1403e7ed0
// BSTArray<std::unique_ptr<`anonymous namespace'::QueuedNodeAttaches,std::default_delete<`anonymous namespace'::QueuedNodeAttaches> >,BSTArrayHeapAllocator>::Add   bstarray.inl:602
namespace f4m_1403e7ee0 {
struct Object;
struct Arg1;
struct Elem2_0;

struct Object
{
	BSTArrayHeapAllocator k0;
	BSTArrayBase k10;
};

struct Arg1
{
	unsigned __int64 u0;
};

struct Elem2_0
{
	unsigned __int64 u0;
};



unsigned int BSTArray_Add_2(Object* apThis, Arg1* apArg1)
{
	unsigned int v0 = apThis->k0.capacity;
	BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> kLocalm18(&apThis->k0);
	unsigned int r0 = apThis->k10.AddUninitialized(kLocalm18, v0, 8);
	Elem2_0* v1 = (Elem2_0*)&((Elem2_0*)apThis->k0.data)[(unsigned __int64)((unsigned int)r0)];
	if (v1)
	{
	unsigned __int64 v2 = apArg1->u0;
	apArg1->u0 = 0;
	v1->u0 = (unsigned __int64)v2;
	}
	return r0;
}
}   // namespace f4m_1403e7ee0

// @f4 0x1403e7f30
// BSTObjectArena<`anonymous namespace'::QueuedAttachData,BSTObjectArenaHeapAlloc,128>::Add   bstobjectarena.h:185
namespace f4m_1403e7f40 {
extern "C" void* BSTObjectArena_Reserve(void* self);

struct Data_1403e7f40 {
    uint32_t value;
    uint8_t flag;
};

struct Obj_1403e7f40 {
    uint64_t unk00[6];
    uint32_t count;
};

extern "C" uint32_t BSTObjectArena_Add(Obj_1403e7f40* self, Data_1403e7f40* src)
{
    void* result = BSTObjectArena_Reserve(self);
    if (result != nullptr) {
        *reinterpret_cast<uint32_t*>(result) = src->value;
        *reinterpret_cast<uint8_t*>(reinterpret_cast<uint8_t*>(result) + 4) = src->flag;
    }
    return self->count - 1;
}
}   // namespace f4m_1403e7f40

// @f4 0x1403e7f80
// BSMultiBoundRoom::AddJoinedMultiBound   bsmultiboundroom.h:85
namespace f4m_1403e7f90 {
inline long AtomicDecrement(volatile long* v) { long count = _InterlockedDecrement(v); return count; }

// Reference-counted object: refcount at +0x8, virtual slot 1 deletes it.
struct RefObject_1403e7f90
{
    virtual ~RefObject_1403e7f90();
    virtual void DeleteThis();

    volatile long refCount;
};

// Smart pointer that holds a reference to its object.
struct Pointer_1403e7f90
{
    Pointer_1403e7f90(RefObject_1403e7f90* p) throw() : object(p) { if (object) _InterlockedIncrement(&object->refCount); }
    ~Pointer_1403e7f90() throw()
    {
        if (object && AtomicDecrement(&object->refCount) == 0)
            object->DeleteThis();
    }
    Pointer_1403e7f90& operator=(const Pointer_1403e7f90& other) throw()
    {
        RefObject_1403e7f90* old = object;
        if (old != other.object)
        {
            if (other.object)
                _InterlockedIncrement(&other.object->refCount);
            object = other.object;
            if (old && _InterlockedDecrement(&old->refCount) == 0)
                old->DeleteThis();
        }
        return *this;
    }

    RefObject_1403e7f90* object;
};

struct ListItem_1403e7f90
{
    ListItem_1403e7f90* next;
    ListItem_1403e7f90* prev;
    Pointer_1403e7f90 element;
};

struct Allocator_1403e7f90
{
    ListItem_1403e7f90* BSPointerAllocator_Allocate() throw();

    uint32_t count;
};

// Doubly linked pointer list (head, tail, allocator with the count).
struct PointerList_1403e7f90
{
    void AddTail(const Pointer_1403e7f90& element) throw()
    {
        ListItem_1403e7f90* item = allocator.BSPointerAllocator_Allocate();
        item->element = element;
        item->next = 0;
        item->prev = tail;
        if (tail)
            tail->next = item;
        else
            head = item;
        ++allocator.count;
        tail = item;
    }

    ListItem_1403e7f90* head;       // 0x180
    ListItem_1403e7f90* tail;       // 0x188
    Allocator_1403e7f90 allocator;  // 0x190
};

struct Owner_1403e7f90
{
    void BSMultiBoundRoom_AddJoinedMultiBound(RefObject_1403e7f90* object);

    char pad00[0x180];
    PointerList_1403e7f90 list;     // 0x180
};

// Appends the object to the list, holding a reference to it.
void Owner_1403e7f90::BSMultiBoundRoom_AddJoinedMultiBound(RefObject_1403e7f90* object)
{
    Pointer_1403e7f90 pointer(object);
    list.AddTail(pointer);
}
}   // namespace f4m_1403e7f90

// @f4 0x1403e80a0
// BSSimpleList<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> > >::AddTail   bssimplelist.inl:237
namespace f4m_1403e80b0 {
extern unsigned char DAT_1438cc980[];
extern unsigned DAT_1438cce00;

extern "C" void MemoryManager_UpdateInitState(void* cbuffer, unsigned* fence);
extern "C" void* MemoryManager_Allocate(void* cbuffer, size_t size, unsigned alignment, bool aligned);

struct TESObjectREFR;

template <unsigned N, unsigned M>
struct BSUntypedPointerHandle
{
    unsigned value;
};

template <class T, class H>
struct BSPointerHandle
{
    H handle;
};

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > RefHandle;
typedef BSSimpleList<RefHandle> RefList;
typedef RefList* (*RefAllocFn)(const RefHandle*, void*);

static inline RefList* InitRefListNode(RefList* node, const RefHandle& item)
{
    RefList** nodeNext = &node->m_pkNext;
    node->m_item = item;
    *nodeNext = nullptr;
    return node;
}

// src: PC_PDB_2019 0x1403e80b0
void BSSimpleList_AddTail(RefList* self, const RefHandle& item, RefAllocFn apAllocateFn, void* apArg)
{
    if (item.handle.value != 0)
    {
        RefList* last = self;
        RefList** next = &self->m_pkNext;
        if (*next)
        {
            do
            {
                last = *next;
                next = &last->m_pkNext;
            } while (*next);
        }

        if (last->m_item.handle.value != 0)
        {
            if (apAllocateFn)
            {
                RefHandle copy = item;
                last->m_pkNext = apAllocateFn(&copy, apArg);
            }
            else
            {
                if (DAT_1438cce00 != 2)
                    MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
                RefList* node = (RefList*)MemoryManager_Allocate(DAT_1438cc980, 0x10, 0, false);
                last->m_pkNext = node ? InitRefListNode(node, item) : node;
            }
        }
        else
            last->m_item = item;
    }
}
}   // namespace f4m_1403e80b0

// @f4 0x1403e8180
// NiTPointerListBase<NiTPointerAllocator<unsigned __int64>,BSPortal *>::AddTail   nitpointerlistbase.inl:220
namespace f4m_1403e8190 {
// One link of the intrusive list: the chain pointers and the stored value.
// src: reasoned name
struct ListNode {
    ListNode* next;  // +0x00
    ListNode* prev;  // +0x08
    void* value;     // +0x10
};

// The list head, tail and length.  src: reasoned name
struct ValueList {
    ListNode* head;   // +0x00
    ListNode* tail;   // +0x08
    uint32_t count;   // +0x10
};

// Takes a fresh node from the pool.  src: reasoned name
extern "C" ListNode* BSPointerAllocator_Allocate(void* pool);

// Appends the value to the list.  src: reasoned name
void NiTPointerListBase_AddTail(ValueList* self, void** value)
{
    ListNode* node = BSPointerAllocator_Allocate(&self->count);

    node->value = *value;
    node->next = NULL;
    node->prev = self->tail;

    if (self->tail != NULL)
        self->tail->next = node;
    else
        self->head = node;

    ++self->count;
    self->tail = node;
}
}   // namespace f4m_1403e8190

// @f4 0x1403e81e0
// NiTPointerListBase<NiTPointerAllocator<unsigned __int64>,NiPointer<BSMultiBound> >::AddTail   nitpointerlistbase.inl:220
namespace f4m_1403e81f0 {
struct RefObject {
    virtual void slot0();
    virtual void DeleteThis();
    long refCount;
};

struct ListNode {
    ListNode* next;
    ListNode* previous;
    RefObject* item;
};

struct List {
    ListNode* head;
    ListNode* tail;
    unsigned int count;
};

extern ListNode* BSPointerAllocator_Allocate(unsigned int* pool);

// Appends a node holding a counted reference to the list.
void NiTPointerListBase_AddTail_2(List* list, RefObject** value)
{
    ListNode* node = BSPointerAllocator_Allocate(&list->count);
    RefObject* old = node->item;
    RefObject* item = *value;
    if (old != item) {
        if (item) {
            _InterlockedIncrement(&item->refCount);
        }
        node->item = item;
        if (old) {
            unsigned int newRefCount = _InterlockedDecrement(&old->refCount);
            if (newRefCount == 0) {
                old->DeleteThis();
            }
        }
    }
    node->next = 0;
    node->previous = list->tail;
    if (list->tail) {
        list->tail->next = node;
    } else {
        list->head = node;
    }
    ++list->count;
    list->tail = node;
}
}   // namespace f4m_1403e81f0

// @f4 0x1403e8270
// BSTArray<LOADED_CELL_DATA::AnimatedRefObject,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_1403e8280 {
struct LOADED_CELL_DATA_AnimatedRefObject;  // LOADED_CELL_DATA::AnimatedRefObject

// BSTArray<LOADED_CELL_DATA::AnimatedRefObject, BSTArrayHeapAllocator>
struct LOADED_CELL_DATA_AnimatedRefObjectArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t LOADED_CELL_DATA_AnimatedRefObjectArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 8  /* sizeof(LOADED_CELL_DATA::AnimatedRefObject) */);
}
}   // namespace f4m_1403e8280

// @f4 0x1403e82b0
// BSTArray<std::unique_ptr<`anonymous namespace'::QueuedNodeAttaches,std::default_delete<`anonymous namespace'::QueuedNodeAttaches> >,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_1403e82c0 {
struct Std_unique_ptrAnonymous_namespace_QueuedNodeAttaches;  // std::unique_ptr<`anonymous_namespace'::QueuedNodeAttaches>

// BSTArray<std::unique_ptr<`anonymous_namespace'::QueuedNodeAttaches>, BSTArrayHeapAllocator>
struct Std_unique_ptrAnonymous_namespace_QueuedNodeAttachesArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t Std_unique_ptrAnonymous_namespace_QueuedNodeAttachesArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 8  /* sizeof(std::unique_ptr<`anonymous_namespace'::QueuedNodeAttaches>) */);
}
}   // namespace f4m_1403e82c0

// @f4 0x1403e82f0
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSMultiBoundNode *,BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,BSTScatterTableDefaultKVStorage> >::Allocate   bstscattertable.h:1665
namespace f4m_1403e8300 {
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

// BSTScatterTableEntry<BSMultiBoundNode*, BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>>>: one slot of the hash table.
struct BSMultiBoundNodeBSPointerHandleTESObjectREFRBSUntypedPointerHandle215Entry {
    void* key;
    uint32_t value;
    BSMultiBoundNodeBSPointerHandleTESObjectREFRBSUntypedPointerHandle215Entry* next;
};

// BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSMultiBoundNode*, BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>>>>
struct BSMultiBoundNodeBSPointerHandleTESObjectREFRBSUntypedPointerHandle215EntryAllocator {
    // BSTScatterTableHeapAllocator::Allocate  // src: modding community (Buffout 4 PDB)
    void* BSTScatterTableHeapAllocator_Allocate(uint32_t count);
};

// Allocates the entry block for count entries.
void* BSMultiBoundNodeBSPointerHandleTESObjectREFRBSUntypedPointerHandle215EntryAllocator::BSTScatterTableHeapAllocator_Allocate(uint32_t count)
{
    return GetMemoryManager().MemoryManager_Allocate(count * sizeof(BSMultiBoundNodeBSPointerHandleTESObjectREFRBSUntypedPointerHandle215Entry), 0, false);
}
}   // namespace f4m_1403e8300

// @f4 0x1403e8340
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESObjectREFR *,TESObjectREFR *,BSTSetKeyValuePolicy> >::Allocate   bstscattertable.h:1665
namespace f4m_1403e8350 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void* MemoryManager_Allocate(void* manager, uint64_t size, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_2(void*, uint32_t count)
{
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    return MemoryManager_Allocate(DAT_1438cc980, static_cast<uint64_t>(count) * 16, 0, false);
}
}   // namespace f4m_1403e8350

// @f4 0x1403e8390
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSTTuple<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,unsigned int>,unsigned int,BSTScatterTableDefaultKVStorage> >::Allocate   bstscattertable.h:1665
namespace f4m_1403e83a0 {
class MemoryManager;
extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool alignmentRequired);

// src: memory manager allocation with a 24-byte element stride.
void* Allocate24ByteEntries_1403e83a0(void*, uint32_t count)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    return MemoryManager_Allocate(&DAT_1438cc980, static_cast<size_t>(count) * 24, 0, false);
}
}   // namespace f4m_1403e83a0

// @f4 0x1403e83e0
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,NiNode *,BSTScatterTableDefaultKVStorage> >::Allocate   bstscattertable.h:1665
namespace f4m_1403e83f0 {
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

// BSTScatterTableEntry<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>>, NiNode*>: one slot of the hash table.
struct BSPointerHandleTESObjectREFRBSUntypedPointerHandle215NiNodeEntry {
    uint32_t key;
    void* value;
    BSPointerHandleTESObjectREFRBSUntypedPointerHandle215NiNodeEntry* next;
};

// BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>>, NiNode*>>
struct BSPointerHandleTESObjectREFRBSUntypedPointerHandle215NiNodeEntryAllocator {
    // BSTScatterTableHeapAllocator::Allocate  // src: modding community (Buffout 4 PDB)
    void* BSTScatterTableHeapAllocator_Allocate_3(uint32_t count);
};

// Allocates the entry block for count entries.
void* BSPointerHandleTESObjectREFRBSUntypedPointerHandle215NiNodeEntryAllocator::BSTScatterTableHeapAllocator_Allocate_3(uint32_t count)
{
    return GetMemoryManager().MemoryManager_Allocate(count * sizeof(BSPointerHandleTESObjectREFRBSUntypedPointerHandle215NiNodeEntry), 0, false);
}
}   // namespace f4m_1403e83f0

// @f4 0x1403e8430
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,TESForm *,BSTScatterTableDefaultKVStorage> >::Allocate   bstscattertable.h:1665
namespace f4m_1403e8440 {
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

// BSTScatterTableEntry<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>>, TESForm*>: one slot of the hash table.
struct BSPointerHandleTESObjectREFRBSUntypedPointerHandle215TESFormEntry {
    uint32_t key;
    void* value;
    BSPointerHandleTESObjectREFRBSUntypedPointerHandle215TESFormEntry* next;
};

// BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>>, TESForm*>>
struct BSPointerHandleTESObjectREFRBSUntypedPointerHandle215TESFormEntryAllocator {
    // BSTScatterTableHeapAllocator::Allocate  // src: modding community (Buffout 4 PDB)
    void* BSTScatterTableHeapAllocator_Allocate_4(uint32_t count);
};

// Allocates the entry block for count entries.
void* BSPointerHandleTESObjectREFRBSUntypedPointerHandle215TESFormEntryAllocator::BSTScatterTableHeapAllocator_Allocate_4(uint32_t count)
{
    return GetMemoryManager().MemoryManager_Allocate(count * sizeof(BSPointerHandleTESObjectREFRBSUntypedPointerHandle215TESFormEntry), 0, false);
}
}   // namespace f4m_1403e8440

// @f4 0x1403e8480
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,NiPointer<BSMultiBoundNode>,BSTScatterTableDefaultKVStorage> >::Allocate   bstscattertable.h:1665
namespace f4m_1403e8490 {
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

// BSTScatterTableEntry<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>>, NiPointer<BSMultiBoundNode>>: one slot of the hash table.
struct BSPointerHandleTESObjectREFRBSUntypedPointerHandle215NiPointerBSMultiBoundNodeEntry {
    uint32_t key;
    void* value;
    BSPointerHandleTESObjectREFRBSUntypedPointerHandle215NiPointerBSMultiBoundNodeEntry* next;
};

// BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>>, NiPointer<BSMultiBoundNode>>>
struct BSPointerHandleTESObjectREFRBSUntypedPointerHandle215NiPointerBSMultiBoundNodeEntryAllocator {
    // BSTScatterTableHeapAllocator::Allocate  // src: modding community (Buffout 4 PDB)
    void* BSTScatterTableHeapAllocator_Allocate_5(uint32_t count);
};

// Allocates the entry block for count entries.
void* BSPointerHandleTESObjectREFRBSUntypedPointerHandle215NiPointerBSMultiBoundNodeEntryAllocator::BSTScatterTableHeapAllocator_Allocate_5(uint32_t count)
{
    return GetMemoryManager().MemoryManager_Allocate(count * sizeof(BSPointerHandleTESObjectREFRBSUntypedPointerHandle215NiPointerBSMultiBoundNodeEntry), 0, false);
}
}   // namespace f4m_1403e8490

// @f4 0x1403e84d0
// BSTObjectArena<`anonymous namespace'::QueuedAttachData,BSTObjectArenaHeapAlloc,128>::Begin   bstobjectarena.h:554
namespace f4m_1403e84e0 {
struct Page
{
    unsigned char data[0x400];
    Page* next;
};

struct Position
{
    Position(unsigned char* where, void* owner) : where(where), owner(owner) {}

    unsigned char* where;
    void* owner;
};

class PagedBuffer
{
public:
    unsigned char* StartPosition() const
    {
        unsigned char* where = start;
        if (page && where >= page->data + 0x400 && page->next)
            where = page->next->data;
        return where;
    }

    Position BSTObjectArena_Begin() const;

    void* owner;
    uint8_t unknown008[0x8];
    Page* page;
    uint8_t unknown018[0x8];
    unsigned char* start;
    unsigned char* current;
};

Position PagedBuffer::BSTObjectArena_Begin() const
{
    return current == start ? Position(StartPosition(), 0) : Position(owner ? current : 0, owner);
}
}   // namespace f4m_1403e84e0

// @f4 0x1403e8540
// BSTArray<std::unique_ptr<`anonymous namespace'::QueuedNodeAttaches,std::default_delete<`anonymous namespace'::QueuedNodeAttaches> >,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_1403e8550 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    int m10; // +0x10
};

struct Object2
{
    Object3* m0; // +0x0
};

struct Object3
{
    Object4* m0; // +0x0
    uint8_t pad8[0x8];
    unsigned char m10; // +0x10
};

struct Object4
{
    virtual void vf0();
    virtual void* vf1();
    int m8; // +0x8
};


extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void* BSTObjectArena_dtor(void*);
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);
void* BSTArrayHeapAllocator_Deallocate(Object*);

void BSTArray_Clear(Object* apArg1, unsigned char apArg2)
{
    Object2* value14 = (Object2*)apArg1->m0;
    if (apArg1->m0 != 0)
    {
        Object2* value12 = (Object2*)apArg1->m0;
        if (apArg1->m10 != 0)
        {
            void* value = apArg1->m0;
            int value2 = apArg1->m10;
            Object2* cur = (Object2*)value;
            unsigned __int64 cur2 = (unsigned int)value2;
            void* value11;
            do
            {
                value11 = cur->m0;
                if (cur->m0 != 0)
                {
                    Object3* value5 = cur->m0;
                    BSTObjectArena_dtor(&cur->m0->m10);
                    if (value5->m0 != 0)
                    {
                        Object4* value7 = value5->m0;
                        long count0 = _InterlockedDecrement((long*)&value5->m0->m8);
                        if (count0 == 0)
                        {
                            value7->vf1();
                        }
                    }
                    if (DAT_1438cce00 != 2)
                    {
                        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
                    }
                    MemoryManager_Deallocate(DAT_1438cc980, value5, 0);
                    value11 = value5;
                }
                cur = (Object2*)((uint8_t*)cur + 0x8);
                cur2 = cur2 - 1;
            } while ((cur2) != 0);
            value12 = cur;
        }
        if (apArg2 != 0)
        {
            BSTArrayHeapAllocator_Deallocate(apArg1);
        }
        apArg1->m10 = 0;
        value14 = value12;
    }
}
}   // namespace f4m_1403e8550

// @f4 0x1403e8620
// BSTObjectArena<`anonymous namespace'::QueuedAttachData,BSTObjectArenaHeapAlloc,128>::Clear   bstobjectarena.h:367
namespace f4m_1403e8630 {
struct QueuePage_1403e8630 {
    uint64_t items[128];
    QueuePage_1403e8630* next;
};

struct PagedQueue_1403e8630 {
    QueuePage_1403e8630* headPage;
    QueuePage_1403e8630** tailNextPtr;
    QueuePage_1403e8630* tailPage;
    QueuePage_1403e8630* freePages;
    uint64_t* writePtr;
    uint64_t* readPtr;
    uint32_t count;

    void ReleaseHeadPage(bool freeMem);
};

extern void BSTObjectArenaHeapAlloc_Deallocate(PagedQueue_1403e8630* queue, QueuePage_1403e8630* page);

inline void PagedQueue_1403e8630::ReleaseHeadPage(bool freeMem) {
    QueuePage_1403e8630* next = headPage->next;
    if (headPage == tailPage) {
        writePtr = 0;
        readPtr = 0;
        tailNextPtr = &headPage;
        tailPage = 0;
    } else {
        readPtr = next->items;
    }
    if (freeMem) {
        BSTObjectArenaHeapAlloc_Deallocate(this, headPage);
    } else {
        headPage->next = freePages;
        freePages = headPage;
    }
    headPage = next;
}

// src: reasoned name (clear POD paged queue entries and optionally release page pool)
void ClearPagedQueue_1403e8630(PagedQueue_1403e8630* q, bool freeAll) {
    while (q->count != 0) {
        ++q->readPtr;
        if (q->readPtr >= q->headPage->items + 128) {
            q->ReleaseHeadPage(freeAll);
        }
        --q->count;
    }
    while (q->headPage != 0) {
        q->ReleaseHeadPage(freeAll);
    }
    q->tailPage = 0;
    q->writePtr = 0;
    q->readPtr = 0;
    q->tailNextPtr = &q->headPage;
    if (freeAll) {
        while (q->freePages != 0) {
            QueuePage_1403e8630* next = q->freePages->next;
            BSTObjectArenaHeapAlloc_Deallocate(q, q->freePages);
            q->freePages = next;
        }
    }
}
}   // namespace f4m_1403e8630

// @f4 0x1403e8760
// BSTObjectArena<`anonymous namespace'::QueuedAttachData,BSTObjectArenaHeapAlloc,128>::ClearFront   bstobjectarena.h:346
namespace f4m_1403e8770 {
extern "C" void BSTObjectArenaHeapAlloc_Deallocate(void* q, void* page);

struct Page_1403e8770 {
    uint64_t items[128];
    Page_1403e8770* next;
};

struct ChunkQueue_1403e8770 {
    Page_1403e8770* head;
    Page_1403e8770** tailNext;
    Page_1403e8770* tail;
    Page_1403e8770* freeList;
    uint64_t* headPtr;
    uint64_t* curItem;
    uint32_t count;
};

// src: reasoned name
void PopFrontPage_1403e8770(ChunkQueue_1403e8770* q, bool freePages)
{
    unsigned char take = freePages;
    q->curItem += 1;
    Page_1403e8770* cur = q->head;
    uint64_t* pageEnd = cur->items + 128;
    if (q->curItem < pageEnd) {
        q->count -= 1;
        return;
    }
    Page_1403e8770* next = cur->next;
    if (cur == q->tail) {
        q->tailNext = &q->head;
        q->headPtr = 0;
        q->curItem = 0;
        q->tail = 0;
    } else {
        q->curItem = next->items;
    }
    if (take) {
        BSTObjectArenaHeapAlloc_Deallocate(q, cur);
        q->head = next;
    } else {
        cur->next = q->freeList;
        Page_1403e8770* oldHead = q->head;
        q->head = next;
        q->freeList = oldHead;
    }
    q->count -= 1;
}
}   // namespace f4m_1403e8770

// @f4 0x1403e88d0
// BSTSingletonSDMOpStaticBuffer<`anonymous namespace'::QueuedCellAttachManager>::Create   bstsingleton.h:217
namespace f4m_1403e88e0 {
extern int DAT_1459d6eb4;
extern int DAT_1459d6ed0;
extern unsigned char DAT_1436e8db8[];
extern unsigned char DAT_1459d6e80[];
extern unsigned char DAT_1459d6e88[];
extern unsigned char DAT_1459d6e98[];
extern void* DAT_1459d6e70;
extern void* DAT_1459d6eac;
extern void* DAT_1459d6eb8;
extern void* DAT_1459d6ec8;
void BSTArrayBase_ctor(void*);
void BSTArrayHeapAllocator_ctor(void*);

void* BSTSingletonSDMOpStaticBuffer_Create()
{
    DAT_1459d6e70 = DAT_1459d6e80;
    BSTArrayHeapAllocator_ctor(DAT_1459d6e88);
    BSTArrayBase_ctor(DAT_1459d6e98);
    DAT_1459d6eac = 0;
    DAT_1459d6eb4 = 0;
    DAT_1459d6ec8 = 0;
    DAT_1459d6eb8 = DAT_1436e8db8;
    DAT_1459d6ed0 = 0;
    return DAT_1459d6e80;
}
}   // namespace f4m_1403e88e0

// @f4 0x1403e8930
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSTTuple<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,unsigned int>,unsigned int,BSTScatterTableDefaultKVStorage> >::Deallocate   bstscattertable.h:1666
namespace f4m_1403e8940 {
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
}   // namespace f4m_1403e8940

// @f4 0x1403e89c0
// BSTArray<std::unique_ptr<`anonymous namespace'::QueuedNodeAttaches,std::default_delete<`anonymous namespace'::QueuedNodeAttaches> >,BSTArrayHeapAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_1403e89d0 {
class MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern void MemoryManager_UpdateInitState(MemoryManager*, int*);
extern void MemoryManager_Deallocate(MemoryManager*, void*, bool);
extern void BSTObjectArena_dtor(void*);

class NiNode {
public:
    virtual ~NiNode();
    virtual void DeleteThis();
    long refCount;
    void DecRefCount()
    {
        unsigned newRefCount = _InterlockedDecrement(&refCount);
        if (newRefCount == 0)
            DeleteThis();
    }
};

namespace {
class QueuedNodeAttaches {
    NiNode* node;
    void* context;
    struct AttachQueue {
        void* data;
    } attaches;
public:
    ~QueuedNodeAttaches() throw()
    {
        BSTObjectArena_dtor(&attaches);
        if (node)
            node->DecRefCount();
    }
    void operator delete(void* storage)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, storage, false);
    }
};
}

template<class T, class Allocator> class BSTArray : public Allocator, public BSTArrayBase {
    void DestructItems(unsigned, unsigned);
};
typedef std::unique_ptr<QueuedNodeAttaches> Attachment;
template<>
// src: PC_PDB_2019 0x1403e89d0
void BSTArray<Attachment, BSTArrayHeapAllocator>::DestructItems(unsigned aiStartIndex, unsigned aiCount) {
    Attachment* next = static_cast<Attachment*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        next->~Attachment();
}
}   // namespace f4m_1403e89d0

// @f4 0x1403e8ad0
// BSTScatterTableKernel<BSTScatterTableTraits<BSTTuple<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,unsigned int>,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashP   bstscattertable.h:301
namespace f4m_1403e8ae0 {
// One bucket-chain entry: key (handle bits + tag), value, and the next entry.
// src: PDB 1.10.155
struct ScatterEntry
{
    unsigned int first;      // key first (handle bits)
    unsigned int second;     // key second (tag)
    unsigned int value;      // stored value
    unsigned int reserved;   // aligns next to its natural boundary
    ScatterEntry* next;      // +0x10
};

struct ScatterKey
{
    unsigned int first;
    unsigned int second;
};

// Per-table kernel state: bucket count at +4, chain terminator at +0x10.
// src: PDB 1.10.155
struct ScatterTable
{
    unsigned char reserved0[4];
    unsigned int uiSize;      // +4
    unsigned int uiFree;      // +8
    unsigned int uiLastFree;  // +0xc
    ScatterEntry* terminator; // +0x10

    // Returns the entry matching aKey in the bucket chain, or null.
    const ScatterEntry* GetAt(const ScatterEntry* apTable, unsigned int hash, const ScatterKey* key) const
    {
        const ScatterEntry* found = nullptr;
        if (apTable)
        {
            const ScatterEntry* entry = &apTable[hash & (uiSize - 1)];
            if (entry && entry->next)
            {
                while (entry->first != key->first || entry->second != key->second)
                {
                    entry = entry->next;
                    if (!entry)
                        return found;
                    if (entry == terminator)
                        return nullptr;
                }
                found = entry;
            }
        }
        return found;
    }
};

// BSTScatterTableKernel<BSTTuple<BSPointerHandle<TESObjectREFR>,unsigned int>,...>::GetAt
// src: PC_PDB_2019 0x1403e8ae0
const ScatterEntry* BSTScatterTableKernel_GetAt_2(ScatterTable* table, const ScatterEntry* apTable, unsigned int hash, const ScatterKey* key)
{
    return table->GetAt(apTable, hash, key);
}
}   // namespace f4m_1403e8ae0

// @f4 0x1403e8b40
// BSTScatterTableBase<BSTScatterTableTraits<BSTTuple<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,unsigned int>,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPol   bstscattertable.h:1133
namespace f4m_1403e8b50 {
void BSCRC32_GenerateCRC(uint32_t *hash, uint64_t key, uint32_t unk);

struct HashEntry_1403e8b50 {
    uint32_t keyLow;    
    uint32_t keyHigh;   
    uint32_t value;     
    uint32_t unk0c;     
    HashEntry_1403e8b50 *next;    
};

struct HashTable_1403e8b50 {
    uint32_t unk000;      
    uint32_t mask;        
    uint32_t unk008;      
    uint32_t unk00c;      
    HashEntry_1403e8b50 *end;       
    uint64_t unk018;      
    HashEntry_1403e8b50 *buckets;   
};

struct HashKey_1403e8b50 {
    uint32_t low;       
    uint32_t high;      
};

bool BSTScatterTableBase_GetAtImpl(HashTable_1403e8b50 *table, const HashKey_1403e8b50 *key, uint32_t *out)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *(const uint64_t *)key, 0);

    HashEntry_1403e8b50 *found = 0;
    HashEntry_1403e8b50 *buckets = table->buckets;
    if (buckets) {
        uint64_t index = (table->mask - 1) & (uint64_t)hash;
        HashEntry_1403e8b50 *entry = &buckets[index];
        if (entry && entry->next) {
            do {
                if (entry->keyLow == key->low && entry->keyHigh == key->high) {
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
}   // namespace f4m_1403e8b50

// @f4 0x1403e8c30
// BSTScatterTableKernel<BSTScatterTableTraits<BSMultiBoundNode *,BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSMultiBoun   bstscattertable.h:236
namespace f4m_1403e8c40 {
// BSTScatterTableEntry<BSMultiBoundNode*, BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>>>: one slot of the hash table.
struct BSMultiBoundNodeBSPointerHandleTESObjectREFRBSUntypedPointerHandle215Entry {
    void* key;
    uint32_t value;
    BSMultiBoundNodeBSPointerHandleTESObjectREFRBSUntypedPointerHandle215Entry* next;
};

// BSTScatterTableKernel for keys BSMultiBoundNode* and values BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>>: the counts of a hash table.
struct BSMultiBoundNodeBSPointerHandleTESObjectREFRBSUntypedPointerHandle215EntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BSMultiBoundNodeBSPointerHandleTESObjectREFRBSUntypedPointerHandle215Entry* BSTScatterTableKernel_GetNewEntry_2(BSMultiBoundNodeBSPointerHandleTESObjectREFRBSUntypedPointerHandle215Entry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BSMultiBoundNodeBSPointerHandleTESObjectREFRBSUntypedPointerHandle215Entry* BSMultiBoundNodeBSPointerHandleTESObjectREFRBSUntypedPointerHandle215EntryKernel::BSTScatterTableKernel_GetNewEntry_2(BSMultiBoundNodeBSPointerHandleTESObjectREFRBSUntypedPointerHandle215Entry* entries)
{
    BSMultiBoundNodeBSPointerHandleTESObjectREFRBSUntypedPointerHandle215Entry* entry = nullptr;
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
}   // namespace f4m_1403e8c40

// @f4 0x1403e8c90
// BSTScatterTableKernel<BSTScatterTableTraits<TESObjectREFR *,TESObjectREFR *,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<TESObjectREFR *>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<TES   bstscattertable.h:236
namespace f4m_1403e8ca0 {
struct HashEntry_1403e8ca0
{
    uint64_t value;     // 00
    HashEntry_1403e8ca0* next;    // 08
};

struct HashTable_1403e8ca0
{
    uint32_t unk00;       // 00
    uint32_t capacity;    // 04
    uint32_t freeCount;   // 08
    uint32_t freeOffset;  // 0C
};

// Finds an unused entry in the table's storage, scanning down from the last free slot.
HashEntry_1403e8ca0* BSTScatterTableKernel_GetNewEntry_3(HashTable_1403e8ca0* table, HashEntry_1403e8ca0* entries)
{
    HashEntry_1403e8ca0* result = 0;
    if (table->freeCount != 0) {
        uint32_t mask = table->capacity - 1;
        do {
            table->freeOffset = (table->freeOffset - 1) & mask;
            HashEntry_1403e8ca0* entry = &entries[table->freeOffset];
            if (entry->next == 0) {
                result = entry;
            }
        } while (result == 0);
        --table->freeCount;
    }
    return result;
}
}   // namespace f4m_1403e8ca0

// @f4 0x1403e8ce0
// BSTScatterTableKernel<BSTScatterTableTraits<BSTTuple<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,unsigned int>,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashP   bstscattertable.h:236
namespace f4m_1403e8cf0 {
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
    BSFixedStringIBSTCreatorIProcedureEntry* BSTScatterTableKernel_GetNewEntry(BSFixedStringIBSTCreatorIProcedureEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BSFixedStringIBSTCreatorIProcedureEntry* BSFixedStringIBSTCreatorIProcedureEntryKernel::BSTScatterTableKernel_GetNewEntry(BSFixedStringIBSTCreatorIProcedureEntry* entries)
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
}   // namespace f4m_1403e8cf0

// @f4 0x1403e8d40
// BSTScatterTableKernel<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,NiNode *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSPointerHandle<TESOb   bstscattertable.h:236
namespace f4m_1403e8d50 {
// BSTScatterTableEntry<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>>, NiNode*>: one slot of the hash table.
struct BSPointerHandleTESObjectREFRBSUntypedPointerHandle215NiNodeEntry {
    uint32_t key;
    void* value;
    BSPointerHandleTESObjectREFRBSUntypedPointerHandle215NiNodeEntry* next;
};

// BSTScatterTableKernel for keys BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>> and values NiNode*: the counts of a hash table.
struct BSPointerHandleTESObjectREFRBSUntypedPointerHandle215NiNodeEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BSPointerHandleTESObjectREFRBSUntypedPointerHandle215NiNodeEntry* BSTScatterTableKernel_GetNewEntry_4(BSPointerHandleTESObjectREFRBSUntypedPointerHandle215NiNodeEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BSPointerHandleTESObjectREFRBSUntypedPointerHandle215NiNodeEntry* BSPointerHandleTESObjectREFRBSUntypedPointerHandle215NiNodeEntryKernel::BSTScatterTableKernel_GetNewEntry_4(BSPointerHandleTESObjectREFRBSUntypedPointerHandle215NiNodeEntry* entries)
{
    BSPointerHandleTESObjectREFRBSUntypedPointerHandle215NiNodeEntry* entry = nullptr;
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
}   // namespace f4m_1403e8d50

// @f4 0x1403e8da0
// BSTScatterTableKernel<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,TESForm *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSPointerHandle<TESO   bstscattertable.h:236
namespace f4m_1403e8db0 {
// BSTScatterTableEntry<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>>, TESForm*>: one slot of the hash table.
struct BSPointerHandleTESObjectREFRBSUntypedPointerHandle215TESFormEntry {
    uint32_t key;
    void* value;
    BSPointerHandleTESObjectREFRBSUntypedPointerHandle215TESFormEntry* next;
};

// BSTScatterTableKernel for keys BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>> and values TESForm*: the counts of a hash table.
struct BSPointerHandleTESObjectREFRBSUntypedPointerHandle215TESFormEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BSPointerHandleTESObjectREFRBSUntypedPointerHandle215TESFormEntry* BSTScatterTableKernel_GetNewEntry_5(BSPointerHandleTESObjectREFRBSUntypedPointerHandle215TESFormEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BSPointerHandleTESObjectREFRBSUntypedPointerHandle215TESFormEntry* BSPointerHandleTESObjectREFRBSUntypedPointerHandle215TESFormEntryKernel::BSTScatterTableKernel_GetNewEntry_5(BSPointerHandleTESObjectREFRBSUntypedPointerHandle215TESFormEntry* entries)
{
    BSPointerHandleTESObjectREFRBSUntypedPointerHandle215TESFormEntry* entry = nullptr;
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
}   // namespace f4m_1403e8db0

// @f4 0x1403e8e00
// BSTScatterTableKernel<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,NiPointer<BSMultiBoundNode>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BS   bstscattertable.h:236
namespace f4m_1403e8e10 {
// BSTScatterTableEntry<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>>, NiPointer<BSMultiBoundNode>>: one slot of the hash table.
struct BSPointerHandleTESObjectREFRBSUntypedPointerHandle215NiPointerBSMultiBoundNodeEntry {
    uint32_t key;
    void* value;
    BSPointerHandleTESObjectREFRBSUntypedPointerHandle215NiPointerBSMultiBoundNodeEntry* next;
};

// BSTScatterTableKernel for keys BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>> and values NiPointer<BSMultiBoundNode>: the counts of a hash table.
struct BSPointerHandleTESObjectREFRBSUntypedPointerHandle215NiPointerBSMultiBoundNodeEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BSPointerHandleTESObjectREFRBSUntypedPointerHandle215NiPointerBSMultiBoundNodeEntry* BSTScatterTableKernel_GetNewEntry_6(BSPointerHandleTESObjectREFRBSUntypedPointerHandle215NiPointerBSMultiBoundNodeEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BSPointerHandleTESObjectREFRBSUntypedPointerHandle215NiPointerBSMultiBoundNodeEntry* BSPointerHandleTESObjectREFRBSUntypedPointerHandle215NiPointerBSMultiBoundNodeEntryKernel::BSTScatterTableKernel_GetNewEntry_6(BSPointerHandleTESObjectREFRBSUntypedPointerHandle215NiPointerBSMultiBoundNodeEntry* entries)
{
    BSPointerHandleTESObjectREFRBSUntypedPointerHandle215NiPointerBSMultiBoundNodeEntry* entry = nullptr;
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
}   // namespace f4m_1403e8e10

// @f4 0x1403e8e60
// TESObjectLIGH::GetNoFlicker   teslight.h:330
namespace f4m_1403e8e70 {
struct Object;

struct Object
{
	char pad00[0x154];
	unsigned int u154;
};



unsigned char TESObjectLIGH_GetNoFlicker(Object* apThis)
{
	unsigned int v0 = apThis->u154;
	if (!((unsigned char)(v0 >> 3) & 1))
	{
	if (!((unsigned char)(v0 >> 6) & 1))
	{
	if (!((unsigned char)(v0 >> 7) & 1))
	{
	if (!((unsigned char)(v0 >> 8) & 1))
	{
	return 1;
	}
	}
	}
	}
	return 0;
}
}   // namespace f4m_1403e8e70

// @f4 0x1403e8e90
// TESForm::GetReflectedByAutoWater   tesform.h:526
namespace f4m_1403e8ea0 {
struct Record_1403e8ea0
{
    unsigned __int64 unk00;
    unsigned __int64 unk08;
    unsigned int flags;
};
unsigned char TESForm_GetReflectedByAutoWater(const Record_1403e8ea0* record)
{
    unsigned char bits = static_cast<unsigned char>(record->flags >> 28);
    return static_cast<unsigned char>(bits & 0x1ULL);
}
}   // namespace f4m_1403e8ea0

// @f4 0x1403e8ea0
// Sky::GetSkyStaticColor   sky.h:490
namespace f4m_1403e8eb0 {
struct Obj { char m_pad[1]; };
Obj* Sky_GetSkyStaticColor(Obj* self) { return (Obj*)((char*)self + 0x144); }
}   // namespace f4m_1403e8eb0

// @f4 0x1403e8eb0
// BSTScatterTableDefaultHashPolicy<BSMultiBoundNode *>::Hash   bstscattertable.h:1634
namespace f4m_1403e8ec0 {
// Hashes one 64-bit value and stores the result through the first pointer.
void BSCRC32_GenerateCRC(uint32_t* result, uint64_t value, uint32_t seed);

// Hashes the value the caller points at, starting from a zero seed.
uint32_t BSTScatterTableDefaultHashPolicy_Hash(void* unused, const uint64_t* value)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *value, 0);
    return hash;
}
}   // namespace f4m_1403e8ec0

// @f4 0x1403e8ed0
// BSTScatterTableDefaultHashPolicy<BSTTuple<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,unsigned int> >::Hash   bstscattertable.h:1634
namespace f4m_1403e8ee0 {
void BSCRC32_GenerateCRC(uint32_t* result, uint64_t value, uint32_t seed);

uint32_t BSTScatterTableDefaultHashPolicy_Hash_2(void* unused, const uint64_t* value)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *value, 0);
    return hash;
}
}   // namespace f4m_1403e8ee0

// @f4 0x1403e9020
// BSTSingletonSDM<`anonymous namespace'::QueuedCellAttachManager,BSTSingletonSDMOpStaticBuffer>::InitSDM   bstsingleton.h:184
namespace f4m_1403e9030 {
extern void* DAT_1459d6e70;
void* BSTSingletonSDMOpStaticBuffer_Create();

void BSTSingletonSDM_InitSDM()
{
    if (DAT_1459d6e70 == 0)
    {
        DAT_1459d6e70 = BSTSingletonSDMOpStaticBuffer_Create();
    }
}
}   // namespace f4m_1403e9030

// @f4 0x1403e9040
// BSTSingletonSDMBase<BSTSDMTraits<`anonymous namespace'::QueuedCellAttachManager,BSTSingletonSDMOpStaticBuffer<`anonymous namespace'::QueuedCellAttachManager> > >::InitSDM   bstsingleton.h:101
namespace f4m_1403e9050 {
extern void* DAT_1459d6e70;
void* BSTSingletonSDMOpStaticBuffer_Create();

void BSTSingletonSDMBase_InitSDM()
{
    if (DAT_1459d6e70 == 0)
    {
        DAT_1459d6e70 = BSTSingletonSDMOpStaticBuffer_Create();
    }
}
}   // namespace f4m_1403e9050

// @f4 0x1403e91e0
// BSTScatterTableKernel<BSTScatterTableTraits<BSTTuple<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,unsigned int>,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashP   bstscattertable.h:148
namespace f4m_1403e91f0 {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_2()
{
}
}   // namespace f4m_1403e91f0

// @f4 0x1403e91f0
// BSTObjectArena<`anonymous namespace'::QueuedAttachData,BSTObjectArenaHeapAlloc,128>::PageEnd   bstobjectarena.h:66
namespace f4m_1403e9200 {
void* BSTObjectArena_PageEnd(void* rcx)
{
    return (void*)((uintptr_t)rcx + 0x400);
}
}   // namespace f4m_1403e9200

// @f4 0x1403e9200
// BSTObjectArena<`anonymous namespace'::QueuedAttachData,BSTObjectArenaHeapAlloc,128>::PageEndT   bstobjectarena.h:68
namespace f4m_1403e9210 {
void* BSTObjectArena_PageEndT(void* rcx)
{
    return (void*)((uintptr_t)rcx + 0x400);
}
}   // namespace f4m_1403e9210

// @f4 0x1403e9210
// `anonymous namespace'::QueuedAttachData::PerformAttach   tesobjectcell_reference.cpp:253
namespace f4m_1403e9220 {
inline long AtomicDecrement(volatile long* v) { long count = _InterlockedDecrement(v); return count; }

class NiNode;

class TESObjectREFR
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v40();
    virtual void v41();
    virtual void v42();
    virtual void v43();
    virtual void v44();
    virtual void v45();
    virtual void v46();
    virtual void v47();
    virtual void v48();
    virtual void v49();
    virtual void v50();
    virtual void v51();
    virtual void v52();
    virtual void v53();
    virtual void v54();
    virtual void v55();
    virtual void v56();
    virtual void v57();
    virtual void v58();
    virtual void v59();
    virtual void v60();
    virtual void v61();
    virtual void v62();
    virtual void v63();
    virtual void v64();
    virtual void v65();
    virtual void v66();
    virtual void v67();
    virtual void v68();
    virtual void v69();
    virtual void v70();
    virtual void v71();
    virtual void v72();
    virtual void v73();
    virtual void v74();
    virtual void v75();
    virtual void v76();
    virtual void v77();
    virtual void v78();
    virtual void v79();
    virtual void v80();
    virtual void v81();
    virtual void v82();
    virtual void v83();
    virtual void v84();
    virtual void v85();
    virtual void v86();
    virtual void v87();
    virtual void v88();
    virtual void v89();
    virtual void v90();
    virtual void v91();
    virtual void v92();
    virtual void v93();
    virtual void v94();
    virtual void v95();
    virtual void v96();
    virtual void v97();
    virtual void v98();
    virtual void v99();
    virtual void v100();
    virtual void v101();
    virtual void v102();
    virtual void v103();
    virtual void v104();
    virtual void v105();
    virtual void v106();
    virtual void v107();
    virtual void v108();
    virtual void v109();
    virtual void v110();
    virtual void v111();
    virtual void v112();
    virtual void v113();
    virtual void v114();
    virtual void v115();
    virtual void v116();
    virtual void v117();
    virtual void v118();
    virtual void v119();
    virtual void v120();
    virtual void v121();
    virtual void v122();
    virtual void v123();
    virtual void v124();
    virtual void v125();
    virtual void v126();
    virtual void v127();
    virtual void v128();
    virtual void v129();
    virtual void v130();
    virtual void v131();
    virtual void v132();
    virtual void v133();
    virtual void v134();
    virtual void v135();
    virtual void v136();
    virtual void v137();
    virtual void v138();
    virtual void v139();
    virtual NiNode* GetNiNode();     // 0x460

    char pad08[0x18];
    class Handle {
    public:
        virtual void Slot0();
        virtual void DeleteThis() throw();
        volatile long count;
        void DecRefHandle() throw()
        {
            if ((AtomicDecrement(&count) & 0x3ff) == 0)
                DeleteThis();
        }
    } handle;           // 0x20
};

template <class T>
class NiPointer
{
public:
    T* m_pObject;
};

// BSPointerHandleManagerInterface<TESObjectREFR,HandleManager>::GetSmartPointer
bool BSPointerHandleManagerInterface_GetSmartPointer(const uint32_t* handle, TESObjectREFR** out) throw();

class QueuedAttachData_1403e9220
{
public:
    // src: PC_PDB_2019 0x1403e9220
    void QueuedAttachData_PerformAttach(const NiPointer<NiNode>& aspParent, void (*apPerformAttachFunc)(TESObjectREFR&, NiNode*, bool)) const;

    uint32_t handle;    // 0x00
    bool flag;          // 0x04
};

void QueuedAttachData_1403e9220::QueuedAttachData_PerformAttach(const NiPointer<NiNode>& aspParent, void (*apPerformAttachFunc)(TESObjectREFR&, NiNode*, bool)) const
{
    TESObjectREFR* spchildRef = 0;
    BSPointerHandleManagerInterface_GetSmartPointer(&handle, &spchildRef);
    TESObjectREFR* childRef = spchildRef;
    if (childRef)
    {
        if (childRef->GetNiNode())
            apPerformAttachFunc(*childRef, aspParent.m_pObject, flag);
        childRef->handle.DecRefHandle();
    }
}
}   // namespace f4m_1403e9220

// @f4 0x1403e9610
// BSTScatterTableBase<BSTScatterTableTraits<BSMultiBoundNode *,BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSMultiBoundN   bstscattertable.h:916
#pragma push_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma push_macro("SCATTER_TABLE_COUNTS_DECLARED")
namespace f4m_1403e9620 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void* MemoryManager_Allocate(void* manager, uint64_t size, uint32_t alignment, bool aligned);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void BSCRC32_GenerateCRC(uint32_t* hash, uint64_t key, uint32_t seed);
extern bool BSTScatterTableKernel_SetAt_8(unsigned char* table, void* entries, uint32_t hash, const void* item);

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

void BSTScatterTableBase_Rehash_3(unsigned char* table)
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
                BSTScatterTableKernel_SetAt_8(table, entries, hash, slot->item);
            }
        }
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, oldEntries, false);
    }
}
}   // namespace f4m_1403e9620
#pragma pop_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma pop_macro("SCATTER_TABLE_COUNTS_DECLARED")

// @f4 0x1403e9720
// BSTScatterTableBase<BSTScatterTableTraits<TESObjectREFR *,TESObjectREFR *,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<TESObjectREFR *>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESOb   bstscattertable.h:916
#pragma push_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma push_macro("SCATTER_TABLE_COUNTS_DECLARED")
namespace f4m_1403e9730 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void* MemoryManager_Allocate(void* manager, uint64_t size, uint32_t alignment, bool aligned);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void BSCRC32_GenerateCRC(uint32_t* hash, uint64_t key, uint32_t seed);
extern bool BSTScatterTableKernel_SetAt_9(unsigned char* table, void* entries, uint32_t hash, const void* item);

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

void BSTScatterTableBase_Rehash_4(unsigned char* table)
{
    typedef ScatterGrowSlot<uint64_t, 8> Slot;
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
                BSTScatterTableKernel_SetAt_9(table, entries, hash, slot->item);
            }
        }
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, oldEntries, false);
    }
}
}   // namespace f4m_1403e9730
#pragma pop_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma pop_macro("SCATTER_TABLE_COUNTS_DECLARED")

// @f4 0x1403e9830
// BSTScatterTableBase<BSTScatterTableTraits<BSTTuple<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,unsigned int>,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPol   bstscattertable.h:916
#pragma push_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma push_macro("SCATTER_TABLE_COUNTS_DECLARED")
namespace f4m_1403e9840 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void* MemoryManager_Allocate(void* manager, uint64_t size, uint32_t alignment, bool aligned);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void BSCRC32_GenerateCRC(uint32_t* hash, uint64_t key, uint32_t seed);
extern bool BSTScatterTableKernel_SetAt_10(unsigned char* table, void* entries, uint32_t hash, const void* item);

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
                BSTScatterTableKernel_SetAt_10(table, entries, hash, slot->item);
            }
        }
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, oldEntries, false);
    }
}
}   // namespace f4m_1403e9840
#pragma pop_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma pop_macro("SCATTER_TABLE_COUNTS_DECLARED")

// @f4 0x1403e9940
// BSTScatterTableBase<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,NiNode *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSPointerHandle<TESObje   bstscattertable.h:916
namespace f4m_1403e9950 {
struct MemoryManager;

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00; // 2 once the memory manager is initialised

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

inline void* Allocate(size_t size)
{
    if (DAT_1438cce00 != 2)
    {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    return MemoryManager_Allocate(&DAT_1438cc980, size, 0, false);
}

inline void Free(void* memory)
{
    if (DAT_1438cce00 != 2)
    {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(&DAT_1438cc980, memory, false);
}

void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t key, uint32_t seed);

struct TableEntry
{
    uint32_t key;
    void* value;
    TableEntry* next;
};

struct IdScatterTable
{
    uint32_t unknown00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeOffset;
    TableEntry* sentinel;
    void* allocator;
    TableEntry* entries;

    bool BSTScatterTableKernel_SetAt_11(TableEntry* table, uint32_t hash, const TableEntry* source);
    void BSTScatterTableBase_Rehash_5();
};

// Doubles the table (eight entries at first) and reinserts every used entry from the old storage.
void IdScatterTable::BSTScatterTableBase_Rehash_5()
{
    uint32_t oldCapacity = capacity;
    TableEntry* oldEntries = entries;
    uint32_t newCapacity = oldCapacity ? oldCapacity * 2 : 8;
    TableEntry* newEntries = static_cast<TableEntry*>(Allocate(newCapacity * sizeof(TableEntry)));
    capacity = newCapacity;
    freeCount = newCapacity;
    entries = newEntries;
    freeOffset = newCapacity;
    if (newEntries)
    {
        TableEntry* entry = newEntries;
        for (uint32_t remaining = newCapacity; remaining; --remaining)
        {
            entry->next = 0;
            ++entry;
        }
    }

    if (oldEntries)
    {
        TableEntry* entry = oldEntries;
        uint32_t remaining = oldCapacity;
        while (remaining)
        {
            --remaining;
            if (entry->next)
            {
                uint32_t hash;
                BSCRC32_GenerateCRC_2(&hash, entry->key, 0);
                BSTScatterTableKernel_SetAt_11(entries, hash, entry);
            }
            ++entry;
        }
        Free(oldEntries);
    }
}
}   // namespace f4m_1403e9950

// @f4 0x1403e9a50
// BSTScatterTableBase<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,TESForm *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSPointerHandle<TESObj   bstscattertable.h:916
#pragma push_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma push_macro("SCATTER_TABLE_COUNTS_DECLARED")
namespace f4m_1403e9a60 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void* MemoryManager_Allocate(void* manager, uint64_t size, uint32_t alignment, bool aligned);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t key, uint32_t seed);
extern bool BSTScatterTableKernel_SetAt_12(unsigned char* table, void* entries, uint32_t hash, const void* item);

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

void BSTScatterTableBase_Rehash_6(unsigned char* table)
{
    typedef ScatterGrowSlot<uint32_t, 16> Slot;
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
                BSCRC32_GenerateCRC_2(&hash, slot->key, 0);
                BSTScatterTableKernel_SetAt_12(table, entries, hash, slot->item);
            }
        }
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, oldEntries, false);
    }
}
}   // namespace f4m_1403e9a60
#pragma pop_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma pop_macro("SCATTER_TABLE_COUNTS_DECLARED")

// @f4 0x1403e9b60
// BSTScatterTableBase<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,NiPointer<BSMultiBoundNode>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSPo   bstscattertable.h:916
namespace f4m_1403e9b70 {
struct MemoryManager;
extern "C" void  MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
extern "C" void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
extern "C" void  MemoryManager_Deallocate(MemoryManager* manager, void* ptr, bool aligned);
extern "C" void  BSCRC32_GenerateCRC_2(uint32_t* outHash, uint32_t key, uint32_t seed);

extern "C" MemoryManager DAT_1438cc980;
extern "C" uint32_t      DAT_1438cce00;

struct MemoryManager {
    static MemoryManager* GetSingleton() {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        return &DAT_1438cc980;
    }
};

// BSTScatterTable<uint32_t, 8-byte value> (24-byte entry)  // src: modding community
struct ScatterTableEntry {
    uint32_t           key;
    uint64_t           value;
    ScatterTableEntry* next;
};

struct BSTScatterTable;
extern "C" void BSTScatterTableKernel_SetAt_13(
    BSTScatterTable*   table,
    ScatterTableEntry* entries,
    uint32_t           hash,
    ScatterTableEntry* sourceEntry);

struct BSTScatterTable {
    uint32_t                 tableFlags;
    uint32_t                 capacity;
    uint32_t                 freeCount;
    uint32_t                 lastFree;
    const ScatterTableEntry* sentinel;
    uint64_t                 allocatorTag;
    ScatterTableEntry*       entries;

    // BSTScatterTable<uint32_t, uint64_t>::Grow instantiation; exact owner unverified
    void BSTScatterTableBase_Rehash_7();
};

void BSTScatterTable::BSTScatterTableBase_Rehash_7() {
    uint32_t           oldCapacity = capacity;
    ScatterTableEntry* oldEntries  = entries;
    uint32_t           newCapacity = (oldCapacity != 0) ? (oldCapacity * 2) : 8;

    ScatterTableEntry* newEntries = static_cast<ScatterTableEntry*>(MemoryManager_Allocate(
        MemoryManager::GetSingleton(),
        static_cast<size_t>(newCapacity) * sizeof(ScatterTableEntry),
        0,
        false));
    capacity  = newCapacity;
    freeCount = newCapacity;
    entries   = newEntries;
    lastFree  = newCapacity;

    if (newEntries) {
        ScatterTableEntry* cur = newEntries;
        for (uint32_t count = newCapacity; count != 0; --count) {
            cur->next = nullptr;
            ++cur;
        }
    }

    if (oldEntries) {
        ScatterTableEntry* entry     = oldEntries;
        uint32_t           remaining = oldCapacity;
        while (remaining != 0) {
            --remaining;
            if (entry->next != nullptr) {
                uint32_t hash;
                BSCRC32_GenerateCRC_2(&hash, entry->key, 0);
                BSTScatterTableKernel_SetAt_13(this, entries, hash, entry);
            }
            ++entry;
        }
        MemoryManager_Deallocate(MemoryManager::GetSingleton(), oldEntries, false);
    }
}
}   // namespace f4m_1403e9b70

// @f4 0x1403e9c70
// BSTHashMapBase<BSTHashMapTraits<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,NiNode *,BSTDefaultScatterTable<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,NiNode *> > >:   bsthashmap.h:238
namespace f4m_1403e9c80 {
struct UnkMap_1403e9c80
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

struct UnkOwner_1403e9c80
{
    uint64_t unk00;
    UnkMap_1403e9c80 map;  // 08
};

void BSCRC32_GenerateCRC_2(uint32_t* a_hash, uint32_t a_key, uint32_t a_seed);
bool BSTScatterTableKernel_ConditionalRemoveAt(UnkMap_1403e9c80* a_map, void* a_entries, uint32_t a_hash, const uint32_t* a_key, bool* a_result);

bool BSTHashMapBase_Remove(UnkOwner_1403e9c80* a_this, const uint32_t* a_key)
{
    UnkMap_1403e9c80* map = &a_this->map;
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, *a_key, 0);
    return BSTScatterTableKernel_ConditionalRemoveAt(map, map->entries, hash, a_key, &result);
}
}   // namespace f4m_1403e9c80

// @f4 0x1403e9cc0
// BSTHashMapBase<BSTHashMapTraits<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,TESForm *,BSTDefaultScatterTable<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,TESForm *> >    bsthashmap.h:238
namespace f4m_1403e9cd0 {
struct UnkMap_1403e9cd0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

struct UnkOwner_1403e9cd0
{
    uint64_t unk00;
    UnkMap_1403e9cd0 map;  // 08
};

void BSCRC32_GenerateCRC_2(uint32_t* a_hash, uint32_t a_key, uint32_t a_seed);
bool BSTScatterTableKernel_ConditionalRemoveAt_2(UnkMap_1403e9cd0* a_map, void* a_entries, uint32_t a_hash, const uint32_t* a_key, bool* a_result);

bool BSTHashMapBase_Remove_2(UnkOwner_1403e9cd0* a_this, const uint32_t* a_key)
{
    UnkMap_1403e9cd0* map = &a_this->map;
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, *a_key, 0);
    return BSTScatterTableKernel_ConditionalRemoveAt_2(map, map->entries, hash, a_key, &result);
}
}   // namespace f4m_1403e9cd0

// @f4 0x1403e9d10
// BSTScatterTableKernel<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,NiNode *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSPointerHandle<TESOb   bstscattertable.h:691
namespace f4m_1403e9d20 {
uintptr_t BSTScatterTableKernel_ConditionalRemoveAt(void* self, void* a, void* b, void* c, void* scratch);

uintptr_t BSTScatterTableKernel_Remove(void* self, void* a, void* b, void* c)
{
    uintptr_t scratch[1];
    return BSTScatterTableKernel_ConditionalRemoveAt(self, a, b, c, scratch);
}
}   // namespace f4m_1403e9d20

// @f4 0x1403e9d30
// BSTScatterTableKernel<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,TESForm *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSPointerHandle<TESO   bstscattertable.h:691
namespace f4m_1403e9d40 {
uintptr_t BSTScatterTableKernel_ConditionalRemoveAt_2(void* self, void* a, void* b, void* c, void* scratch);

uintptr_t BSTScatterTableKernel_Remove_2(void* self, void* a, void* b, void* c)
{
    uintptr_t scratch[1];
    return BSTScatterTableKernel_ConditionalRemoveAt_2(self, a, b, c, scratch);
}
}   // namespace f4m_1403e9d40

// @f4 0x1403e9d50
// BSTObjectArena<`anonymous namespace'::QueuedAttachData,BSTObjectArenaHeapAlloc,128>::RemoveHeadPage   bstobjectarena.h:105
namespace f4m_1403e9d60 {
extern "C" void BSTObjectArenaHeapAlloc_Deallocate(void* q, void* blk);
struct Block {
    char data[0x400];
    Block* next;
};
struct Queue {
    Block* head;
    Block** tailLink;
    Block* tail;
    Block* freeList;
    char* cur;
    char* first;
};
void BSTObjectArena_RemoveHeadPage(Queue* q, bool freeBlk) {
    Block* h = q->head;
    Block* next = h->next;
    if (h == q->tail) {
        q->tailLink = &q->head;
        q->cur = 0;
        q->first = 0;
        q->tail = 0;
    } else {
        q->first = (char*)next;
    }
    if (freeBlk) {
        BSTObjectArenaHeapAlloc_Deallocate(q, h);
        q->head = next;
    } else {
        h->next = q->freeList;
        q->freeList = q->head;
        q->head = next;
    }
}
}   // namespace f4m_1403e9d60

// @f4 0x1403e9dd0
// BSTScatterTableBase<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,NiNode *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSPointerHandle<TESObje   bstscattertable.h:1159
namespace f4m_1403e9de0 {
struct UnkMap_1403e9de0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;
};

void BSCRC32_GenerateCRC_2(uint32_t* out, uint32_t key, uint32_t seed);
void* BSTScatterTableKernel_ConditionalRemoveAt(UnkMap_1403e9de0* map, void* entries, uint32_t hash, const uint32_t* key, bool* found);

void* BSTScatterTableBase_RemoveImpl(UnkMap_1403e9de0* map, const uint32_t* key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, *key, 0);
    bool found;
    return BSTScatterTableKernel_ConditionalRemoveAt(map, map->entries, hash, key, &found);
}
}   // namespace f4m_1403e9de0

// @f4 0x1403e9e20
// BSTScatterTableBase<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,TESForm *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSPointerHandle<TESObj   bstscattertable.h:1159
namespace f4m_1403e9e30 {
struct UnkMap_1403e9e30
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;
};

void BSCRC32_GenerateCRC_2(uint32_t* out, uint32_t key, uint32_t seed);
void* BSTScatterTableKernel_ConditionalRemoveAt_2(UnkMap_1403e9e30* map, void* entries, uint32_t hash, const uint32_t* key, bool* found);

void* BSTScatterTableBase_RemoveImpl_2(UnkMap_1403e9e30* map, const uint32_t* key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, *key, 0);
    bool found;
    return BSTScatterTableKernel_ConditionalRemoveAt_2(map, map->entries, hash, key, &found);
}
}   // namespace f4m_1403e9e30

// @f4 0x1403e9e70
// BSTObjectArena<`anonymous namespace'::QueuedAttachData,BSTObjectArenaHeapAlloc,128>::Reserve   bstobjectarena.h:72
namespace f4m_1403e9e80 {
extern "C" void* BSTObjectArenaHeapAlloc_Allocate(void*, uint32_t sz);
struct Block {
    char data[0x400];
    Block* next;
};
struct Queue {
    Block* head;
    Block** tailLink;
    Block* tail;
    Block* freeList;
    char* cur;
    char* first;
    uint32_t count;
};
void* BSTObjectArena_Reserve(Queue* q) {
    Block* t = q->tail;
    if (!t || q->cur == (char*)t + 0x400) {
        Block* blk = q->freeList;
        if (blk) {
            q->freeList = blk->next;
        } else {
            blk = (Block*)BSTObjectArenaHeapAlloc_Allocate(q, 0x408);
        }
        if (blk) {
            blk->next = 0;
            *q->tailLink = blk;
            q->tailLink = &blk->next;
        }
        q->tail = blk;
        q->cur = (char*)blk;
        if (!q->first) {
            q->first = (char*)blk;
        }
    }
    void* slot = q->cur;
    q->count++;
    q->cur += 0x8;
    return slot;
}
}   // namespace f4m_1403e9e80

// @f4 0x1403e9f60
// BSTScatterTableKernel<BSTScatterTableTraits<BSMultiBoundNode *,BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSMultiBoun   bstscattertable.h:370
namespace f4m_1403e9f70 {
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

extern HashEntry* BSTScatterTableKernel_GetNewEntry_2(HashTable* table, HashEntry* entries);
extern void BSCRC32_GenerateCRC(uint32_t* result, uint64_t key, uint32_t seed);

bool BSTScatterTableKernel_SetAt_8(HashTable* table, HashEntry* entries, uint32_t hash, const HashEntry* entry)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), entry, sizeof(*entry));
            bucket->next = table->chainEnd;
            --table->freeCount;
        } else {
            HashEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_2(table, entries);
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
}   // namespace f4m_1403e9f70

// @f4 0x1403ea0b0
// BSTScatterTableKernel<BSTScatterTableTraits<TESObjectREFR *,TESObjectREFR *,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<TESObjectREFR *>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<TES   bstscattertable.h:370
namespace f4m_1403ea0c0 {
struct SetEntry
{
    uint64_t key;
    SetEntry* next;
};

struct SetTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    SetEntry* chainEnd;
};

extern void BSCRC32_GenerateCRC(uint32_t* result, uint64_t key, uint32_t seed);

inline SetEntry* GetFreeEntry(SetTable* table, SetEntry* entries)
{
    SetEntry* result = 0;
    if (table->freeCount) {
        do {
            table->freeCursor = (table->freeCursor - 1) & (table->capacity - 1);
            SetEntry* entry = &entries[table->freeCursor];
            if (!entry->next) {
                result = entry;
            }
        } while (!result);
        --table->freeCount;
    }
    return result;
}

// Inserts a copy of value at its hash slot; a slot held by another chain's entry is moved to a free slot first.
bool BSTScatterTableKernel_SetAt_9(SetTable* table, SetEntry* entries, uint32_t hash, const SetEntry* value)
{
    if (entries) {
    SetEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
    if (!bucket->next) {
        memcpy_s(bucket, sizeof(*bucket), value, sizeof(*value));
        bucket->next = table->chainEnd;
        --table->freeCount;
        return true;
    }
    SetEntry* freeEntry = GetFreeEntry(table, entries);
    uint32_t residentHash;
    BSCRC32_GenerateCRC(&residentHash, bucket->key, 0);
    SetEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
    if (bucket == home) {
        memcpy_s(freeEntry, sizeof(*freeEntry), value, sizeof(*value));
        freeEntry->next = bucket->next;
        bucket->next = freeEntry;
    } else {
        while (home->next != bucket) {
            home = home->next;
        }
        memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
        home->next = freeEntry;
        memcpy_s(bucket, sizeof(*bucket), value, sizeof(*value));
        bucket->next = table->chainEnd;
    }
    return true;
    }
    return false;
}
}   // namespace f4m_1403ea0c0

// @f4 0x1403ea250
// BSTScatterTableKernel<BSTScatterTableTraits<BSTTuple<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,unsigned int>,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashP   bstscattertable.h:370
namespace f4m_1403ea260 {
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

bool BSTScatterTableKernel_SetAt_10(HashTable* table, HashEntry* entries, uint32_t hash, const HashEntry* entry)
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
}   // namespace f4m_1403ea260

// @f4 0x1403ea3a0
// BSTScatterTableKernel<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,NiNode *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSPointerHandle<TESOb   bstscattertable.h:370
namespace f4m_1403ea3b0 {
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

extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_4(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool BSTScatterTableKernel_SetAt_11(ScatterTable* table, ScatterEntry* entries, uint32_t hash, const ScatterEntry* source)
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
            ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_4(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC_2(&residentHash, bucket->key, 0);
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
}   // namespace f4m_1403ea3b0

// @f4 0x1403ea4f0
// BSTScatterTableKernel<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,TESForm *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSPointerHandle<TESO   bstscattertable.h:370
namespace f4m_1403ea500 {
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

extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_5(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool BSTScatterTableKernel_SetAt_12(ScatterTable* table, ScatterEntry* entries, uint32_t hash, const ScatterEntry* source)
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
            ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_5(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC_2(&residentHash, bucket->key, 0);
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
}   // namespace f4m_1403ea500

// @f4 0x1403ea640
// BSTScatterTableKernel<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,NiPointer<BSMultiBoundNode>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BS   bstscattertable.h:370
namespace f4m_1403ea650 {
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

extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_6(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool BSTScatterTableKernel_SetAt_13(ScatterTable* table, ScatterEntry* entries, uint32_t hash, const ScatterEntry* source)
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
            ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_6(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC_2(&residentHash, bucket->key, 0);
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
}   // namespace f4m_1403ea650

// @f4 0x1403ea790
// BSTScatterTableBase<BSTScatterTableTraits<BSMultiBoundNode *,BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSMultiBoundN   bstscattertable.h:1077
namespace f4m_1403ea7a0 {
struct TableKey;

struct TableEntry
{
    TableKey* key;
    uint32_t value;
    TableEntry* next;
};

struct PointerTable
{
    uint32_t growthPolicy;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t nextFreeIndex;
    TableEntry* sentinel;
    void* allocator;
    TableEntry* entries;

    void BSTScatterTableBase_SetAtImpl_7(TableKey* const& key, const uint32_t& value);
};

void BSCRC32_GenerateCRC(uint32_t* hash, const void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_2(PointerTable* table, TableEntry* entries, uint32_t hash,
    TableKey* const& key, const uint32_t& value, bool* inserted);
void BSTScatterTableBase_Rehash_3(PointerTable* table);

void PointerTable::BSTScatterTableBase_SetAtImpl_7(TableKey* const& key, const uint32_t& value)
{
    uint32_t computedHash;
    BSCRC32_GenerateCRC(&computedHash, key, 0);
    const uint32_t hash = computedHash;
    bool inserted;
    while (!BSTScatterTableKernel_SetAt_2(this, entries, hash, key, value, &inserted))
        BSTScatterTableBase_Rehash_3(this);
}
}   // namespace f4m_1403ea7a0

// @f4 0x1403ea820
// BSTScatterTableBase<BSTScatterTableTraits<TESObjectREFR *,TESObjectREFR *,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<TESObjectREFR *>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESOb   bstscattertable.h:1077
namespace f4m_1403ea830 {
// Scatter hash table mapping a reference pointer to a reference pointer, as used by
// the cell's reference table.  // src: PDB 1.10.155

struct ScatterTableEntry;

bool BSCRC32_GenerateCRC(uint32_t* crc, uint64_t key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_5(void* table, ScatterTableEntry* entries, uint32_t hash,
                   void* const* key, void* const* value, bool* previousValue);
void BSTScatterTableBase_Rehash_4(void* table);

struct ScatterTable
{
    uint8_t capacity[0x20];     // table bookkeeping; only the entry array is touched here
    ScatterTableEntry* entries; // 0x20  // src: PDB 1.10.155 (pTable)
};

// Inserts the key/value pair, growing the table until an entry could be taken.
bool BSTScatterTableBase_SetAtImpl_8(ScatterTable* table, void* const* aKey, void* const* aValue)
{
    uint32_t crc;
    BSCRC32_GenerateCRC(&crc, (uint64_t)*aKey, 0);
    uint32_t hash = crc;

    bool previousValue;
    bool taken = BSTScatterTableKernel_SetAt_5(table, table->entries, hash, aKey, aValue, &previousValue);
    while (!taken)
    {
        BSTScatterTableBase_Rehash_4(table);
        taken = BSTScatterTableKernel_SetAt_5(table, table->entries, hash, aKey, aValue, &previousValue);
    }
    return taken;
}
}   // namespace f4m_1403ea830

// @f4 0x1403ea8b0
// BSTScatterTableBase<BSTScatterTableTraits<BSTTuple<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,unsigned int>,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPol   bstscattertable.h:1077
namespace f4m_1403ea8c0 {
struct HashMap_1403ea8c0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_3(HashMap_1403ea8c0* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash(HashMap_1403ea8c0* map);

void BSTScatterTableBase_SetAtImpl_9(HashMap_1403ea8c0* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_3(map, map->entries, keyHash, key, value, &result))
        BSTScatterTableBase_Rehash(map);
}
}   // namespace f4m_1403ea8c0

// @f4 0x1403ea940
// BSTScatterTableBase<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,NiNode *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSPointerHandle<TESObje   bstscattertable.h:1077
namespace f4m_1403ea950 {
// A hash map whose entry table sits at +0x20.
struct HashMap_1403ea950
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_6(HashMap_1403ea950* map, void* entries, uint32_t hash, const uint32_t* key, void* value, bool* existed);
void BSTScatterTableBase_Rehash_5(HashMap_1403ea950* map);

inline uint32_t CalcHash(const uint32_t& key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, key, 0);
    return hash;
}

void BSTScatterTableBase_SetAtImpl_10(HashMap_1403ea950* map, const uint32_t* key, void* value)
{
    uint32_t hash = CalcHash(*key);
    bool existed;
    while (!BSTScatterTableKernel_SetAt_6(map, map->entries, hash, key, value, &existed))
    {
        BSTScatterTableBase_Rehash_5(map);
    }
}
}   // namespace f4m_1403ea950

// @f4 0x1403ea9d0
// BSTScatterTableBase<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,TESForm *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSPointerHandle<TESObj   bstscattertable.h:1077
namespace f4m_1403ea9e0 {
// A hash map whose entry table sits at +0x20.
struct HashMap_1403ea9e0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_4(HashMap_1403ea9e0* map, void* entries, uint32_t hash, const uint32_t* key, void* value, bool* existed);
void BSTScatterTableBase_Rehash_6(HashMap_1403ea9e0* map);

inline uint32_t CalcHash(const uint32_t& key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, key, 0);
    return hash;
}

void BSTScatterTableBase_SetAtImpl_11(HashMap_1403ea9e0* map, const uint32_t* key, void* value)
{
    uint32_t hash = CalcHash(*key);
    bool existed;
    while (!BSTScatterTableKernel_SetAt_4(map, map->entries, hash, key, value, &existed))
    {
        BSTScatterTableBase_Rehash_6(map);
    }
}
}   // namespace f4m_1403ea9e0

// @f4 0x1403eaa60
// BSTScatterTableBase<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,NiPointer<BSMultiBoundNode>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSPo   bstscattertable.h:1077
namespace f4m_1403eaa70 {
// A hash map whose entry table sits at +0x20.
struct HashMap_1403eaa70
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_7(HashMap_1403eaa70* map, void* entries, uint32_t hash, const uint32_t* key, void* value, bool* existed);
void BSTScatterTableBase_Rehash_7(HashMap_1403eaa70* map);

inline uint32_t CalcHash(const uint32_t& key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, key, 0);
    return hash;
}

void BSTScatterTableBase_SetAtImpl_12(HashMap_1403eaa70* map, const uint32_t* key, void* value)
{
    uint32_t hash = CalcHash(*key);
    bool existed;
    while (!BSTScatterTableKernel_SetAt_7(map, map->entries, hash, key, value, &existed))
    {
        BSTScatterTableBase_Rehash_7(map);
    }
}
}   // namespace f4m_1403eaa70

// @f4 0x1403eabd0
// BSOcclusionShape::SetRotation   bsocclusionshape.h:76
namespace f4m_1403eabe0 {
struct Row_1403eabe0
{
    float v[4];

    Row_1403eabe0& operator=(const Row_1403eabe0& o) throw()
    {
        Set(o.v[0], o.v[1], o.v[2], o.v[3]);
        return *this;
    }

    void Set(float a, float b, float c, float d) throw()
    {
        v[0] = a;
        v[1] = b;
        v[2] = c;
        v[3] = d;
    }
};

struct Transform34_1403eabe0
{
    Row_1403eabe0 rows[3];
};

struct Holder_1403eabe0
{
    char pad00[0x20];
    Transform34_1403eabe0 transform;    // 0x20
    char pad50[4];
    bool dirty;                         // 0x54

    void BSOcclusionShape_SetRotation(const Transform34_1403eabe0& value);
};

void Holder_1403eabe0::BSOcclusionShape_SetRotation(const Transform34_1403eabe0& value)
{
    for (int i = 0; i < 3; ++i)
        transform.rows[i] = value.rows[i];
    dirty = true;
}
}   // namespace f4m_1403eabe0

// @f4 0x1403eac40
// BSPortal::SetSharedGeometryNode   bsportal.h:146
namespace f4m_1403eac50 {
// A reference-counted object that frees itself.  src: reasoned name
struct RefObject {
    virtual void Unknown00();
    virtual void DeleteThis() = 0;  // vtable +0x8
    volatile long refCount;
};

// An object holding a counted pointer at +0x140.  src: reasoned name
struct Holder {
    char unknown000[0x140];
    RefObject* object;

    void BSPortal_SetSharedGeometryNode(RefObject* other);
};

// Takes a reference to the new object and releases the old one.
void Holder::BSPortal_SetSharedGeometryNode(RefObject* other)
{
    RefObject* old = object;
    if (old != other) {
        if (other)
            _InterlockedIncrement(&other->refCount);
        object = other;
        if (old && _InterlockedDecrement(&old->refCount) == 0)
            old->DeleteThis();
    }
}
}   // namespace f4m_1403eac50

// @f4 0x1403eac80
// BSTScatterTableKernel<BSTScatterTableTraits<BSMultiBoundNode *,BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSMultiBoun   bstscattertable.h:221
namespace f4m_1403eac90 {
struct ThreeInts {
    int first;
    int second;
    int third;
    int fourth;
};

void BSTScatterTableKernel_SetTableCounters(ThreeInts* ptr, int value)
{
    ptr->second = value;
    ptr->third = value;
    ptr->fourth = value;
}
}   // namespace f4m_1403eac90

// @f4 0x1403eac90
// BSTScatterTableKernel<BSTScatterTableTraits<TESObjectREFR *,TESObjectREFR *,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<TESObjectREFR *>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<TES   bstscattertable.h:221
namespace f4m_1403eaca0 {
struct ThreeInts {
    int first;
    int second;
    int third;
    int fourth;
};

void BSTScatterTableKernel_SetTableCounters_2(ThreeInts* ptr, int value)
{
    ptr->second = value;
    ptr->third = value;
    ptr->fourth = value;
}
}   // namespace f4m_1403eaca0

// @f4 0x1403eaca0
// BSTScatterTableKernel<BSTScatterTableTraits<BSTTuple<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,unsigned int>,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashP   bstscattertable.h:221
namespace f4m_1403eacb0 {
struct ThreeInts {
    int first;
    int second;
    int third;
    int fourth;
};

void BSTScatterTableKernel_SetTableCounters_3(ThreeInts* ptr, int value)
{
    ptr->second = value;
    ptr->third = value;
    ptr->fourth = value;
}
}   // namespace f4m_1403eacb0

// @f4 0x1403eacb0
// BSTScatterTableKernel<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,NiNode *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSPointerHandle<TESOb   bstscattertable.h:221
namespace f4m_1403eacc0 {
struct ThreeInts {
    int first;
    int second;
    int third;
    int fourth;
};

void BSTScatterTableKernel_SetTableCounters_4(ThreeInts* ptr, int value)
{
    ptr->second = value;
    ptr->third = value;
    ptr->fourth = value;
}
}   // namespace f4m_1403eacc0

// @f4 0x1403eacc0
// BSTScatterTableKernel<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,TESForm *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSPointerHandle<TESO   bstscattertable.h:221
namespace f4m_1403eacd0 {
struct ThreeInts {
    int first;
    int second;
    int third;
    int fourth;
};

void BSTScatterTableKernel_SetTableCounters_5(ThreeInts* ptr, int value)
{
    ptr->second = value;
    ptr->third = value;
    ptr->fourth = value;
}
}   // namespace f4m_1403eacd0

// @f4 0x1403eacd0
// BSTScatterTableKernel<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,NiPointer<BSMultiBoundNode>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BS   bstscattertable.h:221
namespace f4m_1403eace0 {
struct ThreeInts {
    int first;
    int second;
    int third;
    int fourth;
};

void BSTScatterTableKernel_SetTableCounters_6(ThreeInts* ptr, int value)
{
    ptr->second = value;
    ptr->third = value;
    ptr->fourth = value;
}
}   // namespace f4m_1403eace0

// @f4 0x1403eace0
// HandleDetail::AsKeyStorage<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,NiNode *>::SetValue   handletypes.h:119
namespace f4m_1403eacf0 {
struct Object {
    uint8_t pad0[0x8];
    void* ptr;
};

void HandleDetail_AsKeyStorage_SetValue(Object* obj, void** ptr)
{
    obj->ptr = *ptr;
}
}   // namespace f4m_1403eacf0

// @f4 0x1403eacf0
// HandleDetail::AsKeyStorage<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,TESForm *>::SetValue   handletypes.h:119
namespace f4m_1403ead00 {
struct Object {
    uint8_t pad0[0x8];
    void* ptr;
};

void HandleDetail_AsKeyStorage_SetValue_2(Object* obj, void** ptr)
{
    obj->ptr = *ptr;
}
}   // namespace f4m_1403ead00

// @f4 0x1403ead00
// HandleDetail::AsKeyStorage<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,NiPointer<BSMultiBoundNode> >::SetValue   handletypes.h:119
namespace f4m_1403ead10 {
class RefObject_1403ead10
{
public:
    virtual void v0();
    virtual void DeleteThis();
    volatile long refCount;     // 0x08
};

struct RefHolder_1403ead10
{
    void* unk00;
    RefObject_1403ead10* ptr;   // 0x08
};

void HandleDetail_AsKeyStorage_SetValue_3(RefHolder_1403ead10* self, RefObject_1403ead10** other)
{
    RefObject_1403ead10* newObj = *other;
    RefObject_1403ead10* oldObj = self->ptr;
    if (oldObj != newObj)
    {
        if (newObj)
            _InterlockedIncrement(&newObj->refCount);
        self->ptr = newObj;
        if (oldObj && _InterlockedDecrement(&oldObj->refCount) == 0)
            oldObj->DeleteThis();
    }
}
}   // namespace f4m_1403ead10

// @f4 0x1403ead30
// BSTScatterTableDefaultKVStorage<BSMultiBoundNode *,BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> > >::SetValue   bstscattertable.h:1617
namespace f4m_1403ead40 {
// Stores *apValue into the 32-bit field at offset 8. Name unknown.
struct FUN_1403ead40_Object
{
    void* pField00;          // 00
    unsigned int uiField08;  // 08
};

void BSTScatterTableDefaultKVStorage_SetValue(FUN_1403ead40_Object* apObject, const unsigned int* apValue)
{
    apObject->uiField08 = *apValue;
}
}   // namespace f4m_1403ead40

// @f4 0x1403ead40
// BSTScatterTableDefaultKVStorage<BSTTuple<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,unsigned int>,unsigned int>::SetValue   bstscattertable.h:1617
namespace f4m_1403ead50 {
struct Self1403ead50 {
    void* f000;
    int value;
};

// src: reasoned - field accessor at offset 0x8
void BSTScatterTableDefaultKVStorage_SetValue_2(Self1403ead50* self, const int* src)
{
    self->value = *src;
}
}   // namespace f4m_1403ead50

// @f4 0x1403ead50
// BSTScatterTableEntry<BSMultiBoundNode *,BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,BSTScatterTableDefaultKVStorage>::SetValue   bstscattertable.h:79
namespace f4m_1403ead60 {
struct Self1403ead60 {
    void* f000;
    int value;
};

// src: reasoned - field accessor at offset 0x8
void BSTScatterTableEntry_SetValue(Self1403ead60* self, const int* src)
{
    self->value = *src;
}
}   // namespace f4m_1403ead60

// @f4 0x1403ead60
// BSTScatterTableEntry<TESObjectREFR *,TESObjectREFR *,BSTSetKeyValuePolicy>::SetValue   bstscattertable.h:79
namespace f4m_1403ead70 {
// Does nothing (an empty override or callback).
void BSTScatterTableEntry_SetValue_2()
{
}
}   // namespace f4m_1403ead70

// @f4 0x1403ead70
// BSTScatterTableEntry<BSTTuple<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,unsigned int>,unsigned int,BSTScatterTableDefaultKVStorage>::SetValue   bstscattertable.h:79
namespace f4m_1403ead80 {
// Object whose second field receives a 32-bit value from an external source.
class Unk1403EAD80 {
public:
    void BSTScatterTableEntry_SetValue_3(const int* value);

    void* unk00;
    int unk08;
};

// Copies the pointed-to value into the object's second field.
void Unk1403EAD80::BSTScatterTableEntry_SetValue_3(const int* value)
{
    unk08 = *value;
}
}   // namespace f4m_1403ead80

// @f4 0x1403ead80
// BSTScatterTableEntry<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,NiNode *,BSTScatterTableDefaultKVStorage>::SetValue   bstscattertable.h:79
namespace f4m_1403ead90 {
struct Object {
    uint8_t pad0[0x8];
    void* ptr;
};

void BSTScatterTableEntry_SetValue_4(Object* obj, void** ptr)
{
    obj->ptr = *ptr;
}
}   // namespace f4m_1403ead90

// @f4 0x1403ead90
// BSTScatterTableEntry<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,TESForm *,BSTScatterTableDefaultKVStorage>::SetValue   bstscattertable.h:79
namespace f4m_1403eada0 {
struct Object {
    uint8_t pad0[0x8];
    void* ptr;
};

void BSTScatterTableEntry_SetValue_5(Object* obj, void** ptr)
{
    obj->ptr = *ptr;
}
}   // namespace f4m_1403eada0

// @f4 0x1403eada0
// BSTScatterTableEntry<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,NiPointer<BSMultiBoundNode>,BSTScatterTableDefaultKVStorage>::SetValue   bstscattertable.h:79
namespace f4m_1403eadb0 {
inline long AtomicDecrement(volatile long* v) { long count = _InterlockedDecrement(v); return count; }

class NiRefObject_1403eadb0
{
public:
    virtual void Unk00();
    virtual void DeleteThis();
    volatile long refCount;         // 0x08
};

struct Holder_1403eadb0
{
    void* pad00;
    NiRefObject_1403eadb0* ptr;     // 0x08

    void BSTScatterTableEntry_SetValue_6(NiRefObject_1403eadb0* const* other);
};

void Holder_1403eadb0::BSTScatterTableEntry_SetValue_6(NiRefObject_1403eadb0* const* other)
{
    NiRefObject_1403eadb0* object = *other;
    NiRefObject_1403eadb0* old = ptr;
    if (old != object)
    {
        if (object)
            _InterlockedIncrement(&object->refCount);
        ptr = object;
        if (old && AtomicDecrement(&old->refCount) == 0)
            old->DeleteThis();
    }
}
}   // namespace f4m_1403eadb0

// @f4 0x1403eadd0
// BSTSetKeyValuePolicy<TESObjectREFR *,TESObjectREFR *>::SetValue   bstset.h:34
namespace f4m_1403eade0 {
// Empty function: no observable work. Name unknown.
void BSTSetKeyValuePolicy_SetValue()
{
}
}   // namespace f4m_1403eade0

// @f4 0x1403eade0
// BSTArray<std::unique_ptr<`anonymous namespace'::QueuedNodeAttaches,std::default_delete<`anonymous namespace'::QueuedNodeAttaches> >,BSTArrayHeapAllocator>::Swap   bstarray.h:346
namespace f4m_1403eadf0 {
struct Swap18 { void* p; uint32_t a; uint32_t pad; uint32_t b; };
template <class T> inline void SwapValues_1403eadf0(T& x, T& y) { T t = x; x = y; y = t; }
void SwapEntryFields_1403eadf0(Swap18* x, Swap18* y) { SwapValues_1403eadf0(y->b, x->b); SwapValues_1403eadf0(y->a, x->a); SwapValues_1403eadf0(y->p, x->p); }
}   // namespace f4m_1403eadf0

// @f4 0x1403eae10
// BSNonReentrantSpinLock::TryLock   bsnonreentrantspinlock.h:64
namespace f4m_1403eae20 {
// Reasoned: a spin lock word; tries to take it (with a fence on success).
struct FUN_1403eae20_Lock
{
    bool BSNonReentrantSpinLock_TryLock();
    volatile long state;
};

bool FUN_1403eae20_Lock::BSNonReentrantSpinLock_TryLock()
{
    bool taken = _InterlockedCompareExchange(&state, 1, 0) == 0;
    if (taken)
        _mm_mfence();
    return taken;
}
}   // namespace f4m_1403eae20

// @f4 0x1403eaec0
// BSTObjectArena<`anonymous namespace'::QueuedAttachData,BSTObjectArenaHeapAlloc,128>::begin   bstobjectarena.h:555
namespace f4m_1403eaed0 {
struct Page
{
    unsigned char data[0x400];
    Page* next;
};

struct Position
{
    Position(unsigned char* where, void* owner) : where(where), owner(owner) {}

    unsigned char* where;
    void* owner;
};

class PagedBuffer
{
public:
    unsigned char* StartPosition() const
    {
        unsigned char* where = start;
        if (page && where >= page->data + 0x400 && page->next)
            where = page->next->data;
        return where;
    }

    Position BSTObjectArena_begin() const;

    void* owner;
    uint8_t unknown008[0x8];
    Page* page;
    uint8_t unknown018[0x8];
    unsigned char* start;
    unsigned char* current;
};

Position PagedBuffer::BSTObjectArena_begin() const
{
    return current == start ? Position(StartPosition(), 0) : Position(owner ? current : 0, owner);
}
}   // namespace f4m_1403eaed0

// @f4 0x1429ccb60
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_1429ccb70 {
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
}   // namespace f4m_1429ccb70

// @f4 0x1429ccb90
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_1429ccba0 {
extern unsigned char BSPointerHandleManager_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_HandleManagerLock()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_1429ccba0

// @f4 0x1429ccba0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_1429ccbb0 {
void destroy_MaxKeyValue();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue()
{
    atexit_f(destroy_MaxKeyValue);
}
}   // namespace f4m_1429ccbb0

// @f4 0x1429ccbb0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSTerrainVisibilityData *,BSResource::EntryDBTraits<BGSTerrainVisibilityDataDB::DBTraits,BSResource::Ent   bsresourcestreamer.h:162
namespace f4m_1429ccbc0 {
void destroy_MaxKeyValue_2();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_2()
{
    atexit_f(destroy_MaxKeyValue_2);
}
}   // namespace f4m_1429ccbc0

// @f4 0x1429ccbc0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_1429ccbd0 {
void destroy_MaxKeyValue_3();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_3()
{
    atexit_f(destroy_MaxKeyValue_3);
}
}   // namespace f4m_1429ccbd0

// @f4 0x1429ccbd0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSCombinedCellGeometryDB::Data *,BSResource::EntryDBTraits<BGSCombinedCellGeometryDB::DBTraits,BSResourc   bsresourcestreamer.h:162
namespace f4m_1429ccbe0 {
void destroy_MaxKeyValue_4();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_4()
{
    atexit_f(destroy_MaxKeyValue_4);
}
}   // namespace f4m_1429ccbe0

// @f4 0x1429ccbe0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimDB::DBT   bsresourcestreamer.h:162
namespace f4m_1429ccbf0 {
void destroy_MaxKeyValue_5();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_5()
{
    atexit_f(destroy_MaxKeyValue_5);
}
}   // namespace f4m_1429ccbf0

// @f4 0x1429ccbf0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSCombinedCellGeometryDB::ModelDB::DBTraits::StorageType,BSResource::EntryDBTraits<BGSCombinedCellGeomet   bsresourcestreamer.h:162
namespace f4m_1429ccc00 {
void destroy_MaxKeyValue_6();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_6()
{
    atexit_f(destroy_MaxKeyValue_6);
}
}   // namespace f4m_1429ccc00

// @f4 0x1429ccc00
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData,BSTSmartPointerIntrusiveRefCount>,BSResource:   bsresourcestreamer.h:162
namespace f4m_1429ccc10 {
void destroy_MaxKeyValue_7();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_7()
{
    atexit_f(destroy_MaxKeyValue_7);
}
}   // namespace f4m_1429ccc10

// @f4 0x1429ccc10
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits>    bsresourcestreamer.h:162
namespace f4m_1429ccc20 {
void destroy_MaxKeyValue_8();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_8()
{
    atexit_f(destroy_MaxKeyValue_8);
}
}   // namespace f4m_1429ccc20

// @f4 0x1429ccc20
// `anonymous namespace'::`dynamic initializer for 'AddRefLock''   tesobjectcell_reference.cpp:848
namespace f4m_1429ccc30 {
extern int DAT_1459d6e44;

void init_AddRefLock()
{
    DAT_1459d6e44 = 0;
}
}   // namespace f4m_1429ccc30

// @f4 0x1429ccc30
// `anonymous namespace'::`dynamic initializer for 'ChildLockLock''   tesobjectcell_reference.cpp:187
namespace f4m_1429ccc40 {
extern int DAT_1459d6e3c;

void init_ChildLockLock()
{
    DAT_1459d6e3c = 0;
}
}   // namespace f4m_1429ccc40

// @f4 0x1429ccc40
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_1429ccc50 {
extern float DEG_1_f;
extern float DAT_142c494e8;
extern float DEG_15_f;

void init_DEG_15()
{
	DEG_15_f = DAT_142c494e8 * DEG_1_f;
}
}   // namespace f4m_1429ccc50

// @f4 0x1429ccc60
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_1429ccc70 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_1429ccc70

// @f4 0x1429ccc80
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_1429ccc90 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_1429ccc90

// @f4 0x1429ccc90
// `anonymous namespace'::`dynamic initializer for 'LoadedRefArrayLock''   tesobjectcell_reference.cpp:1937
namespace f4m_1429ccca0 {
void destroy_LoadedRefArrayLock();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_LoadedRefArrayLock()
{
    atexit_f(destroy_LoadedRefArrayLock);
}
}   // namespace f4m_1429ccca0

// @f4 0x1429ccca0
// `anonymous namespace'::`dynamic initializer for 'LoadedRefArrayRefOpMap''   tesobjectcell_reference.cpp:1938
namespace f4m_1429cccb0 {
void destroy_LoadedRefArrayRefOpMap();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_LoadedRefArrayRefOpMap()
{
    atexit_f(destroy_LoadedRefArrayRefOpMap);
}
}   // namespace f4m_1429cccb0

// @f4 0x1429cccb0
// `anonymous namespace'::`dynamic initializer for 'NodeChildLockTag''   tesobjectcell_reference.cpp:139
namespace f4m_1429cccc0 {
extern unsigned char NodeChildLockTag_f[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void destroy_NodeChildLockTag();

void init_NodeChildLockTag()
{
    BSFixedString_ctor(NodeChildLockTag_f, "NCL");
    atexit_f(destroy_NodeChildLockTag);
}
}   // namespace f4m_1429cccc0

// @f4 0x1429ccce0
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_1429cccf0 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

float bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
    return 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_1429cccf0

// @f4 0x1429ccd00
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_1429ccd10 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_1429ccd10

// @f4 0x1429ccd20
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_1429ccd30 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_1429ccd30

// @f4 0x1429ccd40
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_1429ccd50 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_1429ccd50

// @f4 0x1429ccd60
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_1429ccd70 {
extern "C" float fBS2HkScaleSC_f;
extern "C" float vBS2HkScaleSC_f;
extern "C" float DAT_1459d6e64;
extern "C" float DAT_1459d6e68;

// src: reasoned name - copies the source float into the three component globals.
void bhkConvert_init_vBS2HkScaleSC()
{
    float v = fBS2HkScaleSC_f;
    vBS2HkScaleSC_f = v;
    DAT_1459d6e64 = v;
    DAT_1459d6e68 = v;
}
}   // namespace f4m_1429ccd70

// @f4 0x1429ccd90
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_1429ccda0 {
extern "C" float fHk2BSScaleSC;
extern "C" float vHk2BSScaleSC_f;
extern "C" float DAT_1459d6e54;
extern "C" float DAT_1459d6e58;

// src: reasoned name - copies the source float into the three component globals.
void bhkConvert_init_vHk2BSScaleSC()
{
    float v = fHk2BSScaleSC;
    vHk2BSScaleSC_f = v;
    DAT_1459d6e54 = v;
    DAT_1459d6e58 = v;
}
}   // namespace f4m_1429ccda0

// @f4 0x142b697b0
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142b697c0 {
struct NiRefObj {
    virtual ~NiRefObj();
    virtual void DeleteThis();
    long refCount;
};

struct NiPtrElem {
    NiRefObj* ptr;
    uint64_t unk08;
};

extern "C" extern NiPtrElem DAT_1458cd038[];

// src: reasoned name (atexit NiPointer array destructor)
void DestroyNiPtrArray_142b697c0() {
    int i = 0x1fffff;
    NiPtrElem* p = DAT_1458cd038;
    for (; i >= 0; --i) {
        --p;
        NiRefObj* obj = p->ptr;
        if (obj && ((_InterlockedExchangeAdd(&obj->refCount, -1) - 1) & 0x3ff) == 0) {
            obj->DeleteThis();
        }
    }
}
}   // namespace f4m_142b697c0

// @f4 0x142b69810
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142b69820 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue()
{
}
}   // namespace f4m_142b69820

// @f4 0x142b69820
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSTerrainVisibilityData *,BSResource::EntryDBTraits<BGSTerrainVisibilityDataDB::DBTraits,BSResourc
namespace f4m_142b69830 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_2()
{
}
}   // namespace f4m_142b69830

// @f4 0x142b69830
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142b69840 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_3()
{
}
}   // namespace f4m_142b69840

// @f4 0x142b69840
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSCombinedCellGeometryDB::Data *,BSResource::EntryDBTraits<BGSCombinedCellGeometryDB::DBTraits,BSR
namespace f4m_142b69850 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_4()
{
}
}   // namespace f4m_142b69850

// @f4 0x142b69850
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimD
namespace f4m_142b69860 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_5()
{
}
}   // namespace f4m_142b69860

// @f4 0x142b69860
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSCombinedCellGeometryDB::ModelDB::DBTraits::StorageType,BSResource::EntryDBTraits<BGSCombinedCell
namespace f4m_142b69870 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_6()
{
}
}   // namespace f4m_142b69870

// @f4 0x142b69870
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData,BSTSmartPointerIntrusiveRefCount>,BSRes
namespace f4m_142b69880 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_7()
{
}
}   // namespace f4m_142b69880

// @f4 0x142b69880
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTr
namespace f4m_142b69890 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_8()
{
}
}   // namespace f4m_142b69890

// @f4 0x142b69890
// `anonymous namespace'::`dynamic atexit destructor for 'LoadedRefArrayLock''
namespace f4m_142b698a0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_LoadedRefArrayLock()
{
}
}   // namespace f4m_142b698a0

// @f4 0x142b698a0
// `anonymous namespace'::`dynamic atexit destructor for 'LoadedRefArrayRefOpMap''
namespace f4m_142b698b0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1436ea028;
void BSTScatterTableBase_dtor_2(void *object);

void destroy_LoadedRefArrayRefOpMap() { BSTScatterTableBase_dtor_2(&DAT_1436ea028); }
}   // namespace f4m_142b698b0

// @f4 0x142b698b0
// `anonymous namespace'::`dynamic atexit destructor for 'NodeChildLockTag''
namespace f4m_142b698c0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char NodeChildLockTag_f;
void BSFixedString_dtor(void *object);

void destroy_NodeChildLockTag() { BSFixedString_dtor(&NodeChildLockTag_f); }
}   // namespace f4m_142b698c0
