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
