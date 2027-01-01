#include "f4_common.h"
#include "BSScrapArray.h"
#include <new>
#include "BSTArray.h"
#include "hkPlanarPrelude.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include "havok_base.h"
#include "BSTArray_inst.h"
#include "BSTSingletonSDM.h"

// @f4 0x141717880
// UniqueBehaviorServer::KillSDM   bsuniquebehaviorserver.cpp:166
namespace f4m_141717890 {
extern __declspec(thread) uint32_t etMemContextS;   // thread memory context

struct ScopedMemoryContext_141717890
{
    explicit ScopedMemoryContext_141717890(uint32_t context) throw() : saved(etMemContextS) { etMemContextS = context; }
    ~ScopedMemoryContext_141717890() throw() { etMemContextS = saved; }

    uint32_t saved;
};

struct Manager_141717890
{
    char pad00[0x18];
    char member18[0x30];
    char member48[0x10];
};

class Listener_141717890
{
public:
    virtual ~Listener_141717890();
};

void BSTScatterTableBase_dtor(void* member) throw();
void BSTScatterTableBase_dtor_2(void* member) throw();

extern Manager_141717890* DAT_145b05778;
extern Listener_141717890* DAT_145b05780;

void UniqueBehaviorServer_KillSDM()
{
    ScopedMemoryContext_141717890 memoryContext(0x73);
    Manager_141717890* manager = DAT_145b05778;
    if (manager)
    {
        BSTScatterTableBase_dtor(manager->member48);
        BSTScatterTableBase_dtor_2(manager->member18);
        DAT_145b05778 = 0;
    }
    if (DAT_145b05780)
    {
        DAT_145b05780->~Listener_141717890();
        DAT_145b05780 = 0;
    }
}
}   // namespace f4m_141717890

// @f4 0x141717fc0
// BSTArray<LoadedBehavior,BSScrapArrayAllocator>::ConstructItems<LoadedBehavior const &>   bstarray.inl:1352
namespace f4m_141717fd0 {
// The engine's dynamic array.  src: PC_PDB_2019
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
private:
    // src: PC_PDB_2019
    template <class A1>
    void ConstructItems(uint32_t index, uint32_t count, A1 first);
};

// A counted Havok reference; this copy constructor is shared by several element types.  src: PC_PDB_2019
struct hkRefPtr_1418843d0 {
    hkRefPtr_1418843d0(const hkRefPtr_1418843d0& other);

    void* object;
};

// src: PC_PDB_2019
struct LoadedBehavior {
    hkRefPtr_1418843d0 graph;
};

// Copy-constructs count elements starting at index.
// src: PC_PDB_2019 0x141717fd0
template <>
template <>
void BSTArray<LoadedBehavior, BSScrapArrayAllocator>::ConstructItems<const LoadedBehavior&>(uint32_t index, uint32_t count, const LoadedBehavior& first)
{
    LoadedBehavior* item = static_cast<LoadedBehavior*>(data) + index;
    for (uint32_t i = 0; i < count; ++i) {
        new (item) LoadedBehavior(first);
        ++item;
    }
}
}   // namespace f4m_141717fd0

// @f4 0x1417192d0
// CleanupQueue<`anonymous namespace'::BehaviorGraphQueuePolicy,DoNothingCleanupPolicy,DoNothingProcessPolicy,DoNothingPostCleanupPolicy>::~CleanupQueue<`anonymous namespace'::BehaviorGraphQueuePolicy,Do   ideferreddeleter.h:524
namespace f4m_1417192e0 {
// src: PDB 1.10.155 0x1417192e0 (function name; the shared map does not name this address)
// src: PDB 1.10.155 (class, struct, member, method, parameter and local names, layouts and template arguments of the stand-in types)

// src: PDB 1.10.155 (base)
class hkbBehaviorGraph : public hkReferencedObject
{
};

template <class T>
struct BSTSmartPointerIntrusiveRefCount;

// src: PDB 1.10.155 (Acquire, Release and their parameter): the Havok objects' own reference count
template <class T>
struct BSTSmartPointerHavokRefCount
{
    static T* Acquire(T* apPtr)
    {
        if (apPtr)
            apPtr->addReference();
        return apPtr;
    }

    static void Release(T* apPtr)
    {
        if (apPtr)
            apPtr->removeReference();
    }
};

// src: PDB 1.10.155 (member, the constructors, the destructor, the copy and move assignments with their parameters)
template <class T, template <class> class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    BSTSmartPointer(const BSTSmartPointer& aRhs) : pPtr(RefManager<T>::Acquire(aRhs.pPtr)) {}
    ~BSTSmartPointer() { RefManager<T>::Release(pPtr); }

    const BSTSmartPointer& operator=(const BSTSmartPointer& aRhs)
    {
        if (aRhs.pPtr != pPtr)
        {
            T* pold = pPtr;
            pPtr = RefManager<T>::Acquire(aRhs.pPtr);
            RefManager<T>::Release(pold);
        }
        return *this;
    }

    const BSTSmartPointer& operator=(BSTSmartPointer&& aRhs)
    {
        T* pold = pPtr;
        if (pold != aRhs.pPtr)
        {
            pPtr = aRhs.pPtr;
            aRhs.pPtr = pold;
        }
        return *this;
    }

    T* pPtr;
};

namespace BSTLocklessQueue
{
// src: PDB 1.10.155 (member, Add, Next); a private stand-in until include/ has it
template <class T, unsigned int Capacity, unsigned int Flags>
class PtrMultiProdCons
{
public:
    void Add(T* apItem);
    T* Next();

    T* QueueA[Capacity];
    uint8_t unknown400[0x200];
};

// src: PDB 1.10.155 (members, Consume, FreeObject); a private stand-in until include/ has it
template <class Queue, class T, unsigned int Capacity, unsigned int Flags>
class ObjQueueBase
{
public:
    T* Consume() { return Queued.Next(); }
    void FreeObject(T* apObject) { Free.Add(apObject); }

    T ObjectA[Capacity];
    Queue Queued;
    Queue Free;
};

// src: PDB 1.10.155 (base)
template <class T, unsigned int Capacity, unsigned int Flags>
class ObjMultiProdCons : public ObjQueueBase<PtrMultiProdCons<T, Capacity * 2, Flags>, T, Capacity, Flags>
{
};
}

// src: PDB 1.10.155 (Deallocate); a private stand-in until include/ has it
struct BSTObjectArenaHeapAlloc
{
    void Deallocate(void* apMemory) const;
};

// src: PDB 1.10.155 (base, members, Page with its members, PageEnd, RemoveHeadPage, QEmpty, QFront, ClearFront and
// their parameters, the destructor); a private stand-in until include/ has it
template <class T, class Allocation, unsigned int PageCapacity>
class BSTObjectArena : protected Allocation
{
public:
    struct Page
    {
        char cBuffer[sizeof(T) * PageCapacity];
        Page* pNext;
    };

    ~BSTObjectArena();

    static const char* PageEnd(const Page* apPage) { return reinterpret_cast<const char*>(&apPage->pNext); }

    void RemoveHeadPage(bool abFree)
    {
        Page* pOldHead = pHead;
        Page* pNewHead = pHead->pNext;
        if (pOldHead == pCurr)
        {
            pCurrAddPos = 0;
            pCurrHeadPos = 0;
            ppTail = &pHead;
            pCurr = 0;
        }
        else
        {
            pCurrHeadPos = pNewHead->cBuffer;
        }

        if (abFree)
        {
            this->Deallocate(pOldHead);
            pHead = pNewHead;
        }
        else
        {
            pOldHead->pNext = pAvail;
            pAvail = pHead;
            pHead = pNewHead;
        }
    }

    unsigned int QSize() const { return Size; }
    bool QEmpty() const { return Size == 0; }
    T& QFront() { return *reinterpret_cast<T*>(pCurrHeadPos); }

    void ClearFront(bool abFree)
    {
        reinterpret_cast<T*>(pCurrHeadPos)->~T();
        pCurrHeadPos += sizeof(T);
        if (pCurrHeadPos >= PageEnd(pHead))
            RemoveHeadPage(abFree);
        --Size;
    }

    Page* pHead;
    Page** ppTail;
    Page* pCurr;
    Page* pAvail;
    char* pCurrAddPos;
    char* pCurrHeadPos;
    unsigned int Size;
};

// src: PDB 1.10.155 (members, Pop and its parameter); a private stand-in until include/ has it
template <class T, int Capacity>
class QueueWithOverflow
{
public:
    bool Pop(T& arItem);

    BSTLocklessQueue::ObjMultiProdCons<T, Capacity, 0> ItemQueue;
    BSSpinLock OverflowLock;
    BSTObjectArena<T, BSTObjectArenaHeapAlloc, 256> OverflowA;
};

// src: PDB 1.10.155 (the queue interface's virtual functions)
class IGCQueue
{
public:
    virtual ~IGCQueue() {}
    virtual bool PumpQueue() = 0;
    virtual const char* GetName() const = 0;
    virtual bool HasItems() const = 0;
    virtual unsigned int ItemCount() const = 0;
    virtual unsigned int QueueSize() const = 0;
    virtual void PostCleanup() = 0;
};

class IDDQueueCollection;

// QinstancePtr's function-local static pinstanceS (src: PDB 1.10.155): the queue collection; the shared map does not
// name it
extern IDDQueueCollection* DAT_145a73d10;

// src: PDB 1.10.155 (QinstancePtr, QInstance, QInitialized)
template <class T>
struct BSTSingletonExplicit
{
    // The function-local static of QinstancePtr, read through its placeholder because the checker binds only
    // placeholders (the template has one instance here).
    static T*& QinstancePtr() { return DAT_145a73d10; }
    static T& QInstance() { return *QinstancePtr(); }
    static bool QInitialized() { return QinstancePtr() != 0; }
};

// src: PDB 1.10.155 (base, UnregisterQueue and its parameter); a private stand-in until include/ has it
class IDDQueueCollection : public BSTSingletonExplicit<IDDQueueCollection>
{
public:
    void UnregisterQueue(IGCQueue& arQueue);
};

// src: PDB 1.10.155 (the traits, the static-buffer policy, the singleton base with its policy as its private base and
// QInstancePtr, the singleton and its destructor, which clears the instance pointer)
template <class T, class Op>
struct BSTSDMTraits
{
};

template <class T>
struct BSTSingletonSDMOpStaticBuffer
{
};

template <class Traits>
struct BSTSingletonSDMBase;

template <class T, class Op>
struct BSTSingletonSDMBase<BSTSDMTraits<T, Op> > : public BSTSDMTraits<T, Op>, private Op
{
    static T*& QInstancePtr();
};

template <class T, template <class> class Op>
struct BSTSingletonSDM : public BSTSingletonSDMBase<BSTSDMTraits<T, Op<T> > >
{
    ~BSTSingletonSDM() { this->QInstancePtr() = 0; }
};


// The queue's Pop, a class template member defined beside the class as the original's header defines it. The game
// keeps it out of line (a call) but compiled its callers with this body in view.
template <class T, int Capacity>
bool QueueWithOverflow<T, Capacity>::Pop(T& arItem)
{
    bool bresult = false;
    T* pItem = ItemQueue.Consume();
    if (pItem)
    {
        arItem = *pItem;
        *pItem = T();
        ItemQueue.FreeObject(pItem);
        bresult = true;
    }
    else
    {
        BSAutoLock<BSSpinLock> locker(OverflowLock);
        if (!OverflowA.QEmpty())
        {
            arItem = OverflowA.QFront();
            OverflowA.ClearFront(true);
            bresult = true;
        }
    }

    return bresult;
}

// src: PDB 1.10.155 (the do-nothing policies and CleanupItem with its parameter)
template <class QueuePolicy>
class DoNothingCleanupPolicy
{
public:
    bool CleanupItem(const typename QueuePolicy::ItemType& arItem) { return true; }
};

template <class QueuePolicy>
class DoNothingProcessPolicy
{
};

template <class QueuePolicy>
class DoNothingPostCleanupPolicy
{
};

namespace
{
// src: PDB 1.10.155 (the policy)
struct BehaviorGraphQueuePolicy
{
    typedef BSTSmartPointer<hkbBehaviorGraph, BSTSmartPointerHavokRefCount> ItemType;
    enum { QueueSizeC = 64 };
};
}

// src: PDB 1.10.155 (bases, members, the virtual functions, CleanNextItem); a private stand-in until include/ has it.
// The item type and the queue's size are reached through the policy (the names ItemType and QueueSizeC are ours: the
// PDB lists only the policy's QName)
template <class QueuePolicy, template <class> class CleanupPolicy, template <class> class ProcessPolicy,
          template <class> class PostCleanupPolicy>
class CleanupQueue
    : public IGCQueue,
      public BSTSingletonSDM<CleanupQueue<QueuePolicy, CleanupPolicy, ProcessPolicy, PostCleanupPolicy>,
                             BSTSingletonSDMOpStaticBuffer>
{
public:
    typedef typename QueuePolicy::ItemType ItemType;

    virtual ~CleanupQueue();
    virtual bool PumpQueue();
    virtual const char* GetName() const;
    virtual bool HasItems() const;
    virtual unsigned int ItemCount() const;
    virtual unsigned int QueueSize() const;
    virtual void PostCleanup();

private:
    bool CleanNextItem();

public:
    uint8_t unknown009[0x77];
    QueueWithOverflow<typename QueuePolicy::ItemType, QueuePolicy::QueueSizeC> ItemQueue;
    CleanupPolicy<QueuePolicy> ItemCleanupPolicy;
    ProcessPolicy<QueuePolicy> ItemProcessPolicy;
    PostCleanupPolicy<QueuePolicy> ItemPostCleanupPolicy;
};

// CleanNextItem, the class template's member: pops one item, hands it to the cleanup policy, and the local releases it
template <class QueuePolicy, template <class> class CleanupPolicy, template <class> class ProcessPolicy,
          template <class> class PostCleanupPolicy>
bool CleanupQueue<QueuePolicy, CleanupPolicy, ProcessPolicy, PostCleanupPolicy>::CleanNextItem()
{
    ItemType topItem;
    bool bresult = ItemQueue.Pop(topItem);
    if (bresult)
        ItemCleanupPolicy.CleanupItem(topItem);
    return bresult;
}

typedef CleanupQueue<BehaviorGraphQueuePolicy, DoNothingCleanupPolicy, DoNothingProcessPolicy, DoNothingPostCleanupPolicy>
    BehaviorGraphCleanupQueue;

// QInstancePtr's function-local static for this queue (src: PDB 1.10.155); the shared map does not name it
extern BehaviorGraphCleanupQueue* DAT_145b05780;

template <>
inline BehaviorGraphCleanupQueue*& BSTSingletonSDMBase<BSTSDMTraits<BehaviorGraphCleanupQueue, BSTSingletonSDMOpStaticBuffer<BehaviorGraphCleanupQueue> > >::QInstancePtr()
{
    return DAT_145b05780;
}

// Pops and releases every queued item, takes the queue out of the collection, then the members and bases go.
template <>
BehaviorGraphCleanupQueue::~CleanupQueue()
{
    while (CleanNextItem())
    {
    }

    if (IDDQueueCollection::QInitialized())
        IDDQueueCollection::QInstance().UnregisterQueue(*this);
}
}   // namespace f4m_1417192e0

// @f4 0x1417193b0
// BSTLocklessQueue::ObjQueueBase<BSTLocklessQueue::PtrMultiProdCons<BSTSmartPointer<hkbBehaviorGraph,BSTSmartPointerHavokRefCount>,128,0>,BSTSmartPointer<hkbBehaviorGraph,BSTSmartPointerHavokRefCount>,6
namespace f4m_1417193c0 {
// src: reasoned (Havok hkReferencedObject: the low 16 bits of the word count references, the high 16 bits hold the
// memory size, 0 for objects that are not reference counted)
class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    virtual void unk08();
    virtual void unk10();
    virtual void deleteThisReferencedObject();

    void addReference()
    {
        if (memSize != 0) {
            long oldValue, newValue;
            do {
                oldValue = memSizeAndRefCount;
                newValue = oldValue ^ ((oldValue ^ (oldValue + 1)) & 0xffff);
            } while (_InterlockedCompareExchange(&memSizeAndRefCount, newValue, oldValue) != oldValue);
        }
    }

    void removeReference()
    {
        if (memSize != 0) {
            long oldValue, newValue;
            do {
                oldValue = memSizeAndRefCount;
                newValue = oldValue ^ ((oldValue ^ (oldValue - 1)) & 0xffff);
            } while (_InterlockedCompareExchange(&memSizeAndRefCount, newValue, oldValue) != oldValue);
            if ((uint16_t)newValue == 0)
                deleteThisReferencedObject();
        }
    }

    union {
        volatile long memSizeAndRefCount;
        struct {
            uint16_t refCount;
            uint16_t memSize;
        };
    };
};

// An hkRefPtr<T> (one reference-counted Havok object pointer).  src: reasoned
struct hkRefPtr_1417193c0 {
    // Drops the reference.
    ~hkRefPtr_1417193c0()
    {
        if (object)
            object->removeReference();
    }
    hkReferencedObject* object;
};

// An object holding 64 reference-counted Havok objects.  src: reasoned
struct HavokReferenceTable_1417193c0 {
    ~HavokReferenceTable_1417193c0();

    hkRefPtr_1417193c0 entries[64];
};

// src: reasoned (destructor: releases the entries, last first)
HavokReferenceTable_1417193c0::~HavokReferenceTable_1417193c0()
{
}
}   // namespace f4m_1417193c0

// @f4 0x141719730
// BSTArray<LoadedBehavior,BSScrapArrayAllocator>::Add   bstarray.inl:584
namespace f4m_141719740 {
// BSTArrayAllocatorFunctor<BSScrapArrayAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c49db8[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSScrapArrayAllocator>, its vtable set by hand.
struct ArrayAllocatorFunctor {
    const void* const* vtable;
    BSScrapArrayAllocator* allocator;
};

// The engine's dynamic array.  src: PC_PDB_2019
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    uint32_t Add(const T& value);
};

// src: PC_PDB_2019
struct hkRefPtr_1418843d0 {
public:
    // src: PC_PDB_2019
    hkRefPtr_1418843d0(const hkRefPtr_1418843d0& other);

    uint64_t unk00;
};

// src: PC_PDB_2019
struct LoadedBehavior {
public:
    hkRefPtr_1418843d0 value;
};

// src: PC_PDB_2019 0x141719740
template <>
uint32_t BSTArray<LoadedBehavior, BSScrapArrayAllocator>::Add(const LoadedBehavior& value)
{
    ArrayAllocatorFunctor functor;
    functor.vtable = DAT_142c49db8;
    functor.allocator = this;
    uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(LoadedBehavior));
    functor.vtable = DAT_142c496c8;
    if (index != 0xFFFFFFFF) {
        new (static_cast<LoadedBehavior*>(data) + index) LoadedBehavior(value);
    }
    return index;
}
}   // namespace f4m_141719740

// @f4 0x14171a440
// UniqueBehaviorServerHelper::GetUniqueBehaviors   bsuniquebehaviorserver.cpp:46
namespace f4m_14171a450 {
class hkbBehaviorGraph : public hkReferencedObject {};
struct LoadedBehavior {
  hkbBehaviorGraph *behavior;
  ~LoadedBehavior() {
    if (behavior)
      behavior->removeReference();
  }
};
template <class T, unsigned N> class BSTSmallArray;
extern void BSTArray_ctor(void *, const void *);
extern void BSTArray_Clear(void *, bool);
extern void BSScrapArrayAllocator_Deallocate(void *);
extern void BSTArrayBase_dtor(BSTArrayBase *);
extern unsigned BSTArray_Add(void *, hkRefPtr<hkbBehaviorGraph>);
extern hkbBehaviorGraph *hkbBehaviorGraph_cloneDeep(hkbBehaviorGraph *, bool, bool, bool,
                                       void *, void *, void *, void *);
struct GraphArray {
  void *heap;
  LoadedBehavior *data;
  unsigned capacity;
  unsigned allocatorPadding;
  BSTArrayBase count;
  GraphArray(const BSTSmallArray<LoadedBehavior, 1> &src) {
    BSTArray_ctor(this, &src);
  }
  ~GraphArray() {
    LoadedBehavior *p = data;
    if (p) {
      unsigned n = count.size;
      if (n) {
        size_t remaining = n;
        do {
          p->~LoadedBehavior();
          ++p;
        } while (--remaining);
      }
      BSScrapArrayAllocator_Deallocate(this);
      count.size = 0;
    }
    BSTArrayBase_dtor(&count);
  }
};
namespace BSCRC32 {
void GenerateCRC(unsigned &, unsigned __int64, unsigned);
}
struct NoOpPreviousValueFunctor {};
extern bool BSTScatterTableKernel_SetAt(void *, void *, unsigned, hkbBehaviorGraph *const &,
                          hkbBehaviorGraph *const &,
                          NoOpPreviousValueFunctor &);
extern void BSTScatterTableBase_Rehash(void *);
extern void BSTScatterTableBase_Rehash_2(void *);
extern __declspec(thread) unsigned etMemContextS;

class MemoryContext {
  unsigned previous;

public:
  explicit MemoryContext(unsigned id) : previous(etMemContextS) {
    etMemContextS = id;
  }
  ~MemoryContext() { etMemContextS = previous; }
};

struct BehaviorGraphData {
  unsigned count : 31;
  unsigned returned : 1;
};
template <class V> struct BehaviorKernel {
  struct Entry {
    hkbBehaviorGraph *key;
    V value;
    Entry *next;
    Entry(hkbBehaviorGraph *k, V v, Entry *n) : key(k), value(v), next(n) {}
  };
  unsigned policy, capacity, freeCount, freeIndex;
  Entry *sentinel;
  void *allocator;
  Entry *entries;
  static unsigned HashKey(hkbBehaviorGraph *k) {
    unsigned hash;
    BSCRC32::GenerateCRC(hash, reinterpret_cast<unsigned __int64>(k), 0);
    return hash;
  }

  bool get(hkbBehaviorGraph *key, V &value) const {
    unsigned crc = HashKey(key);
    Entry *found = 0;
    if (entries) {
      Entry *entry = entries + (crc & (size_t)(capacity - 1));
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
    bool exists = found != 0;
    if (exists)
      value = found->value;
    return exists;
  }
  __forceinline Entry *GetNewEntry(Entry *table) {
    Entry *result = nullptr;
    unsigned mask = capacity - 1;
    if (freeCount) {
      do {
        freeIndex = (freeIndex - 1) & mask;
        Entry *entry = table + freeIndex;
        if (!entry->next)
          result = entry;
      } while (!result);
      --freeCount;
    }
    return result;
  }
  static __forceinline void ConstructEntry(Entry *dest, Entry *next,
                                           hkbBehaviorGraph *const &key,
                                           const V &value) {
    new (dest) Entry(key, value, next);
  }
  __forceinline bool Insert(Entry *cells, unsigned h,
                            hkbBehaviorGraph *const &key, const V &value) {
    if (!cells)
      return false;

    Entry *home = cells + (size_t(h) & (capacity - 1));
    if (!home->next) {
      ConstructEntry(home, sentinel, key, value);
      --freeCount;
      return true;
    }

    Entry *p = home;
    do {
      if (p->key == key) {
        p->value = value;
        return true;
      }
      p = p->next;
    } while (p != sentinel);

    Entry *slot = GetNewEntry(cells);
    if (slot) {
      Entry *prev = cells + (size_t(HashKey(home->key)) & (capacity - 1));
      if (home == prev) {
        ConstructEntry(slot, home->next, key, value);
        home->next = slot;
      } else {
        while (prev->next != home)
          prev = prev->next;
        memcpy_s(slot, sizeof(Entry), home, sizeof(Entry));
        prev->next = slot;
        ConstructEntry(home, sentinel, key, value);
      }
      return true;
    }
    return false;
  }
  __forceinline void SetAt(hkbBehaviorGraph *const &key, const V &value) {
    unsigned crc;
    BSCRC32::GenerateCRC(crc, reinterpret_cast<unsigned __int64>(key), 0);
    unsigned h = crc;
    while (!Insert(entries, h, key, value))
      BSTScatterTableBase_Rehash_2(this);
  }
};
template <class V> struct BehaviorMap {
  void *base;
  BehaviorKernel<V> kernel;
};
class UniqueBehaviorServerHelper {
public:
  unsigned singleton;
  BSSpinLock InternalsLock;
  BehaviorMap<BehaviorGraphData> UniqueBehaviorMap;
  BehaviorMap<hkbBehaviorGraph *> UniqueBehaviorToOriginalMap;
  void
  GetUniqueBehaviors(BSTSmallArray<LoadedBehavior, 1> &arBehaviorToMakeUniqueA);
};
// src: PC_PDB_2019 0x14171a450
void UniqueBehaviorServerHelper::GetUniqueBehaviors(
    BSTSmallArray<LoadedBehavior, 1> &arBehaviorToMakeUniqueA) {
  BSAutoLock<BSSpinLock> lock(InternalsLock);
  GraphArray behaviorToMakeUniqueA(arBehaviorToMakeUniqueA);
  BSTArray_Clear(&arBehaviorToMakeUniqueA, false);
  for (unsigned i = 0; i < behaviorToMakeUniqueA.count.size; ++i) {
    BehaviorGraphData counts = {0, 1};
    hkRefPtr<hkbBehaviorGraph> unique;
    if (UniqueBehaviorMap.kernel.get(behaviorToMakeUniqueA.data[i].behavior,
                                     counts) &&
        !counts.returned) {
      MemoryContext context(0x7a);
      LoadedBehavior &loaded = behaviorToMakeUniqueA.data[i];
      unique.setAndDontIncrementRefCount(
          hkbBehaviorGraph_cloneDeep(loaded.behavior, false, true, false, 0, 0, 0, 0));
      hkbBehaviorGraph *value = behaviorToMakeUniqueA.data[i].behavior;
      hkbBehaviorGraph *key = unique.val();
      BehaviorKernel<hkbBehaviorGraph *> &kernel =
          UniqueBehaviorToOriginalMap.kernel;
      unsigned hash = kernel.HashKey(key);
      NoOpPreviousValueFunctor replace;
      while (!BSTScatterTableKernel_SetAt(&kernel, kernel.entries, hash, key, value, replace))
        BSTScatterTableBase_Rehash(&kernel);
    } else {
      unique = behaviorToMakeUniqueA.data[i].behavior;
      counts.returned = 0;
    }
    if (unique)
      BSTArray_Add(&arBehaviorToMakeUniqueA, unique);
    ++counts.count;
    hkbBehaviorGraph *graph = behaviorToMakeUniqueA.data[i].behavior;
    UniqueBehaviorMap.kernel.SetAt(graph, counts);
  }
}
}   // namespace f4m_14171a450

// @f4 0x14171b7a0
// UniqueBehaviorServerHelper::ReturnBehaviors   bsuniquebehaviorserver.cpp:103
namespace f4m_14171b7b0 {
class hkbBehaviorGraph;
struct LoadedBehavior {
  hkbBehaviorGraph *behavior;
};
template <class T, int N> class BSTSmallArray;
template <>
class BSTSmallArray<LoadedBehavior, 1>
    : public BSTArray<LoadedBehavior, BSTSmallArrayHeapAllocator<8>> {
  // The high capacity bit selects the inline element instead of a heap pointer.
  struct Buffer {
    unsigned capacity;
    union {
      LoadedBehavior *heap;
      LoadedBehavior storage[1];
    };
  };

public:
  const LoadedBehavior &operator[](unsigned i) const {
    const Buffer &buffer = *reinterpret_cast<const Buffer *>(ExtendedBuffer);
    return (buffer.capacity >> 31 ? buffer.storage : buffer.heap)[i];
  }
};
namespace BSCRC32 {
void GenerateCRC(unsigned &, unsigned __int64, unsigned);
}
class hkbBehaviorGraph {
public:
  void setData(class hkbBehaviorGraphData *);
};
class IDDQueueCollection;
class BehaviorCleanupQueue;
// The queue takes the address of the loaded graph handle and a separate cleanup queue.
extern void IDDQueueCollection_AddToQueue(IDDQueueCollection *, hkbBehaviorGraph *const &,
                          BehaviorCleanupQueue *);
namespace BShkbUtils {
void ClearLoadedBehaviorInfo(hkbBehaviorGraph &);
}
struct BehaviorGraphCounts {
  unsigned count : 31;
  unsigned returned : 1;
};
template <class V> struct BehaviorMap {
  struct Slot {
    hkbBehaviorGraph *key;
    V value;
    Slot *next;
    Slot(hkbBehaviorGraph *const &k, const V &v, Slot *n) : key(k), value(v), next(n) {}
  };

  unsigned policy;
  unsigned capacity, freeCount, freeIndex;
  Slot *sentinel;
  void *allocator;
  Slot *entries;

  static unsigned hash(hkbBehaviorGraph *graph) {
    unsigned crc;
    BSCRC32::GenerateCRC(crc, reinterpret_cast<unsigned __int64>(graph), 0);
    return crc;
  }
  bool get(hkbBehaviorGraph *key, V &value) const {
    unsigned crc = hash(key);
    Slot *found = 0;
    if (entries) {
      Slot *entry = entries + (crc & (size_t)(capacity - 1));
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
    bool exists = found != 0;
    if (exists)
      value = found->value;
    return exists;
  }
  __forceinline void remove(hkbBehaviorGraph *key) {
    unsigned crc = hash(key);
    if (!entries)
      return;
    Slot *entry = entries + (crc & (size_t)(capacity - 1));
    if (!entry->next)
      return;
    Slot *previous = 0;
    do {
      if (entry->key == key) {
        Slot *next = entry->next;
        if (next == sentinel) {
          if (previous)
            previous->next = sentinel;
          entry->next = 0;
          ++freeCount;
          return;
        } else {
          entry->next = 0;
          memcpy_s(entry, sizeof(Slot), next, sizeof(Slot));
          next->next = 0;
          ++freeCount;
          return;
        }
      }
      previous = entry;
      entry = entry->next;
    } while (entry != sentinel);
  }
  void set(hkbBehaviorGraph *const &key, const V &value);
};
typedef BehaviorMap<BehaviorGraphCounts> GraphTable;
typedef GraphTable::Slot GraphEntry;
struct NoOpPreviousValueFunctor {};
// Entry allocation receives the kernel and its slot array. Growth takes the kernel alone.
extern GraphEntry *BSTScatterTableKernel_GetNewEntry(GraphTable *, GraphEntry *);
extern void BSTScatterTableBase_Rehash_2(GraphTable *);
// SetAt receives the kernel and slots separately, with the counts and handler by reference.
// @f4-second-body 0x1417184a0
bool BSTScatterTableKernel_SetAt_2(GraphTable *self, GraphEntry *apTable, unsigned auiHashValue,
                   hkbBehaviorGraph *const &aKey, const BehaviorGraphCounts &aValue,
                   NoOpPreviousValueFunctor &arPreviousValueHandler) {
  bool result = false;
  if (apTable) {
    GraphEntry *slot = &apTable[(self->capacity - 1) & size_t(auiHashValue)];
    if (!slot->next) {
      new (slot) GraphEntry(aKey, aValue, self->sentinel);
      --self->freeCount;
      result = true;
    } else {
      GraphEntry *current = slot;
      do {
        if (current->key == aKey) {
          current->value = aValue;
          result = true;
          break;
        }
        current = current->next;
      } while (current != self->sentinel);
      if (!result) {
        GraphEntry *available = BSTScatterTableKernel_GetNewEntry(self, apTable);
        if (available) {
          unsigned hash;
          BSCRC32::GenerateCRC(hash, reinterpret_cast<size_t>(slot->key), 0);
          GraphEntry *head = &apTable[(self->capacity - 1) & size_t(hash)];
          if (slot == head) {
            new (available) GraphEntry(aKey, aValue, slot->next);
            slot->next = available;
          } else {
            while (head->next != slot)
              head = head->next;
            memcpy_s(available, sizeof(GraphEntry), slot, sizeof(GraphEntry));
            head->next = available;
            new (slot) GraphEntry(aKey, aValue, self->sentinel);
          }
          result = true;
        }
      }
    }
  }
  return result;
}
template <>
__forceinline void GraphTable::set(hkbBehaviorGraph *const &key,
                                   const BehaviorGraphCounts &value) {
  NoOpPreviousValueFunctor ignore;
  unsigned crc = hash(key);
  while (!BSTScatterTableKernel_SetAt_2(this, entries, crc, key, value, ignore))
    BSTScatterTableBase_Rehash_2(this);
}
template <class V> struct GraphMap {
  struct HashPolicy {
  } policy;
  BehaviorMap<V> kernel;
};
extern IDDQueueCollection *DAT_145a73d10;
extern BehaviorCleanupQueue *DAT_145b05780;
extern __declspec(thread) unsigned etMemContextS;

class MemoryContext {
  unsigned previous;

public:
  explicit MemoryContext(unsigned id) : previous(etMemContextS) { etMemContextS = id; }
  ~MemoryContext() { etMemContextS = previous; }
};

class UniqueBehaviorServerHelper
    : public BSTSingletonSDM<UniqueBehaviorServerHelper, BSTSingletonSDMOpStaticBuffer> {
  typedef BehaviorGraphCounts BehaviorGraphData;
  BSSpinLock InternalsLock;
  GraphMap<BehaviorGraphData> UniqueBehaviorMap;
  GraphMap<hkbBehaviorGraph *> UniqueBehaviorToOriginalMap;

public:
  void ReturnBehaviors(const BSTSmallArray<LoadedBehavior, 1> &);
};

// src: PC_PDB_2019 0x14171b7b0
void UniqueBehaviorServerHelper::ReturnBehaviors(
    const BSTSmallArray<LoadedBehavior, 1> &arBehaviorToReturnA) {
  BSAutoLock<BSSpinLock> lock(InternalsLock);
  for (unsigned i = 0; i < arBehaviorToReturnA.size; ++i) {
    hkbBehaviorGraph *poriginalBehavior = arBehaviorToReturnA[i].behavior;
    bool returnedOriginal = false;
    if (UniqueBehaviorToOriginalMap.kernel.get(arBehaviorToReturnA[i].behavior,
                                               poriginalBehavior)) {
      MemoryContext context(0x7a);
      UniqueBehaviorToOriginalMap.kernel.remove(arBehaviorToReturnA[i].behavior);
      if (DAT_145a73d10) {
        arBehaviorToReturnA[i].behavior->setData(0);
        IDDQueueCollection_AddToQueue(DAT_145a73d10, arBehaviorToReturnA[i].behavior, DAT_145b05780);
      }
    } else {
      BShkbUtils::ClearLoadedBehaviorInfo(*poriginalBehavior);
      returnedOriginal = true;
    }
    BehaviorGraphData graphData;
    if (poriginalBehavior && UniqueBehaviorMap.kernel.get(poriginalBehavior, graphData)) {
      if (--graphData.count == 0)
        UniqueBehaviorMap.kernel.remove(poriginalBehavior);
      else {
        graphData.returned = graphData.returned || returnedOriginal;
        UniqueBehaviorMap.kernel.set(poriginalBehavior, graphData);
      }
    }
  }
}
}   // namespace f4m_14171b7b0
