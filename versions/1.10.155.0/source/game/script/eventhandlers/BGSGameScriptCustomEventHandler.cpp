#include "f4_common.h"
#include <intrin.h>
#include "BSSpinLock.h"
#include "BSFixedString.h"
#include "MemoryManager.h"
#include <new>
#include "BSTArray.h"
#include <atomic>
#include <stdint.h>
#include <string.h>

// @f4 0x1413129b0
// GameScript::CustomEventHandler::CustomEventHandler   bgsgamescriptcustomeventhandler.cpp:479
namespace f4m_1413129c0 {
// The vftable installed into the handler at +0x00.  src: RTTI
extern "C" char DAT_142d8f520[];
// The vftable of the embedded handler object at +0x38.  src: RTTI
extern "C" char DAT_14380db20[];

// Singleton slot recorded when a handler is constructed.
extern void* DAT_145adccc0;
// Global game object; the pointer it exposes at +0xb0 is adopted by the handler.
extern void* volatile DAT_1458d3308;

// Refcounted game object: hidden vfptr at +0x00, refcount at +0x08.  src: RTTI
struct RefCounted {
    volatile long refCount; // +0x08
    virtual void release(unsigned int flags);
};

namespace GameScript {

class CustomEventHandler {
public:
    void* volatile vfptr;         // +0x00
    uint64_t unk08;               // +0x08
    RefCounted* volatile handler; // +0x10
    union {
        struct {
            volatile uint32_t unk18; // +0x18
            volatile uint32_t unk1c; // +0x1c
        };
        volatile uint64_t unk18Pair; // +0x18
    };
    uint32_t unk20;               // +0x20
    uint32_t unk24;               // +0x24
    uint32_t unk28;               // +0x28
    uint32_t unk2c;               // +0x2c
    uint32_t unk30;               // +0x30
    uint32_t unk34;               // +0x34
    void* volatile handlerVft;    // +0x38
    uint32_t unk40;               // +0x40
    uint32_t unk44;               // +0x44
    uint32_t unk48;               // +0x48
    uint32_t unk4c;               // +0x4c

    CustomEventHandler();
};

// src: RTTI (??_7CustomEventHandler@GameScript@@6B@)
CustomEventHandler::CustomEventHandler() {
    void* selfPtr = &unk08;
    DAT_145adccc0 = selfPtr ? (char*)selfPtr - 8 : nullptr;

    vfptr = &DAT_142d8f520;
    handler = nullptr;
    unk18 = 0;
    unk1c = 0;
    uint64_t observed = unk18Pair;
    (void)observed;
    unk2c = 0;
    unk30 = 0;
    unk34 = 0;
    unk48 = 0;
    unk4c = 0;
    handlerVft = &DAT_14380db20;

    void* owner = DAT_1458d3308;
    RefCounted* prev = handler;
    RefCounted* next = *(RefCounted**)((char*)owner + 0xb0);
    if (next != prev) {
        if (next)
            _InterlockedIncrement(&next->refCount);
        handler = next;
        if (prev) {
            if (_InterlockedDecrement(&prev->refCount) == 0)
                prev->release(1);
        }
    }
}

} // namespace GameScript
}   // namespace f4m_1413129c0

// @f4 0x141312a50
// GameScript::CustomEventHandler::~CustomEventHandler   bgsgamescriptcustomeventhandler.cpp:485
namespace f4m_141312a60 {
void BSTScatterTableBase_dtor(char*);
extern char DAT_142d8f520[];
extern char* DAT_145adccc0;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void GameScript_CustomEventHandler_dtor(char* arg0)
{
    *reinterpret_cast<char**>(((arg0 + 0x28) - 0x28)) = DAT_142d8f520;
    BSTScatterTableBase_dtor((arg0 + 0x28));
    char* value2 = *reinterpret_cast<char**>((arg0 + 0x10));
    if (value2 != 0) {
        long value3 = _InterlockedDecrement(reinterpret_cast<long*>((value2 + 0x8)));
        if (value3 == 0) {
            char* value4 = *reinterpret_cast<char**>(value2);
            (*reinterpret_cast<void (***)(char*, uint32_t)>(value2))[0](value2, 1);
        }
    }
    DAT_145adccc0 = 0;
}
}   // namespace f4m_141312a60

// @f4 0x141312aa0
// GameScript::CustomEventHandler::DropAllRunningData   bgsgamescriptcustomeventhandler.cpp:491
namespace f4m_141312ab0 {
extern __declspec(thread) uint32_t etMemContextS;   // thread memory context

struct ScopedMemoryContext_141312ab0
{
    explicit ScopedMemoryContext_141312ab0(uint32_t context) throw() : saved(etMemContextS) { etMemContextS = context; }
    ~ScopedMemoryContext_141312ab0() throw() { etMemContextS = saved; }

    uint32_t saved;
};

struct BSAutoLock_141312ab0
{
    explicit BSAutoLock_141312ab0(BSSpinLock* lock) throw() : lock(lock) { lock->Lock(0); }
    ~BSAutoLock_141312ab0() throw()
    {
        if (lock)
            lock->Unlock();
    }

    BSSpinLock* lock;
};

namespace BSScript { class Object; }
namespace GameScript { namespace Internal { class CustomEventRelay; } }
struct BSTSmartPointerIntrusiveRefCount;
template <class T, class P> class BSTSmartPointer;

template <class K, class V>
struct BSTScatterTableDefaultKVStorage
{
    ~BSTScatterTableDefaultKVStorage() throw();
};

typedef BSTScatterTableDefaultKVStorage<BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>,
    BSTSmartPointer<GameScript::Internal::CustomEventRelay, BSTSmartPointerIntrusiveRefCount> > RelayStorage_141312ab0;

struct Entry_141312ab0
{
    void* key;                  // 0x00
    void* value;                // 0x08
    Entry_141312ab0* next;      // 0x10
};

void BSTScatterTableKernel_NoOpFunctor(Entry_141312ab0* entry, void** value) throw();

namespace GameScript
{
    class CustomEventHandler
    {
    public:
        void DropAllRunningData();

        void* vtable;               // 0x00
        char pad08[0x10];
        BSSpinLock CustomEventLock; // 0x18
        char pad20[0x0c];
        uint32_t size;              // 0x2c
        uint32_t freeCount;         // 0x30
        uint32_t lastFree;          // 0x34
        char pad38[0x10];
        Entry_141312ab0* entries;   // 0x48
    };

    // src: PC_PDB_2019 0x141312ab0
    void CustomEventHandler::DropAllRunningData()
    {
        ScopedMemoryContext_141312ab0 memoryContext(0x12);
        BSAutoLock_141312ab0 lock(&CustomEventLock);
        Entry_141312ab0* entry = entries;
        if (entry)
        {
            uint32_t remaining = size;
            if (remaining)
            {
                do
                {
                    --remaining;
                    if (entry->next)
                    {
                        BSTScatterTableKernel_NoOpFunctor(entry, &entry->value);
                        entry->next = 0;
                        ((RelayStorage_141312ab0*)entry)->~RelayStorage_141312ab0();
                    }
                    ++entry;
                } while (remaining);
            }
        }
        else
        {
            size = 0;
        }
        freeCount = size;
        lastFree = size;
    }
}
}   // namespace f4m_141312ab0

// @f4 0x141313310
// GameScript::CustomEventHandler::RegisterForCustomEvent   bgsgamescriptcustomeventhandler.cpp:656
namespace f4m_141313320 {
struct BSTSmartPointerIntrusiveRefCount {};
namespace BSScript {
class IVirtualMachine;
class Object {
public:
  void IncRef() throw();
  void DecRef() throw();
};
} // namespace BSScript
template <class T, class Policy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
  T *pPtr;
  BSTSmartPointer() : pPtr(0) {}
  BSTSmartPointer(const BSTSmartPointer &p) : pPtr(p.pPtr) {
    if (pPtr)
      pPtr->IncRef();
  }
  __forceinline ~BSTSmartPointer() {
    if (pPtr)
      pPtr->DecRef();
  }
  const BSTSmartPointer &operator=(T *replacement) {
    T *old = pPtr;
    if (replacement != old) {
      if (replacement)
        replacement->IncRef();
      pPtr = replacement;
      if (old)
        old->DecRef();
    }
    return *this;
  }
  const BSTSmartPointer &operator=(const BSTSmartPointer &rhs) {
    if (pPtr != rhs.pPtr) {
      BSTSmartPointer copy(rhs);
      T *old = pPtr;
      pPtr = copy.pPtr;
      copy.pPtr = old;
    }
    return *this;
  }
  bool operator==(const BSTSmartPointer &rhs) const { return pPtr == rhs.pPtr; }
};
typedef BSTSmartPointer<BSScript::Object> ObjectPtr;

extern const BSFixedString &BSFixedString_QEmptyString() throw();
extern void BSCRC32_GenerateCRC(unsigned &, unsigned __int64, unsigned) throw();
extern char DAT_14380db24;
extern void BSTScatterTableKernel_NoOpFunctor_2(const BSFixedString &, const void *) throw();
extern void BSTScatterTableBase_KillTable(void *, decltype(BSTScatterTableKernel_NoOpFunctor_2) &, bool) throw();

struct BSIntrusiveRefCounted {
  long refCount;
  BSIntrusiveRefCounted() : refCount(0) {}
  void IncRef() { _InterlockedIncrement(&refCount); }
};
namespace GameScript {
namespace Internal {
class CustomEventRelay : public BSIntrusiveRefCounted {
public:
  struct Table {
    unsigned flags, capacity, freeCount, freeOffset;
    const void *sentinel;
    void *allocation;
    void *entries;
    Table()
        : capacity(0), freeCount(0), freeOffset(0), sentinel(&DAT_14380db24),
          entries(0) {}
    ~Table() { BSTScatterTableBase_KillTable(this, BSTScatterTableKernel_NoOpFunctor_2, true); }
  };
  struct EventsHashMap {
    void *policy;
    Table kernel;
  } EventsMap;
  __forceinline void DecRef() {
    if (!_InterlockedDecrement(&refCount))
      delete this;
  }

  static void operator delete(void *p) {
    MemoryManager::Instance().Deallocate(p, false);
  }
  void AddRelay(const BSFixedString &, const ObjectPtr &) throw();
};
} // namespace Internal
typedef Internal::CustomEventRelay Relay;
typedef BSTSmartPointer<Relay> RelayPtr;
} // namespace GameScript
struct BSTScatterTableDefaultKVStorage {};
template <class K> struct BSTScatterTableDefaultHashPolicy {};
template <class E> struct BSTScatterTableHeapAllocator {};
template <class K, class V, class S> struct BSTScatterTableEntry {
  K key;
  V value;
  BSTScatterTableEntry *next;
  BSTScatterTableEntry(const K &k, const V &value, BSTScatterTableEntry *n)
      : key(k), value(value), next(n) {}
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
  typedef typename Traits::Key Key;
  struct NoOpPreviousValueFunctor {};
  unsigned traits, capacity, freeCount, lastFree;
  Entry *sentinel;
  void *allocator;
  Entry *entries;
  static unsigned Hash(const Key &key) {
    unsigned hash;
    BSCRC32_GenerateCRC(hash, reinterpret_cast<uint64_t>(key.pPtr), 0);
    return hash;
  }
  Entry *GetNewEntry(Entry *);
  __forceinline bool find(const Key &key, Entry *&found) const {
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
  __forceinline bool get(const Key &key, V &value) const {
    Entry *entry;
    bool found = find(key, entry);
    if (found)
      value = entry->value;
    return found;
  }

  template <class Previous>
  bool SetAt(Entry *table, unsigned hash, const Key &key, const V &value,
             Previous &previous) {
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

public:
  __forceinline void set(const typename Traits::Key &key,
                         const typename Traits::Value &value) {
    unsigned hash = Kernel::Hash(key);
    typename Kernel::NoOpPreviousValueFunctor previous;
    while (!this->SetAt(this->entries, hash, key, value, previous))
      Rehash();
  }
};
namespace GameScript {
typedef BSTScatterTableDefaultKVStorage Storage;
typedef BSTScatterTableEntry<ObjectPtr, RelayPtr, Storage> RelayEntry;
typedef BSTScatterTableTraits<ObjectPtr, RelayPtr, Storage,
                              BSTScatterTableDefaultHashPolicy<ObjectPtr>,
                              BSTScatterTableHeapAllocator<RelayEntry>, 8>
    RelayTraits;
typedef BSTScatterTableBase<RelayTraits> RelayTable;
class CustomEventHandler {
public:
  char singleton[16];
  BSTSmartPointer<BSScript::IVirtualMachine> pVM;
  BSSpinLock CustomEventLock;
  struct {
    void *allocator;
    RelayTable kernel;
  } CustomEventRelays;
  void RegisterForCustomEvent(const ObjectPtr &, const BSFixedString &,
                              const ObjectPtr &) throw();
};
// src: PC_PDB_2019 0x141313320
void CustomEventHandler::RegisterForCustomEvent(
    const ObjectPtr &apEventSource, const BSFixedString &asEventName,
    const ObjectPtr &apEventTarget) throw() {
  if (!apEventSource.pPtr || !apEventTarget.pPtr ||
      asEventName.pData == BSFixedString_QEmptyString().pData)
    return;
  BSAutoLock<BSSpinLock> lock(CustomEventLock);
  RelayPtr prelay;
  if (!CustomEventRelays.kernel.get(apEventSource, prelay) || !prelay.pPtr) {
    prelay = new Relay;
    CustomEventRelays.kernel.set(apEventSource, prelay);
  }
  prelay.pPtr->AddRelay(asEventName, apEventTarget);
}
} // namespace GameScript
}   // namespace f4m_141313320

// @f4 0x1413136e0
// GameScript::CustomEventHandler::UnregisterForAllCustomEvents   bgsgamescriptcustomeventhandler.cpp:695
namespace f4m_1413136f0 {
void BSTScatterTableBase_ConditionalRemoveImpl(void* list, void** item);

struct Holder_1413136f0 {
    uint8_t unk00[0x18];
    BSSpinLock lock;
    uint8_t unk20[8];
    uint8_t list28;
};

void GameScript_CustomEventHandler_UnregisterForAllCustomEvents(Holder_1413136f0* holder, void** item)
{
    if (*item == 0)
        return;

    BSSpinLock* lock = &holder->lock;
    lock->Lock(0);

    void* local = item;
    BSTScatterTableBase_ConditionalRemoveImpl(&holder->list28, &local);

    if (lock != 0)
    {
        uint32_t current = lock->lockCount;
        uint32_t remaining = current - 1;
        if (remaining == 0)
        {
            lock->owningThread = remaining;
            _mm_mfence();
            _InterlockedCompareExchange((long*)&lock->lockCount, remaining, current);
        }
        else
        {
            _InterlockedDecrement((long*)&lock->lockCount);
        }
    }
}
}   // namespace f4m_1413136f0

// @f4 0x141313760
// GameScript::CustomEventHandler::SendCustomEvent   bgsgamescriptcustomeventhandler.cpp:718
namespace f4m_141313770 {
namespace BSScript
{
    class Object;
    class IVirtualMachine;
    class Variable;
}

// The intrusive reference-count policy of BSTSmartPointer.  // src: PC_PDB_2019
struct BSTSmartPointerIntrusiveRefCount;

// BSTSmartPointer<T, RefCountPolicy>  // src: PC_PDB_2019
template <class T, class RefCountPolicy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    T* pPtr;    // 0x00
};

// BSScrapArray<T>  // src: PC_PDB_2019
template <class T>
class BSScrapArray;

// A relay of custom events to the script objects that listen for them.  // src: PC_PDB_2019
namespace GameScript
{
    namespace Internal
    {
        struct CustomEventRelay
        {
            void RelayEvent(const BSTSmartPointer<BSScript::Object>& apEventSource,
                            const BSFixedString& asEventName,
                            const BSScrapArray<BSScript::Variable>& aArgsA,
                            BSScript::IVirtualMachine& arVM) const;    // 0x141313f40

            long uiRefCount;          // 0x00
            uint32_t uiReserved;      // 0x04
            uint64_t uiReserved2;     // 0x08
            char EventsMap[0x30];     // 0x10  the map of event names to the targets that listen for them
        };
    }
}

// One bucket entry of the custom event relay map.  // src: PC_PDB_2019
struct RelayEntry
{
    BSScript::Object* pKey;                                         // 0x00
    BSTSmartPointer<GameScript::Internal::CustomEventRelay> Value;   // 0x08
    RelayEntry* pNext;                                              // 0x10
};

// The relay map of a custom event handler: a scatter table keyed by the script object.  // src: PC_PDB_2019
struct CustomEventRelayMap
{
    char pad00[0x0c];
    uint32_t uiSize;            // 0x0c
    char pad10[0x08];
    RelayEntry* pTerminator;    // 0x18
    char pad20[0x08];
    RelayEntry* pTable;         // 0x28

    bool Find(uint32_t auiHash, const BSTSmartPointer<BSScript::Object>& apKey, RelayEntry*& apEntry) const
    {
        apEntry = 0;
        RelayEntry* entries = pTable;
        if (entries)
        {
            RelayEntry* entry = &entries[auiHash & (uiSize - 1)];
            if (entry && entry->pNext)
            {
                do
                {
                    if (entry->pKey == apKey.pPtr)
                    {
                        apEntry = entry;
                        break;
                    }
                    entry = entry->pNext;
                } while (entry && entry != pTerminator);
            }
        }
        return apEntry != 0;
    }
};

namespace GameScript
{
    class CustomEventHandler
    {
    public:
        void SendCustomEvent(const BSTSmartPointer<BSScript::Object>& apEventSource,
                             const BSFixedString& asEventName,
                             const BSScrapArray<BSScript::Variable>& aArgsA) const;    // 0x141313770

        char pad00[0x10];
        BSTSmartPointer<BSScript::IVirtualMachine> pVM;    // 0x10
        mutable BSSpinLock CustomEventLock;                // 0x18
        CustomEventRelayMap CustomEventRelays;             // 0x20
    };
}

// Calls the memory manager's protected first-use set-up.  // src: PC_PDB_2019
class MemoryManagerAccess : public MemoryManager
{
public:
    static void InitState(char* apBuffer, unsigned int* apInitFence)
    {
        MemoryManager::UpdateInitState(apBuffer, apInitFence);
    }
};

// The empty string published by BSFixedString::QEmptyString, with its init guard and its atexit destructor.
extern BSFixedString DAT_1458d4170;      // 0x1458d4170
extern unsigned int DAT_1458d4178;       // 0x1458d4178
extern const char DAT_142c4bb83[];       // the empty string of the pool

// BSFixedString::BSFixedString  // src: PC_PDB_2019
extern void BSFixedString_ctor(BSFixedString* apString, const char* apText);
extern __int64 atexit_f(void (*apDestructor)());
extern void QEmptyString_2_destroy_empty();

// The memory manager's own buffer and first-use fence.  // src: PC_PDB_2019
extern char DAT_1438cc980[];             // 0x1438cc980
extern unsigned int DAT_1438cce00;       // 0x1438cce00

// BSCRC32::GenerateCRC  // src: PC_PDB_2019
namespace BSCRC32
{
    void GenerateCRC(uint32_t& aruiCRC, uint64_t auiValue, uint32_t auiSeed);
}

// BSTScatterTableBase<...>::KillTable  // src: PC_PDB_2019
extern void BSTScatterTableBase_KillTable(void* apTable, void (*apFunctor)(), bool abDeallocate);
extern void BSTScatterTableKernel_NoOpFunctor_2();

// GameScript::CustomEventHandler::SendCustomEvent  // src: PC_PDB_2019 0x141313770
void GameScript::CustomEventHandler::SendCustomEvent(const BSTSmartPointer<BSScript::Object>& apEventSource,
                                                     const BSFixedString& asEventName,
                                                     const BSScrapArray<BSScript::Variable>& aArgsA) const
{
    if (apEventSource.pPtr == nullptr)
        return;

    // The empty string of BSFixedString::QEmptyString is built on its first use.
    if ((DAT_1458d4178 & 1) == 0)
    {
        DAT_1458d4178 |= 1u;
        BSFixedString_ctor(&DAT_1458d4170, DAT_142c4bb83);
        atexit_f(QEmptyString_2_destroy_empty);
    }

    if (asEventName.pData == DAT_1458d4170.pData)
        return;

    BSSpinLock* pLock = &this->CustomEventLock;
    pLock->Lock();

    uint32_t uiHash;
    BSCRC32::GenerateCRC(uiHash, reinterpret_cast<uint64_t>(apEventSource.pPtr), 0);

    RelayEntry* pEntry;
    const bool bHasRelay = CustomEventRelays.Find(uiHash, apEventSource, pEntry);
    // Q14: the doubled operand keeps the compiler from folding the lookup's bool result away.
    if ((bHasRelay & bHasRelay) != 0)
    {
        Internal::CustomEventRelay* pRelay = pEntry->Value.pPtr;
        if (pRelay != nullptr)
        {
            _InterlockedIncrement(&pRelay->uiRefCount);
            pRelay->RelayEvent(apEventSource, asEventName, aArgsA, *this->pVM.pPtr);
            if (_InterlockedDecrement(&pRelay->uiRefCount) == 0)
            {
                BSTScatterTableBase_KillTable(&pRelay->EventsMap, BSTScatterTableKernel_NoOpFunctor_2, true);
                if (DAT_1438cce00 != 2)
                    MemoryManagerAccess::InitState(DAT_1438cc980, &DAT_1438cce00);
                reinterpret_cast<MemoryManager*>(DAT_1438cc980)->Deallocate(pRelay, false);
            }
        }
    }

    if (pLock != nullptr)
    {
        const long lockCount = static_cast<long>(pLock->lockCount);
        const long remaining = lockCount - 1;
        if (remaining == 0)
        {
            pLock->owningThread = 0;
            _mm_mfence();
            _InterlockedCompareExchange((long*)&pLock->lockCount, 0, lockCount);
        }
        else
        {
            _InterlockedDecrement((long*)&pLock->lockCount);
        }
    }
}
}   // namespace f4m_141313770

// @f4 0x141313900
// GameScript::CustomEventHandler::DumpPersistenceInformationToLog   bgsgamescriptcustomeventhandler.cpp:734
namespace f4m_141313910 {
struct Object_141313910
{
    const char* text;                     
};

extern "C" Object_141313910 DAT_1458d4170;
extern "C" uint32_t DAT_1458d4178;
extern "C" const char DAT_142c4bb83;
extern "C" uint8_t QEmptyString_2_destroy_empty_2;

void BSFixedString_ctor(void* object, const char* text);
void atexit_f(void* target);
bool GameScript_CustomEventHandler_DumpInformationToLogImpl(void* object, bool flag, void* arg2, void* arg3, Object_141313910* name, void* arg4);

bool GameScript_CustomEventHandler_DumpPersistenceInformationToLog(void* object, void* arg2, void* arg3, void* arg4)
{
    uint32_t flags = DAT_1458d4178;
    Object_141313910* name = &DAT_1458d4170;

    if ((flags & 1) == 0)
    {
        DAT_1458d4178 = flags | 1;
        BSFixedString_ctor(name, &DAT_142c4bb83);
        atexit_f(&QEmptyString_2_destroy_empty_2);
    }

    return GameScript_CustomEventHandler_DumpInformationToLogImpl(object, true, arg2, arg3, name, arg4);
}
}   // namespace f4m_141313910

// @f4 0x1413139a0
// GameScript::CustomEventHandler::DumpEventInformationToLog   bgsgamescriptcustomeventhandler.cpp:744
namespace f4m_1413139b0 {
void GameScript_CustomEventHandler_DumpInformationToLogImpl(unsigned __int64, unsigned int, unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64);

void GameScript_CustomEventHandler_DumpEventInformationToLog(unsigned __int64 auiArg0, unsigned __int64 auiArg1, unsigned __int64 auiArg2, unsigned __int64 auiArg3, unsigned __int64 auiArg4)
{
	GameScript_CustomEventHandler_DumpInformationToLogImpl(auiArg0, 0, auiArg1, auiArg2, auiArg3, auiArg4);
}
}   // namespace f4m_1413139b0

// @f4 0x1413139d0
// GameScript::CustomEventHandler::DumpInformationToLogImpl   bgsgamescriptcustomeventhandler.cpp:756
namespace f4m_1413139e0 {
// src: modding community (BSFixedString)
class BSFixedString
{
public:
    BSFixedString() throw();
    ~BSFixedString() throw();

    const char* pData;
};

// src: PC_PDB_2019 (FixedLengthMemoryManagementPol: the characters live inside the string object)
class FixedLengthMemoryManagementPol;

// src: PC_PDB_2019 (BSStringT<char,64,FixedLengthMemoryManagementPol>; only the parts used here)
template <class T, unsigned int N, class Policy>
class BSStringT
{
public:
    BSStringT() : pString(0), sLen(0), sMaxLen(0) {}
    int SPrintF(const char* apFormat, ...) throw();

    T cBuffer[N];        // 00
    T* pString;          // 40
    uint16_t sLen;       // 48
    uint16_t sMaxLen;    // 4a
};

namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

void BSScript_ICachedErrorMessage_ctor(void* apMessage) throw();   // BSScript::ICachedErrorMessage::ICachedErrorMessage
void BSScript_ICachedErrorMessage_dtor(void* apMessage) throw();   // BSScript::ICachedErrorMessage::~ICachedErrorMessage

namespace BSScript
{
    class Object;

    // src: RTTI (BSScript::ICachedErrorMessage, modelled with its vtable pointer as a field)
    class ICachedErrorMessage
    {
    public:
        ICachedErrorMessage(const void* apVftable)
        {
            BSScript_ICachedErrorMessage_ctor(this);
            vftable = apVftable;
        }
        ~ICachedErrorMessage() { BSScript_ICachedErrorMessage_dtor(this); }

        const void* vftable;   // 00
    };

    namespace Internal
    {
        class CustomEventRelay;

        // src: RTTI (BSScript::Internal::CachedErrorMessageImpl<lambda> vtable for the handler's header line)
        extern const void* const DAT_142d8f710[];

        // src: RTTI (BSScript::Internal::CachedErrorMessageImpl<F>: formats the message lazily through F)
        template <class F>
        class CachedErrorMessageImpl : public ICachedErrorMessage
        {
        public:
            CachedErrorMessageImpl(const F& arFunctor) : ICachedErrorMessage(DAT_142d8f710), rFunctor(arFunctor) {}

            const F& rFunctor;          // 08
            BSFixedString kMessage;     // 10
        };
    }

    // src: PC_PDB_2019 (BSScript::ErrorLogger)
    class ErrorLogger
    {
    public:
        enum Severity
        {
            kInfo = 0,
            kWarning = 1,
            kError = 2,
            kFatal = 3
        };

        template <class F>
        void PostError(const F& arFunctor, Severity aeSeverity)
        {
            PostCachedError(Internal::CachedErrorMessageImpl<F>(arFunctor), aeSeverity);
        }

    private:
        void PostCachedError(const ICachedErrorMessage& arMessage, Severity aeSeverity) throw();
    };
}

namespace GameScript
{
    namespace Internal
    {
        class CustomEventRelay;
    }

    // src: PC_PDB_2019 (BSTHashMap<BSTSmartPointer<Object>, BSTSmartPointer<CustomEventRelay>> entry)
    struct CustomEventRelayEntry
    {
        BSScript::Object* pObject;                  // 00 key
        Internal::CustomEventRelay* pRelay;         // 08 value
        CustomEventRelayEntry* pNext;               // 10 chain link, null when the slot is free
    };

    // src: PC_PDB_2019 (BSTHashMap<..., BSTDefaultScatterTable>; only the parts used here)
    struct CustomEventRelayMap
    {
        uint32_t pad00[3];
        uint32_t uiCapacity;                        // 0c
        char pad10[0x28 - 0x10];
        CustomEventRelayEntry* pEntries;            // 28

        CustomEventRelayEntry* End() const { return pEntries ? pEntries + uiCapacity : 0; }
    };

    // Reasoned: the header line's message lambda (captures the line prefix).
    struct HeaderMessage
    {
        const char* pLinePrefix;
    };

    // Reasoned: the per-relay lambda's captures.
    struct RelayDumper
    {
        bool bIncludePersistenceInfo;               // 00
        unsigned __int64 uiObject;                  // 08
        const BSFixedString& rScriptName;           // 10
        BSScript::ErrorLogger& rLogger;             // 18
        BSStringT<char, 64, FixedLengthMemoryManagementPol>& rPrefix;   // 20
    };

    // src: PC_PDB_2019 (GameScript::CustomEventHandler; only the parts used here)
    class CustomEventHandler
    {
    public:
        char pad00[0x18];
        BSSpinLock CustomEventLock;                 // 18
        CustomEventRelayMap CustomEventRelays;      // 20

    private:
        void DumpInformationToLogImpl(bool aIncludePersistenceInfo, const char* apLinePrefix, unsigned __int64 aObject,
                                      const BSFixedString& aScriptName, BSScript::ErrorLogger& arLogger) const;
    };
}

// <lambda_f2366b676a57d018914eecf0c87ae936>::operator(): logs one relay.
BSContainer::ForEachResult lambda_f2366b67_op_call(const GameScript::RelayDumper* apDumper, BSScript::Object* const& arpObject,
                                         GameScript::Internal::CustomEventRelay* const& arpRelay) throw();

// "%s\t": the indented line prefix.
extern const char DAT_142d8e0e0[];

// src: PC_PDB_2019 0x1413139e0 (Game/Script/EventHandlers/BGSGameScriptCustomEventHandler.cpp)
// Logs a header line, then every custom event relay of the given object.
void GameScript::CustomEventHandler::DumpInformationToLogImpl(bool aIncludePersistenceInfo, const char* apLinePrefix,
                                                              unsigned __int64 aObject, const BSFixedString& aScriptName,
                                                              BSScript::ErrorLogger& arLogger) const
{
    BSStringT<char, 64, FixedLengthMemoryManagementPol> kPrefix;
    kPrefix.SPrintF(DAT_142d8e0e0, apLinePrefix);
    HeaderMessage kHeader = { apLinePrefix };
    arLogger.PostError(kHeader, BSScript::ErrorLogger::kInfo);

    BSAutoLock<BSSpinLock> kLock(const_cast<BSSpinLock&>(CustomEventLock));
    RelayDumper kDumper = { aIncludePersistenceInfo, aObject, aScriptName, arLogger, kPrefix };
    CustomEventRelayEntry* pEntries = CustomEventRelays.pEntries;
    CustomEventRelayEntry* pEntry = 0;
    CustomEventRelayEntry* pScanEnd = 0;
    if (pEntries)
    {
        pEntry = pEntries;
        pScanEnd = pEntries + CustomEventRelays.uiCapacity;
        bool bFound = false;
        while (!bFound && pEntry < pScanEnd)
        {
            if (pEntry->pNext)
                bFound = true;
            else
                ++pEntry;
        }
    }
    CustomEventRelayEntry* pEnd = CustomEventRelays.End();
    BSContainer::ForEachResult eResult = BSContainer::kContinue;
    while (pEntry != pEnd && eResult == BSContainer::kContinue)
    {
        eResult = lambda_f2366b67_op_call(&kDumper, pEntry->pObject, pEntry->pRelay);
        do
            ++pEntry;
        while (pEntry < pScanEnd && !pEntry->pNext);
    }
}
}   // namespace f4m_1413139e0

// @f4 0x141313b70
// GameScript::Internal::CustomEventRelay::CustomEventToFunctionName   bgsgamescriptcustomeventhandler.cpp:91
namespace f4m_141313b80 {
class BSFixedString
{
public:
    BSFixedString& operator=(const char* string) throw();

    const char* data;
};

extern const char DAT_142c4bb83[];

struct FormatBuffer_141313b80
{
    char buffer[0x400];     // 0x000
    char* pString;          // 0x400
    uint32_t length;        // 0x408
};

const char* BSFixedString_QString(void* name);
void BSStringT_SPrintF(FormatBuffer_141313b80* out, const char* format, const char* arg);

void Internal_CustomEventRelay_CustomEventToFunctionName(void* source, BSFixedString* result)
{
    FormatBuffer_141313b80 text;
    text.pString = 0;
    text.length = 0;
    BSStringT_SPrintF(&text, "::remote_%s", BSFixedString_QString(source));
    *result = text.pString ? text.pString : DAT_142c4bb83;
}
}   // namespace f4m_141313b80

// @f4 0x141313f00
// GameScript::Internal::CustomEventRelay::RemoveAllRelays   bgsgamescriptcustomeventhandler.cpp:132
namespace f4m_141313f10 {
struct Arg;

// src: reasoned name
struct Member {
    char unknown000[1];
};

// An object with a member at +0x10.  src: reasoned name
struct Owner {
    char unknown000[0x10];
    Member member;

    void Internal_CustomEventRelay_RemoveAllRelays(Arg* arg);
};

void BSTScatterTableBase_ConditionalRemoveImpl_2(Member* member, Arg** arg);

// Hands the member a copy of the argument by address.
void Owner::Internal_CustomEventRelay_RemoveAllRelays(Arg* arg)
{
    Arg* copy = arg;
    BSTScatterTableBase_ConditionalRemoveImpl_2(&member, &copy);
}
}   // namespace f4m_141313f10

// @f4 0x141314110
// GameScript::Internal::CustomEventRelay::PreSave   bgsgamescriptcustomeventhandler.cpp:220
namespace f4m_141314120 {
extern "C" void Internal_WritableStringTable_AddToStringTable(void* a, void* b);

struct Entry {
    uint64_t key;
    uint64_t value;
    Entry* next;
};

struct TableIterator {
    Entry* cur;
    Entry* end;

    TableIterator(Entry* c, Entry* e) : cur(c), end(e) {}

    TableIterator& operator++() {
        do {
            ++cur;
        } while (cur < end && !cur->next);
        return *this;
    }

    bool operator!=(const TableIterator& rhs) const {
        return cur != rhs.cur;
    }
};

struct Table {
    uint32_t pad0[5];
    uint32_t capacity;
    uint32_t pad18[6];
    Entry* entries;

    TableIterator begin() const {
        TableIterator it(0, 0);
        if (entries) {
            it.cur = entries;
            it.end = entries + capacity;
            while (it.cur < it.end ? !it.cur->next : false) {
                ++it.cur;
            }
        }
        return it;
    }

    TableIterator end() const {
        if (!entries) {
            return TableIterator(0, 0);
        }
        Entry* last = entries + capacity;
        return TableIterator(last, last);
    }
};

struct SaveLoadInterface;

struct SaveLoadInterfaceVtbl {
    uint64_t pad[0xa0 / 8];
    void* (*getScriptObject)(SaveLoadInterface* self);
};

struct SaveLoadInterface {
    SaveLoadInterfaceVtbl* vtbl;
};

struct Relay {
    Table events;
};

void Internal_CustomEventRelay_PreSave(const Relay* relay, SaveLoadInterface* arSaveLoadInterface)
{
    TableIterator it = relay->events.begin();
    TableIterator last = relay->events.end();
    while (it != last) {
        SaveLoadInterfaceVtbl* vtbl = arSaveLoadInterface->vtbl;
        void* scriptObject = vtbl->getScriptObject(arSaveLoadInterface);
        Internal_WritableStringTable_AddToStringTable(scriptObject, it.cur);
        ++it;
    }
}
}   // namespace f4m_141314120

// @f4 0x1413141c0
// GameScript::Internal::CustomEventRelay::Save   bgsgamescriptcustomeventhandler.cpp:252
namespace f4m_1413141d0 {
namespace BSStorageDefs {
enum ErrorCode { kSuccess = 0 };
struct StreamBuffer {
  void *pStart;
  void *pEnd;
  char *pCurrent;
};
} // namespace BSStorageDefs
class BSIntrusiveRefCounted {
public:
  unsigned int uiRefCount;
};
class BSStorage {
public:
  virtual ~BSStorage();
  virtual void FUN_vslot1();
  virtual void FUN_vslot2();
  virtual void FUN_vslot3();
  virtual void FUN_vslot4();
  virtual BSStorageDefs::ErrorCode Write(unsigned __int64 auiSize, const void *apData);

  BSStorageDefs::ErrorCode WriteData(unsigned __int64 auiSize, const void *apData) {
    BSStorageDefs::ErrorCode eResult;
    if (UseStreamBuffer && upStreamBuffer) {
      eResult = PrepareStreamBuffer(auiSize);
      if (eResult == BSStorageDefs::kSuccess) {
        BSStorageDefs::StreamBuffer *pBuffer = upStreamBuffer;
        *reinterpret_cast<unsigned int *>(pBuffer->pCurrent) = *static_cast<const unsigned int *>(apData);
        pBuffer->pCurrent += auiSize;
      }
    } else {
      eResult = Write(auiSize, apData);
    }
    return eResult;
  }

protected:
  BSStorageDefs::ErrorCode PrepareStreamBuffer(unsigned __int64 auiSize);

public:
  BSIntrusiveRefCounted kRefCount;
  BSStorageDefs::StreamBuffer *upStreamBuffer;
  bool UseStreamBuffer;
};

struct BSTSmartPointerIntrusiveRefCount {};
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount> class BSTSmartPointer {
public:
  T *pObject;
};
namespace BSScript {
class Object;
class IVirtualMachine;
class IVMSaveLoadInterface {
public:
  virtual ~IVMSaveLoadInterface();
};
} // namespace BSScript

namespace BSContainer {
enum ForEachResult { kStop = 0, kContinue = 1 };
}
template <class Key, class Value> struct BSTScatterTableEntry {
  Key kKey;
  Value kValue;
  BSTScatterTableEntry *pNext;
};
template <class Key> struct BSTScatterTableDefaultHashPolicy {};
struct BSTScatterTableDefaultKVStorage {};
template <class Key, class Value> class BSTScatterTable {
public:
  typedef BSTScatterTableEntry<Key, Value> entry_type;
  class const_iterator {
  public:
    const_iterator(entry_type *apData, unsigned int auiCapacity) : pEntry(0), pEnd(0) {
      if (apData) {
        pEntry = apData;
        pEnd = apData + auiCapacity;
        while (!Done())
          ++pEntry;
      }
    }
    bool Done() const { return pEntry >= pEnd || pEntry->pNext; }
    const_iterator &operator++() {
      do {
        ++pEntry;
      } while (pEntry < pEnd && !pEntry->pNext);
      return *this;
    }
    bool operator!=(const const_iterator &rhs) const { return pEntry != rhs.pEntry; }
    // The end position.
    const_iterator(entry_type *apEntry) : pEntry(apEntry), pEnd(apEntry) {}
    entry_type *pEntry;
    entry_type *pEnd;
  };
  template <class F> __forceinline void ForEach(F &arFunctor) const {
    const_iterator it = begin();
    const_iterator itEnd = end();
    BSContainer::ForEachResult eResult = BSContainer::kContinue;
    for (; it != itEnd && eResult == BSContainer::kContinue; ++it)
      eResult = arFunctor(it.pEntry->kKey, it.pEntry->kValue);
  }
  const_iterator begin() const { return const_iterator(pEntries, uiCapacity); }
  const_iterator end() const { return const_iterator(pEntries ? pEntries + uiCapacity : 0); }
  unsigned int QSize() const { return uiCapacity - uiFree; }

  unsigned int uiPad00;
  unsigned int uiCapacity;
  unsigned int uiFree;
  unsigned int uiGood;
  entry_type *pSentinel;
  unsigned __int64 uiAllocatorPad;
  entry_type *pEntries;
};
template <class Key, class Value>
class BSTHashMap : public BSTScatterTableDefaultHashPolicy<Key>, public BSTScatterTableDefaultKVStorage,
                   public BSTScatterTable<Key, Value> {};

namespace GameScript {
namespace Internal {
// The map's value type (`anonymous namespace'::CustomEventTargets in the game).
class CustomEventTargets;
class CustomEventRelay : public BSIntrusiveRefCounted {
public:
  // The Save lambda's captures; its call operator is out of line (a lambda type cannot be named here).
  struct SaveEventFunctor {
    BSContainer::ForEachResult lambda_1605deb1_op_call(const BSFixedString &arEventName,
                                             const BSTSmartPointer<CustomEventTargets> &arspTargets) const;
    BSContainer::ForEachResult operator()(const BSFixedString &arEventName, const BSTSmartPointer<CustomEventTargets> &arspTargets) const {
      return lambda_1605deb1_op_call(arEventName, arspTargets);
    }
    bool *pbResult;
    const BSScript::IVMSaveLoadInterface *pSaveLoadInterface;
    BSStorage *pStorage;
  };

  bool Save(BSStorage &arStorage, const BSScript::IVMSaveLoadInterface &aSaveLoadInterface) const;

  BSTHashMap<BSFixedString, BSTSmartPointer<CustomEventTargets> > EventsMap;
};

// src: PC_PDB_2019 0x1413141d0
bool CustomEventRelay::Save(BSStorage &arStorage, const BSScript::IVMSaveLoadInterface &aSaveLoadInterface) const {
  unsigned int uiCount = EventsMap.QSize();
  bool bResult = arStorage.WriteData(4, &uiCount) == BSStorageDefs::kSuccess;
  if (bResult) {
    SaveEventFunctor kFunctor = {&bResult, &aSaveLoadInterface, &arStorage};
    EventsMap.ForEach(kFunctor);
  }
  return bResult;
}
} // namespace Internal
} // namespace GameScript
}   // namespace f4m_1413141d0

// @f4 0x141314300
// GameScript::Internal::CustomEventRelay::SaveEmpty   bgsgamescriptcustomeventhandler.cpp:319
namespace f4m_141314310 {
struct WriteBuffer
{
    uint8_t unknown000[0x10];
    int* writePointer;
};

class Object
{
public:
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual int unknown028(int count, int* value);

    uint8_t unknown008Bytes[0x8];
    WriteBuffer* buffer;
    uint8_t flag;
};

int BSStorage_PrepareStreamBuffer(Object* object, int count);

bool Internal_CustomEventRelay_SaveEmpty(Object* object)
{
    int value = 0;
    if (object->flag == 0 || object->buffer == 0)
        return object->unknown028(4, &value) == 0;

    int result = BSStorage_PrepareStreamBuffer(object, 4);
    if (result == 0)
    {
        WriteBuffer* buffer = object->buffer;
        *buffer->writePointer = value;
        ++buffer->writePointer;
    }
    return result == 0;
}
}   // namespace f4m_141314310

// @f4 0x141314b00
// GameScript::Internal::CustomEventRelay::DumpReceiversToLog   bgsgamescriptcustomeventhandler.cpp:400
namespace f4m_141314b10 {
void BSTScatterTableBase_ForEachImpl(char*, void*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void Internal_CustomEventRelay_DumpReceiversToLog(char* arg0, char* arg1, char* arg2)
{
    struct Local20 {
        char* f0;
        char* f8;
    };
    Local20 out1;
    out1.f0 = arg1;
    out1.f8 = arg2;
    BSTScatterTableBase_ForEachImpl((arg0 + 0x10), &out1);
}
}   // namespace f4m_141314b10

// @f4 0x141314b30
// GameScript::Internal::CustomEventRelay::DumpEventInformationToLog   bgsgamescriptcustomeventhandler.cpp:435
namespace f4m_141314b40 {
struct Params {
    uint64_t a;
    uint64_t b;
    uint64_t c;
    uint64_t d;
    uint64_t e;
};

int lambda_c1605bc3_op_call(Params* p, uint64_t* key, uint64_t* value);

struct Entry {
    uint64_t key;
    uint64_t value;
    Entry* next;
};

struct TableIterator {
    Entry* cur;
    Entry* end;

    TableIterator(Entry* c, Entry* e) : cur(c), end(e) {}

    TableIterator& operator++() {
        do {
            ++cur;
        } while (cur < end && !cur->next);
        return *this;
    }

    bool operator!=(const TableIterator& rhs) const {
        return cur != rhs.cur;
    }
};

struct Table {
    uint32_t pad0[5];
    uint32_t capacity;
    uint32_t pad18[6];
    Entry* entries;

    TableIterator begin() const {
        TableIterator it(0, 0);
        if (entries) {
            it.cur = entries;
            it.end = entries + capacity;
            while (it.cur < it.end ? !it.cur->next : false) {
                ++it.cur;
            }
        }
        return it;
    }

    TableIterator end() const {
        if (!entries) {
            return TableIterator(0, 0);
        }
        Entry* last = entries + capacity;
        return TableIterator(last, last);
    }
};

int Internal_CustomEventRelay_DumpEventInformationToLog(Table* table, uint64_t a, uint64_t b, uint64_t c, uint64_t d, uint64_t e)
{
    Params p;
    p.a = a;
    p.b = b;
    p.c = c;
    p.d = d;
    p.e = e;

    TableIterator it = table->begin();
    TableIterator last = table->end();
    int result = 1;
    while (it != last && result == 1) {
        result = lambda_c1605bc3_op_call(&p, &it.cur->key, &it.cur->value);
        ++it;
    }
    return result;
}
}   // namespace f4m_141314b40

// @f4 0x141314c10
// <lambda_285bdf1b3f721fb729a71508c0eda8dd>::operator()   bgsgamescriptcustomeventhandler.cpp:134
namespace f4m_141314c20 {
// src: reasoned name. Visitor step adding a pointer key to a hash set (BSTScatterTable-style: hash = CRC-32 of the
// pointer): done at once when there is no set; otherwise inserts the key and reports done when the table's size
// (capacity - free count) is zero. Always continues.

struct KeyObject;

void BSCRC32_GenerateCRC(uint32_t* hash, const KeyObject* key, uint32_t seed);   // BSCRC32 of a pointer

struct PointerSetTable
{
    uint32_t unk00;
    uint32_t capacity;    // 04
    uint32_t freeCount;   // 08

    uint32_t size() const { return capacity - freeCount; }
    char unk0c[0x20 - 0x0c];
    void* entries;        // 20
};

bool BSTScatterTableKernel_ConditionalRemoveAt(PointerSetTable* table, void* entries, uint32_t hash, KeyObject* const* key, char* inserted);

struct PointerSet
{
    char unk00[0x10];
    PointerSetTable table;   // 10
};

struct AddKeyToSetFunctor
{
    KeyObject* const* key;

    int operator()(void* unused, PointerSet*& set, bool& done) const;
};

int AddKeyToSetFunctor::operator()(void* unused, PointerSet*& set, bool& done) const
{
    done = set == 0;
    if (!done) {
        KeyObject* const* k = key;
        PointerSet* s = set;
        uint32_t hash;
        BSCRC32_GenerateCRC(&hash, *k, 0);
        char inserted;
        BSTScatterTableKernel_ConditionalRemoveAt(&s->table, s->table.entries, hash, k, &inserted);
        done = set->table.size() == 0;
    }
    return 1;
}
}   // namespace f4m_141314c20

// @f4 0x1413150d0
// <lambda_b71d28fc0f58e163d52c746c9185a6bc>::operator()   bgsgamescriptcustomeventhandler.cpp:197
namespace f4m_1413150e0 {
namespace BSScript {

struct Object {};
struct ObjectTypeInfo {};
struct IVirtualMachine {};

template <class T>
struct SmartPtr {
    T* ptr;
};

struct Variable {
    union {
        uint64_t all;
        uint32_t type;
    };
    uint64_t value;

    Variable() { all = 0; type = 0; value = 0; }
};

} // namespace BSScript

struct ScrapVarArray {
    uint64_t unk0;
    BSScript::Variable* data;
    uint32_t capacity;
    uint32_t size;
};

struct LambdaCtx {
    BSScript::SmartPtr<BSScript::Object>* sourceObj;
    BSScript::SmartPtr<BSScript::ObjectTypeInfo>* typeInfo;
    ScrapVarArray* array;
    BSScript::IVirtualMachine* vm;
};

bool BSTArray_SetSize(ScrapVarArray* array, unsigned int newSize);
void BSScript_Variable_FromObject(BSScript::Variable* var, const BSScript::SmartPtr<BSScript::Object>* obj,
                   const BSScript::SmartPtr<BSScript::ObjectTypeInfo>* ti);
void BSScript_ArrayWrapper_ReplaceArray(BSScript::Variable* var, const ScrapVarArray* array, BSScript::IVirtualMachine* vm);
void BSScript_Variable_Assign(BSScript::Variable* var, const BSScript::Variable* src);
void BSScript_Variable_Cleanup(BSScript::Variable* var);

// src: PC_PDB_2019 0x1413150e0
bool lambda_b71d28fc_op_call(LambdaCtx* ctx, ScrapVarArray* arArgs)
{
    bool b = ctx->sourceObj->ptr != nullptr;
    if (b) {
        BSTArray_SetSize(arArgs, 2);

        BSScript::Variable v1;
        BSScript_Variable_FromObject(&v1, ctx->sourceObj, ctx->typeInfo);
        BSScript_Variable_Assign(&arArgs->data[0], &v1);

        BSScript::Variable v2;
        BSScript_ArrayWrapper_ReplaceArray(&v2, ctx->array, ctx->vm);

        BSScript::Variable v3;
        BSScript_Variable_Assign(&v3, &v2);
        BSScript_Variable_Cleanup(&v2);

        BSScript::Variable* elems = arArgs->data;
        union { uint64_t u; } t;
        t.u = v3.all;
        v3.all = elems[1].all;
        elems[1].all = t.u;
        uint64_t* qa = &v3.value;
        uint64_t* qb = &elems[1].value;
        uint64_t u = *qa;
        *qa = *qb;
        *qb = u;
        BSScript_Variable_Cleanup(&v3);
        BSScript_Variable_Cleanup(&v1);
    }
    return b;
}
}   // namespace f4m_1413150e0

// @f4 0x1413151f0
// <lambda_529dcc57d4862dae490923d7a2f69fd1>::operator()   bgsgamescriptcustomeventhandler.cpp:222
namespace f4m_141315200 {
void Internal_WritableStringTable_AddToStringTable(char*, char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t lambda_529dcc57_op_call(char* arg0, char* arg1)
{
    char* value1 = *reinterpret_cast<char**>(arg0);
    char* value2 = *reinterpret_cast<char**>(value1);
    char* result3 = (*reinterpret_cast<char* (***)(char*)>(value1))[20](value1);
    Internal_WritableStringTable_AddToStringTable(result3, arg1);
    return 1;
}
}   // namespace f4m_141315200

// @f4 0x141315250
// <lambda_1605deb133d7997346df59f206a01976>::operator()   bgsgamescriptcustomeventhandler.cpp:258
namespace f4m_141315260 {
class BSFixedString;

namespace BSContainer
{
enum ForEachResult
{
    kForEachStop = 0,
    kForEachContinue = 1,
};
}

namespace BSStorageDefs
{
enum ErrorCode
{
    kSuccess = 0,
    kFailure = 1,
};

struct StreamBuffer
{
    unsigned __int64 Capacity;   // 0x00
    void* pBuffer;               // 0x08
    unsigned __int8* pHead;      // 0x10
};
}

class BSStorage
{
public:
    virtual ~BSStorage();                                                                             // 0x00
    virtual unsigned __int64 GetSize();                                                               // 0x08
    virtual unsigned __int64 GetPosition();                                                           // 0x10
    virtual BSStorageDefs::ErrorCode Seek();                                                          // 0x18
    virtual BSStorageDefs::ErrorCode Read();                                                          // 0x20
    virtual BSStorageDefs::ErrorCode Write(unsigned __int64 a_size, const unsigned __int8* ap_data);  // 0x28

    template <class T>
    BSStorageDefs::ErrorCode Write(T a_value)
    {
        if (UseStreamBuffer && upStreamBuffer)
        {
            BSStorageDefs::ErrorCode eResult = PrepareStreamBuffer(sizeof(T));
            if (eResult == BSStorageDefs::kSuccess)
            {
                BSStorageDefs::StreamBuffer* pStreamBuffer = upStreamBuffer;
                *reinterpret_cast<T*>(pStreamBuffer->pHead) = a_value;
                pStreamBuffer->pHead += sizeof(T);
                return BSStorageDefs::kSuccess;
            }
            return eResult;
        }
        return Write(sizeof(T), reinterpret_cast<const unsigned __int8*>(&a_value));
    }

protected:
    BSStorageDefs::ErrorCode PrepareStreamBuffer(unsigned __int64 a_size);

public:
    unsigned int uiRefCount;                      // 0x08
    unsigned int uiUnk0C;                         // 0x0C
    BSStorageDefs::StreamBuffer* upStreamBuffer;  // 0x10
    bool UseStreamBuffer;                         // 0x18
};

// The unit's out-of-line instantiation of the write template.
template <>
BSStorageDefs::ErrorCode BSStorage::Write<unsigned int>(unsigned int a_value);

namespace BSScript
{
namespace Internal
{
class WritableStringTable
{
public:
    bool WriteString(BSStorage& arStorage, const BSFixedString& arName) const;
};
}
}

// src: PDB 1.10.155
class IVMSaveLoadInterface
{
public:
    virtual void Dtor();                                      // 0x00
    virtual bool SaveGame();                                  // 0x08
    virtual bool LoadGame();                                  // 0x10
    virtual void MarkSaveInvalid();                           // 0x18
    virtual unsigned __int16 GetSaveGameVersion();            // 0x20
    virtual void CleanupSave();                               // 0x28
    virtual void CleanupLoad();                               // 0x30
    virtual void DropAllRunningData();                        // 0x38
    virtual unsigned __int64 GetSaveHandleForObject();        // 0x40
    virtual void SetSaveHandleForObject();                    // 0x48
    virtual bool GetObjectBySaveHandle();                     // 0x50
    virtual bool GetObjectBySaveHandle_2();                   // 0x58
    virtual unsigned __int64 GetSaveHandleForStruct();        // 0x60
    virtual void SetSaveHandleForStruct();                    // 0x68
    virtual bool GetStructBySaveHandle();                     // 0x70
    virtual unsigned __int64 GetSaveHandleForArray();         // 0x78
    virtual void SetSaveHandleForArray();                     // 0x80
    virtual bool GetArrayBySaveHandle();                      // 0x88
    virtual bool GetStackByID();                              // 0x90
    virtual const BSScript::Internal::WritableStringTable* GetWritableStringTable();  // 0x98
};

struct TargetEntry_141315260
{
    void* pValue;                            // 0x00
    TargetEntry_141315260* pNext;            // 0x08
};

struct TargetIterator_141315260
{
    TargetEntry_141315260* pCurr;
    TargetEntry_141315260* pEnd;

    TargetEntry_141315260* operator*() const { return pCurr; }

    TargetIterator_141315260& operator++()
    {
        do
            ++pCurr;
        while (pCurr < pEnd && !pCurr->pNext);
        return *this;
    }

    bool operator!=(const TargetIterator_141315260& arOther) const { return pCurr != arOther.pCurr; }
};

struct SaveTargetFunctor_141315260
{
    bool* pbResult;                                   // 0x00
    BSStorage* pStorage;                              // 0x08
    IVMSaveLoadInterface* pSaveLoadInterface;         // 0x10

    BSContainer::ForEachResult operator()(TargetEntry_141315260* apEntry) const;
};

BSContainer::ForEachResult lambda_28cbda7f_op_call(const SaveTargetFunctor_141315260* apFunctor, TargetEntry_141315260* apEntry);

inline BSContainer::ForEachResult SaveTargetFunctor_141315260::operator()(TargetEntry_141315260* apEntry) const
{
    return lambda_28cbda7f_op_call(this, apEntry);
}

// src: PDB 1.10.155 (CustomEventTargets, field layout of its target set)
struct EventTargets_141315260
{
    unsigned __int64 unk00;                  // 0x00
    unsigned __int64 unk08;                  // 0x08
    unsigned int unk10;                      // 0x10
    unsigned int uiSize;                     // 0x14
    unsigned int uiFree;                     // 0x18
    unsigned int unk1c;                      // 0x1C
    unsigned __int64 unk20;                  // 0x20
    unsigned __int64 unk28;                  // 0x28
    TargetEntry_141315260* pTable;           // 0x30

    TargetIterator_141315260 begin() const
    {
        TargetIterator_141315260 it;
        it.pCurr = 0;
        it.pEnd = 0;
        if (pTable)
        {
            it.pCurr = pTable;
            it.pEnd = it.pCurr + uiSize;
            bool bOccupied = false;
            while (!bOccupied && it.pCurr < it.pEnd)
            {
                if (it.pCurr->pNext)
                    bOccupied = true;
                else
                    ++it.pCurr;
            }
        }
        return it;
    }

    TargetIterator_141315260 end() const
    {
        TargetIterator_141315260 it;
        it.pCurr = pTable ? pTable + uiSize : 0;
        it.pEnd = 0;
        return it;
    }
};

struct EventTargetsPtr_141315260
{
    EventTargets_141315260* pPtr;
};

// src: PC_PDB_2019 0x141315260
class SaveEventFunctor_141315260
{
public:
    BSContainer::ForEachResult operator()(const BSFixedString& asEventName, const EventTargetsPtr_141315260& apTargetList) const;

    bool* pbResult;                            // 0x00
    IVMSaveLoadInterface* pSaveLoadInterface;  // 0x08
    BSStorage* pStorage;                       // 0x10
};

BSContainer::ForEachResult SaveEventFunctor_141315260::operator()(const BSFixedString& asEventName, const EventTargetsPtr_141315260& apTargetList) const
{
    *pbResult = *pbResult &&
        pSaveLoadInterface->GetWritableStringTable()->WriteString(*pStorage, asEventName);

    if (apTargetList.pPtr)
    {
        *pbResult = *pbResult &&
            pStorage->Write<unsigned int>(apTargetList.pPtr->uiSize - apTargetList.pPtr->uiFree) == BSStorageDefs::kSuccess;

        SaveTargetFunctor_141315260 saveTargetFunctor;
        saveTargetFunctor.pbResult = pbResult;
        saveTargetFunctor.pStorage = pStorage;
        saveTargetFunctor.pSaveLoadInterface = pSaveLoadInterface;

        BSContainer::ForEachResult eResult = BSContainer::kForEachContinue;
        for (TargetIterator_141315260 it = apTargetList.pPtr->begin(), itEnd = apTargetList.pPtr->end();
            it != itEnd; ++it)
        {
            if (eResult != BSContainer::kForEachContinue)
                break;
            eResult = saveTargetFunctor(*it);
        }
    }
    else
    {
        *pbResult = *pbResult && (pStorage->Write(0) == BSStorageDefs::kSuccess);
    }

    return *pbResult ? BSContainer::kForEachContinue : BSContainer::kForEachStop;
}
}   // namespace f4m_141315260

// @f4 0x141315430
// <lambda_28cbda7f554a7650f3b25ee263f693e5>::operator()   bgsgamescriptcustomeventhandler.cpp:265
namespace f4m_141315440 {
struct vc0 {
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual void s6();
    virtual void s7();
    virtual __int64 s8(__int64);
};

int BSStorage_PrepareStreamBuffer(__int64, int);

int lambda_28cbda7f_op_call(__int64 a0, __int64 a1)
{
    __int64 v1004;
    __int64 v1005;
    __int64 v1006;
    __int64 v1007;
    __int64 v1008;
    __int64 v1009;
    __int64 v1014;
    __int64 v1023;
    __int64 v_lh0;
    unsigned int v1024;
    __int64 v1025;
    unsigned int v1030;
    __int64 v1039;
    __int64 v1040;
    __int64 v1041;
    unsigned int v1042;
    __int64 v1043;
    __int64 v1044;
    unsigned int v1045;
    __int64 v1046;
    unsigned int v1051;
    __int64 v1060;
    __int64 v1062;
    unsigned int v1063;
    unsigned int v1064;
    v1004 = (__int64)(*(__int64*)((char*)((__int64)(a0))));
    v1005 = (unsigned int)((unsigned int)0);
    v1006 = (__int64)((__int64)(a0));
    if ((unsigned char)*(unsigned char*)((char*)(v1004)) != (unsigned char)(v1005)) {
        v1007 = (__int64)(*(__int64*)((char*)((__int64)(a0)) + 16));
        v1008 = (__int64)(*(__int64*)((char*)((__int64)(a1))));
        v1009 = (__int64)(*(__int64*)((char*)(v1007)));
        v1014 = (__int64)((vc0*)(v1007))->s8((__int64)(v1008));
        v1023 = (__int64)(*(__int64*)((char*)(v1006) + 8));
        v_lh0 = (__int64)(v1014);
        if ((unsigned char)*(unsigned char*)((char*)(v1023) + 24) != (unsigned char)(v1005)) {
            if ((__int64)*(__int64*)((char*)(v1023) + 16) != v1005) {
                v1024 = (unsigned int)((unsigned int)(v1005) + (unsigned int)8);
                v1025 = (__int64)(v1023);
                v1030 = (int)BSStorage_PrepareStreamBuffer((__int64)(v1025), (int)((int)(v1024)));
                if (v1030 != (unsigned int)0) goto L1413154c5;
                v1039 = (__int64)(*(__int64*)((char*)(v1023) + 16));
                v1040 = (__int64)(v_lh0);
                v1041 = (__int64)(*(__int64*)((char*)(v1039) + 16));
                *(__int64*)((char*)(v1041)) = (__int64)(v1040);
                *(__int64*)((char*)(v1039) + 16) += (__int64)8;
                v1042 = (unsigned int)((unsigned int)(v1005) + (unsigned int)1);
                goto L1413154c7;
            }
        }
        v1043 = (__int64)(*(__int64*)((char*)(v1023)));
        v1044 = (__int64)((__int64)&v_lh0);
        v1045 = (unsigned int)((int)8);
        v1046 = (__int64)(v1023);
        v1051 = (int)((int (*)(__int64, int, __int64))(*(__int64*)((char*)(v1043) + 40)))((__int64)(v1046), (int)((int)(v1045)), (__int64)(v1044));
        if (v1051 == (unsigned int)0) {
            std::atomic_signal_fence(std::memory_order_seq_cst); v1042 = (unsigned int)((int)1);
            goto L1413154c7;
        }
    }
    L1413154c5:;
    v1042 = (unsigned int)((unsigned int)(v1005));
    L1413154c7:;
    v1060 = (__int64)(*(__int64*)((char*)(v1006)));
    *(unsigned char*)((char*)(v1060)) = (unsigned char)((unsigned char)(v1042));
    v1062 = (__int64)(*(__int64*)((char*)(v1006)));
    v1063 = (unsigned int)((unsigned char)*(unsigned char*)((char*)(v1062)) != (unsigned char)(v1005));
    v1064 = (unsigned int)(v1063);
    return (int)((int)(v1064));
}
}   // namespace f4m_141315440

// @f4 0x1413154f0
// <lambda_a57a479d66a0a79461bdfe3100fb0f41>::operator()   bgsgamescriptcustomeventhandler.cpp:362
namespace f4m_141315500 {
extern "C" {
    extern const char DAT_142d8f570[];
    extern const char DAT_142c4bb83[];
    void BSStringT_SPrintF(void* buf, const char* fmt, void* arg);
    void BSFixedString_op_shift_left(void* dst, const char* s);
}

struct _FmtBuf_141315500 {
    char buf[0x400];
    const char* ptr;
    uint32_t f408;
    _FmtBuf_141315500() : ptr(0), f408(0) {}
    const char* CStr() const { return ptr ? ptr : DAT_142c4bb83; }
};

// Formats the object tag string into a stack buffer and assigns the destination string.
// src: reasoned name
void FormatLabel_141315500(void*** a, void* dst) {
    _FmtBuf_141315500 b;
    BSStringT_SPrintF(&b, DAT_142d8f570, **a);
    BSFixedString_op_shift_left(dst, b.CStr());
}
}   // namespace f4m_141315500

// @f4 0x141315570
// <lambda_d3568c7108f7e3bb1589b088e3c4d6df>::operator()   bgsgamescriptcustomeventhandler.cpp:402
namespace f4m_141315580 {
uint64_t BSTScatterTableBase_ForEachImpl_2(uint64_t, uint64_t, uint64_t, uint64_t);

uint32_t lambda_d3568c71_op_call(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    struct LocalHelperState1 {
        uint64_t value1;
        uint64_t value2;
        uint64_t value3;
    };
    LocalHelperState1 localState1;
    uint64_t localState2;
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg3);
    if (value1 == 0) {
        return 1;
    }
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1);
    localState1.value3 = arg2;
    localState1.value1 = value2;
    const uint64_t value5 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
    localState1.value2 = value5;
    localState2 = reinterpret_cast<uintptr_t>(&localState1);
    BSTScatterTableBase_ForEachImpl_2((value1 + 16), reinterpret_cast<uintptr_t>(&localState2), arg3, arg1);
    return 1;
}
}   // namespace f4m_141315580

// @f4 0x1413155e0
// <lambda_6a5e608ecf08695d16ef258cdf407f8c>::operator()   bgsgamescriptcustomeventhandler.cpp:406
namespace f4m_1413155f0 {
// src: RTTI / symbols in the executable
extern "C" void BSScript_ICachedErrorMessage_ctor(void* self);
extern "C" void BSFixedString_ctor_2(void* self);
extern "C" void BSScript_ErrorLogger_PostCachedError(void* logger, const void* error, uint32_t severity);
extern "C" void BSFixedString_dtor(void* self);
extern "C" void BSScript_ICachedErrorMessage_dtor(void* self);
extern uint8_t DAT_142d8f6c8[];

struct Copy
{
    uint64_t a, b, c;
};
struct CachedError
{
    void*    vptr;
    void*    data;
    uint64_t str;
};

int lambda_6a5e608e_op_call(const void* src, const void* info)
{
    if (!*(const void**)info)
        return 1;
    void* logger = *(void**)((const char*)src + 8);
    Copy payload;
    payload.a = *(const uint64_t*)src;
    payload.b = *(const uint64_t*)((const char*)src + 0x10);
    payload.c = (uint64_t)info;
    CachedError err;
    BSScript_ICachedErrorMessage_ctor(&err);
    err.vptr = (void*)DAT_142d8f6c8;
    err.data = &payload;
    BSFixedString_ctor_2(&err.str);
    BSScript_ErrorLogger_PostCachedError(logger, &err, 0);
    BSFixedString_dtor(&err.str);
    BSScript_ICachedErrorMessage_dtor(&err);
    return 1;
}
}   // namespace f4m_1413155f0

// @f4 0x141315690
// <lambda_28503d173863320e3c63523caa8eb16b>::operator()   bgsgamescriptcustomeventhandler.cpp:410
namespace f4m_1413156a0 {
class FixedLengthMemoryManagementPol {};

template <typename T, int N, typename P>
class BSStringT {
public:
    BSStringT() : pBuffer(nullptr), uiLength(0) {}
    int SPrintF(const char* fmt, ...);
    const char* c_str() const { return pBuffer ? pBuffer : ""; }

    T data[N];
    T* pBuffer;
    uint32_t uiLength;
};

class BSFixedString {
public:
    const char* QString() const;
    BSFixedString& operator=(const char* str);
};

namespace BSScript {
class Object {
public:
    void CastToString(char* buffer, uint32_t size, bool flag) const;
};
}

struct EventLambda {
    const char* handlerName;
    BSFixedString* eventName;
    BSScript::Object** target;
};

// src: PC_PDB_2019 0x1413156a0
void lambda_28503d17_op_call(EventLambda* self, BSFixedString* arMessage)
{
    char buffer[0x400];
    (*self->target)->CastToString(buffer, 0x400, false);
    BSStringT<char, 1024, FixedLengthMemoryManagementPol> targetName;
    targetName.SPrintF("%s%s listening for event %s", self->handlerName, buffer, self->eventName->QString());
    *arMessage = targetName.c_str();
}
}   // namespace f4m_1413156a0

// @f4 0x141315760
// <lambda_c1605bc3cec6599c0d8359859eef75f5>::operator()   bgsgamescriptcustomeventhandler.cpp:437
namespace f4m_141315770 {
enum ForEachResult {
    kAbort = 0,
    kContinue = 1
};

struct ScatterEntry {
    uint64_t value;
    ScatterEntry* next;
};

struct TargetScatterTable {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t capacity;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    ScatterEntry* entries;

    struct iterator {
        ScatterEntry* cur;
        ScatterEntry* end;

        iterator() : cur(0), end(0) {}

        void Start(ScatterEntry* apFirst, ScatterEntry* apLast) {
            cur = apFirst;
            end = apLast;
            bool bFound = false;
            while (!bFound && cur < end) {
                if (cur->next) {
                    bFound = true;
                } else {
                    ++cur;
                }
            }
        }

        iterator& operator++() {
            do {
                ++cur;
            } while (cur < end && !cur->next);
            return *this;
        }

        ScatterEntry& operator*() const {
            return *cur;
        }

        bool operator!=(const iterator& arOther) const {
            return cur != arOther.cur;
        }
    };

    iterator begin() {
        iterator it;
        if (entries) {
            it.Start(entries, entries + capacity);
        }
        return it;
    }

    iterator end() {
        iterator it;
        if (entries) {
            it.cur = entries + capacity;
            it.end = it.cur;
        }
        return it;
    }
};

struct InnerEventFunctor {
    void* capture00;
    void* capture08;
    void* capture10;
    void* capture18;
    void* capture20;
    void* eventName;

    InnerEventFunctor(void* ap00, void* ap08, void* ap10, void* ap18, void* ap20, void* apEventName)
        : capture00(ap00), capture08(ap08), capture10(ap10), capture18(ap18), capture20(ap20), eventName(apEventName) {}

    ForEachResult operator()(ScatterEntry& arEntry) const;
};

extern "C" ForEachResult lambda_2e810bba_op_call(const InnerEventFunctor* apFunctor, ScatterEntry* apEntry);

inline ForEachResult InnerEventFunctor::operator()(ScatterEntry& arEntry) const {
    return lambda_2e810bba_op_call(this, &arEntry);
}

struct lambda_c1605bc3cec6599c0d8359859eef75f5 {
    void* capture00;
    void* capture08;
    void* capture10;
    void* capture18;
    void* capture20;

    ForEachResult operator()(void* aEventName, TargetScatterTable** aspTargets) const;
};

// src: PC_PDB_2019 0x141315770
ForEachResult lambda_c1605bc3cec6599c0d8359859eef75f5::operator()(void* aEventName, TargetScatterTable** aspTargets) const {
    TargetScatterTable* pTargets = *aspTargets;
    if (pTargets) {
        InnerEventFunctor functor(capture00, capture08, capture10, capture18, capture20, aEventName);
        TargetScatterTable::iterator it = pTargets->begin();
        TargetScatterTable::iterator last = pTargets->end();
        ForEachResult eResult = kContinue;
        for (; it != last && eResult == kContinue; ++it) {
            eResult = functor(*it);
        }
    }
    return kContinue;
}
}   // namespace f4m_141315770

// @f4 0x141315890
// <lambda_2e810bbaaf4c29679488fba3ad64ec79>::operator()   bgsgamescriptcustomeventhandler.cpp:441
namespace f4m_1413158a0 {
extern "C" const void* const DAT_142d8f6e0[];

extern "C" void* BSScript_Object_GetHandle(void* value);
extern "C" int BSFixedString_QLength(void* target);
extern "C" bool BSScript_IsTypeOrParentType(void* target, void* value);
extern "C" void BSScript_ICachedErrorMessage_ctor(void* report);
extern "C" void BSFixedString_ctor_2(void* string);
extern "C" void BSScript_ErrorLogger_PostCachedError(void* target, void* report, void* reserved);
extern "C" void BSFixedString_dtor(void* string);
extern "C" void BSScript_ICachedErrorMessage_dtor(void* report);

struct Argument_1413158a0 {
    void* unk00;  
};

struct Context_1413158a0 {
    void* unk00;  
    void* unk08;  
    void* unk10;  
    void* unk18;  
    void* unk20;  
    void* unk28;  
};

struct ErrorReport_1413158a0 {
    const void* const* vtable;     
    void* captured;                
    void* stringData;              
    void* first;                   
    void* second;                  
    void* third;                   
    void* fourth;                  
};

int lambda_2e810bba_op_call(Context_1413158a0* context, Argument_1413158a0* argument)
{
    void* value = argument->unk00;
    if (value == 0)
        return 1;

    if (BSScript_Object_GetHandle(value) != context->unk10)
        return 1;

    if (BSFixedString_QLength(context->unk18) != 0) {
        if (!BSScript_IsTypeOrParentType(context->unk18, argument->unk00))
            return 1;
    }

    ErrorReport_1413158a0 report;
    report.fourth = argument;
    report.first = context->unk00;
    report.second = context->unk28;
    report.third = context->unk08;
    void* target = context->unk20;

    BSScript_ICachedErrorMessage_ctor(&report);
    report.vtable = DAT_142d8f6e0;
    report.captured = &report.first;
    BSFixedString_ctor_2(&report.stringData);

    BSScript_ErrorLogger_PostCachedError(target, &report, 0);

    BSFixedString_dtor(&report.stringData);
    BSScript_ICachedErrorMessage_dtor(&report);

    return 1;
}
}   // namespace f4m_1413158a0

// @f4 0x141315990
// <lambda_b5d608a1a9e396817ca6c52ee888439f>::operator()   bgsgamescriptcustomeventhandler.cpp:447
namespace f4m_1413159a0 {
// Builds the description "%s%s listening for event %s from %s" of an event registration in stack buffers and stores
// the resulting string in a_result.  src: string in the executable

class BSFixedString  // src: RTTI
{
public:
	BSFixedString& operator=(const char* a_string);

	const char* data;  // 00
};

struct FormattedString
{
	void BSStringT_SPrintF(const char* a_format, ...);

	char inlineBuffer[0x400];  // 000
	const char* heap;          // 400
	uint32_t length;           // 408
};

void BSScript_Object_CastToString(void* a_source, char* a_buffer, uint32_t a_size, uint32_t a_flags);
const char* BSFixedString_QString(void* a_source);

extern const char DAT_142c4bb83[];

struct Registration
{
	void lambda_b5d608a1_op_call(BSFixedString* a_result);

	const char* unk00;  // 00
	void* source;       // 08
	void** object;      // 10
	void** owner;       // 18
};

void Registration::lambda_b5d608a1_op_call(BSFixedString* a_result)
{
	char ownerName[0x400];
	char objectName[0x400];
	BSScript_Object_CastToString(*owner, ownerName, 0x400, 0);
	if (*object)
		BSScript_Object_CastToString(*object, objectName, 0x400, 0);
	else
		strcpy_s(objectName, 0x400, "<unknown>");
	FormattedString text;
	text.heap = 0;
	text.length = 0;
	text.BSStringT_SPrintF("%s%s listening for event %s from %s", unk00, ownerName, BSFixedString_QString(source), objectName);
	*a_result = text.heap ? text.heap : DAT_142c4bb83;
}
}   // namespace f4m_1413159a0

// @f4 0x141315a90
// <lambda_72a093e9e23d85592e027e0a0107e4e1>::operator()   bgsgamescriptcustomeventhandler.cpp:505
namespace f4m_141315aa0 {
void Internal_CustomEventRelay_PreSave(void *first, void *second);

int lambda_72a093e9_op_call(void *object, void *, void *const *source) {
  void *first = *reinterpret_cast<void **>(object);
  void *second = *source;
  Internal_CustomEventRelay_PreSave(second, first);
  return 1;
}
}   // namespace f4m_141315aa0

// @f4 0x141315ad0
// <lambda_a4d89a26f962cac32b5596663deeb125>::operator()   bgsgamescriptcustomeventhandler.cpp:545
namespace f4m_141315ae0 {
// src: PC_PDB_2019 0x141315ae0
// <lambda_a4d89a26f962cac32b5596663deeb125>::operator()(apObject, apRelay) in
// Game/Script/EventHandlers/BGSGameScriptCustomEventHandler.cpp: the per-entry save step of the custom event relay
// map; writes the object's save handle, then the relay (or an empty-relay marker), and stops at the first failure.
// The lambda's closure (captures by reference) is modelled as RelaySaveCaptures.

namespace BSStorageDefs
{
    // src: PC_PDB_2019
    enum ErrorCode
    {
        kSuccess = 0
    };

    enum SeekMode
    {
    };
}

namespace BSContainer
{
    // src: PC_PDB_2019
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

// src: PC_PDB_2019 (BSStorage, reduced to the stream buffer used by the inline writers)
class BSStorage
{
public:
    struct StreamBuffer
    {
        char* pStart;      // 00
        char* pEnd;        // 08
        char* pCurrent;    // 10
    };

    virtual ~BSStorage();
    virtual size_t GetSize() const;
    virtual size_t GetPosition() const;
    virtual BSStorageDefs::ErrorCode Seek(size_t auiOffset, BSStorageDefs::SeekMode aeMode) const;
    virtual BSStorageDefs::ErrorCode Read(size_t auiBytes, char* apBuffer) const;
    virtual BSStorageDefs::ErrorCode Write(size_t auiBytes, const char* apBuffer);

    template <class T>
    __forceinline bool SaveData(T aData)
    {
        if (bUseStreamBuffer && pStreamBuffer)
        {
            if (PrepareStreamBuffer(sizeof(T)) != BSStorageDefs::kSuccess)
                return false;
            StreamBuffer* pBuffer = pStreamBuffer;
            *(T*)pBuffer->pCurrent = aData;
            pBuffer->pCurrent += sizeof(T);
            return true;
        }
        return Write(sizeof(T), (const char*)&aData) == BSStorageDefs::kSuccess;
    }

protected:
    BSStorageDefs::ErrorCode PrepareStreamBuffer(size_t auiBytes);

public:
    uint32_t uiRefCount;            // 08
    StreamBuffer* pStreamBuffer;    // 10
    bool bUseStreamBuffer;          // 18
};

namespace BSScript
{
    class Object;

    // src: PC_PDB_2019 (BSScript::IVMSaveLoadInterface); virtual names from the modding community
    class IVMSaveLoadInterface
    {
    public:
        virtual ~IVMSaveLoadInterface();
        virtual void VirtualSlot01();
        virtual void VirtualSlot02();
        virtual void VirtualSlot03();
        virtual void VirtualSlot04();
        virtual void VirtualSlot05();
        virtual void VirtualSlot06();
        virtual void VirtualSlot07();
        virtual uint64_t GetSaveHandleForObject(const Object* apObject) const;   // 08
    };
}

namespace GameScript
{
    namespace Internal
    {
        // src: PC_PDB_2019 (GameScript::Internal::CustomEventRelay)
        class CustomEventRelay
        {
        public:
            bool Save(BSStorage& arStorage, const BSScript::IVMSaveLoadInterface& arSaveLoad) const;
            static bool SaveEmpty(BSStorage& arStorage);
        };
    }
}

// src: PC_PDB_2019 (BSTSmartPointer<T, BSTSmartPointerIntrusiveRefCount>, reduced)
template <class T>
class BSTSmartPointer
{
public:
    T* operator->() const { return pObject; }
    operator T*() const { return pObject; }

    T* pObject;
};

// The lambda's closure: everything captured by reference.
struct RelaySaveCaptures
{
    bool* pbSuccess;                                 // 00
    BSStorage* pStorage;                               // 08
    const BSScript::IVMSaveLoadInterface* pSaveLoad;   // 10
};

// src: PC_PDB_2019 0x141315ae0
BSContainer::ForEachResult lambda_a4d89a26_op_call(const RelaySaveCaptures* apCaptures, BSScript::Object* const& apObject,
                                         const BSTSmartPointer<GameScript::Internal::CustomEventRelay>& apRelay)
{
    *apCaptures->pbSuccess = *apCaptures->pbSuccess && apCaptures->pStorage->SaveData(apCaptures->pSaveLoad->GetSaveHandleForObject(apObject));
    if (apRelay)
        *apCaptures->pbSuccess = *apCaptures->pbSuccess && apRelay->Save(*apCaptures->pStorage, *apCaptures->pSaveLoad);
    else
        *apCaptures->pbSuccess = *apCaptures->pbSuccess && GameScript::Internal::CustomEventRelay::SaveEmpty(*apCaptures->pStorage);
    return *apCaptures->pbSuccess ? BSContainer::kContinue : BSContainer::kStop;
}
}   // namespace f4m_141315ae0

// @f4 0x141315be0
// <lambda_ba104fb8977a947bd5e22f90ef7accb2>::operator()   bgsgamescriptcustomeventhandler.cpp:618
namespace f4m_141315bf0 {
extern "C" {
    extern const char DAT_142d8f610[];
    extern const char DAT_142c4bb83[];
    void BSStringT_SPrintF(void* buf, const char* fmt, void* arg);
    void BSFixedString_op_shift_left(void* dst, const char* s);
}

struct _FmtBuf_141315bf0 {
    char buf[0x400];
    const char* ptr;
    uint32_t f408;
    _FmtBuf_141315bf0() : ptr(0), f408(0) {}
    const char* CStr() const { return ptr ? ptr : DAT_142c4bb83; }
};

// Formats the object tag string into a stack buffer and assigns the destination string.
// src: reasoned name
void FormatLabel_141315bf0(void*** a, void* dst) {
    _FmtBuf_141315bf0 b;
    BSStringT_SPrintF(&b, DAT_142d8f610, **a);
    BSFixedString_op_shift_left(dst, b.CStr());
}
}   // namespace f4m_141315bf0

// @f4 0x141315c50
// <lambda_0fad5b1f487a3f6080fa9f9324ffcab6>::operator()   bgsgamescriptcustomeventhandler.cpp:701
namespace f4m_141315c60 {
struct RemoveTargetFunctor_141315c60
{
    void* hTarget;
};

struct TargetTable_141315c60
{
    uint32_t QSize() const { return uiCapacity - uiFree; }
    bool empty() const { return QSize() == 0; }

    uint32_t uiPad00;
    uint32_t uiCapacity;    // 0x04
    uint32_t uiFree;        // 0x08
};

void BSTScatterTableBase_ConditionalRemoveImpl_2(TargetTable_141315c60* table, RemoveTargetFunctor_141315c60* functor);

struct CustomEventTargets_141315c60
{
    char pad00[0x10];
    TargetTable_141315c60 Targets;  // 0x10
};

struct Lambda_141315c60
{
    void* hTarget;
};

// src: PC_PDB_2019 0x141315c60 (lambda operator() in BGSGameScriptCustomEventHandler.cpp)
int lambda_0fad5b1f_op_call(Lambda_141315c60* self, const void* __formal, CustomEventTargets_141315c60* const& apRelay, bool& arbRemove)
{
    arbRemove = apRelay == 0;
    if (!arbRemove)
    {
        RemoveTargetFunctor_141315c60 functor = { self->hTarget };
        BSTScatterTableBase_ConditionalRemoveImpl_2(&apRelay->Targets, &functor);
        arbRemove = apRelay->Targets.empty();
    }
    return 1;
}
}   // namespace f4m_141315c60

// @f4 0x141315cc0
// <lambda_56f6ce5baae90c7f4167387cdf1e73fb>::operator()   bgsgamescriptcustomeventhandler.cpp:762
namespace f4m_141315cd0 {
class BSFixedString
{
public:
    BSFixedString& operator=(const char* a_string);
};

// Fixed 1 KB text buffer filled by a printf-style formatter.
struct FormatBuffer
{
    char        text[0x400];
    const char* result;
    int         length;

    FormatBuffer() : result(0), length(0) {}
};

void BSStringT_SPrintF(FormatBuffer* a_buffer, const char* a_format, ...);

// Builds the "Animation Events:" header line, prefixed by the owner's indent string.
void lambda_56f6ce5b_op_call(const char** a_prefix, BSFixedString* a_out)
{
    FormatBuffer buffer;
    BSStringT_SPrintF(&buffer, "%sCustom Events:", *a_prefix);
    *a_out = buffer.result ? buffer.result : "";
}
}   // namespace f4m_141315cd0

// @f4 0x141315d50
// <lambda_f2366b676a57d018914eecf0c87ae936>::operator()   bgsgamescriptcustomeventhandler.cpp:770
namespace f4m_141315d60 {
class BSFixedString {
public:
    BSFixedString() throw();
    ~BSFixedString() throw();
    static const BSFixedString& QEmptyString() throw();

    const char* pData;
};

class FixedLengthMemoryManagementPol {};

template <class T, uint32_t N, class AllocPolicy>
class BSStringT {
public:
    BSStringT() throw() : pData(0), uiLenAndMax(0) {}

    int SPrintF(const char* apFormat, ...) throw();
    const char* Get() const throw() { return pData; }

    char buffer[N];
    char* pData;
    uint32_t uiLenAndMax;
};

struct Table_141316e60;
struct Visitor_141316e60 {
    const char* pIndent;
    void* pLogger;
};
void Traverse_141316e60(Table_141316e60* apTable, Visitor_141316e60* apVisitor) throw();

extern "C" {
    extern const char DAT_142c4bb83[];
    extern const char DAT_142d8e0e0[];
    extern void* DAT_142d8f728[];
}

struct BSTSmartPointerIntrusiveRefCount {};

template <class T, class RefCount = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    T* pObject;
};

struct CustomEventLogFunctor;

namespace BSScript {
class Object {
public:
    uint64_t GetHandle() const throw();
};

class ICachedErrorMessage {
public:
    ICachedErrorMessage() throw();
    virtual ~ICachedErrorMessage() throw();
};

class ErrorLogger {
public:
    enum Severity {
        kSeverity_Info = 0
    };

    template <class T>
    void PostError(const T& arData, Severity aeSeverity) throw();

private:
    void PostCachedError(const ICachedErrorMessage& arMessage, Severity aeSeverity) throw();
};

namespace Internal {
struct CachedErrorMessageBase {
    CachedErrorMessageBase() throw() {
        *reinterpret_cast<void**>(&inner) = DAT_142d8f728;
    }

    ICachedErrorMessage inner;
};

template <class T>
struct CachedErrorMessageLambda {
    explicit CachedErrorMessageLambda(const T& arData) throw() : base(), m_data(arData) {}

    CachedErrorMessageBase base;
    const T& m_data;
    BSFixedString m_cachedMsg;
};
}

template <class T>
void ErrorLogger::PostError(const T& arData, Severity aeSeverity) throw() {
    Internal::CachedErrorMessageLambda<T> msg(arData);
    PostCachedError(msg.base.inner, aeSeverity);
}
}

namespace GameScript {
namespace Internal {

struct CustomEventInfo {
    uint8_t pad00[0x40];
    const char* pName;
};

class CustomEventRelay {
public:
    void DumpEventInformationToLog(
        const char* apEventName,
        const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>& aspSender,
        uint64_t auiHandle,
        const BSFixedString& arStateName,
        BSScript::ErrorLogger& arLogger) const throw();

    uint8_t pad00[0x10];
    uint8_t targets[8];
};

}
}

struct SenderErrorCapture {
    const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>* ppSender;
    const GameScript::Internal::CustomEventInfo* pEventInfo;
};

struct CustomEventLogFunctor {
    bool bCheckSender;                                          // 0x00
    uint64_t uiSenderHandle;                                    // 0x08
    const BSFixedString* pEventName;                            // 0x10
    BSScript::ErrorLogger* pLogger;                             // 0x18
    const GameScript::Internal::CustomEventInfo* pEventInfo;    // 0x20

    int operator()(
        const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>& aspSender,
        const BSTSmartPointer<GameScript::Internal::CustomEventRelay, BSTSmartPointerIntrusiveRefCount>& aspReceivers) const throw();
};

// src: PC_PDB_2019 0x141315d60
int CustomEventLogFunctor::operator()(
    const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>& aspSender,
    const BSTSmartPointer<GameScript::Internal::CustomEventRelay, BSTSmartPointerIntrusiveRefCount>& aspReceivers) const throw() {
    if (bCheckSender && aspSender.pObject && aspSender.pObject->GetHandle() == uiSenderHandle) {
        {
            SenderErrorCapture errCapture = { &aspSender, pEventInfo };
            pLogger->PostError(errCapture, BSScript::ErrorLogger::kSeverity_Info);
        }

        if (aspReceivers.pObject) {
            BSStringT<char, 64, FixedLengthMemoryManagementPol> receiverIndent;
            receiverIndent.SPrintF(DAT_142d8e0e0, pEventInfo->pName ? pEventInfo->pName : DAT_142c4bb83);
            Visitor_141316e60 visitor = {
                receiverIndent.Get() ? receiverIndent.Get() : DAT_142c4bb83,
                pLogger
            };
            Traverse_141316e60(reinterpret_cast<Table_141316e60*>(aspReceivers.pObject->targets), &visitor);
        }
    }

    if (aspReceivers.pObject) {
        aspReceivers.pObject->DumpEventInformationToLog(
            pEventInfo->pName ? pEventInfo->pName : DAT_142c4bb83,
            aspSender,
            uiSenderHandle,
            bCheckSender ? BSFixedString::QEmptyString() : *pEventName,
            *pLogger);
    }

    return 1;
}
}   // namespace f4m_141315d60

// @f4 0x141315f10
// <lambda_68ae5d28c34207d14300f222945ceb13>::operator()   bgsgamescriptcustomeventhandler.cpp:776
namespace f4m_141315f20 {
class BSFixedString
{
public:
    BSFixedString& operator=(const char* text);
    const char* data;
};

struct NamedThing
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    const char* name;
};

struct EventSource
{
    void** target;
    NamedThing* owner;
};

// Text built by the engine's formatter: inline characters, then the heap pointer and length.
struct FormatText
{
    char inlineChars[0x400];
    char* data;
    uint32_t size;
};

extern "C" const char DAT_142c4bb83[];
extern "C" const char DAT_142d8f678[];
void BSScript_Object_CastToString(void* object, char* buffer, uint32_t size, uint32_t flags);
void BSStringT_SPrintF(FormatText* text, const char* format, ...);

void lambda_68ae5d28_op_call(EventSource* source, BSFixedString* result)
{
    char scratch[0x400];
    BSScript_Object_CastToString(*source->target, scratch, 0x400, 0);
    FormatText text;
    text.data = 0;
    text.size = 0;
    const char* name = source->owner->name;
    BSStringT_SPrintF(&text, DAT_142d8f678, name ? name : DAT_142c4bb83, scratch);
    *result = text.data ? text.data : DAT_142c4bb83;
}
}   // namespace f4m_141315f20

// @f4 0x141316220
// BSScript::ArrayWrapper<BSScript::Variable>::ArrayWrapper<BSScript::Variable><BSScrapArrayAllocator>   bsscriptarraywrapper.h:40
namespace f4m_141316230 {
void BSScript_ArrayWrapper_ReplaceArray(void*);

void* BSScript_ArrayWrapper_ctor(void* apArg1)
{
    *(uintptr_t*)apArg1 = 0;
    *(int*)apArg1 = 0;
    *(uintptr_t*)((uint8_t*)apArg1 + 8) = 0;
    BSScript_ArrayWrapper_ReplaceArray(apArg1);
    return apArg1;
}
}   // namespace f4m_141316230

// @f4 0x1413162a0
// BSTScatterTableKernel<BSTScatterTableTraits<BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount>,BSTSmartPointer<GameScript::Internal::CustomEventRelay,BSTSmartPointerIntrusiveRefCount>,   bstscattertable.h:606
namespace f4m_1413162b0 {
// Pooled key handle: equality compares the pointers; destroyed out of line.  src: reasoned (layout from use)
struct ScatterTableKey1413162b0 {
    bool operator==(const ScatterTableKey1413162b0& other) const { return data == other.data; }
    const void* data;
};
extern void BSTScatterTableDefaultKVStorage_dtor(ScatterTableKey1413162b0* key);

struct ScatterTableEntry1413162b0
{
    ScatterTableKey1413162b0 key;
    uint64_t value;
    ScatterTableEntry1413162b0* next;
};

struct ScatterTable1413162b0
{
    uint32_t pad00;
    uint32_t capacity;
    uint32_t free;
    uint32_t good;
    ScatterTableEntry1413162b0* sentinel;
};

// src: reasoned name (BSTScatterTable remove keyed by a pooled handle: finds the key in its bucket chain, unlinks and destroys the entry)
bool ScatterTable_Remove_1413162b0(ScatterTable1413162b0* table, ScatterTableEntry1413162b0* entries, uint32_t hash, const ScatterTableKey1413162b0* key)
{
    bool removed = false;
    if (entries) {
        ScatterTableEntry1413162b0* entry = &entries[hash & (table->capacity - 1)];
        if (entry->next) {
            ScatterTableEntry1413162b0* previous = 0;
            do {
                if (entry->key == *key) {
                    removed = true;
                    ScatterTableEntry1413162b0* next = entry->next;
                    if (next == table->sentinel) {
                        if (previous)
                            previous->next = table->sentinel;
                        entry->next = 0;
                        BSTScatterTableDefaultKVStorage_dtor(&entry->key);
                    } else {
                        entry->next = 0;
                        BSTScatterTableDefaultKVStorage_dtor(&entry->key);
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
}   // namespace f4m_1413162b0

// @f4 0x1413163a0
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,BSTSmartPointer<`anonymous namespace'::CustomEventTargets,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDef   bstscattertable.h:606
namespace f4m_1413163b0 {
// Pooled key handle: equality compares the pointers; destroyed out of line.  src: reasoned (layout from use)
struct ScatterTableKey1413163b0 {
    bool operator==(const ScatterTableKey1413163b0& other) const { return data == other.data; }
    const void* data;
};
extern void BSTScatterTableDefaultKVStorage_dtor_2(ScatterTableKey1413163b0* key);

struct ScatterTableEntry1413163b0
{
    ScatterTableKey1413163b0 key;
    uint64_t value;
    ScatterTableEntry1413163b0* next;
};

struct ScatterTable1413163b0
{
    uint32_t pad00;
    uint32_t capacity;
    uint32_t free;
    uint32_t good;
    ScatterTableEntry1413163b0* sentinel;
};

// src: reasoned name (BSTScatterTable remove keyed by a pooled handle: finds the key in its bucket chain, unlinks and destroys the entry)
bool ScatterTable_Remove_1413163b0(ScatterTable1413163b0* table, ScatterTableEntry1413163b0* entries, uint32_t hash, const ScatterTableKey1413163b0* key)
{
    bool removed = false;
    if (entries) {
        ScatterTableEntry1413163b0* entry = &entries[hash & (table->capacity - 1)];
        if (entry->next) {
            ScatterTableEntry1413163b0* previous = 0;
            do {
                if (entry->key == *key) {
                    removed = true;
                    ScatterTableEntry1413163b0* next = entry->next;
                    if (next == table->sentinel) {
                        if (previous)
                            previous->next = table->sentinel;
                        entry->next = 0;
                        BSTScatterTableDefaultKVStorage_dtor_2(&entry->key);
                    } else {
                        entry->next = 0;
                        BSTScatterTableDefaultKVStorage_dtor_2(&entry->key);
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
}   // namespace f4m_1413163b0

// @f4 0x1413164a0
// BSTScatterTableBase<BSTScatterTableTraits<BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount>,BSTSmartPointer<GameScript::Internal::CustomEventRelay,BSTSmartPointerIntrusiveRefCount>,BS   bstscattertable.h:1181
namespace f4m_1413164b0 {
// src: PC_PDB_2019 0x1413164b0 (BSTScatterTableBase<BSTScatterTableTraits<BSTSmartPointer<BSScript::Object,
// BSTSmartPointerIntrusiveRefCount>,BSTSmartPointer<GameScript::Internal::CustomEventRelay,
// BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSTSmartPointer<
// BSScript::Object,BSTSmartPointerIntrusiveRefCount> >,BSTScatterTableHeapAllocator<BSTScatterTableEntry<
// BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount>,BSTSmartPointer<GameScript::Internal::
// CustomEventRelay,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage> >,8> >::ConditionalRemoveImpl<
// <lambda_0fad5b1f487a3f6080fa9f9324ffcab6> >; the function-template instance over a lambda type stays under its
// placeholder)
// src: PDB 1.10.155 (class, struct, member and layout of the stand-in types; untouched ranges are gaps named by their offset)

// src: PC_PDB_2019 0x140003110: the engine's global release over its memory manager.
inline void operator delete(void* apPtr)
{
    MemoryManager::Instance().Deallocate(apPtr, false);
}

namespace BSCRC32
{
    // src: PC_PDB_2019 0x141b10830
    void GenerateCRC(unsigned int& auiCRC, unsigned __int64 auiData, unsigned int auiInitialValue);
}

// src: PDB 1.10.155 (BSFixedString equality comparison; the PDB does not list this operator)
inline bool operator==(const BSFixedString& arLHS, const BSFixedString& arRHS)
{
    return arLHS.pData == arRHS.pData;
}

// src: PDB 1.10.155 (struct template BSIntToType)
template <int TypeValue>
struct BSIntToType
{
};

namespace BSCRC32
{
    // src: PDB 1.10.155 (function templates CRC)
    template <class T>
    unsigned int CRC(const T& aData, unsigned int auiInitialValue, BSIntToType<8>)
    {
        unsigned int auiCRC;
        GenerateCRC(auiCRC, *reinterpret_cast<const unsigned __int64*>(&aData), auiInitialValue);
        return auiCRC;
    }

    template <class T>
    unsigned int CRC(const T& aData, unsigned int auiInitialValue)
    {
        return CRC(aData, auiInitialValue, BSIntToType<sizeof(T)>());
    }
}

// src: PDB 1.10.155 (struct BSIntrusiveRefCounted: the member, the constructor, IncRef and DecRef)
struct BSIntrusiveRefCounted
{
    BSIntrusiveRefCounted() : uiRefCount(0) {}

    unsigned int IncRef() { return _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
    unsigned int DecRef() { return _InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount)); }

    unsigned int uiRefCount;
};

// src: PDB 1.10.155 (struct BSTSmartPointerIntrusiveRefCount: Acquire and Release)
template <class T>
struct BSTSmartPointerIntrusiveRefCount
{
    static T* Acquire(T* apPtr)
    {
        if (apPtr)
            apPtr->IncRef();
        return apPtr;
    }

    static void Release(T* apPtr)
    {
        if (apPtr && apPtr->DecRef() == 0)
            delete apPtr;
    }
};

// src: PDB 1.10.155 (class template BSTSmartPointer: the constructors, the destructor, the assignments and the
// dereference; the count is the pointed-to object's own reference count)
template <class T, template <class> class RefCountPolicy>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    BSTSmartPointer(const BSTSmartPointer& arspOther)
    {
        pPtr = arspOther.pPtr;
        if (arspOther.pPtr)
            arspOther.pPtr->IncRef();
    }
    ~BSTSmartPointer() { RefCountPolicy<T>::Release(pPtr); }

    const BSTSmartPointer& operator=(T* apPtr)
    {
        T* pOldPtr = pPtr;
        if (apPtr != pOldPtr)
        {
            pPtr = RefCountPolicy<T>::Acquire(apPtr);
            RefCountPolicy<T>::Release(pOldPtr);
        }
        return *this;
    }

    const BSTSmartPointer& operator=(const BSTSmartPointer& arspOther)
    {
        if (arspOther.pPtr != pPtr)
        {
            T* pOldPtr = pPtr;
            pPtr = RefCountPolicy<T>::Acquire(arspOther.pPtr);
            RefCountPolicy<T>::Release(pOldPtr);
        }
        return *this;
    }

    T* operator->() const { return pPtr; }
    bool operator!() const { return pPtr == 0; }

    T* pPtr;
};

namespace BSScript
{
    class ObjectTypeInfo;

    // src: PDB 1.10.155 (class Object: the members; IncRef, DecRef and the destructor are declared only, where the
    // game's copies are)
    class Object
    {
    public:
        ~Object();
        void IncRef();
        unsigned int DecRef();

        unsigned int bConstructed : 1;   // bit 0
        unsigned int bInitialized : 1;   // bit 1
        unsigned int bValid : 1;   // bit 2
        unsigned int uiRemainingPropsToInit : 29;   // bit 3
        BSTSmartPointer<ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount> pType;   // 8
        BSFixedString sCurrentState;   // 10
        void* pLockStructure;   // 18
        unsigned __int64 hHandle;   // 20
        unsigned int uiRefCountAndHandleLock;   // 28
    };
}

// src: PDB 1.10.155 (struct template BSTScatterTableDefaultHashPolicy: Hash)
template <class TLookup>
struct BSTScatterTableDefaultHashPolicy
{
    unsigned int Hash(const TLookup& aKey) const { return BSCRC32::CRC(aKey, 0); }
};

// src: PDB 1.10.155 (struct template BSTScatterTableDefaultKVStorage: the key, the value, QKey and QValue; the game
// keeps the destructor out of line, so the text declares it where the PDB lists none)
template <class TLookupKey, class TMappedValue>
struct BSTScatterTableDefaultKVStorage
{
    ~BSTScatterTableDefaultKVStorage();

    const TLookupKey& QKey() const { return Key; }
    const TMappedValue& QValue() const { return Value; }

private:
    TLookupKey Key;
    TMappedValue Value;
};

// src: PDB 1.10.155 (struct template BSTScatterTableEntry: the protected key-value storage base and pNext)
template <class TLookup, class TStored, template <class, class> class TStorage>
struct BSTScatterTableEntry : protected TStorage<TLookup, TStored>
{
    const TLookup& QKey() const { return TStorage<TLookup, TStored>::QKey(); }
    const TStored& QValue() const { return TStorage<TLookup, TStored>::QValue(); }

    BSTScatterTableEntry* pNext;
};

// src: PDB 1.10.155 (struct template BSTScatterTableHeapAllocator)
template <class TEntry>
struct BSTScatterTableHeapAllocator
{
};

// src: PDB 1.10.155 (struct template BSTScatterTableTraits; the typedef names are ours)
template <class TLookup, class TStored, template <class, class> class TStorage, class THashPolicy, class TAllocator,
    unsigned int CHUNK>
struct BSTScatterTableTraits
{
    typedef TLookup KeyType;
    typedef TStored ValueType;
    typedef BSTScatterTableEntry<TLookup, TStored, TStorage> EntryType;
    typedef THashPolicy HashPolicyType;
    typedef TAllocator AllocatorType;
};

namespace BSScript
{
    class Object;
    struct Variable;
    class IVirtualMachine;
}

namespace
{
    class CustomEventTargets;
}

namespace GameScript
{
    namespace Internal
    {
        class CustomEventRelay;
    }
}

// The lambdas of GameScript::CustomEventHandler::UnregisterForAllCustomEvents, written out as the closures the compiler
// generates (their captures and their call operators), because the checker binds only placeholders.
// src: PDB 1.10.155 (the captures of <lambda_285bdf1b3f721fb729a71508c0eda8dd>)
class lambda_285bdf1b3f721fb729a71508c0eda8dd
{
public:
    void operator()(const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>& apEventTarget) const;
    lambda_285bdf1b3f721fb729a71508c0eda8dd(
        const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>& apCapture) : apEventTarget(apCapture) {}

    const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>& apEventTarget;
};

class lambda_0fad5b1f487a3f6080fa9f9324ffcab6;

// The traits of the event relay map of GameScript::CustomEventHandler.
typedef BSTScatterTableTraits<BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>,
    BSTSmartPointer<GameScript::Internal::CustomEventRelay, BSTSmartPointerIntrusiveRefCount>,
    BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSTSmartPointer<BSScript::Object,
    BSTSmartPointerIntrusiveRefCount> >, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSTSmartPointer<BSScript::Object,
    BSTSmartPointerIntrusiveRefCount>, BSTSmartPointer<GameScript::Internal::CustomEventRelay,
    BSTSmartPointerIntrusiveRefCount>, BSTScatterTableDefaultKVStorage> >, 8> RelayMapTraits;

// The traits of the event name map (CustomEventRelay::EventsMap).
typedef BSTScatterTableTraits<BSFixedString, BSTSmartPointer<CustomEventTargets, BSTSmartPointerIntrusiveRefCount>,
    BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>,
    BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BSTSmartPointer<CustomEventTargets,
    BSTSmartPointerIntrusiveRefCount>, BSTScatterTableDefaultKVStorage> >, 8> EventMapTraits;

// The scatter tables' shared empty terminator entry, kept at this address (no map name; the PDB's QTerminatorAddr returns it).
extern unsigned int DAT_14380b50c;

// src: PDB 1.10.155 (class template BSTScatterTableKernel: the bases, the nested functors, the constructor, HashToIndex,
// HashToEntry and GetAt; SetAt and ConditionalRemoveAt are declared only, where the game's copies are)
template <class TTraits>
class BSTScatterTableKernel : public TTraits, public TTraits::HashPolicyType
{
public:
    typedef typename TTraits::KeyType KeyType;
    typedef typename TTraits::ValueType ValueType;
    typedef typename TTraits::EntryType EntryType;

    struct AlwaysMatchFunctor
    {
    };

    struct NoOpPreviousValueFunctor
    {
    };

    // src: PDB 1.10.155 (BSTScatterTableKernel<...>::NoOpFunctor; no map name)
    static void BSTScatterTableKernel_NoOpFunctor_3(const KeyType&, const ValueType&);
    static void NoOpFunctor(const KeyType&, const ValueType&);

    BSTScatterTableKernel()
        : uiSize(0), uiFree(0), uiLastFree(0), pTerminator(reinterpret_cast<EntryType*>(&DAT_14380b50c))
    {
    }

    unsigned int HashToIndex(unsigned int auiHashValue) const { return auiHashValue & (uiSize - 1); }
    const EntryType* HashToEntry(const EntryType* apTable, unsigned int auiHashValue) const
    {
        return &apTable[HashToIndex(auiHashValue)];
    }
    EntryType* HashToEntry(EntryType* apTable, unsigned int auiHashValue)
    {
        return &apTable[HashToIndex(auiHashValue)];
    }

    const EntryType* GetAt(const EntryType* apTable, unsigned int auiHashValue, const KeyType& aKey) const
    {
        const EntryType* pFound = 0;
        if (apTable)
        {
            const EntryType* pEntry = HashToEntry(apTable, auiHashValue);
            if (pEntry && pEntry->pNext)
            {
                do
                {
                    if (pEntry->QKey() == aKey)
                    {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                } while (pEntry && pEntry != pTerminator);
            }
        }
        return pFound;
    }

    template <class TPrevFunc>
    bool SetAt(EntryType* apTable, unsigned int auiHashValue, const KeyType& aKey, const ValueType& aValue,
        TPrevFunc& arPreviousValueHandler);

    template <class TMatchFunctor>
    bool ConditionalRemoveAt(EntryType* apTable, unsigned int auiHashValue, const KeyType& aKey,
        TMatchFunctor& aMatchFunctor);

    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    EntryType* pTerminator;
};

// src: PDB 1.10.155 (class template BSTScatterTableBase: the bases, GetAtImpl, ClearImpl, the table and the nested
// iterator; Rehash, SetAtImpl, KillTable and ConditionalRemoveImpl are declared only, where the game's copies are)
template <class TTraits>
class BSTScatterTableBase : protected BSTScatterTableKernel<TTraits>, public TTraits::AllocatorType
{
public:
    typedef typename TTraits::KeyType KeyType;
    typedef typename TTraits::ValueType ValueType;
    typedef typename TTraits::EntryType EntryType;

    struct ConstIterator
    {
        ConstIterator(EntryType* apTable, unsigned int auiSize) : pCurr(0), pEnd(0)
        {
            if (apTable)
            {
                pCurr = apTable;
                pEnd = apTable + auiSize;
                while (IsEmptySlot()) ++pCurr;
            }
        }
        ConstIterator(EntryType* apCurr, const EntryType* apEnd) : pCurr(apCurr), pEnd(apEnd) {}
        bool IsEmptySlot() const { return pCurr < pEnd && pCurr->pNext == 0; }
        bool operator!=(const ConstIterator& arOther) const { return pCurr != arOther.pCurr; }
        ConstIterator& operator++()
        {
            do { ++pCurr; } while (IsEmptySlot());
            return *this;
        }

        EntryType* pCurr;
        const EntryType* pEnd;
    };

    ~BSTScatterTableBase() { ClearImpl(true); }

    void Rehash();

protected:
    bool GetAtImpl(const KeyType& aKey, ValueType& aValue) const
    {
        const EntryType* pEntry = this->GetAt(pTable, this->Hash(aKey), aKey);
        const bool bFound = pEntry != 0;
        if (bFound)
            aValue = pEntry->QValue();
        return bFound;
    }

    void ClearImpl(bool abFreeMemory) { KillTable(NoOpFunctor, abFreeMemory); }

    unsigned int QSizeImpl() const { return uiSize - uiFree; }

    bool SetAtImpl(const KeyType& aKey, const ValueType& aValue);

    // The game's conditional-remove member is protected (the map's decorated name carries IEAA); the lambda closures and
    // the placeholder target reach it as the game's own caller does.
    template <class TFunctor>
    void ConditionalRemoveImpl(const TFunctor& aFunctor);

private:
    template <class TFunctor>
    void KillTable(TFunctor& aKillFunctor, bool abFree);

protected:
    EntryType* pTable;

    // The game's caller of this protected member reaches it through its friendship; the placeholder target does the same.
    friend void BSTScatterTableBase_ConditionalRemoveImpl(BSTScatterTableBase<TTraits>* apBase,
        const lambda_0fad5b1f487a3f6080fa9f9324ffcab6& aFunctor);
};

// src: PDB 1.10.155 (class template BSTScatterTable: base)
template <class TLookup, class TStored, template <class, class> class TStorage, template <class> class THashPolicy,
    template <class> class TAllocator, unsigned int CHUNK>
class BSTScatterTable : public BSTScatterTableBase<BSTScatterTableTraits<TLookup, TStored, TStorage,
    THashPolicy<TLookup>, TAllocator<BSTScatterTableEntry<TLookup, TStored, TStorage> >, CHUNK> >
{
};

// src: PDB 1.10.155 (struct template BSTDefaultScatterTable: base)
template <class TLookup, class TStored>
struct BSTDefaultScatterTable : public BSTScatterTable<TLookup, TStored, BSTScatterTableDefaultKVStorage,
    BSTScatterTableDefaultHashPolicy, BSTScatterTableHeapAllocator, 8>
{
};

// src: PDB 1.10.155 (struct template BSTHashMapTraits; the typedef names are ours)
template <class TLookup, class TStored, class TTable>
struct BSTHashMapTraits
{
    typedef TLookup KeyType;
    typedef TStored ValueType;
    typedef TTable TableType;
};

// src: PDB 1.10.155 (class template BSTHashMapBase: the bases, GetAt and SetAt; Remove is declared only, where the
// game's copy is)
template <class TTraits>
class BSTHashMapBase : public TTraits, private TTraits::TableType
{
public:
    bool GetAt(const typename TTraits::KeyType& aKey, typename TTraits::ValueType& aValue) const
    {
        return this->GetAtImpl(aKey, aValue);
    }

    bool SetAt(const typename TTraits::KeyType& aKey, const typename TTraits::ValueType& aValue)
    {
        unsigned int auiHashValue = this->Hash(aKey);
        typename TTraits::TableType::NoOpPreviousValueFunctor aPreviousValueHandler;
        while (!this->SetAt(this->pTable, auiHashValue, aKey, aValue, aPreviousValueHandler))
        {
            this->Rehash();
        }
        return true;
    }

    bool Remove(const typename TTraits::KeyType& aKey);

    unsigned int QSize() const { return this->QSizeImpl(); }

    // The game's caller of the protected conditional-remove member reaches it through its friendship.
    friend class lambda_0fad5b1f487a3f6080fa9f9324ffcab6;
};

// src: PDB 1.10.155 (class template BSTHashMap: base)
template <class TLookup, class TStored, template <class, class> class TTable>
class BSTHashMap : public BSTHashMapBase<BSTHashMapTraits<TLookup, TStored, TTable<TLookup, TStored> > >
{
};

template <class T>
class BSScrapArray;

namespace GameScript
{
    namespace Internal
    {
        // src: PDB 1.10.155 (the base and the member; size 0x38)
        class CustomEventRelay : public BSIntrusiveRefCounted
        {
        public:
            void RemoveRelay(const BSFixedString& asEventName,
                const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>& apDestObj);
            void AddRelay(const BSFixedString& asEventName,
                const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>& apDestObj);
            void RelayEvent(const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>& apEventSource,
                const BSFixedString& asEventName, const BSScrapArray<BSScript::Variable>& aArgsA,
                BSScript::IVirtualMachine& arVM) const;

            // 8
            BSTHashMap<BSFixedString, BSTSmartPointer<CustomEventTargets, BSTSmartPointerIntrusiveRefCount>,
                BSTDefaultScatterTable> EventsMap;
        };
    }
}

// src: PDB 1.10.155 (the captures of <lambda_0fad5b1f487a3f6080fa9f9324ffcab6>)
class lambda_0fad5b1f487a3f6080fa9f9324ffcab6
{
public:
    void operator()(const BSTSmartPointer<GameScript::Internal::CustomEventRelay,
        BSTSmartPointerIntrusiveRefCount>& aspRelay) const
    {
        aspRelay->EventsMap.ConditionalRemoveImpl(lambda_285bdf1b3f721fb729a71508c0eda8dd(apEventTarget));
    }

    const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>& apEventTarget;
};

// src: PC_PDB_2019 0x1413164b0 (the ConditionalRemoveImpl instance over the lambda; the PDB name is in the src tag above)
void BSTScatterTableBase_ConditionalRemoveImpl(BSTScatterTableBase<RelayMapTraits>* apBase,
    const lambda_0fad5b1f487a3f6080fa9f9324ffcab6& aFunctor)
{
    typedef BSTScatterTableBase<RelayMapTraits> TableBase;
    TableBase::ConstIterator iter(apBase->pTable, apBase->uiSize);
    TableBase::ConstIterator iterEnd(apBase->pTable ? apBase->pTable + apBase->uiSize : 0,
        apBase->pTable ? apBase->pTable + apBase->uiSize : 0);
    while (iter != iterEnd)
    {
        TableBase::EntryType* pCurr = iter.pCurr;
        // The value is reached through one reference: with direct accesses the compiler drops the
        // null test on the entry below, which the game keeps.
        const BSTSmartPointer<GameScript::Internal::CustomEventRelay, BSTSmartPointerIntrusiveRefCount>& rValue = pCurr->QValue();
        bool bRemove = rValue.pPtr == 0;
        if (!bRemove)
        {
            aFunctor(rValue);
            bRemove = rValue->EventsMap.QSize() == 0;
        }
        if (bRemove)
        {
            if (pCurr)
            {
                TableBase::EntryType* pNext = pCurr->pNext;
                // Inferred: the terminator is read through a reference taken here (register assignment depends on it).
                TableBase::EntryType*& rpTerminator = apBase->pTerminator;
                if (pCurr->pNext != 0)
                {
                    TableBase::EntryType* pFree;
                    if (pNext == rpTerminator)
                    {
                        const unsigned int auiHashValue = apBase->Hash(pCurr->QKey());
                        TableBase::EntryType* pEntry = apBase->HashToEntry(apBase->pTable, auiHashValue);
                        if (pEntry != pCurr)
                        {
                            while (pEntry->pNext != pCurr) pEntry = pEntry->pNext;
                            pEntry->pNext = rpTerminator;
                        }
                        pFree = pCurr;
                        ++iter.pCurr;
                    }
                    else
                    {
                        *pCurr = *pNext;
                        if (pNext < pCurr) ++iter.pCurr;
                        pFree = pNext;
                    }
                    pFree->pNext = 0;
                    pFree->~BSTScatterTableEntry<BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>,
                        BSTSmartPointer<GameScript::Internal::CustomEventRelay, BSTSmartPointerIntrusiveRefCount>,
                        BSTScatterTableDefaultKVStorage>();
                    ++apBase->uiFree;
                }
                while (iter.IsEmptySlot()) ++iter.pCurr;
            }
        }
        else
        {
            ++iter;
        }
    }
}
}   // namespace f4m_1413164b0

// @f4 0x141316b20
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,BSTSmartPointer<`anonymous namespace'::CustomEventTargets,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefau   bstscattertable.h:1520
namespace f4m_141316b30 {
int lambda_1605deb1_op_call(void* context, void* key, void* value);

struct Entry {
    uint64_t field_00;
    uint64_t field_08;
    void* field_10;
};

static bool IsEmpty(const Entry* current, const Entry* limit) { return current < limit && current->field_10 == 0; }

struct Table {
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    void* field_10;
    uint64_t field_18;
    Entry* entries;

    Entry* end() const
    {
        return entries ? entries + count : 0;
    }
};

// Calls a function on each occupied entry until it returns something other than one.
void BSTScatterTableBase_ForEachImpl_3(Table* table, void* context)
{
    Entry* current = 0;
    Entry* limit = 0;
    if (table->entries) {
        current = table->entries;
        limit = table->entries + table->count;
        while (IsEmpty(current, limit))
            ++current;
    }
    Entry* end = table->end();
    int result = 1;
    while (current != end && result == 1) {
        result = lambda_1605deb1_op_call(context, current, &current->field_08);
        do {
            ++current;
        } while (current < limit && current->field_10 == 0);
    }
}
}   // namespace f4m_141316b30

// @f4 0x141316bc0
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,BSTSmartPointer<`anonymous namespace'::CustomEventTargets,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefau   bstscattertable.h:1520
namespace f4m_141316bd0 {
// One entry of the array: a value plus the object it publishes.  src: reasoned name
struct Entry {
    unsigned char unknown00[0x10];
    void* object;  // +0x10
};

// The array the entries live in.  src: reasoned name
class EntryArray {
public:
    unsigned char unknown00[4];
    uint32_t count;    // +0x04
    unsigned char unknown08[0x18];
    Entry* entries;    // +0x20
};

// The object the entries are handed to; the target is its twentieth virtual
// function.  src: reasoned name
struct EntrySinkVtbl {
    void* pUnk00[0x14];                    // 0x00
    void* (*GetTarget)(void* apSink);      // 0xa0
};

struct EntrySink {
    EntrySinkVtbl* vtbl;  // +0x00
};

struct EntryVisitor {
    EntrySink* sink;  // +0x00
};

extern "C" void Internal_WritableStringTable_AddToStringTable(void* apTarget, Entry* apEntry);

// True while there is more of the array to scan and the entry is unset.
// src: reasoned name
inline bool EntryArray_MoreToSkip(Entry* apEntry, Entry* apEnd)
{
    return apEntry < apEnd && !apEntry->object;
}

// Hands every published entry to the visitor's current target.  src: reasoned name
void EntryArray_Publish(EntryArray* self, EntryVisitor* apVisitor)
{
    Entry* end = 0;
    Entry* it = 0;
    Entry* skipEnd = 0;
    if (self->entries)
    {
        it = self->entries;
        skipEnd = self->entries + self->count;
        while (EntryArray_MoreToSkip(it, skipEnd))
            ++it;
    }
    if (self->entries)
        end = self->entries + self->count;
    while (it != end)
    {
        Internal_WritableStringTable_AddToStringTable(apVisitor->sink->vtbl->GetTarget(apVisitor->sink), it);
        ++it;
        while (EntryArray_MoreToSkip(it, skipEnd))
            ++it;
    }
}
}   // namespace f4m_141316bd0

// @f4 0x141316c70
// BSTScatterTableBase<BSTScatterTableTraits<BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount>,BSTSmartPointer<GameScript::Internal::CustomEventRelay,BSTSmartPointerIntrusiveRefCount>,BS   bstscattertable.h:1520
namespace f4m_141316c80 {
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

namespace BSScript {
// A script object.  src: RTTI
class Object;
// The save and load interface of the script machine.  src: RTTI
class IVMSaveLoadInterface;
}

namespace GameScript {
namespace Internal {
// The relay of a custom script event.  src: RTTI
class CustomEventRelay {
public:
    // GameScript::Internal::CustomEventRelay::PreSave  // src: modding community (Buffout 4 PDB)
    void Internal_CustomEventRelay_PreSave(BSScript::IVMSaveLoadInterface& saveLoad);
};
}
}

// A hash table: script objects to custom event relays.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (capacity at +4,
// entries at +0x20; an empty entry has no next)
class RelayTable {
public:
    struct Entry {
        BSTSmartPointer<BSScript::Object> key;
        BSTSmartPointer<GameScript::Internal::CustomEventRelay> value;
        Entry* next;
    };

    // BSTScatterTableBase<...>::ForEachImpl<_lambda_72a093e9e23d85592e027e0a0107e4e1_>  // src: modding community (Buffout 4 PDB)
    template <class F>
    void BSTScatterTableBase_ForEachImpl_4(F& functor);

    uint32_t pad00;
    uint32_t capacity;
    uint8_t pad08[0x18];
    Entry* entries;
};

// _lambda_72a093e9e23d85592e027e0a0107e4e1_: gets each relay ready to save (its type has no name in C++).
struct PreSave72a093e9 {
    BSContainer::ForEachResult operator()(BSTSmartPointer<BSScript::Object>& object,
                                          BSTSmartPointer<GameScript::Internal::CustomEventRelay>& relay)
    {
        relay->Internal_CustomEventRelay_PreSave(saveLoad);
        return BSContainer::kContinue;
    }

    BSScript::IVMSaveLoadInterface& saveLoad;
};

// Calls the functor on each used entry until it says to stop.
template <>
void RelayTable::BSTScatterTableBase_ForEachImpl_4<PreSave72a093e9>(PreSave72a093e9& functor)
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
}   // namespace f4m_141316c80

// @f4 0x141316d10
// BSTScatterTableBase<BSTScatterTableTraits<BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount>,BSTSmartPointer<GameScript::Internal::CustomEventRelay,BSTSmartPointerIntrusiveRefCount>,BS   bstscattertable.h:1520
namespace f4m_141316d20 {
int lambda_a4d89a26_op_call(void* context, void* key, void* value);

struct Entry {
    uint64_t field_00;
    uint64_t field_08;
    void* field_10;
};

static bool IsEmpty(const Entry* current, const Entry* limit) { return current < limit && current->field_10 == 0; }

struct Table {
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    void* field_10;
    uint64_t field_18;
    Entry* entries;

    Entry* end() const
    {
        return entries ? entries + count : 0;
    }
};

// Calls a function on each occupied entry until it returns something other than one.
void BSTScatterTableBase_ForEachImpl_5(Table* table, void* context)
{
    Entry* current = 0;
    Entry* limit = 0;
    if (table->entries) {
        current = table->entries;
        limit = table->entries + table->count;
        while (IsEmpty(current, limit))
            ++current;
    }
    Entry* end = table->end();
    int result = 1;
    while (current != end && result == 1) {
        result = lambda_a4d89a26_op_call(context, current, &current->field_08);
        do {
            ++current;
        } while (current < limit && current->field_10 == 0);
    }
}
}   // namespace f4m_141316d20

// @f4 0x141316db0
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,BSTSmartPointer<`anonymous namespace'::CustomEventTargets,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefau   bstscattertable.h:1505
namespace f4m_141316dc0 {
int lambda_c1605bc3_op_call(void* context, void* key, void* value);

struct Entry {
    uint64_t field_00;
    uint64_t field_08;
    void* field_10;
};

static bool IsEmpty(const Entry* current, const Entry* limit) { return current < limit && current->field_10 == 0; }

struct Table {
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    void* field_10;
    uint64_t field_18;
    Entry* entries;

    Entry* end() const
    {
        return entries ? entries + count : 0;
    }
};

// Calls a function on each occupied entry until it returns something other than one.
void BSTScatterTableBase_ForEachImpl_6(Table* table, void* context)
{
    Entry* current = 0;
    Entry* limit = 0;
    if (table->entries) {
        current = table->entries;
        limit = table->entries + table->count;
        while (IsEmpty(current, limit))
            ++current;
    }
    Entry* end = table->end();
    int result = 1;
    while (current != end && result == 1) {
        result = lambda_c1605bc3_op_call(context, current, &current->field_08);
        do {
            ++current;
        } while (current < limit && current->field_10 == 0);
    }
}
}   // namespace f4m_141316dc0

// @f4 0x141316e50
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,BSTSmartPointer<`anonymous namespace'::CustomEventTargets,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefau   bstscattertable.h:1505
namespace f4m_141316e60 {
struct Entry_141316e60 {
    uint64_t key;
    uint8_t* val;
    Entry_141316e60* next;
};

struct Iter_141316e60 {
    Entry_141316e60* cur;
    Entry_141316e60* end;

    Iter_141316e60(Entry_141316e60* entries, uint32_t cap) : cur(0), end(0) {
        if (entries) {
            cur = entries;
            end = entries + cap;
            bool go = true;
            while (go) {
                if (cur >= end || cur->next) {
                    go = false;
                } else {
                    ++cur;
                }
            }
        }
    }

    void Advance() {
        do {
            ++cur;
        } while (cur < end && !cur->next);
    }
};

struct Table_141316e60 {
    uint32_t pad0;
    uint32_t cap;
    uint8_t pad1[0x18];
    Entry_141316e60* entries;

    Iter_141316e60 Begin() const {
        return Iter_141316e60(entries, cap);
    }

    Entry_141316e60* End() const {
        return entries ? entries + cap : 0;
    }
};

struct Visitor_141316e60 {
    void* a;
    void* b;
};
struct SubCtx_141316e60 {
    void* a;
    void* b;
    Entry_141316e60* entry;
};
extern "C" void __fastcall BSTScatterTableBase_ForEachImpl_2(void* target, SubCtx_141316e60** ppCtx);

// Iterates occupied hash-table entries and invokes the entry visitor.
// src: PC_PDB_2019 0x141316e60
void Traverse_141316e60(Table_141316e60* table, Visitor_141316e60* vis) {
    Iter_141316e60 it = table->Begin();
    Entry_141316e60* end = table->End();
    while (it.cur != end) {
        uint8_t* v = it.cur->val;
        if (v) {
            SubCtx_141316e60 ctx;
            ctx.a = vis->a;
            ctx.b = vis->b;
            ctx.entry = it.cur;
            SubCtx_141316e60* pCtx = &ctx;
            BSTScatterTableBase_ForEachImpl_2(v + 0x10, &pCtx);
        }
        it.Advance();
    }
}
}   // namespace f4m_141316e60

// @f4 0x141316f20
// BSTScatterTableBase<BSTScatterTableTraits<BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount>,BSTSmartPointer<GameScript::Internal::CustomEventRelay,BSTSmartPointerIntrusiveRefCount>,BS   bstscattertable.h:1505
namespace f4m_141316f30 {
int lambda_f2366b67_op_call(void* context, void* key, void* value);

struct Entry {
    uint64_t field_00;
    uint64_t field_08;
    void* field_10;
};

static bool IsEmpty(const Entry* current, const Entry* limit) { return current < limit && current->field_10 == 0; }

struct Table {
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    void* field_10;
    uint64_t field_18;
    Entry* entries;

    Entry* end() const
    {
        return entries ? entries + count : 0;
    }
};

// Calls a function on each occupied entry until it returns something other than one.
void BSTScatterTableBase_ForEachImpl_7(Table* table, void* context)
{
    Entry* current = 0;
    Entry* limit = 0;
    if (table->entries) {
        current = table->entries;
        limit = table->entries + table->count;
        while (IsEmpty(current, limit))
            ++current;
    }
    Entry* end = table->end();
    int result = 1;
    while (current != end && result == 1) {
        result = lambda_f2366b67_op_call(context, current, &current->field_08);
        do {
            ++current;
        } while (current < limit && current->field_10 == 0);
    }
}
}   // namespace f4m_141316f30

// @f4 0x141316fc0
// BSTScatterTableBase<BSTScatterTableTraits<BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount>,BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount>,BSTSetKeyValuePolicy,BST   bstscattertable.h:1505
namespace f4m_141316fd0 {
struct Slot {
    void* key;
    void* next;
};

struct SlotTable {
    uint32_t field_0;
    uint32_t count;
    uint8_t field_8[0x18];
    Slot* slots;
};

static bool IsEmptySlot(const Slot* current, const Slot* limit) { return current < limit && current->next == 0; }

struct SlotIterator {
    Slot* current;
    Slot* limit;

    explicit SlotIterator(const SlotTable* table)
    {
        current = 0;
        limit = 0;
        if (table->slots) {
            current = table->slots;
            limit = table->slots + table->count;
            while (IsEmptySlot(current, limit))
                ++current;
        }
    }

    void advance()
    {
        do {
            ++current;
        } while (current < limit && current->next == 0);
    }
};

extern int lambda_2e810bba_op_call(void* context, Slot* slot);

// Calls a function on each occupied slot of a table until one returns something other than 1.
void BSTScatterTableBase_ForEachImpl_8(SlotTable* table, void** context)
{
    SlotIterator iterator(table);
    Slot* end = 0;
    if (table->slots) {
        end = table->slots + table->count;
    }
    int result = 1;
    for (; iterator.current != end && result == 1; iterator.advance()) {
        result = lambda_2e810bba_op_call(*context, iterator.current);
    }
}
}   // namespace f4m_141316fd0

// @f4 0x141317060
// BSTScatterTableBase<BSTScatterTableTraits<BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount>,BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount>,BSTSetKeyValuePolicy,BST   bstscattertable.h:1505
namespace f4m_141317110 {
// src: PC_PDB_2019 0x141317110

extern "C" char DAT_142d8f6c8[];

struct Entry { void* value; void* key; };
struct Table { char pad0[4]; unsigned int count; char pad1[0x18]; Entry* pTable; };
static_assert(sizeof(Table) == 40, "layout");
struct Lam { void* first; void* logger; void* second; };
struct Functor { Lam* p; };
struct Capture { void* first; void* second; Entry* entry; };
struct Msg { void* vtable; Capture* capture; void* text; };

void BSScript_ICachedErrorMessage_ctor(void* msg);
void BSScript_ICachedErrorMessage_dtor(void* msg);
void BSFixedString_ctor_2(void* text);
void BSFixedString_dtor(void* text);
void BSScript_ErrorLogger_PostCachedError(void* logger, void* msg, bool sev);

void BSTScatterTableBase_ForEachImpl_2(Table* table, Functor const& aFunctor)
{
    Entry* entries = table->pTable;
    Entry* end = 0;
    Entry* it = end;
    Entry* fence = end;
    if (entries)
    {
        it = entries;
        fence = entries + table->count;
        bool stop = false;
        while (!stop) {
            if (it >= fence) stop = true;
            else if (it->key) stop = true;
            else ++it;
        }
    }
    if (table->pTable)
        end = table->pTable + table->count;
    if (it == end)
        return;

    void* vtable = DAT_142d8f6c8;
    for (;;)
    {
        Lam* lam = aFunctor.p;
        if (it->value)
        {
            Capture cap;
            cap.entry = it;
            cap.first = lam->first;
            cap.second = lam->second;
            void* logger = lam->logger;

            Msg msg;
            BSScript_ICachedErrorMessage_ctor(&msg);
            msg.capture = &cap;
            msg.vtable = vtable;

            BSFixedString_ctor_2(&msg.text);
            BSScript_ErrorLogger_PostCachedError(logger, &msg, false);
            BSFixedString_dtor(&msg.text);
            BSScript_ICachedErrorMessage_dtor(&msg);
        }
        do { ++it; if (it >= fence) break; if (it->key) break; } while (it < fence);
        if (it == end)
            return;
    }
}
}   // namespace f4m_141317110

// @f4 0x141317180
// BSTScatterTableBase<BSTScatterTableTraits<BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount>,BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount>,BSTSetKeyValuePolicy,BST   bstscattertable.h:1505
namespace f4m_141317070 {
struct Slot {
    void* key;
    void* next;
};

struct SlotTable {
    uint32_t field_0;
    uint32_t count;
    uint8_t field_8[0x18];
    Slot* slots;
};

static bool IsEmptySlot(const Slot* current, const Slot* limit) { return current < limit && current->next == 0; }

struct SlotIterator {
    Slot* current;
    Slot* limit;

    explicit SlotIterator(const SlotTable* table)
    {
        current = 0;
        limit = 0;
        if (table->slots) {
            current = table->slots;
            limit = table->slots + table->count;
            while (IsEmptySlot(current, limit))
                ++current;
        }
    }

    void advance()
    {
        do {
            ++current;
        } while (current < limit && current->next == 0);
    }
};

extern int lambda_b16fa452_op_call(void* context, Slot* slot);

// Calls a function on each occupied slot of a table until one returns something other than 1.
void BSTScatterTableBase_ForEachImpl_9(SlotTable* table, void** context)
{
    SlotIterator iterator(table);
    Slot* end = 0;
    if (table->slots) {
        end = table->slots + table->count;
    }
    int result = 1;
    for (; iterator.current != end && result == 1; iterator.advance()) {
        result = lambda_b16fa452_op_call(*context, iterator.current);
    }
}
}   // namespace f4m_141317070

// @f4 0x141317220
// BSTScatterTableBase<BSTScatterTableTraits<BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount>,BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount>,BSTSetKeyValuePolicy,BST   bstscattertable.h:1520
namespace f4m_141317230 {
struct Slot {
    void* key;
    void* next;
};

struct SlotTable {
    uint32_t field_0;
    uint32_t count;
    uint8_t field_8[0x18];
    Slot* slots;
};

static bool IsEmptySlot(const Slot* current, const Slot* limit) { return current < limit && current->next == 0; }

struct SlotIterator {
    Slot* current;
    Slot* limit;

    explicit SlotIterator(const SlotTable* table)
    {
        current = 0;
        limit = 0;
        if (table->slots) {
            current = table->slots;
            limit = table->slots + table->count;
            while (IsEmptySlot(current, limit))
                ++current;
        }
    }

    void advance()
    {
        do {
            ++current;
        } while (current < limit && current->next == 0);
    }
};

extern int lambda_28cbda7f_op_call(void* context, Slot* slot);

// Calls a function on each occupied slot of a table until one returns something other than 1.
void BSTScatterTableBase_ForEachImpl_10(SlotTable* table, void** context)
{
    SlotIterator iterator(table);
    Slot* end = 0;
    if (table->slots) {
        end = table->slots + table->count;
    }
    int result = 1;
    for (; iterator.current != end && result == 1; iterator.advance()) {
        result = lambda_28cbda7f_op_call(*context, iterator.current);
    }
}
}   // namespace f4m_141317230

// @f4 0x1413172c0
// BSTScatterTableKernel<BSTScatterTableTraits<BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount>,BSTSmartPointer<GameScript::Internal::CustomEventRelay,BSTSmartPointerIntrusiveRefCount>,   bstscattertable.h:342
namespace f4m_1413172d0 {
struct ChainNode {
    uint64_t key;
    void* value;
    ChainNode* next;
};

struct ChainTable {
    uint32_t field_00;
    uint32_t bucket_count;
    uint64_t field_08;
    ChainNode* end_marker;
};

void BSTSmartPointer_op_assign(void* context, void* value);

// Looks up a key in a chained hash table; when the key is found, passes its stored value on.
bool BSTScatterTableKernel_GetAt(ChainTable* table, ChainNode* buckets, uint32_t hash, const uint64_t* key, void* context) {
    ChainNode* found = 0;
    if (buckets != 0) {
        ChainNode* node = &buckets[(table->bucket_count - 1) & hash];
        if (node != 0 && node->next != 0) {
            do {
                if (node->key == *key) {
                    found = node;
                    break;
                }
                node = node->next;
            } while (node != 0 && node != table->end_marker);
        }
    }
    bool ok = found != 0;
    if (ok) {
        BSTSmartPointer_op_assign(context, &found->value);
    }
    return ok;
}
}   // namespace f4m_1413172d0

// @f4 0x141317330
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,BSTSmartPointer<`anonymous namespace'::CustomEventTargets,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDef   bstscattertable.h:342
namespace f4m_141317340 {
struct RegistryRecord;
struct RegistryKey;

struct RecordPtr
{
    RegistryRecord* value;
};

void BSTSmartPointer_op_assign_2(RecordPtr* destination, const RecordPtr* source);

struct RegistryEntry
{
    const RegistryKey* key;
    RecordPtr record;
    RegistryEntry* next;
};

struct RegistryTable
{
    uint32_t size;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeHint;
    RegistryEntry* endOfChain;

    RegistryEntry* Find(RegistryEntry* entries, uint32_t hash, const RegistryKey* const& key) const
    {
        RegistryEntry* found = 0;
        if (entries)
        {
            size_t bucket = static_cast<size_t>(capacity - 1) & static_cast<size_t>(hash);
            RegistryEntry* entry = &entries[bucket];
            if (entry && entry->next)
            {
                const RegistryKey* match = key;
                do
                {
                    if (entry->key == match)
                    {
                        found = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != endOfChain);
            }
        }
        return found;
    }

    bool BSTScatterTableKernel_GetAt_2(RegistryEntry* entries, uint32_t hash, const RegistryKey* const& key, RecordPtr* result) const;
};

bool RegistryTable::BSTScatterTableKernel_GetAt_2(RegistryEntry* entries, uint32_t hash, const RegistryKey* const& key, RecordPtr* result) const
{
    RegistryEntry* entry = Find(entries, hash, key);
    bool found = entry != 0;
    if (found)
        BSTSmartPointer_op_assign_2(result, &entry->record);
    return found;
}
}   // namespace f4m_141317340

// @f4 0x1413173a0
// BSTScatterTableBase<BSTScatterTableTraits<BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount>,BSTSmartPointer<GameScript::Internal::CustomEventRelay,BSTSmartPointerIntrusiveRefCount>,BS   bstscattertable.h:962
namespace f4m_1413173b0 {
struct Slot {
    void* field_00;
    void* field_08;
    void* field_10;
};

struct Container {
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    void* field_10;
    void* field_18;
    Slot* data;
};

extern int DAT_1438cce00;
extern char DAT_1438cc980;
void BSTScatterTableDefaultKVStorage_dtor(Slot* slot);
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, int flags);

// Runs a callback over each occupied slot, optionally frees the storage, then syncs the counters.
void BSTScatterTableBase_KillTable_2(Container* container, void (*callback)(Slot*, void**), bool release)
{
    Slot* slot = container->data;
    if (slot) {
        uint32_t remaining = container->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (slot->field_10) {
                    callback(slot, &slot->field_08);
                    slot->field_10 = 0;
                    BSTScatterTableDefaultKVStorage_dtor(slot);
                }
                ++slot;
            } while (remaining != 0);
        }
        if (release) {
            void* memory = container->data;
            if (DAT_1438cce00 != 2)
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            MemoryManager_Deallocate(&DAT_1438cc980, memory, 0);
            container->count = 0;
            container->data = 0;
        }
    } else {
        container->count = 0;
    }
    container->field_08 = container->count;
    container->field_0c = container->count;
}
}   // namespace f4m_1413173b0

// @f4 0x141317460
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,BSTSmartPointer<`anonymous namespace'::CustomEventTargets,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefau   bstscattertable.h:962
namespace f4m_141317470 {
// Generic shapes for a table of named, reference-counted entries.
struct BSFixedString {
    uint64_t handle;
    ~BSFixedString();
};

struct RefTarget {
    uint32_t refCount;
    uint32_t field_04;
    uint64_t field_08;
    uint64_t field_10;
};

struct TableEntry {
    BSFixedString name;
    RefTarget* value;
    uint64_t flag;
};

struct EntryTable {
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    uint64_t field_10;
    uint64_t field_18;
    TableEntry* entries;
};

typedef void (*EntryCallback)(TableEntry* entry, RefTarget** value);

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* guard);
extern void BSTScatterTableBase_KillTable_3(void* object, void (*handler)(), bool flag);
extern void BSTScatterTableKernel_NoOpFunctor_3();

inline void ReleaseStorage(void* memory)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    DAT_1438cc980.Deallocate(memory, false);
}

void BSTScatterTableBase_KillTable(EntryTable* table, EntryCallback callback, bool freeStorage)
{
    TableEntry* entries = table->entries;
    if (entries) {
        uint32_t remaining = table->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (entries->flag != 0) {
                    callback(entries, &entries->value);
                    RefTarget* value = entries->value;
                    entries->flag = 0;
                    if (value) {
                        if (_InterlockedDecrement(reinterpret_cast<long*>(&value->refCount)) == 0) {
                            BSTScatterTableBase_KillTable_3(&value->field_10, BSTScatterTableKernel_NoOpFunctor_3, true);
                            ReleaseStorage(value);
                        }
                    }
                    entries->name.~BSFixedString();
                }
                ++entries;
            } while (remaining != 0);
        }
        if (freeStorage) {
            ReleaseStorage(table->entries);
            table->count = 0;
            table->entries = 0;
        }
    } else {
        table->count = 0;
    }
    table->field_08 = table->count;
    table->field_0c = table->count;
}
}   // namespace f4m_141317470

// @f4 0x141317590
// BSScript::ErrorLogger::PostError<<lambda_28503d173863320e3c63523caa8eb16b> >   bsscripterrorlogger.h:236
namespace f4m_1413175a0 {
extern char DAT_142d8f710;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSScript_ICachedErrorMessage_dtor(void* object);
void BSFixedString_ctor_2(void* object);
void BSFixedString_dtor(void* object);
void BSScript_ErrorLogger_PostCachedError(void* logger, void* message, uint32_t severity);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void BSScript_ErrorLogger_PostError(void* logger, void* lambda, uint32_t severity)
{
    CachedErrorMessageImpl message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &DAT_142d8f710;
    message.lambda = lambda;
    BSFixedString_ctor_2(&message.cachedMessage);
    BSScript_ErrorLogger_PostCachedError(logger, &message, severity);
    BSFixedString_dtor(&message.cachedMessage);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace f4m_1413175a0

// @f4 0x141317610
// BSScript::ErrorLogger::PostError<<lambda_56f6ce5baae90c7f4167387cdf1e73fb> >   bsscripterrorlogger.h:236
namespace f4m_141317620 {
extern char DAT_142d8f728;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSScript_ICachedErrorMessage_dtor(void* object);
void BSFixedString_ctor_2(void* object);
void BSFixedString_dtor(void* object);
void BSScript_ErrorLogger_PostCachedError(void* logger, void* message, uint32_t severity);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void BSScript_ErrorLogger_PostError_2(void* logger, void* lambda, uint32_t severity)
{
    CachedErrorMessageImpl message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &DAT_142d8f728;
    message.lambda = lambda;
    BSFixedString_ctor_2(&message.cachedMessage);
    BSScript_ErrorLogger_PostCachedError(logger, &message, severity);
    BSFixedString_dtor(&message.cachedMessage);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace f4m_141317620

// @f4 0x141317690
// BSScript::ErrorLogger::PostError<<lambda_68ae5d28c34207d14300f222945ceb13> >   bsscripterrorlogger.h:236
namespace f4m_1413176a0 {
extern char DAT_142d8f6c8;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSScript_ICachedErrorMessage_dtor(void* object);
void BSFixedString_ctor_2(void* object);
void BSFixedString_dtor(void* object);
void BSScript_ErrorLogger_PostCachedError(void* logger, void* message, uint32_t severity);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void BSScript_ErrorLogger_PostError_3(void* logger, void* lambda, uint32_t severity)
{
    CachedErrorMessageImpl message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &DAT_142d8f6c8;
    message.lambda = lambda;
    BSFixedString_ctor_2(&message.cachedMessage);
    BSScript_ErrorLogger_PostCachedError(logger, &message, severity);
    BSFixedString_dtor(&message.cachedMessage);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace f4m_1413176a0

// @f4 0x141317710
// BSScript::ErrorLogger::PostError<<lambda_b5d608a1a9e396817ca6c52ee888439f> >   bsscripterrorlogger.h:236
namespace f4m_141317720 {
extern char DAT_142d8f6e0;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSScript_ICachedErrorMessage_dtor(void* object);
void BSFixedString_ctor_2(void* object);
void BSFixedString_dtor(void* object);
void BSScript_ErrorLogger_PostCachedError(void* logger, void* message, uint32_t severity);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void BSScript_ErrorLogger_PostError_4(void* logger, void* lambda, uint32_t severity)
{
    CachedErrorMessageImpl message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &DAT_142d8f6e0;
    message.lambda = lambda;
    BSFixedString_ctor_2(&message.cachedMessage);
    BSScript_ErrorLogger_PostCachedError(logger, &message, severity);
    BSFixedString_dtor(&message.cachedMessage);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace f4m_141317720

// @f4 0x141317790
// BSScript::IVirtualMachine::PostErrorToLogger<char const [49]>   bsscriptivirtualmachine.h:537
namespace f4m_1413177a0 {
struct StringHandle {
    void* field_0;
};
struct MessageObject {
    void* vtable;
    char* text;
    StringHandle name;
};
// The receiving object: Report is virtual slot 0x3d.
class Target {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot0A();
    virtual void Slot0B();
    virtual void Slot0C();
    virtual void Slot0D();
    virtual void Slot0E();
    virtual void Slot0F();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot1A();
    virtual void Slot1B();
    virtual void Slot1C();
    virtual void Slot1D();
    virtual void Slot1E();
    virtual void Slot1F();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual void Slot29();
    virtual void Slot2A();
    virtual void Slot2B();
    virtual void Slot2C();
    virtual void Slot2D();
    virtual void Slot2E();
    virtual void Slot2F();
    virtual void Slot30();
    virtual void Slot31();
    virtual void Slot32();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void Slot37();
    virtual void Slot38();
    virtual void Slot39();
    virtual void Slot3A();
    virtual void Slot3B();
    virtual void Slot3C();
    virtual void Report(MessageObject* message, uint32_t flags);
};

extern char DAT_142d8dce0;
void BSScript_ICachedErrorMessage_ctor(MessageObject* object);
void BSFixedString_ctor_2(StringHandle* handle);
void BSFixedString_dtor(StringHandle* handle);
void BSScript_ICachedErrorMessage_dtor(MessageObject* object);

// Builds a temporary message object around the text, passes it to the target, then releases it.
void BSScript_IVirtualMachine_PostErrorToLogger(Target* target, char* text, uint32_t flags)
{
    MessageObject message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &DAT_142d8dce0;
    message.text = text;
    BSFixedString_ctor_2(&message.name);
    target->Report(&message, flags);
    BSFixedString_dtor(&message.name);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace f4m_1413177a0

// @f4 0x141317810
// BSScript::IVirtualMachine::PostErrorToLogger<<lambda_a57a479d66a0a79461bdfe3100fb0f41> >   bsscriptivirtualmachine.h:537
namespace f4m_141317820 {
struct StringHandle {
    void* field_0;
};
struct MessageObject {
    void* vtable;
    char* text;
    StringHandle name;
};
// The receiving object: Report is virtual slot 0x3d.
class Target {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot0A();
    virtual void Slot0B();
    virtual void Slot0C();
    virtual void Slot0D();
    virtual void Slot0E();
    virtual void Slot0F();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot1A();
    virtual void Slot1B();
    virtual void Slot1C();
    virtual void Slot1D();
    virtual void Slot1E();
    virtual void Slot1F();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual void Slot29();
    virtual void Slot2A();
    virtual void Slot2B();
    virtual void Slot2C();
    virtual void Slot2D();
    virtual void Slot2E();
    virtual void Slot2F();
    virtual void Slot30();
    virtual void Slot31();
    virtual void Slot32();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void Slot37();
    virtual void Slot38();
    virtual void Slot39();
    virtual void Slot3A();
    virtual void Slot3B();
    virtual void Slot3C();
    virtual void Report(MessageObject* message, uint32_t flags);
};

extern char DAT_142d8f6b0;
void BSScript_ICachedErrorMessage_ctor(MessageObject* object);
void BSFixedString_ctor_2(StringHandle* handle);
void BSFixedString_dtor(StringHandle* handle);
void BSScript_ICachedErrorMessage_dtor(MessageObject* object);

// Builds a temporary message object around the text, passes it to the target, then releases it.
void BSScript_IVirtualMachine_PostErrorToLogger_2(Target* target, char* text, uint32_t flags)
{
    MessageObject message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &DAT_142d8f6b0;
    message.text = text;
    BSFixedString_ctor_2(&message.name);
    target->Report(&message, flags);
    BSFixedString_dtor(&message.name);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace f4m_141317820

// @f4 0x141317890
// BSScript::IVirtualMachine::PostErrorToLogger<<lambda_ba104fb8977a947bd5e22f90ef7accb2> >   bsscriptivirtualmachine.h:537
namespace f4m_1413178a0 {
struct StringHandle {
    void* field_0;
};
struct MessageObject {
    void* vtable;
    char* text;
    StringHandle name;
};
// The receiving object: Report is virtual slot 0x3d.
class Target {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot0A();
    virtual void Slot0B();
    virtual void Slot0C();
    virtual void Slot0D();
    virtual void Slot0E();
    virtual void Slot0F();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot1A();
    virtual void Slot1B();
    virtual void Slot1C();
    virtual void Slot1D();
    virtual void Slot1E();
    virtual void Slot1F();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual void Slot29();
    virtual void Slot2A();
    virtual void Slot2B();
    virtual void Slot2C();
    virtual void Slot2D();
    virtual void Slot2E();
    virtual void Slot2F();
    virtual void Slot30();
    virtual void Slot31();
    virtual void Slot32();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void Slot37();
    virtual void Slot38();
    virtual void Slot39();
    virtual void Slot3A();
    virtual void Slot3B();
    virtual void Slot3C();
    virtual void Report(MessageObject* message, uint32_t flags);
};

extern char DAT_142d8f6f8;
void BSScript_ICachedErrorMessage_ctor(MessageObject* object);
void BSFixedString_ctor_2(StringHandle* handle);
void BSFixedString_dtor(StringHandle* handle);
void BSScript_ICachedErrorMessage_dtor(MessageObject* object);

// Builds a temporary message object around the text, passes it to the target, then releases it.
void BSScript_IVirtualMachine_PostErrorToLogger_3(Target* target, char* text, uint32_t flags)
{
    MessageObject message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &DAT_142d8f6f8;
    message.text = text;
    BSFixedString_ctor_2(&message.name);
    target->Report(&message, flags);
    BSFixedString_dtor(&message.name);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace f4m_1413178a0

// @f4 0x141317ac0
// BSTScatterTableKernel<BSTScatterTableTraits<BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount>,BSTSmartPointer<GameScript::Internal::CustomEventRelay,BSTSmartPointerIntrusiveRefCount>,   bstscattertable.h:438
namespace f4m_141317ad0 {
struct KeyObj_141317ad0 { uint64_t unk00; };
extern "C" void BSScript_Object_IncRef(KeyObj_141317ad0* obj);

struct KeyPtr_141317ad0 {
    KeyObj_141317ad0* ptr;
    __forceinline KeyPtr_141317ad0(const KeyPtr_141317ad0& other) : ptr(other.ptr) {
        if (other.ptr) {
            BSScript_Object_IncRef(other.ptr);
        }
    }
};

struct RefObj_141317ad0 { volatile long refCount; };

struct SmartPtr_141317ad0 {
    RefObj_141317ad0* ptr;
    __forceinline SmartPtr_141317ad0(const SmartPtr_141317ad0& other) : ptr(other.ptr) {
        if (other.ptr) {
            _InterlockedIncrement(&other.ptr->refCount);
        }
    }
};

extern "C" void BSTSmartPointer_op_assign(SmartPtr_141317ad0* dst, const SmartPtr_141317ad0* src);

struct ScatterEntry_141317ad0;
extern "C" void BSTScatterTableKernel_ConstructEntry(ScatterEntry_141317ad0* dst, ScatterEntry_141317ad0* next, const KeyPtr_141317ad0* key, const SmartPtr_141317ad0* value);

struct ScatterEntry_141317ad0 {
    KeyPtr_141317ad0 key;
    SmartPtr_141317ad0 value;
    ScatterEntry_141317ad0* next;

    __forceinline ScatterEntry_141317ad0(ScatterEntry_141317ad0* nextEntry, const KeyPtr_141317ad0& newKey, const SmartPtr_141317ad0& newValue)
        : key(newKey), value(newValue), next(nextEntry) {}
};

struct ScatterTable_141317ad0;
extern ScatterEntry_141317ad0* BSTScatterTableKernel_GetNewEntry(ScatterTable_141317ad0* table, ScatterEntry_141317ad0* entries);
extern void BSCRC32_GenerateCRC(uint32_t* outHash, KeyObj_141317ad0* key, uint32_t seed);

struct ScatterTable_141317ad0 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_141317ad0* sentinel;
    bool SetAt(ScatterEntry_141317ad0* entries, uint32_t hash, const KeyPtr_141317ad0* key, const SmartPtr_141317ad0* value);
};

// src: PC_PDB_2019 0x141317ad0
bool ScatterTable_141317ad0::SetAt(ScatterEntry_141317ad0* entries, uint32_t hash, const KeyPtr_141317ad0* key, const SmartPtr_141317ad0* value) {
    bool result = false;
    if (entries) {
        ScatterEntry_141317ad0* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry_141317ad0(sentinel, *key, *value);
            --freeCount;
            result = true;
        } else {
            ScatterEntry_141317ad0* cur = entry;
            do {
                if (cur->key.ptr == key->ptr) {
                    BSTSmartPointer_op_assign(&cur->value, value);
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);
            if (!result) {
                ScatterEntry_141317ad0* freeEntry = BSTScatterTableKernel_GetNewEntry(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC(&existingHash, entry->key.ptr, 0);
                    ScatterEntry_141317ad0* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        BSTScatterTableKernel_ConstructEntry(freeEntry, entry->next, key, value);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry_141317ad0), entry, sizeof(ScatterEntry_141317ad0));
                        home->next = freeEntry;
                        BSTScatterTableKernel_ConstructEntry(entry, sentinel, key, value);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_141317ad0

// @f4 0x141317c40
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,BSTSmartPointer<`anonymous namespace'::CustomEventTargets,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDef   bstscattertable.h:438
namespace f4m_141317c50 {
struct FixedStr_141317c50 {
    void* pData;
};

struct RefObj_141317c50 {
    volatile long refCount;
};

struct SmartPtr_141317c50 {
    RefObj_141317c50* ptr;
    __forceinline SmartPtr_141317c50(const SmartPtr_141317c50& other) : ptr(other.ptr) {
        if (other.ptr) {
            _InterlockedIncrement(&other.ptr->refCount);
        }
    }
};

extern "C" {
void BSFixedString_ctor_3(FixedStr_141317c50* dst, const FixedStr_141317c50* src);
void BSTSmartPointer_op_assign_2(SmartPtr_141317c50* dst, const SmartPtr_141317c50* src);
}

struct ScatterEntry_141317c50;
extern "C" void BSTScatterTableKernel_ConstructEntry_2(ScatterEntry_141317c50* dst, ScatterEntry_141317c50* next, const FixedStr_141317c50* key, const SmartPtr_141317c50* value);

struct ScatterEntry_141317c50 {
    FixedStr_141317c50 key;
    SmartPtr_141317c50 value;
    ScatterEntry_141317c50* next;

    __forceinline ScatterEntry_141317c50(ScatterEntry_141317c50* nextEntry, const FixedStr_141317c50& newKey, const SmartPtr_141317c50& newValue)
        : value(newValue) {
        BSFixedString_ctor_3(&key, &newKey);
        next = nextEntry;
    }
};

struct FixedStrWrap_141317c50 {
    void* pData;
    __forceinline FixedStrWrap_141317c50(const FixedStrWrap_141317c50& o) {
        BSFixedString_ctor_3((FixedStr_141317c50*)this, (const FixedStr_141317c50*)&o);
    }
};

struct ScatterEntryB_141317c50 {
    FixedStrWrap_141317c50 key;
    SmartPtr_141317c50 value;
    ScatterEntryB_141317c50* next;

    __forceinline ScatterEntryB_141317c50(ScatterEntryB_141317c50* nextEntry, const FixedStrWrap_141317c50& newKey, const SmartPtr_141317c50& newValue)
        : key(newKey), value(newValue), next(nextEntry) {}
};

struct ScatterTable_141317c50;
extern ScatterEntryB_141317c50* BSTScatterTableKernel_GetNewEntry_2(ScatterTable_141317c50* table, ScatterEntryB_141317c50* entries);
extern void BSCRC32_GenerateCRC(uint32_t* outHash, void* key, uint32_t seed);

struct ScatterTable_141317c50 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntryB_141317c50* sentinel;
    bool SetAt(ScatterEntryB_141317c50* entries, uint32_t hash, const FixedStrWrap_141317c50* key, const SmartPtr_141317c50* value);
};

// src: PC_PDB_2019 0x141317c50
bool ScatterTable_141317c50::SetAt(ScatterEntryB_141317c50* entries, uint32_t hash, const FixedStrWrap_141317c50* key, const SmartPtr_141317c50* value) {
    bool result = false;
    if (entries) {
        ScatterEntryB_141317c50* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntryB_141317c50(sentinel, *key, *value);
            --freeCount;
            result = true;
        } else {
            ScatterEntryB_141317c50* cur = entry;
            do {
                if (cur->key.pData == key->pData) {
                    BSTSmartPointer_op_assign_2(&cur->value, value);
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);
            if (!result) {
                ScatterEntryB_141317c50* freeEntry = BSTScatterTableKernel_GetNewEntry_2(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC(&existingHash, entry->key.pData, 0);
                    ScatterEntryB_141317c50* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        BSTScatterTableKernel_ConstructEntry_2((ScatterEntry_141317c50*)freeEntry, (ScatterEntry_141317c50*)entry->next, (const FixedStr_141317c50*)key, value);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntryB_141317c50), entry, sizeof(ScatterEntryB_141317c50));
                        home->next = freeEntry;
                        BSTScatterTableKernel_ConstructEntry_2((ScatterEntry_141317c50*)entry, (ScatterEntry_141317c50*)sentinel, (const FixedStr_141317c50*)key, value);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_141317c50

// @f4 0x141317dc0
// BSTScatterTableBase<BSTScatterTableTraits<BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount>,BSTSmartPointer<GameScript::Internal::CustomEventRelay,BSTSmartPointerIntrusiveRefCount>,BS   bstscattertable.h:1058
namespace f4m_141317dd0 {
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
}   // namespace f4m_141317dd0

// @f4 0x141317e50
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,BSTSmartPointer<`anonymous namespace'::CustomEventTargets,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefau   bstscattertable.h:1058
namespace f4m_141317e60 {
struct ScatterTable {
    uint64_t state;
    uint64_t count;
    uint64_t capacity;
    uint64_t flags;
    void* entries;
};

void BSTScatterTableBase_Rehash_2(ScatterTable* table);
void BSCRC32_GenerateCRC(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt_2(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl_2(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_2(table, table->entries, keyHash, key, value, extra)) {
        BSTScatterTableBase_Rehash_2(table);
    }
}
}   // namespace f4m_141317e60

// @f4 0x1413180e0
// BSTDefaultScatterTable<BSFixedString,BSTSmartPointer<`anonymous namespace'::CustomEventTargets,BSTSmartPointerIntrusiveRefCount> >::BSTDefaultScatterTable<BSFixedString,BSTSmartPointer<`anonymous name   bstscattertable.h:1679
namespace f4m_1413180f0 {
void BSTScatterTableBase_ctor(void* apThis);

void* BSTDefaultScatterTable_ctor(void* apThis)
{
	BSTScatterTableBase_ctor(apThis);
	return apThis;
}
}   // namespace f4m_1413180f0

// @f4 0x141318140
// BSTHashMap<BSFixedString,BSTSmartPointer<`anonymous namespace'::CustomEventTargets,BSTSmartPointerIntrusiveRefCount>,BSTDefaultScatterTable>::BSTHashMap<BSFixedString,BSTSmartPointer<`anonymous namesp   bsthashmap.h:455
namespace f4m_141318150 {
void BSTScatterTableBase_ctor(void*);

void* BSTHashMap_ctor(void* apArg1)
{
    void* ptr = reinterpret_cast<uint8_t*>(apArg1) + 8;
    BSTScatterTableBase_ctor(ptr);
    return apArg1;
}
}   // namespace f4m_141318150

// @f4 0x1413181a0
// BSTHashMapBase<BSTHashMapTraits<BSFixedString,BSTSmartPointer<`anonymous namespace'::CustomEventTargets,BSTSmartPointerIntrusiveRefCount>,BSTDefaultScatterTable<BSFixedString,BSTSmartPointer<`anonymou   bsthashmap.h:153
namespace f4m_1413181b0 {
void BSTScatterTableBase_ctor(void*);

void* BSTHashMapBase_ctor(void* apArg1)
{
    void* ptr = reinterpret_cast<uint8_t*>(apArg1) + 8;
    BSTScatterTableBase_ctor(ptr);
    return apArg1;
}
}   // namespace f4m_1413181b0

// @f4 0x1413181e0
// BSTScatterTable<BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount>,BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount>,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPol   bstscattertable.h:1593
namespace f4m_1413181f0 {
void BSTScatterTableBase_ctor_2(void* apThis);

void* BSTScatterTable_ctor(void* apThis)
{
	BSTScatterTableBase_ctor_2(apThis);
	return apThis;
}
}   // namespace f4m_1413181f0

// @f4 0x141318220
// BSTScatterTable<BSFixedString,BSTSmartPointer<`anonymous namespace'::CustomEventTargets,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy,BSTScatterTab   bstscattertable.h:1593
namespace f4m_141318230 {
void BSTScatterTableBase_ctor(void* apThis);

void* BSTScatterTable_ctor_2(void* apThis)
{
	BSTScatterTableBase_ctor(apThis);
	return apThis;
}
}   // namespace f4m_141318230

// @f4 0x141318260
// BSTScatterTableBase<BSTScatterTableTraits<BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount>,BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount>,BSTSetKeyValuePolicy,BST   bstscattertable.h:1012
namespace f4m_141318270 {
extern "C" {
extern int32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern uint8_t DAT_14380b50c[];
void MemoryManager_UpdateInitState(void* allocator, void* state);
void* MemoryManager_Allocate(void* allocator, size_t bytes, uint32_t a3, uint32_t a4);
}

// A two-word slot in the backing store; its link field is cleared on construction.
struct ArraySlot {
    void* value;
    void* link;
};

struct ArrayContainer {
    uint32_t reserved0;   // 0x00
    uint32_t capacity;    // 0x04
    uint32_t count;       // 0x08
    uint32_t limit;       // 0x0c
    void* emptyData;      // 0x10
    uint8_t pad[0x08];    // 0x18
    void* storage;        // 0x20
};

static_assert(offsetof(ArrayContainer, storage) == 0x20, "layout");

// Clears the link field of every slot in a freshly allocated block.
static void clearSlots(ArraySlot* slot, uint32_t n)
{
    while (n--) {
        slot->link = nullptr;
        ++slot;
    }
}

ArrayContainer* BSTScatterTableBase_ctor_2(ArrayContainer* self, uint32_t count)
{
    uint32_t cap;
    if (count != 0) {
        cap = 1;
        uint32_t bit = 31;
        while (cap < count && bit--)
            cap <<= 1;
    } else {
        cap = 0;
    }

    self->capacity = cap;
    self->count = cap;
    self->limit = cap;
    self->emptyData = DAT_14380b50c;

    void* storage;
    if (count != 0) {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        storage = MemoryManager_Allocate(&DAT_1438cc980, static_cast<size_t>(cap) * 16, 0, 0);
    } else {
        storage = nullptr;
    }
    self->storage = storage;

    if (count != 0 && storage != nullptr) {
        uint32_t n = self->capacity;
        if (n != 0)
            clearSlots(static_cast<ArraySlot*>(storage), n);
    }
    return self;
}
}   // namespace f4m_141318270

// @f4 0x141318360
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,BSTSmartPointer<`anonymous namespace'::CustomEventTargets,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefau   bstscattertable.h:1012
namespace f4m_141318370 {
extern char DAT_14380db24;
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
    table->field_10 = &DAT_14380db24;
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
}   // namespace f4m_141318370

// @f4 0x141318460
// BSTScatterTableDefaultKVStorage<BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount>,BSTSmartPointer<GameScript::Internal::CustomEventRelay,BSTSmartPointerIntrusiveRefCount> >::BSTScatte   bstscattertable.h:1611
namespace f4m_141318470 {
extern "C" void BSScript_Object_IncRef(void* ptr);

struct RefCounted_1412fde60 {
    volatile long refCount;
};

struct Result_1412fde60 {
    void* ptr0;
    RefCounted_1412fde60* ptr8;
};

extern "C" Result_1412fde60* BSTScatterTableDefaultKVStorage_ctor(Result_1412fde60* self, void** src, RefCounted_1412fde60** src2)
{
    void* v = *src;
    self->ptr0 = v;
    void* v2 = *src;
    if (v2 != nullptr) {
        BSScript_Object_IncRef(v2);
    }
    RefCounted_1412fde60* r = *src2;
    self->ptr8 = r;
    RefCounted_1412fde60* r2 = *src2;
    if (r2 != nullptr) {
        _InterlockedIncrement(&r2->refCount);
    }
    return self;
}
}   // namespace f4m_141318470

// @f4 0x1413184b0
// BSTScatterTableDefaultKVStorage<BSFixedString,BSTSmartPointer<`anonymous namespace'::CustomEventTargets,BSTSmartPointerIntrusiveRefCount> >::BSTScatterTableDefaultKVStorage<BSFixedString,BSTSmartPoint   bstscattertable.h:1611
namespace f4m_1413184c0 {
struct TargetObject
{
    uint8_t unknown000[0x8];
    void* unknown008;
};

void BSFixedString_ctor_3(TargetObject* object, void* context);

extern "C" long _InterlockedIncrement(long* addend);

TargetObject* BSTScatterTableDefaultKVStorage_ctor_2(TargetObject* object, void* context, void** source)
{
    BSFixedString_ctor_3(object, context);
    object->unknown008 = *source;
    if (*source != NULL)
        _InterlockedIncrement((long*)*source);
    return object;
}
}   // namespace f4m_1413184c0

// @f4 0x1413184f0
// BSTScatterTableEntry<BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount>,BSTSmartPointer<GameScript::Internal::CustomEventRelay,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultK   bstscattertable.h:70
namespace f4m_141318500 {
// Atomic increment of a 32-bit reference count.
extern "C" long _InterlockedIncrement(long* value);

// The object whose lifetime is tracked by a reference-counted handle.
struct RefCounter {
    uint32_t count;
};

// A handle: an object pointer, a reference-count block, and an owner value.
struct Handle {
    void* object;       // +0x00
    RefCounter* refs;   // +0x08
    void* owner;        // +0x10
};

void BSScript_Object_IncRef(void* object);

// Copies a handle, acquiring a reference on the counted block.
Handle* BSTScatterTableEntry_ctor(Handle* self, void* owner, void** objectSource, RefCounter** refSource)
{
    self->object = *objectSource;
    if (*objectSource)
        BSScript_Object_IncRef(*objectSource);

    self->refs = *refSource;
    if (*refSource)
        _InterlockedIncrement(reinterpret_cast<long*>(&(*refSource)->count));

    self->owner = owner;
    return self;
}
}   // namespace f4m_141318500

// @f4 0x141318550
// BSTScatterTableEntry<BSFixedString,BSTSmartPointer<`anonymous namespace'::CustomEventTargets,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage>::BSTScatterTableEntry<BSFixedString,BSTS   bstscattertable.h:70
namespace f4m_141318560 {
extern "C" void BSFixedString_ctor_3(void* self, const void* other);

struct BSFixedString_14016f0e0 {
    void* data;
};

struct RefCounted_14016f0e0 {
    volatile long refCount;
};

struct Result_14016f0e0 {
    BSFixedString_14016f0e0 str;
    RefCounted_14016f0e0* ref;
    void* unk10;
};

extern "C" Result_14016f0e0* BSTScatterTableEntry_ctor_2(Result_14016f0e0* self, void* param_rdx, const void* param_r8, RefCounted_14016f0e0** param_r9)
{
    BSFixedString_ctor_3(&self->str, param_r8);
    self->ref = *param_r9;
    RefCounted_14016f0e0* ref = *param_r9;
    if (ref != nullptr) {
        _InterlockedIncrement(&ref->refCount);
    }
    self->unk10 = param_rdx;
    return self;
}
}   // namespace f4m_141318560

// @f4 0x1413186a0
// BSTSet<BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultHashPolicy>::BSTSet<BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDe   bstset.h:192
namespace f4m_1413186b0 {
void BSTScatterTableBase_ctor_2(void*);

void* BSTSet_ctor(void* apArg1)
{
    void* ptr = reinterpret_cast<uint8_t*>(apArg1) + 8;
    BSTScatterTableBase_ctor_2(ptr);
    return apArg1;
}
}   // namespace f4m_1413186b0

// @f4 0x1413186c0
// BSTSetBase<BSTSetTraits<BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultHashPolicy,BSTScatterTableHeapAllocator> >::BSTSetBase<BSTSetTraits<BSTSmartPointer<BSS   bstset.h:60
namespace f4m_1413186d0 {
void BSTScatterTableBase_ctor_2(void*);

void* BSTSetBase_ctor(void* apArg1)
{
    void* ptr = reinterpret_cast<uint8_t*>(apArg1) + 8;
    BSTScatterTableBase_ctor_2(ptr);
    return apArg1;
}
}   // namespace f4m_1413186d0

// @f4 0x141318800
// BSScript::Internal::CachedErrorMessageImpl<<lambda_28503d173863320e3c63523caa8eb16b> >::CachedErrorMessageImpl<<lambda_28503d173863320e3c63523caa8eb16b> >   bsscripterrorlogger.h:159
namespace f4m_141318810 {
extern char DAT_142d8f710;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSFixedString_ctor_2(void* object);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void* Internal_CachedErrorMessageImpl_ctor(CachedErrorMessageImpl* object, void* lambda)
{
    BSScript_ICachedErrorMessage_ctor(object);
    object->lambda = lambda;
    object->vtable = &DAT_142d8f710;
    BSFixedString_ctor_2(&object->cachedMessage);
    return object;
}
}   // namespace f4m_141318810

// @f4 0x141318840
// BSScript::Internal::CachedErrorMessageImpl<<lambda_56f6ce5baae90c7f4167387cdf1e73fb> >::CachedErrorMessageImpl<<lambda_56f6ce5baae90c7f4167387cdf1e73fb> >   bsscripterrorlogger.h:159
namespace f4m_141318850 {
extern char DAT_142d8f728;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSFixedString_ctor_2(void* object);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void* Internal_CachedErrorMessageImpl_ctor_2(CachedErrorMessageImpl* object, void* lambda)
{
    BSScript_ICachedErrorMessage_ctor(object);
    object->lambda = lambda;
    object->vtable = &DAT_142d8f728;
    BSFixedString_ctor_2(&object->cachedMessage);
    return object;
}
}   // namespace f4m_141318850

// @f4 0x141318880
// BSScript::Internal::CachedErrorMessageImpl<<lambda_68ae5d28c34207d14300f222945ceb13> >::CachedErrorMessageImpl<<lambda_68ae5d28c34207d14300f222945ceb13> >   bsscripterrorlogger.h:159
namespace f4m_141318890 {
extern char DAT_142d8f6b0;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSFixedString_ctor_2(void* object);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void* Internal_CachedErrorMessageImpl_ctor_3(CachedErrorMessageImpl* object, void* lambda)
{
    BSScript_ICachedErrorMessage_ctor(object);
    object->lambda = lambda;
    object->vtable = &DAT_142d8f6b0;
    BSFixedString_ctor_2(&object->cachedMessage);
    return object;
}
}   // namespace f4m_141318890

// @f4 0x1413188c0
// BSScript::Internal::CachedErrorMessageImpl<<lambda_a57a479d66a0a79461bdfe3100fb0f41> >::CachedErrorMessageImpl<<lambda_a57a479d66a0a79461bdfe3100fb0f41> >   bsscripterrorlogger.h:159
namespace f4m_1413188d0 {
struct ScriptErrorContext;
struct CachedErrorMessage;

struct FixedString
{
    const char* text;
};

extern const void* const DAT_142d8f6f8[];
void BSScript_ICachedErrorMessage_ctor(CachedErrorMessage* error);
void BSFixedString_ctor_2(FixedString* text);

struct CachedErrorMessage
{
    const void* dispatch;
    const ScriptErrorContext* context;
    FixedString cachedText;

    CachedErrorMessage* Internal_CachedErrorMessageImpl_ctor_4(const ScriptErrorContext* source);
};

CachedErrorMessage* CachedErrorMessage::Internal_CachedErrorMessageImpl_ctor_4(const ScriptErrorContext* source)
{
    BSScript_ICachedErrorMessage_ctor(this);
    context = source;
    dispatch = DAT_142d8f6f8;
    BSFixedString_ctor_2(&cachedText);
    return this;
}
}   // namespace f4m_1413188d0

// @f4 0x141318900
// BSScript::Internal::CachedErrorMessageImpl<<lambda_b5d608a1a9e396817ca6c52ee888439f> >::CachedErrorMessageImpl<<lambda_b5d608a1a9e396817ca6c52ee888439f> >   bsscripterrorlogger.h:159
namespace f4m_141318910 {
extern char DAT_142d8f6c8;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSFixedString_ctor_2(void* object);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void* Internal_CachedErrorMessageImpl_ctor_5(CachedErrorMessageImpl* object, void* lambda)
{
    BSScript_ICachedErrorMessage_ctor(object);
    object->lambda = lambda;
    object->vtable = &DAT_142d8f6c8;
    BSFixedString_ctor_2(&object->cachedMessage);
    return object;
}
}   // namespace f4m_141318910

// @f4 0x141318940
// BSScript::Internal::CachedErrorMessageImpl<<lambda_ba104fb8977a947bd5e22f90ef7accb2> >::CachedErrorMessageImpl<<lambda_ba104fb8977a947bd5e22f90ef7accb2> >   bsscripterrorlogger.h:159
namespace f4m_141318950 {
extern char DAT_142d8f6e0;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSFixedString_ctor_2(void* object);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void* Internal_CachedErrorMessageImpl_ctor_6(CachedErrorMessageImpl* object, void* lambda)
{
    BSScript_ICachedErrorMessage_ctor(object);
    object->lambda = lambda;
    object->vtable = &DAT_142d8f6e0;
    BSFixedString_ctor_2(&object->cachedMessage);
    return object;
}
}   // namespace f4m_141318950

// @f4 0x141318c00
// BSTScatterTableBase<BSTScatterTableTraits<BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount>,BSTSmartPointer<GameScript::Internal::CustomEventRelay,BSTSmartPointerIntrusiveRefCount>,BS   bstscattertable.h:1024
namespace f4m_141318c10 {
struct TableEntry
{
    void* key;
    void* value;
    TableEntry* next;
};

struct EntryTable
{
    uint32_t unknown000;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFree;
    uint8_t unknown010[0x10];
    TableEntry* entries;
};

struct MemoryPool;

void BSTScatterTableKernel_NoOpFunctor(TableEntry* entry, void** value);
void BSTScatterTableDefaultKVStorage_dtor(TableEntry* entry);
void MemoryManager_UpdateInitState(MemoryPool* pool, int* initState);
void MemoryManager_Deallocate(MemoryPool* pool, void* memory, int flags);  // MemoryManager::Deallocate (src: CommonLibF4 id 1582181)

extern MemoryPool DAT_1438cc980;  // g_mainHeap (src: F4SE 0.6.23 GameAPI.cpp)
extern int DAT_1438cce00;

inline void FreeMemory(void* memory)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    MemoryManager_Deallocate(&DAT_1438cc980, memory, 0);
}

// Releases every used entry, frees the entry block and leaves the table empty.
void BSTScatterTableBase_dtor(EntryTable* table)
{
    TableEntry* entry = table->entries;
    if (entry != NULL)
    {
        uint32_t remaining = table->capacity;
        while (remaining-- > 0)
        {
            if (entry->next != NULL)
            {
                BSTScatterTableKernel_NoOpFunctor(entry, &entry->value);
                entry->next = NULL;
                BSTScatterTableDefaultKVStorage_dtor(entry);
            }
            ++entry;
        }

        FreeMemory(table->entries);
        table->capacity = 0;
        table->freeCount = 0;
        table->entries = NULL;
        table->lastFree = 0;
    }
    else
    {
        table->capacity = 0;
        table->freeCount = 0;
        table->lastFree = 0;
    }
}
}   // namespace f4m_141318c10

// @f4 0x141318ce0
// BSTScatterTableDefaultKVStorage<BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount>,BSTSmartPointer<GameScript::Internal::CustomEventRelay,BSTSmartPointerIntrusiveRefCount> >::~BSTScatt
namespace f4m_141318cf0 {
extern "C" void BSTScatterTableBase_KillTable(void* self, void* fn, uint8_t flag);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" int BSScript_Object_DecRef(void* self);
extern "C" void BSScript_Object_dtor(void* self);
extern "C" void BSTScatterTableKernel_NoOpFunctor_2();
extern "C" int DAT_1438cce00;
extern "C" int DAT_1438cc980;

struct RefCounted_141318cf0 {
    volatile long refCount;
};

struct Cls_141318cf0 {
    void* unk00;
    void* unk08;
};

extern "C" void BSTScatterTableDefaultKVStorage_dtor(Cls_141318cf0* self)
{
    void* rbx = self->unk08;
    if (rbx != nullptr) {
        if (_InterlockedDecrement(&reinterpret_cast<RefCounted_141318cf0*>(rbx)->refCount) == 0) {
            BSTScatterTableBase_KillTable(reinterpret_cast<uint8_t*>(rbx) + 0x10, reinterpret_cast<void*>(BSTScatterTableKernel_NoOpFunctor_2), 1);
            if (DAT_1438cce00 != 2) {
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            }
            MemoryManager_Deallocate(&DAT_1438cc980, rbx, false);
        }
    }
    rbx = self->unk00;
    if (rbx != nullptr) {
        if (BSScript_Object_DecRef(rbx) == 0) {
            BSScript_Object_dtor(rbx);
            if (DAT_1438cce00 != 2) {
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            }
            MemoryManager_Deallocate(&DAT_1438cc980, rbx, false);
        }
    }
}
}   // namespace f4m_141318cf0

// @f4 0x141318da0
// BSTScatterTableDefaultKVStorage<BSFixedString,BSTSmartPointer<`anonymous namespace'::CustomEventTargets,BSTSmartPointerIntrusiveRefCount> >::~BSTScatterTableDefaultKVStorage<BSFixedString,BSTSmartPoin
namespace f4m_141318db0 {
extern "C" void BSTScatterTableBase_KillTable_3(void* self, void* fn, bool flag);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" void BSFixedString_dtor(void* self);
extern "C" void BSTScatterTableKernel_NoOpFunctor_3();
extern "C" uint32_t DAT_1438cce00;
extern "C" void* DAT_1438cc980;

struct RefCounted_141318db0 {
    volatile long refCount;
};

struct Cls_141318db0 {
    uint64_t unk00;
    RefCounted_141318db0* ref;
};

extern "C" void BSTScatterTableDefaultKVStorage_dtor_2(Cls_141318db0* self)
{
    RefCounted_141318db0* rbx = self->ref;
    if (rbx != nullptr) {
        if (_InterlockedDecrement(&rbx->refCount) == 0) {
            BSTScatterTableBase_KillTable_3(reinterpret_cast<uint8_t*>(rbx) + 0x10, reinterpret_cast<void*>(&BSTScatterTableKernel_NoOpFunctor_3), true);
            if (DAT_1438cce00 != 2U) {
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            }
            MemoryManager_Deallocate(&DAT_1438cc980, rbx, false);
        }
    }
    BSFixedString_dtor(self);
}
}   // namespace f4m_141318db0

// @f4 0x141318ea0
// BSTSmartPointer<BSScript::Array,BSTSmartPointerIntrusiveRefCount>::~BSTSmartPointer<BSScript::Array,BSTSmartPointerIntrusiveRefCount>   bstsmartpointer.h:165
namespace f4m_141318eb0 {
// Allocator instance used for the block and the lock word that guards it.
extern uint8_t DAT_1438cc980;
extern uint32_t DAT_1438cce00;

// Intrusive reference count of the block released below.
struct RefCountedBlock
{
    volatile long refCount;
};

void BSScript_Array_dtor(RefCountedBlock* object);
void MemoryManager_UpdateInitState(void*,uint32_t*);
void MemoryManager_Deallocate(void* allocator, void* object, bool aligned);

// Drops the count of the held block; the last owner runs its finaliser and
// hands the block to the default allocator.
void BSTSmartPointer_dtor(RefCountedBlock** slot)
{
    RefCountedBlock* object = *slot;
    if (object == nullptr)
        return;

    if (_InterlockedDecrement(&object->refCount) != 0)
        return;

    BSScript_Array_dtor(object);

    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, (uint32_t*)&DAT_1438cce00);

    MemoryManager_Deallocate(&DAT_1438cc980, object, false);
}
}   // namespace f4m_141318eb0

// @f4 0x141318f00
// BSTSmartPointer<GameScript::Internal::CustomEventRelay,BSTSmartPointerIntrusiveRefCount>::~BSTSmartPointer<GameScript::Internal::CustomEventRelay,BSTSmartPointerIntrusiveRefCount>   bstsmartpointer.h:165
namespace f4m_141318f10 {
struct MemoryManager;

struct RefCounted
{
    long refCount;
    uint8_t unknown004[0xC];
    uint8_t unknown010;
};

struct Reference
{
    RefCounted* object;
};

extern int DAT_1438cce00;
extern unsigned char BSTScatterTableKernel_NoOpFunctor_4[];
extern MemoryManager DAT_1438cc980;

extern "C" long _InterlockedDecrement(long* addend);

void BSTScatterTableBase_KillTable(uint8_t* object, unsigned char* info, bool flag);
void MemoryManager_UpdateInitState(MemoryManager* pool, int* state);
void MemoryManager_Deallocate(MemoryManager* pool, void* object, int flags);

void BSTSmartPointer_dtor_2(Reference* reference)
{
    RefCounted* object = reference->object;
    if (object == NULL)
        return;
    if (_InterlockedDecrement(&object->refCount) != 0)
        return;
    BSTScatterTableBase_KillTable(&object->unknown010, BSTScatterTableKernel_NoOpFunctor_4, true);
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
}
}   // namespace f4m_141318f10

// @f4 0x141318f60
// BSTSmartPointer<`anonymous namespace'::CustomEventTargets,BSTSmartPointerIntrusiveRefCount>::~BSTSmartPointer<`anonymous namespace'::CustomEventTargets,BSTSmartPointerIntrusiveRefCount>   bstsmartpointer.h:165
namespace f4m_141318f70 {
struct MemoryManager;

struct RefCounted
{
    long refCount;
    uint8_t unknown004[0xC];
    uint8_t unknown010;
};

struct Reference
{
    RefCounted* object;
};

extern int DAT_1438cce00;
extern unsigned char BSTScatterTableKernel_NoOpFunctor_5[];
extern MemoryManager DAT_1438cc980;

extern "C" long _InterlockedDecrement(long* addend);

void BSTScatterTableBase_KillTable_3(uint8_t* object, unsigned char* info, bool flag);
void MemoryManager_UpdateInitState(MemoryManager* pool, int* state);
void MemoryManager_Deallocate(MemoryManager* pool, void* object, int flags);

void BSTSmartPointer_dtor_3(Reference* reference)
{
    RefCounted* object = reference->object;
    if (object == NULL)
        return;
    if (_InterlockedDecrement(&object->refCount) != 0)
        return;
    BSTScatterTableBase_KillTable_3(&object->unknown010, BSTScatterTableKernel_NoOpFunctor_5, true);
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
}
}   // namespace f4m_141318f70

// @f4 0x141318fd0
// BSScript::Internal::CachedErrorMessageImpl<<lambda_28503d173863320e3c63523caa8eb16b> >::~CachedErrorMessageImpl<<lambda_28503d173863320e3c63523caa8eb16b> >
namespace f4m_141318fe0 {
// An object with a member at +0x10.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    Member member;

    void Internal_CachedErrorMessageImpl_dtor();
};

void BSFixedString_dtor(Member* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::Internal_CachedErrorMessageImpl_dtor()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace f4m_141318fe0

// @f4 0x141318ff0
// BSScript::Internal::CachedErrorMessageImpl<<lambda_56f6ce5baae90c7f4167387cdf1e73fb> >::~CachedErrorMessageImpl<<lambda_56f6ce5baae90c7f4167387cdf1e73fb> >
namespace f4m_141319000 {
// An object with a member at +0x10.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    Member member;

    void Internal_CachedErrorMessageImpl_dtor_2();
};

void BSFixedString_dtor(Member* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::Internal_CachedErrorMessageImpl_dtor_2()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace f4m_141319000

// @f4 0x141319010
// BSScript::Internal::CachedErrorMessageImpl<<lambda_68ae5d28c34207d14300f222945ceb13> >::~CachedErrorMessageImpl<<lambda_68ae5d28c34207d14300f222945ceb13> >
namespace f4m_141319020 {
// An object with a member at +0x10.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    Member member;

    void Internal_CachedErrorMessageImpl_dtor_3();
};

void BSFixedString_dtor(Member* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::Internal_CachedErrorMessageImpl_dtor_3()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace f4m_141319020

// @f4 0x141319030
// BSScript::Internal::CachedErrorMessageImpl<<lambda_a57a479d66a0a79461bdfe3100fb0f41> >::~CachedErrorMessageImpl<<lambda_a57a479d66a0a79461bdfe3100fb0f41> >
namespace f4m_141319040 {
// An object with a member at +0x10.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    Member member;

    void Internal_CachedErrorMessageImpl_dtor_4();
};

void BSFixedString_dtor(Member* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::Internal_CachedErrorMessageImpl_dtor_4()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace f4m_141319040

// @f4 0x141319050
// BSScript::Internal::CachedErrorMessageImpl<<lambda_b5d608a1a9e396817ca6c52ee888439f> >::~CachedErrorMessageImpl<<lambda_b5d608a1a9e396817ca6c52ee888439f> >
namespace f4m_141319060 {
// An object with a member at +0x10.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    Member member;

    void Internal_CachedErrorMessageImpl_dtor_5();
};

void BSFixedString_dtor(Member* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::Internal_CachedErrorMessageImpl_dtor_5()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace f4m_141319060

// @f4 0x141319070
// BSScript::Internal::CachedErrorMessageImpl<<lambda_ba104fb8977a947bd5e22f90ef7accb2> >::~CachedErrorMessageImpl<<lambda_ba104fb8977a947bd5e22f90ef7accb2> >
namespace f4m_141319080 {
// An object with a member at +0x10.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    Member member;

    void Internal_CachedErrorMessageImpl_dtor_6();
};

void BSFixedString_dtor(Member* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::Internal_CachedErrorMessageImpl_dtor_6()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace f4m_141319080

// @f4 0x141319120
// BSTScatterTableEntry<BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount>,BSTSmartPointer<GameScript::Internal::CustomEventRelay,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultK   bstscattertable.h:75
namespace f4m_141319130 {
struct HeadPart
{
    uint64_t data;
};

struct BodyPart
{
    uint64_t data;
};

struct Composite;

void BSTSmartPointer_op_assign_3(Composite* target, const Composite* source);
void BSTSmartPointer_op_assign(BodyPart* target, const BodyPart* source);

// Three-part value copied part by part.
struct Composite
{
    HeadPart head;    // 0x00
    BodyPart body;    // 0x08
    uint64_t extra;   // 0x10

    Composite& BSTScatterTableEntry_op_assign(const Composite& other);
};

// Copy assignment: copies the head and body through their own copy routines, then the trailing word.
Composite& Composite::BSTScatterTableEntry_op_assign(const Composite& other)
{
    BSTSmartPointer_op_assign_3(this, &other);
    BSTSmartPointer_op_assign(&body, &other.body);
    extra = other.extra;
    return *this;
}
}   // namespace f4m_141319130

// @f4 0x141319160
// BSTScatterTableEntry<BSFixedString,BSTSmartPointer<`anonymous namespace'::CustomEventTargets,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage>::operator=   bstscattertable.h:75
namespace f4m_141319170 {
extern "C" void BSFixedString_op_assign(void* self);
extern "C" void BSTSmartPointer_op_assign_2(void* self, void* other);

extern "C" void* BSTScatterTableEntry_op_assign_2(void* self, void* other)
{
    uint8_t* dst = reinterpret_cast<uint8_t*>(self);
    uint8_t* src = reinterpret_cast<uint8_t*>(other);
    BSFixedString_op_assign(self);
    BSTSmartPointer_op_assign_2(dst + 8, src + 8);
    *reinterpret_cast<uint64_t*>(dst + 0x10) = *reinterpret_cast<uint64_t*>(src + 0x10);
    return self;
}
}   // namespace f4m_141319170

// @f4 0x1413191c0
// BSTSmartPointer<GameScript::Internal::CustomEventRelay,BSTSmartPointerIntrusiveRefCount>::operator=   bstsmartpointer.h:194
namespace f4m_1413191d0 {
// BSTSmartPointer_op_assign: assignment of a shared map handle. Takes a reference to the new block and
// drops the old one; the last reference clears the old block's map and returns the block to
// the pool.

struct PoolState
{
    int state;
};

struct InstancePool
{
    unsigned char pad00[0x10];
};

extern InstancePool DAT_1438cc980;
extern PoolState DAT_1438cce00;

void MemoryManager_UpdateInitState(InstancePool* a_pool, PoolState* a_state);
void MemoryManager_Deallocate(InstancePool* a_pool, void* a_block, int a_unk);

struct SharedMapData
{
    unsigned char pad00[0x28];
};

typedef void (*EntryVisitor)(void* a_entry, void* a_key);

void BSTScatterTableKernel_NoOpFunctor_2(void* a_entry, void* a_key);
void BSTScatterTableBase_KillTable(SharedMapData* a_map, EntryVisitor a_visitor, bool a_release);

struct SharedMapBlock
{
    volatile long refCount;
    unsigned int pad04;
    void* unk08;
    SharedMapData map;
};

struct SharedMapHandle
{
    SharedMapHandle& BSTSmartPointer_op_assign(const SharedMapHandle& a_rhs);

    SharedMapBlock* block;
};

SharedMapHandle& SharedMapHandle::BSTSmartPointer_op_assign(const SharedMapHandle& a_rhs)
{
    SharedMapBlock* newBlock = a_rhs.block;
    SharedMapBlock* oldBlock = block;
    if (newBlock != oldBlock) {
        if (newBlock) {
            _InterlockedIncrement(&newBlock->refCount);
        }
        block = newBlock;
        if (oldBlock && _InterlockedDecrement(&oldBlock->refCount) == 0) {
            BSTScatterTableBase_KillTable(&oldBlock->map, BSTScatterTableKernel_NoOpFunctor_2, true);
            if (DAT_1438cce00.state != 2) {
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            }
            MemoryManager_Deallocate(&DAT_1438cc980, oldBlock, 0);
        }
    }
    return *this;
}
}   // namespace f4m_1413191d0

// @f4 0x141319260
// BSTSmartPointer<`anonymous namespace'::CustomEventTargets,BSTSmartPointerIntrusiveRefCount>::operator=   bstsmartpointer.h:194
namespace f4m_141319270 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern uint8_t BSTScatterTableKernel_NoOpFunctor_3;

struct SharedBlock {
    int32_t refCount;
    int32_t field_04;
    int32_t field_08;
    int32_t field_0c;
    uint8_t payload[1];
};

void BSTScatterTableBase_KillTable_3(void* payload, void* info, bool flag);
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

// Assigns a counted reference, releasing the previous target and freeing it when its count reaches zero.
SharedBlock** BSTSmartPointer_op_assign_2(SharedBlock** self, SharedBlock** source)
{
    SharedBlock* block = *source;
    SharedBlock* previous = *self;
    if (block != previous) {
        if (block)
            _InterlockedIncrement(reinterpret_cast<long*>(&block->refCount));
        *self = block;
        if (previous && _InterlockedDecrement(reinterpret_cast<long*>(&previous->refCount)) == 0) {
            BSTScatterTableBase_KillTable_3(previous->payload, &BSTScatterTableKernel_NoOpFunctor_3, true);
            if (DAT_1438cce00 != 2)
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            MemoryManager_Deallocate(&DAT_1438cc980, previous, 0);
        }
    }
    return self;
}
}   // namespace f4m_141319270

// @f4 0x141319500
// BSTScatterTableEntry<BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount>,BSTSmartPointer<GameScript::Internal::CustomEventRelay,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultK
namespace f4m_141319510 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSTScatterTableDefaultKVStorage_dtor(void*, int);

void* BSTScatterTableEntry_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    *(void**)((char*)apArg1 + 0x10) = 0;
    BSTScatterTableDefaultKVStorage_dtor(apArg1, apArg2);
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
}   // namespace f4m_141319510

// @f4 0x141319560
// BSTScatterTableEntry<BSFixedString,BSTSmartPointer<`anonymous namespace'::CustomEventTargets,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage>::`scalar deleting destructor'
namespace f4m_141319570 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSTScatterTableDefaultKVStorage_dtor_2(void*, int);

void* BSTScatterTableEntry_scalar_deleting_destructor_2(void* apArg1, int apArg2)
{
    *(void**)((char*)apArg1 + 0x10) = 0;
    BSTScatterTableDefaultKVStorage_dtor_2(apArg1, apArg2);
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
}   // namespace f4m_141319570

// @f4 0x1413195c0
// BSScript::Internal::CachedErrorMessageImpl<<lambda_28503d173863320e3c63523caa8eb16b> >::`scalar deleting destructor'
namespace f4m_1413195d0 {
extern int DAT_1438cce00;       // memory manager init state
extern uint8_t DAT_1438cc980[]; // memory manager

void MemoryManager_UpdateInitState(void* manager, int* initState);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

// A lazily formatted script error message: the lambda capture and the cached text.  src: RTTI
struct CachedErrorMessageImpl1413195d0 {
    const void* const* vtable;
    void* capture;
    void* message;

    CachedErrorMessageImpl1413195d0* ScalarDeletingDestructor(uint32_t flags);
};

void BSFixedString_dtor(void** str);                            // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessageImpl1413195d0* error); // ErrorMessage base destructor

// src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda>, virtual slot 0 (scalar deleting destructor)
CachedErrorMessageImpl1413195d0* CachedErrorMessageImpl1413195d0::ScalarDeletingDestructor(uint32_t flags)
{
    BSFixedString_dtor(&message);
    BSScript_ICachedErrorMessage_dtor(this);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_1413195d0

// @f4 0x141319630
// BSScript::Internal::CachedErrorMessageImpl<<lambda_56f6ce5baae90c7f4167387cdf1e73fb> >::`scalar deleting destructor'
namespace f4m_141319640 {
struct MemoryManager;
struct CachedErrorMessage;

struct InternedString
{
    const char* text;
};

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);
void BSFixedString_dtor(InternedString* text);
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessage* message);

struct CachedErrorMessage
{
    const void* vtable;
    const void* formatterContext;
    InternedString cachedText;

    CachedErrorMessage* Internal_CachedErrorMessageImpl_scalar_deleting_destructor(uint32_t flags);
};

CachedErrorMessage* CachedErrorMessage::Internal_CachedErrorMessageImpl_scalar_deleting_destructor(uint32_t flags)
{
    BSFixedString_dtor(&cachedText);
    BSScript_ICachedErrorMessage_dtor(this);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_141319640

// @f4 0x1413196a0
// BSScript::Internal::CachedErrorMessageImpl<<lambda_68ae5d28c34207d14300f222945ceb13> >::`scalar deleting destructor'
namespace f4m_1413196b0 {
extern int DAT_1438cce00;       // memory manager init state
extern uint8_t DAT_1438cc980[]; // memory manager

void MemoryManager_UpdateInitState(void* manager, int* initState);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

// A lazily formatted script error message: the lambda capture and the cached text.  src: RTTI
struct CachedErrorMessageImpl1413196b0 {
    const void* const* vtable;
    void* capture;
    void* message;

    CachedErrorMessageImpl1413196b0* ScalarDeletingDestructor(uint32_t flags);
};

void BSFixedString_dtor(void** str);                            // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessageImpl1413196b0* error); // ErrorMessage base destructor

// src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda>, virtual slot 0 (scalar deleting destructor)
CachedErrorMessageImpl1413196b0* CachedErrorMessageImpl1413196b0::ScalarDeletingDestructor(uint32_t flags)
{
    BSFixedString_dtor(&message);
    BSScript_ICachedErrorMessage_dtor(this);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_1413196b0

// @f4 0x141319710
// BSScript::Internal::CachedErrorMessageImpl<<lambda_a57a479d66a0a79461bdfe3100fb0f41> >::`scalar deleting destructor'
namespace f4m_141319720 {
extern int DAT_1438cce00;       // memory manager init state
extern uint8_t DAT_1438cc980[]; // memory manager

void MemoryManager_UpdateInitState(void* manager, int* initState);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

// A lazily formatted script error message: the lambda capture and the cached text.  src: RTTI
struct CachedErrorMessageImpl141319720 {
    const void* const* vtable;
    void* capture;
    void* message;

    CachedErrorMessageImpl141319720* ScalarDeletingDestructor(uint32_t flags);
};

void BSFixedString_dtor(void** str);                            // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessageImpl141319720* error); // ErrorMessage base destructor

// src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda>, virtual slot 0 (scalar deleting destructor)
CachedErrorMessageImpl141319720* CachedErrorMessageImpl141319720::ScalarDeletingDestructor(uint32_t flags)
{
    BSFixedString_dtor(&message);
    BSScript_ICachedErrorMessage_dtor(this);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_141319720

// @f4 0x141319780
// BSScript::Internal::CachedErrorMessageImpl<<lambda_b5d608a1a9e396817ca6c52ee888439f> >::`scalar deleting destructor'
namespace f4m_141319790 {
extern int DAT_1438cce00;       // memory manager init state
extern uint8_t DAT_1438cc980[]; // memory manager

void MemoryManager_UpdateInitState(void* manager, int* initState);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

// A lazily formatted script error message: the lambda capture and the cached text.  src: RTTI
struct CachedErrorMessageImpl141319790 {
    const void* const* vtable;
    void* capture;
    void* message;

    CachedErrorMessageImpl141319790* ScalarDeletingDestructor(uint32_t flags);
};

void BSFixedString_dtor(void** str);                            // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessageImpl141319790* error); // ErrorMessage base destructor

// src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda>, virtual slot 0 (scalar deleting destructor)
CachedErrorMessageImpl141319790* CachedErrorMessageImpl141319790::ScalarDeletingDestructor(uint32_t flags)
{
    BSFixedString_dtor(&message);
    BSScript_ICachedErrorMessage_dtor(this);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_141319790

// @f4 0x1413197f0
// BSScript::Internal::CachedErrorMessageImpl<<lambda_ba104fb8977a947bd5e22f90ef7accb2> >::`scalar deleting destructor'
namespace f4m_141319800 {
extern int DAT_1438cce00;       // memory manager init state
extern uint8_t DAT_1438cc980[]; // memory manager

void MemoryManager_UpdateInitState(void* manager, int* initState);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

// A lazily formatted script error message: the lambda capture and the cached text.  src: RTTI
struct CachedErrorMessageImpl141319800 {
    const void* const* vtable;
    void* capture;
    void* message;

    CachedErrorMessageImpl141319800* ScalarDeletingDestructor(uint32_t flags);
};

void BSFixedString_dtor(void** str);                            // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessageImpl141319800* error); // ErrorMessage base destructor

// src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda>, virtual slot 0 (scalar deleting destructor)
CachedErrorMessageImpl141319800* CachedErrorMessageImpl141319800::ScalarDeletingDestructor(uint32_t flags)
{
    BSFixedString_dtor(&message);
    BSScript_ICachedErrorMessage_dtor(this);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_141319800

// @f4 0x141319860
// std::_Func_impl<std::_Callable_obj<<lambda_b71d28fc0f58e163d52c746c9185a6bc>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_N
namespace f4m_141319870 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142ca2068[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, ptr, 0);
}

void* std_Func_impl_scalar_deleting_destructor(void** self, uint32_t flags) {
    *self = DAT_142ca2068;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_141319870

// @f4 0x1413198b0
// BSScript::Array::`scalar deleting destructor'
namespace f4m_1413198c0 {
struct MemoryManager;
struct ScriptType;

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* object, bool aligned);
void BSScript_Array_dtor(ScriptType* function);

struct ScriptType
{
    ScriptType* BSScript_Array_scalar_deleting_destructor(uint32_t deleteFlags);
};

ScriptType* ScriptType::BSScript_Array_scalar_deleting_destructor(uint32_t deleteFlags)
{
    BSScript_Array_dtor(this);
    if (deleteFlags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, this, false);
    }

    return this;
}
}   // namespace f4m_1413198c0

// @f4 0x141319910
// GameScript::CustomEventHandler::`scalar deleting destructor'
namespace f4m_141319920 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    Object2* m10; // +0x10
    uint8_t pad18[0x10];
    unsigned char m28; // +0x28
};

struct Object2
{
    virtual void* vf0(int);
    int m8; // +0x8
};


extern int DAT_1438cce00;
extern unsigned char DAT_142d8f520[];
extern unsigned char DAT_1438cc980[];
extern void* DAT_145adccc0;
void* BSTScatterTableBase_dtor(void*, int);
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);

void* GameScript_CustomEventHandler_scalar_deleting_destructor(Object* apArg1, int apArg2)
{
    apArg1->m0 = DAT_142d8f520;
    BSTScatterTableBase_dtor(&apArg1->m28, apArg2);
    if (apArg1->m10 != 0)
    {
        Object2* value2 = apArg1->m10;
        if (_InterlockedDecrement((long*)&apArg1->m10->m8) == 0)
        {
            value2->vf0(1);
        }
    }
    DAT_145adccc0 = 0;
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
}   // namespace f4m_141319920

// @f4 0x1413199a0
// GameScript::Internal::CustomEventRelay::`scalar deleting destructor'
namespace f4m_1413199b0 {
struct ManagedObject {
    uint8_t header[0x10];
    uint8_t members[0x10];
};

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void BSTScatterTableKernel_NoOpFunctor_2(void* member);
void BSTScatterTableBase_KillTable(void* members, void (*destroy)(void*), bool flag);
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, int flags);

void* Internal_CustomEventRelay_scalar_deleting_destructor(ManagedObject* object, uint32_t flags)
{
    BSTScatterTableBase_KillTable(object->members, BSTScatterTableKernel_NoOpFunctor_2, true);
    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_1413199b0

// @f4 0x141319a10
// `anonymous namespace'::CustomEventTargets::`scalar deleting destructor'
namespace f4m_141319a20 {
struct ManagedObject {
    uint8_t header[0x10];
    uint8_t members[0x10];
};

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void BSTScatterTableKernel_NoOpFunctor_3(void* member);
void BSTScatterTableBase_KillTable_3(void* members, void (*destroy)(void*), bool flag);
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, int flags);

void* CustomEventTargets_scalar_deleting_destructor(ManagedObject* object, uint32_t flags)
{
    BSTScatterTableBase_KillTable_3(object->members, BSTScatterTableKernel_NoOpFunctor_3, true);
    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_141319a20

// @f4 0x141319aa0
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount>,BSTSmartPointer<GameScript::Internal::CustomEventRelay,BSTSmartPointerIntrusiveRefC   bstscattertable.h:1665
namespace f4m_141319ab0 {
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
}   // namespace f4m_141319ab0

// @f4 0x141319af0
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString,BSTSmartPointer<`anonymous namespace'::CustomEventTargets,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage> >::Allocate   bstscattertable.h:1665
namespace f4m_141319b00 {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_2(ArrayAllocator*, uint32_t count)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    const size_t elementSize = 24;
    return MemoryManager_Allocate(&DAT_1438cc980, count * elementSize, 0, false);
}
}   // namespace f4m_141319b00

// @f4 0x141319c70
// BSTScatterTableKernel<BSTScatterTableTraits<BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount>,BSTSmartPointer<GameScript::Internal::CustomEventRelay,BSTSmartPointerIntrusiveRefCount>,   bstscattertable.h:209
namespace f4m_141319c80 {
// Initializes a handle object that keeps two reference-counted resources alive.
struct ResourceHandle {
    void* first;   // offset 0
    void* second;  // offset 8
    void* third;   // offset 0x10
};

extern "C" void BSScript_Object_IncRef(void* resource);

void BSTScatterTableKernel_ConstructEntry(ResourceHandle* handle, void* value, void** first, void** second)
{
    if (!handle)
        return;
    handle->first = *first;
    if (*first)
        BSScript_Object_IncRef(*first);
    handle->second = *second;
    if (*second)
        _InterlockedIncrement((long*)*second);
    handle->third = value;
}
}   // namespace f4m_141319c80

// @f4 0x141319cd0
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,BSTSmartPointer<`anonymous namespace'::CustomEventTargets,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDef   bstscattertable.h:209
namespace f4m_141319ce0 {
struct BSTSmartPointer_CustomEventTargets {
    void *pPtr;
};

struct BSTScatterTableEntry_CustomEventTargets {
    BSFixedString Key;
    BSTSmartPointer_CustomEventTargets Value;
    BSTScatterTableEntry_CustomEventTargets *pNext;
};

void __fastcall BSFixedString_ctor_3(BSFixedString *dst, const BSFixedString *src);

void __fastcall BSTScatterTableKernel_ConstructEntry_2(
    BSTScatterTableEntry_CustomEventTargets *apEntry,
    BSTScatterTableEntry_CustomEventTargets *apNext,
    const BSFixedString *aKey,
    const BSTSmartPointer_CustomEventTargets *aValue)
{
    if (apEntry != nullptr) {
        BSFixedString_ctor_3(&apEntry->Key, aKey);
        apEntry->Value.pPtr = aValue->pPtr;
        if (aValue->pPtr != nullptr) {
            _InterlockedIncrement((long *)aValue->pPtr);
        }
        apEntry->pNext = apNext;
    }
}
}   // namespace f4m_141319ce0

// @f4 0x141319d20
// BSScript::TypeTraits<BSScript::ArrayWrapper<BSScript::Variable> >::CreateVarFromValue   bsscripttypetraitsarray.inl:56
namespace f4m_141319d30 {
uint64_t BSScript_Variable_Assign();
uint64_t BSScript_Variable_Cleanup(uint64_t);

uint64_t BSScript_TypeTraits_CreateVarFromValue(uint64_t arg1, uint64_t arg2)
{
    *reinterpret_cast<uint64_t*>(arg1) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint32_t*>(arg1) = 0;
    *reinterpret_cast<uint64_t*>(arg1 + 0x8) = static_cast<uint64_t>(0);
    BSScript_Variable_Assign();
    BSScript_Variable_Cleanup(arg2);
    return arg1;
}
}   // namespace f4m_141319d30

// @f4 0x141319e30
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount>,BSTSmartPointer<GameScript::Internal::CustomEventRelay,BSTSmartPointerIntrusiveRefC   bstscattertable.h:1666
namespace f4m_141319e40 {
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
}   // namespace f4m_141319e40

// @f4 0x141319e70
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString,BSTSmartPointer<`anonymous namespace'::CustomEventTargets,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage> >::Dealloca   bstscattertable.h:1666
namespace f4m_141319e80 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_2(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    MemoryManager_Deallocate(&DAT_1438cc980, block, false);
}
}   // namespace f4m_141319e80

// @f4 0x141319fc0
// BSTScatterTableKernel<BSTScatterTableTraits<BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount>,BSTSmartPointer<GameScript::Internal::CustomEventRelay,BSTSmartPointerIntrusiveRefCount>,   bstscattertable.h:301
namespace f4m_141319fd0 {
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

    TableEntry* BSTScatterTableKernel_GetAt_3(TableEntry* table, uint32_t hash, const uint64_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::BSTScatterTableKernel_GetAt_3(TableEntry* table, uint32_t hash, const uint64_t& key) const {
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
}   // namespace f4m_141319fd0

// @f4 0x14131a020
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,BSTSmartPointer<`anonymous namespace'::CustomEventTargets,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDef   bstscattertable.h:301
namespace f4m_14131a030 {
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

    TableEntry* BSTScatterTableKernel_GetAt_4(TableEntry* table, uint32_t hash, const uint64_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::BSTScatterTableKernel_GetAt_4(TableEntry* table, uint32_t hash, const uint64_t& key) const {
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
}   // namespace f4m_14131a030

// @f4 0x14131a080
// BSTScatterTableBase<BSTScatterTableTraits<BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount>,BSTSmartPointer<GameScript::Internal::CustomEventRelay,BSTSmartPointerIntrusiveRefCount>,BS   bstscattertable.h:1133
namespace f4m_14131a090 {
struct HashEntry {
    uint64_t key;
    uint64_t value;
    HashEntry* next;
};

struct HashTable {
    uint32_t field_00;
    uint32_t capacity;
    uint64_t field_08;
    HashEntry* sentinel;
    uint64_t field_18;
    HashEntry* entries;
};

void BSCRC32_GenerateCRC(uint32_t* hash, uint64_t key, uint32_t seed);
void BSTSmartPointer_op_assign(void* destination, void* source);

// Looks up a key in a chained hash table and copies the found value to the destination.
bool BSTScatterTableBase_GetAtImpl(HashTable* table, uint64_t* key, void* destination)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);

    HashEntry* found = 0;
    if (table->entries) {
        HashEntry* entry = &table->entries[hash & (table->capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == *key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != table->sentinel);
        }
    }

    bool result = found != 0;
    if (result)
        BSTSmartPointer_op_assign(destination, &found->value);
    return result;
}
}   // namespace f4m_14131a090

// @f4 0x14131a120
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,BSTSmartPointer<`anonymous namespace'::CustomEventTargets,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefau   bstscattertable.h:1133
namespace f4m_14131a130 {
struct HashEntry {
    uint64_t key;
    uint64_t value;
    HashEntry* next;
};

struct HashTable {
    uint32_t field_00;
    uint32_t capacity;
    uint64_t field_08;
    HashEntry* sentinel;
    uint64_t field_18;
    HashEntry* entries;
};

void BSCRC32_GenerateCRC(uint32_t* hash, uint64_t key, uint32_t seed);
void BSTSmartPointer_op_assign_2(void* destination, void* source);

// Looks up a key in a chained hash table and copies the found value to the destination.
bool BSTScatterTableBase_GetAtImpl_2(HashTable* table, uint64_t* key, void* destination)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);

    HashEntry* found = 0;
    if (table->entries) {
        HashEntry* entry = &table->entries[hash & (table->capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == *key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != table->sentinel);
        }
    }

    bool result = found != 0;
    if (result)
        BSTSmartPointer_op_assign_2(destination, &found->value);
    return result;
}
}   // namespace f4m_14131a130

// @f4 0x14131a5d0
// BSTScatterTableKernel<BSTScatterTableTraits<BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount>,BSTSmartPointer<GameScript::Internal::CustomEventRelay,BSTSmartPointerIntrusiveRefCount>,   bstscattertable.h:236
namespace f4m_14131a5e0 {
// BSTScatterTableEntry<BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount>, BSTSmartPointer<GameScript::Internal::CustomEventRelay,BSTSmartPointerIntrusiveRefCount>>: one slot of the hash table.
struct BSTSmartPointerBSScript_ObjectBSTSmartPointerIntrusiveRefCountBSTSmartPointerGameScript_Internal_CustomEventRelayBSTSmartPointerIntrusiveRefCountEntry {
    void* key;
    void* value;
    BSTSmartPointerBSScript_ObjectBSTSmartPointerIntrusiveRefCountBSTSmartPointerGameScript_Internal_CustomEventRelayBSTSmartPointerIntrusiveRefCountEntry* next;
};

// BSTScatterTableKernel for keys BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount> and values BSTSmartPointer<GameScript::Internal::CustomEventRelay,BSTSmartPointerIntrusiveRefCount>: the counts of a hash table.
struct BSTSmartPointerBSScript_ObjectBSTSmartPointerIntrusiveRefCountBSTSmartPointerGameScript_Internal_CustomEventRelayBSTSmartPointerIntrusiveRefCountEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BSTSmartPointerBSScript_ObjectBSTSmartPointerIntrusiveRefCountBSTSmartPointerGameScript_Internal_CustomEventRelayBSTSmartPointerIntrusiveRefCountEntry* GetNewEntry(BSTSmartPointerBSScript_ObjectBSTSmartPointerIntrusiveRefCountBSTSmartPointerGameScript_Internal_CustomEventRelayBSTSmartPointerIntrusiveRefCountEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BSTSmartPointerBSScript_ObjectBSTSmartPointerIntrusiveRefCountBSTSmartPointerGameScript_Internal_CustomEventRelayBSTSmartPointerIntrusiveRefCountEntry* BSTSmartPointerBSScript_ObjectBSTSmartPointerIntrusiveRefCountBSTSmartPointerGameScript_Internal_CustomEventRelayBSTSmartPointerIntrusiveRefCountEntryKernel::GetNewEntry(BSTSmartPointerBSScript_ObjectBSTSmartPointerIntrusiveRefCountBSTSmartPointerGameScript_Internal_CustomEventRelayBSTSmartPointerIntrusiveRefCountEntry* entries)
{
    BSTSmartPointerBSScript_ObjectBSTSmartPointerIntrusiveRefCountBSTSmartPointerGameScript_Internal_CustomEventRelayBSTSmartPointerIntrusiveRefCountEntry* entry = nullptr;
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
}   // namespace f4m_14131a5e0

// @f4 0x14131a630
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,BSTSmartPointer<`anonymous namespace'::CustomEventTargets,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDef   bstscattertable.h:236
namespace f4m_14131a640 {
// BSTScatterTableEntry<BSFixedString, BSTSmartPointer<`anonymous_namespace'::CustomEventTargets,BSTSmartPointerIntrusiveRefCount>>: one slot of the hash table.
struct BSFixedStringBSTSmartPointerAnonymous_namespace_CustomEventTargetsBSTSmartPointerIntrusiveRefCountEntry {
    void* key;
    void* value;
    BSFixedStringBSTSmartPointerAnonymous_namespace_CustomEventTargetsBSTSmartPointerIntrusiveRefCountEntry* next;
};

// BSTScatterTableKernel for keys BSFixedString and values BSTSmartPointer<`anonymous_namespace'::CustomEventTargets,BSTSmartPointerIntrusiveRefCount>: the counts of a hash table.
struct BSFixedStringBSTSmartPointerAnonymous_namespace_CustomEventTargetsBSTSmartPointerIntrusiveRefCountEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BSFixedStringBSTSmartPointerAnonymous_namespace_CustomEventTargetsBSTSmartPointerIntrusiveRefCountEntry* GetNewEntry(BSFixedStringBSTSmartPointerAnonymous_namespace_CustomEventTargetsBSTSmartPointerIntrusiveRefCountEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BSFixedStringBSTSmartPointerAnonymous_namespace_CustomEventTargetsBSTSmartPointerIntrusiveRefCountEntry* BSFixedStringBSTSmartPointerAnonymous_namespace_CustomEventTargetsBSTSmartPointerIntrusiveRefCountEntryKernel::GetNewEntry(BSFixedStringBSTSmartPointerAnonymous_namespace_CustomEventTargetsBSTSmartPointerIntrusiveRefCountEntry* entries)
{
    BSFixedStringBSTSmartPointerAnonymous_namespace_CustomEventTargetsBSTSmartPointerIntrusiveRefCountEntry* entry = nullptr;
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
}   // namespace f4m_14131a640

// @f4 0x14131a7b0
// BSTScatterTableKernel<BSTScatterTableTraits<BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount>,BSTSmartPointer<GameScript::Internal::CustomEventRelay,BSTSmartPointerIntrusiveRefCount>,   bstscattertable.h:148
namespace f4m_14131a7c0 {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor()
{
}
}   // namespace f4m_14131a7c0

// @f4 0x14131a7c0
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,BSTSmartPointer<`anonymous namespace'::CustomEventTargets,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDef   bstscattertable.h:148
namespace f4m_14131a7d0 {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_2()
{
}
}   // namespace f4m_14131a7d0

// @f4 0x14131a7d0
// GameScript::Internal::CustomEventRelay::QHasRelays   bgsgamescriptcustomeventhandler.cpp:56
namespace f4m_14131a7e0 {
// An object with two signed 32-bit values at +0x14 and +0x18.
struct Counter_14131a7e0
{
	void* unk00;   // 00
	void* unk08;   // 08
	int unk10;     // 10
	int m_first;   // 14
	int m_second;  // 18

	bool Internal_CustomEventRelay_QHasRelays() const;
};

// True when the two values differ (their difference is not zero).
bool Counter_14131a7e0::Internal_CustomEventRelay_QHasRelays() const
{
	return m_first - m_second != 0;
}
}   // namespace f4m_14131a7e0

// @f4 0x14131a7e0
// BSTSingletonSDMBase<BSTSDMTraits<GameScript::CustomEventHandler,BSTSingletonSDMOpStaticBuffer<GameScript::CustomEventHandler> > >::QInstancePtr   bstsingleton.h:81
namespace f4m_14131a7f0 {
extern char DAT_145adccc0;

class BGSProcedureRangeExecState
{
public:
    const void* BSTSingletonSDMBase_QInstancePtr() const;
};

const void* BGSProcedureRangeExecState::BSTSingletonSDMBase_QInstancePtr() const
{
    return &DAT_145adccc0;
}
}   // namespace f4m_14131a7f0

// @f4 0x14131a7f0
// BSTScatterTableDefaultKVStorage<BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount>,BSTSmartPointer<GameScript::Internal::CustomEventRelay,BSTSmartPointerIntrusiveRefCount> >::QKey   bstscattertable.h:1615
namespace f4m_14131a800 {
void* BSTScatterTableDefaultKVStorage_QKey(void* value)
{
    return value;
}
}   // namespace f4m_14131a800

// @f4 0x14131a800
// BSTScatterTableDefaultKVStorage<BSFixedString,BSTSmartPointer<`anonymous namespace'::CustomEventTargets,BSTSmartPointerIntrusiveRefCount> >::QKey   bstscattertable.h:1615
namespace f4m_14131a810 {
void* BSTScatterTableDefaultKVStorage_QKey_2(void* value)
{
    return value;
}
}   // namespace f4m_14131a810

// @f4 0x14131a810
// BSTScatterTableEntry<BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount>,BSTSmartPointer<GameScript::Internal::CustomEventRelay,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultK   bstscattertable.h:77
namespace f4m_14131a820 {
void* BSTScatterTableEntry_QKey(void* value)
{
    return value;
}
}   // namespace f4m_14131a820

// @f4 0x14131a820
// BSTScatterTableEntry<BSFixedString,BSTSmartPointer<`anonymous namespace'::CustomEventTargets,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage>::QKey   bstscattertable.h:77
namespace f4m_14131a830 {
void* BSTScatterTableEntry_QKey_2(void* value)
{
    return value;
}
}   // namespace f4m_14131a830

// @f4 0x14131a830
// BSTHashMapBase<BSTHashMapTraits<BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount>,BSTSmartPointer<GameScript::Internal::CustomEventRelay,BSTSmartPointerIntrusiveRefCount>,BSTDefaultSc   bsthashmap.h:309
namespace f4m_14131a840 {
struct Obj {
    char m_pad_0x0[0xc];
    int m_a;
    int m_b;
};
int BSTHashMapBase_QSize(Obj* self) { return self->m_a - self->m_b; }
}   // namespace f4m_14131a840

// @f4 0x14131a840
// BSTHashMapBase<BSTHashMapTraits<BSFixedString,BSTSmartPointer<`anonymous namespace'::CustomEventTargets,BSTSmartPointerIntrusiveRefCount>,BSTDefaultScatterTable<BSFixedString,BSTSmartPointer<`anonymou   bsthashmap.h:309
namespace f4m_14131a850 {
struct Obj {
    char m_pad_0x0[0xc];
    int m_a;
    int m_b;
};
int BSTHashMapBase_QSize_2(Obj* self) { return self->m_a - self->m_b; }
}   // namespace f4m_14131a850

// @f4 0x14131a850
// BSTScatterTableBase<BSTScatterTableTraits<BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount>,BSTSmartPointer<GameScript::Internal::CustomEventRelay,BSTSmartPointerIntrusiveRefCount>,BS   bstscattertable.h:1243
namespace f4m_14131a860 {
struct Record_14131a860
{
    unsigned int unk00;
    unsigned int unk04;
    unsigned int unk08;
};
unsigned int BSTScatterTableBase_QSizeImpl(const Record_14131a860* record)
{
    return record->unk04 - record->unk08;
}
}   // namespace f4m_14131a860

// @f4 0x14131a860
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,BSTSmartPointer<`anonymous namespace'::CustomEventTargets,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefau   bstscattertable.h:1243
namespace f4m_14131a870 {
struct Record_14131a870
{
    unsigned int unk00;
    unsigned int unk04;
    unsigned int unk08;
};
unsigned int BSTScatterTableBase_QSizeImpl_2(const Record_14131a870* record)
{
    return record->unk04 - record->unk08;
}
}   // namespace f4m_14131a870

// @f4 0x14131a870
// BSTScatterTableKernel<BSTScatterTableTraits<BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount>,BSTSmartPointer<GameScript::Internal::CustomEventRelay,BSTSmartPointerIntrusiveRefCount>,   bstscattertable.h:163
namespace f4m_14131a880 {
extern char DAT_14380db20;

class BGSProcedureRangeExecState
{
public:
    const void* BSTScatterTableKernel_QTerminatorAddr() const;
};

const void* BGSProcedureRangeExecState::BSTScatterTableKernel_QTerminatorAddr() const
{
    return &DAT_14380db20;
}
}   // namespace f4m_14131a880

// @f4 0x14131a880
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,BSTSmartPointer<`anonymous namespace'::CustomEventTargets,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDef   bstscattertable.h:163
namespace f4m_14131a890 {
extern char DAT_14380db24;

class BGSProcedureRangeExecState
{
public:
    const void* BSTScatterTableKernel_QTerminatorAddr_2() const;
};

const void* BGSProcedureRangeExecState::BSTScatterTableKernel_QTerminatorAddr_2() const
{
    return &DAT_14380db24;
}
}   // namespace f4m_14131a890

// @f4 0x14131a890
// BSScript::ArrayWrapper<BSScript::Variable>::QTypeInfo   bsscriptarraywrapper.h:63
namespace f4m_14131a8a0 {
namespace BSScript {
class IVirtualMachine;
class Variable;

class TypeInfo {
public:
    enum RawType : unsigned int {
        kNone, kObject, kString, kInt, kFloat, kBool, kVar, kStruct,
        kObjectArray = 11, kStructArray = 17, kArrayEnd
    };

    explicit TypeInfo(RawType type) : bits(0) { rawType = type; }

    bool IsArray() const
    {
        return (rawType >= kObjectArray && rawType <= kStructArray) ||
               (rawType >= kArrayEnd && (bits & 1) != 0);
    }

    void SetArray()
    {
        if (!IsArray()) {
            if (rawType >= kArrayEnd)
                bits |= 1;
            else
                rawType = ArrayRawType(rawType);
        }
    }

private:
    static RawType ArrayRawType(RawType type)
    {
        return type >= kObjectArray && type <= kStructArray ? type : static_cast<RawType>(type + 10);
    }

    union {
        RawType rawType;
        uintptr_t bits;
    };
};

template <class T>
class ArrayWrapper {
public:
    static TypeInfo QTypeInfo(IVirtualMachine& vm);
};

// src: PC_PDB_2019 0x14131a8a0
template <>
TypeInfo ArrayWrapper<Variable>::QTypeInfo(IVirtualMachine&)
{
    const TypeInfo elementType(TypeInfo::kVar);
    TypeInfo arrayType(elementType);
    arrayType.SetArray();
    return arrayType;
}
}
}   // namespace f4m_14131a8a0

// @f4 0x14131a8e0
// BSScript::TypeTraits<BSScript::Variable>::QTypeInfo   bsscripttypetraits.h:149
namespace f4m_14131a8f0 {
// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
char* BSScript_TypeTraits_QTypeInfo(char* p0)
{
    *reinterpret_cast<char**>(p0) = 0;
    *reinterpret_cast<uint32_t*>(p0) = 0x6;
    return p0;
}
}   // namespace f4m_14131a8f0

// @f4 0x14131a900
// BSTScatterTableDefaultKVStorage<BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount>,BSTSmartPointer<GameScript::Internal::CustomEventRelay,BSTSmartPointerIntrusiveRefCount> >::QValue   bstscattertable.h:1616
namespace f4m_14131a910 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableDefaultKVStorage_QValue(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_14131a910

// @f4 0x14131a910
// BSTScatterTableDefaultKVStorage<BSFixedString,BSTSmartPointer<`anonymous namespace'::CustomEventTargets,BSTSmartPointerIntrusiveRefCount> >::QValue   bstscattertable.h:1616
namespace f4m_14131a920 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableDefaultKVStorage_QValue_2(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_14131a920

// @f4 0x14131a920
// BSTScatterTableEntry<BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount>,BSTSmartPointer<GameScript::Internal::CustomEventRelay,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultK   bstscattertable.h:78
namespace f4m_14131a930 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableEntry_QValue(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_14131a930

// @f4 0x14131a930
// BSTScatterTableEntry<BSFixedString,BSTSmartPointer<`anonymous namespace'::CustomEventTargets,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage>::QValue   bstscattertable.h:78
namespace f4m_14131a940 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableEntry_QValue_2(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_14131a940

// @f4 0x14131a940
// BSScript::ArrayWrapper<BSScript::Variable>::QVariable   bsscriptarraywrapper.h:67
namespace f4m_14131a950 {
void BSScript_Variable_Assign(void* a, void* b);

struct Entry
{
    uint64_t unk00;   
    uint64_t unk08;   
};

Entry* BSScript_ArrayWrapper_QVariable(void* self, Entry* entry)
{
    entry->unk00 = 0;
    *(uint32_t*)&entry->unk00 = 0;
    entry->unk08 = 0;
    BSScript_Variable_Assign(entry, self);
    return entry;
}
}   // namespace f4m_14131a950

// @f4 0x14131a970
// BSTScatterTableBase<BSTScatterTableTraits<BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount>,BSTSmartPointer<GameScript::Internal::CustomEventRelay,BSTSmartPointerIntrusiveRefCount>,BS   bstscattertable.h:916
namespace f4m_14131a980 {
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
void BSTScatterTableKernel_SetAt_3(ScatterTable* table, ScatterEntry* entries, uint32_t hash, ScatterEntry* entry);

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
			BSTScatterTableKernel_SetAt_3(table, table->entries, hash, entry);
		}
		++entry;
	}
	if (DAT_1438cce00 != 2)
		MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
	MemoryManager_Deallocate(&DAT_1438cc980, oldEntries, false);
}
}   // namespace f4m_14131a980

// @f4 0x14131aa80
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,BSTSmartPointer<`anonymous namespace'::CustomEventTargets,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefau   bstscattertable.h:916
namespace f4m_14131aa90 {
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
void BSTScatterTableKernel_SetAt_4(ScatterTable* table, ScatterEntry* entries, uint32_t hash, ScatterEntry* entry);

// Doubles the table (8 entries when empty) and re-inserts every used entry.
void BSTScatterTableBase_Rehash_2(ScatterTable* table)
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
			BSTScatterTableKernel_SetAt_4(table, table->entries, hash, entry);
		}
		++entry;
	}
	if (DAT_1438cce00 != 2)
		MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
	MemoryManager_Deallocate(&DAT_1438cc980, oldEntries, false);
}
}   // namespace f4m_14131aa90

// @f4 0x14131ab90
// BSTSmartPointerIntrusiveRefCount<BSScript::Array>::Release   bstsmartpointer.h:428
namespace f4m_14131aba0 {
class MemoryManager;

struct ReferencedResourceStorag14131aba0 {
    volatile long referenceCount;
};

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

void BSScript_Array_dtor(ReferencedResourceStorag14131aba0* resource);
void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* storage, bool aligned);

// src: reasoned name from destroying and freeing the resource after its last reference.
void ReleaseReferencedResourceStorage_14131aba0(ReferencedResourceStorag14131aba0* resource)
{
    if (resource && _InterlockedDecrement(&resource->referenceCount) == 0) {
        BSScript_Array_dtor(resource);
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, resource, false);
    }
}
}   // namespace f4m_14131aba0

// @f4 0x14131abe0
// BSTSmartPointerIntrusiveRefCount<GameScript::Internal::CustomEventRelay>::Release   bstsmartpointer.h:428
namespace f4m_14131abf0 {
// The global heap and its singleton state (2 = initialised).
extern char DAT_1438cc980[];
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(void* heap, int* state);
void MemoryManager_Deallocate(void* heap, void* block, bool aligned);

// Clear the contents, calling `destroy` for each item.
void BSTScatterTableBase_KillTable(void* contents, void (*destroy)(void* item), bool release);
// The per-item destroy callback.
void BSTScatterTableKernel_NoOpFunctor_4(void* item);

// A BSIntrusiveRefCounted container.
struct Shared14131abf0 {
    long refCount;      // 00
    char pad04[0xc];
    char contents[8];   // 10
};

// Drop a reference to `shared`; the last one clears and frees it.
void BSTSmartPointerIntrusiveRefCount_Release(Shared14131abf0* shared)
{
    if (shared != NULL && _InterlockedDecrement(&shared->refCount) == 0)
    {
        BSTScatterTableBase_KillTable(shared->contents, BSTScatterTableKernel_NoOpFunctor_4, true);
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, shared, false);
    }
}
}   // namespace f4m_14131abf0

// @f4 0x14131ac40
// BSTSmartPointerIntrusiveRefCount<`anonymous namespace'::CustomEventTargets>::Release   bstsmartpointer.h:428
namespace f4m_14131ac50 {
struct MemoryManager;
struct ReleaseEntries;
struct ReleaseEntry;
extern int32_t DAT_1438cce00;
extern MemoryManager DAT_1438cc980;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

void BSTScatterTableKernel_NoOpFunctor_3(ReleaseEntry* entry);
void BSTScatterTableBase_KillTable_3(ReleaseEntries* entries, void (*release)(ReleaseEntry*), bool releaseStorage);

struct ReferenceBlock
{
    long references;
    uint32_t flags;
    void* owner;
    ReleaseEntries* entries;
};

void BSTSmartPointerIntrusiveRefCount_Release_2(ReferenceBlock* block)
{
    if (block && _InterlockedDecrement(&block->references) == 0)
    {
        BSTScatterTableBase_KillTable_3(reinterpret_cast<ReleaseEntries*>(&block->entries), BSTScatterTableKernel_NoOpFunctor_3, true);
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, block, false);
    }
}
}   // namespace f4m_14131ac50

// @f4 0x14131aca0
// BSTHashMapBase<BSTHashMapTraits<BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount>,BSTSmartPointer<GameScript::Internal::CustomEventRelay,BSTSmartPointerIntrusiveRefCount>,BSTDefaultSc   bsthashmap.h:238
namespace f4m_14131acb0 {
struct UnkTable_14131acb0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* unk20;
};

struct UnkOwner_14131acb0
{
    uint64_t unk00;
    UnkTable_14131acb0 table;
};

void BSCRC32_GenerateCRC(uint32_t* hash, uint64_t key, uint32_t seed);
void BSTScatterTableKernel_ConditionalRemoveAt_2(UnkTable_14131acb0* table, void* entries, uint32_t hash, uint64_t* key, bool* result);

void BSTHashMapBase_Remove(UnkOwner_14131acb0* owner, uint64_t* key)
{
    UnkTable_14131acb0* table = &owner->table;
    uint32_t hash;
    bool result;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    BSTScatterTableKernel_ConditionalRemoveAt_2(table, table->unk20, hash, key, &result);
}
}   // namespace f4m_14131acb0

// @f4 0x14131acf0
// BSTHashMapBase<BSTHashMapTraits<BSFixedString,BSTSmartPointer<`anonymous namespace'::CustomEventTargets,BSTSmartPointerIntrusiveRefCount>,BSTDefaultScatterTable<BSFixedString,BSTSmartPointer<`anonymou   bsthashmap.h:238
namespace f4m_14131ad00 {
struct Entry;
struct RemovalPolicy {};

struct Table
{
    uint32_t flags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeHint;
    Entry* chainEnd;
    void* allocator;
    Entry* entries;

    bool Remove(const uint64_t& key);
};

struct ScriptRegistry
{
    void* owner;
    Table table;

    bool BSTHashMapBase_Remove_2(const uint64_t& key);
};

void BSCRC32_GenerateCRC(uint32_t* hash, uint64_t key, uint32_t seed);
bool BSTScatterTableKernel_ConditionalRemoveAt_3(Table* table, Entry* entries, uint32_t hash,
                   const uint64_t& key, const RemovalPolicy& policy);

inline bool Table::Remove(const uint64_t& key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, key, 0);
    const RemovalPolicy policy;
    return BSTScatterTableKernel_ConditionalRemoveAt_3(this, entries, hash, key, policy);
}

bool ScriptRegistry::BSTHashMapBase_Remove_2(const uint64_t& key)
{
    return table.Remove(key);
}
}   // namespace f4m_14131ad00

// @f4 0x14131ad40
// BSTScatterTableKernel<BSTScatterTableTraits<BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount>,BSTSmartPointer<GameScript::Internal::CustomEventRelay,BSTSmartPointerIntrusiveRefCount>,   bstscattertable.h:691
namespace f4m_14131ad50 {
uintptr_t BSTScatterTableKernel_ConditionalRemoveAt_2(void* self, void* a, void* b, void* c, void* scratch);

uintptr_t BSTScatterTableKernel_Remove(void* self, void* a, void* b, void* c)
{
    uintptr_t scratch[1];
    return BSTScatterTableKernel_ConditionalRemoveAt_2(self, a, b, c, scratch);
}
}   // namespace f4m_14131ad50

// @f4 0x14131ad60
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,BSTSmartPointer<`anonymous namespace'::CustomEventTargets,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDef   bstscattertable.h:691
namespace f4m_14131ad70 {
uintptr_t BSTScatterTableKernel_ConditionalRemoveAt_3(void* self, void* a, void* b, void* c, void* scratch);

uintptr_t BSTScatterTableKernel_Remove_2(void* self, void* a, void* b, void* c)
{
    uintptr_t scratch[1];
    return BSTScatterTableKernel_ConditionalRemoveAt_3(self, a, b, c, scratch);
}
}   // namespace f4m_14131ad70

// @f4 0x14131ad80
// BSTScatterTableBase<BSTScatterTableTraits<BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount>,BSTSmartPointer<GameScript::Internal::CustomEventRelay,BSTSmartPointerIntrusiveRefCount>,BS   bstscattertable.h:1442
namespace f4m_14131ad90 {
extern "C" {
    void BSCRC32_GenerateCRC(uint32_t* outHash, uint64_t key, int seed);
    void BSTSmartPointer_op_assign_3(void* dst, const void* src);
    void BSTSmartPointer_op_assign(void* dst, const void* src);
    void BSTScatterTableDefaultKVStorage_dtor(void* slot);
}

struct Entry_14131ad90 {
    uint64_t key;
    uint64_t val;
    Entry_14131ad90* next;
};

struct Iter_14131ad90 {
    Entry_14131ad90* cur;
    Entry_14131ad90* end;
};


struct Table_14131ad90 {
    uint32_t pad00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t pad0c;
    Entry_14131ad90* sentinel;
    uint64_t pad18;
    Entry_14131ad90* entries;

    // src: reasoned name
    Iter_14131ad90 ScatterTable_Erase_14131ad90(Iter_14131ad90 pos);
};


// Erases an occupied entry from a 24-byte scatter-table and returns the next valid iterator.
Iter_14131ad90 Table_14131ad90::ScatterTable_Erase_14131ad90(Iter_14131ad90 pos)
{
    Entry_14131ad90* cur = pos.cur;
    if (cur) {
        Entry_14131ad90* next = cur->next;
        if (next) {
            Entry_14131ad90* toFree;
            if (next == sentinel) {
                uint32_t h;
                BSCRC32_GenerateCRC(&h, cur->key, 0);
                Entry_14131ad90* bucket = &entries[h & (capacity - 1)];
                if (bucket != cur) {
                    if (bucket->next != cur) {
                        do {
                            bucket = bucket->next;
                        } while (bucket->next != cur);
                    }
                    bucket->next = sentinel;
                }
                toFree = cur;
                ++cur;
            } else {
                BSTSmartPointer_op_assign_3(cur, next);
                BSTSmartPointer_op_assign(&cur->val, &next->val);
                cur->next = next->next;
                if (next < cur) {
                    ++cur;
                }
                toFree = next;
            }
            toFree->next = NULL;
            BSTScatterTableDefaultKVStorage_dtor(toFree);
            ++freeCount;
        }
        bool go = true;
        Entry_14131ad90* end = pos.end;
        while (go) {
            if (cur >= end || cur->next) {
                go = false;
            } else {
                ++cur;
            }
        }
    }
    Iter_14131ad90 ret;
    ret.cur = cur;
    ret.end = pos.end;
    return ret;
}
}   // namespace f4m_14131ad90

// @f4 0x14131ae80
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,BSTSmartPointer<`anonymous namespace'::CustomEventTargets,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefau   bstscattertable.h:1442
namespace f4m_14131ae90 {
extern "C" {
    void BSCRC32_GenerateCRC(uint32_t* outHash, uint64_t key, int seed);
    void BSFixedString_op_assign(void* dst, const void* src);
    void BSTSmartPointer_op_assign_2(void* dst, const void* src);
    void BSTScatterTableDefaultKVStorage_dtor_2(void* slot);
}

struct Entry_14131ae90 {
    uint64_t key;
    uint64_t val;
    Entry_14131ae90* next;
};

struct Iter_14131ae90 {
    Entry_14131ae90* cur;
    Entry_14131ae90* end;
};


struct Table_14131ae90 {
    uint32_t pad00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t pad0c;
    Entry_14131ae90* sentinel;
    uint64_t pad18;
    Entry_14131ae90* entries;

    // src: reasoned name
    Iter_14131ae90 ScatterTable_Erase_14131ae90(Iter_14131ae90 pos);
};


// Erases an occupied entry from a 24-byte scatter-table and returns the next valid iterator.
Iter_14131ae90 Table_14131ae90::ScatterTable_Erase_14131ae90(Iter_14131ae90 pos)
{
    Entry_14131ae90* cur = pos.cur;
    if (cur) {
        Entry_14131ae90* next = cur->next;
        if (next) {
            Entry_14131ae90* toFree;
            if (next == sentinel) {
                uint32_t h;
                BSCRC32_GenerateCRC(&h, cur->key, 0);
                Entry_14131ae90* bucket = &entries[h & (capacity - 1)];
                if (bucket != cur) {
                    if (bucket->next != cur) {
                        do {
                            bucket = bucket->next;
                        } while (bucket->next != cur);
                    }
                    bucket->next = sentinel;
                }
                toFree = cur;
                ++cur;
            } else {
                BSFixedString_op_assign(cur, next);
                BSTSmartPointer_op_assign_2(&cur->val, &next->val);
                cur->next = next->next;
                if (next < cur) {
                    ++cur;
                }
                toFree = next;
            }
            toFree->next = NULL;
            BSTScatterTableDefaultKVStorage_dtor_2(toFree);
            ++freeCount;
        }
        bool go = true;
        Entry_14131ae90* end = pos.end;
        while (go) {
            if (cur >= end || cur->next) {
                go = false;
            } else {
                ++cur;
            }
        }
    }
    Iter_14131ae90 ret;
    ret.cur = cur;
    ret.end = pos.end;
    return ret;
}
}   // namespace f4m_14131ae90

// @f4 0x14131af80
// BSTScatterTableBase<BSTScatterTableTraits<BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount>,BSTSmartPointer<GameScript::Internal::CustomEventRelay,BSTSmartPointerIntrusiveRefCount>,BS   bstscattertable.h:1159
namespace f4m_14131af90 {
struct HashMap_14131af90
{
	uint64_t unk00;  // 00
	uint64_t unk08;  // 08
	uint64_t unk10;  // 10
	uint64_t unk18;  // 18
	void* entries;   // 20
};

void BSCRC32_GenerateCRC(uint32_t* a_hash, void* a_key, uint32_t a_seed);
bool BSTScatterTableKernel_ConditionalRemoveAt_2(HashMap_14131af90* a_map, void* a_entries, uint32_t a_hash, void** a_key, bool* a_result);

bool BSTScatterTableBase_RemoveImpl(HashMap_14131af90* a_map, void** a_key)
{
	uint32_t hash;
	bool result;
	BSCRC32_GenerateCRC(&hash, *a_key, 0);
	return BSTScatterTableKernel_ConditionalRemoveAt_2(a_map, a_map->entries, hash, a_key, &result);
}
}   // namespace f4m_14131af90

// @f4 0x14131afd0
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,BSTSmartPointer<`anonymous namespace'::CustomEventTargets,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefau   bstscattertable.h:1159
namespace f4m_14131afe0 {
struct HashMap_14131afe0
{
	uint64_t unk00;  // 00
	uint64_t unk08;  // 08
	uint64_t unk10;  // 10
	uint64_t unk18;  // 18
	void* entries;   // 20
};

void BSCRC32_GenerateCRC(uint32_t* a_hash, void* a_key, uint32_t a_seed);
bool BSTScatterTableKernel_ConditionalRemoveAt_3(HashMap_14131afe0* a_map, void* a_entries, uint32_t a_hash, void** a_key, bool* a_result);

bool BSTScatterTableBase_RemoveImpl_2(HashMap_14131afe0* a_map, void** a_key)
{
	uint32_t hash;
	bool result;
	BSCRC32_GenerateCRC(&hash, *a_key, 0);
	return BSTScatterTableKernel_ConditionalRemoveAt_3(a_map, a_map->entries, hash, a_key, &result);
}
}   // namespace f4m_14131afe0

// @f4 0x14131b030
// BSTScatterTableBase<BSTScatterTableTraits<BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount>,BSTSmartPointer<GameScript::Internal::CustomEventRelay,BSTSmartPointerIntrusiveRefCount>,BS   bstscattertable.h:1030
namespace f4m_14131b040 {
struct Slot {
    uint64_t field_00;
    uint64_t field_08;
    uint64_t link;
};

struct SlotTable {
    uint32_t field_00;
    uint32_t capacity;
    uint32_t field_08;
    uint32_t field_0c;
    uint64_t field_10;
    uint64_t field_18;
    Slot* slots;
};

extern int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;

void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);

// Allocates the slot array of an empty table, sized to a power of two of at least the requested count.
void BSTScatterTableBase_ReserveImpl(SlotTable* table, uint32_t count)
{
    if (count == 0)
        return;
    if (table->slots != 0 || table->capacity != 0)
        return;
    uint32_t size = 1;
    uint32_t steps = 31;
    while (size < count) {
        if (steps-- == 0)
            break;
        size += size;
    }
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    Slot* slots = static_cast<Slot*>(DAT_1438cc980.Allocate(size * sizeof(Slot), 0, false));
    table->slots = slots;
    if (!slots)
        return;
    table->capacity = size;
    table->field_08 = size;
    table->field_0c = size;
    for (; size != 0; --size) {
        slots->link = 0;
        ++slots;
    }
}
}   // namespace f4m_14131b040

// @f4 0x14131b180
// BSTScatterTableDefaultKVStorage<BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount>,BSTSmartPointer<GameScript::Internal::CustomEventRelay,BSTSmartPointerIntrusiveRefCount> >::Set   bstscattertable.h:1621
namespace f4m_14131b190 {
extern "C" {
    void BSTSmartPointer_op_assign_3(void* param);
    void BSTSmartPointer_op_assign(void* param1, void* param2);
}

void BSTScatterTableDefaultKVStorage_Set(void* param, void* param2) {
    BSTSmartPointer_op_assign_3(param);
    BSTSmartPointer_op_assign((uint8_t*)param + 8, (uint8_t*)param2 + 8);
}
}   // namespace f4m_14131b190

// @f4 0x14131b1b0
// BSTScatterTableDefaultKVStorage<BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount>,BSTSmartPointer<GameScript::Internal::CustomEventRelay,BSTSmartPointerIntrusiveRefCount> >::Set   bstscattertable.h:1619
namespace f4m_14131b1c0 {
extern "C" {
    void BSTSmartPointer_op_assign_3(void* param);
    void BSTSmartPointer_op_assign(void* param1, void* param2);
}

void BSTScatterTableDefaultKVStorage_Set_2(void* param_rcx, void* param_rdx, void* param_r8) {
    void* rbx = param_rcx;
    void* rdi = param_r8;

    BSTSmartPointer_op_assign_3(rbx);

    void* arg_rcx = (uint8_t*)rbx + 0x8;
    void* arg_rdx = rdi;

    BSTSmartPointer_op_assign(arg_rcx, arg_rdx);
}
}   // namespace f4m_14131b1c0

// @f4 0x14131b1e0
// BSTScatterTableDefaultKVStorage<BSFixedString,BSTSmartPointer<`anonymous namespace'::CustomEventTargets,BSTSmartPointerIntrusiveRefCount> >::Set   bstscattertable.h:1621
namespace f4m_14131b1f0 {
extern "C" {
    void BSFixedString_op_assign(void* param);
    void BSTSmartPointer_op_assign_2(void* param1, void* param2);
}

void BSTScatterTableDefaultKVStorage_Set_3(void* param, void* param2) {
    BSFixedString_op_assign(param);
    BSTSmartPointer_op_assign_2((uint8_t*)param + 8, (uint8_t*)param2 + 8);
}
}   // namespace f4m_14131b1f0

// @f4 0x14131b210
// BSTScatterTableDefaultKVStorage<BSFixedString,BSTSmartPointer<`anonymous namespace'::CustomEventTargets,BSTSmartPointerIntrusiveRefCount> >::Set   bstscattertable.h:1619
namespace f4m_14131b220 {
extern "C" {
    void BSFixedString_op_assign(void* param);
    void BSTSmartPointer_op_assign_2(void* param1, void* param2);
}

void BSTScatterTableDefaultKVStorage_Set_4(void* param_rcx, void* param_rdx, void* param_r8) {
    void* rbx = param_rcx;
    void* rdi = param_r8;

    BSFixedString_op_assign(rbx);

    void* arg_rcx = (uint8_t*)rbx + 0x8;
    void* arg_rdx = rdi;

    BSTSmartPointer_op_assign_2(arg_rcx, arg_rdx);
}
}   // namespace f4m_14131b220

// @f4 0x14131b260
// BSTScatterTableKernel<BSTScatterTableTraits<BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount>,BSTSmartPointer<GameScript::Internal::CustomEventRelay,BSTSmartPointerIntrusiveRefCount>,   bstscattertable.h:370
namespace f4m_14131b270 {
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
bool BSTScatterTableKernel_SetAt_3(ScatterTable* table, ScatterEntry* entries, uint32_t hash, const ScatterEntry* source)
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
}   // namespace f4m_14131b270

// @f4 0x14131b3b0
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,BSTSmartPointer<`anonymous namespace'::CustomEventTargets,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDef   bstscattertable.h:370
namespace f4m_14131b3c0 {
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
bool BSTScatterTableKernel_SetAt_4(ScatterTable* table, ScatterEntry* entries, uint32_t hash, const ScatterEntry* source)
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
}   // namespace f4m_14131b3c0

// @f4 0x14131b500
// BSTScatterTableBase<BSTScatterTableTraits<BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount>,BSTSmartPointer<GameScript::Internal::CustomEventRelay,BSTSmartPointerIntrusiveRefCount>,BS   bstscattertable.h:1077
namespace f4m_14131b510 {
struct HashMap_14131b510
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt(HashMap_14131b510* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash(HashMap_14131b510* map);

void BSTScatterTableBase_SetAtImpl_3(HashMap_14131b510* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt(map, map->entries, keyHash, key, value, &result))
        BSTScatterTableBase_Rehash(map);
}
}   // namespace f4m_14131b510

// @f4 0x14131b590
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,BSTSmartPointer<`anonymous namespace'::CustomEventTargets,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefau   bstscattertable.h:1077
namespace f4m_14131b5a0 {
struct Entry
{
    const void* key;
    void* value;
    Entry* next;
};

void BSCRC32_GenerateCRC(uint32_t* hash, const void* key, uint32_t seed);

struct FunctionTable
{
    uint32_t tableFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t nextFree;
    Entry* chainEnd;
    void* allocator;
    Entry* entries;

    bool BSTScatterTableKernel_SetAt_2(Entry* storage, uint32_t hash, const void* const& key,
                       void* const& value, bool* inserted);
    void BSTScatterTableBase_Rehash_2();
    void BSTScatterTableBase_SetAtImpl_4(const void* const& key, void* const& value);
};

void FunctionTable::BSTScatterTableBase_SetAtImpl_4(const void* const& key, void* const& value)
{
    uint32_t hashValue;
    BSCRC32_GenerateCRC(&hashValue, key, 0);
    const uint32_t hash = hashValue;
    bool inserted;
    while (!BSTScatterTableKernel_SetAt_2(entries, hash, key, value, &inserted))
        BSTScatterTableBase_Rehash_2();
}
}   // namespace f4m_14131b5a0

// @f4 0x14131b860
// std::_Func_impl<std::_Callable_obj<<lambda_b71d28fc0f58e163d52c746c9185a6bc>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_N   functional:239
namespace f4m_14131b870 {
// vtable of the _Func_impl for this lambda
extern const void* const DAT_142d8f748;

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

void MemoryManager_UpdateInitState(void* pool, int* initState);
void* MemoryManager_GetThreadScrapHeap(void* pool);
void* ScrapHeap_Allocate(void* scrapHeap, size_t size, size_t alignment);

// The thread scrap-heap STL allocator the function object was built with.
struct ThreadScrapSTLAllocator {
    ThreadScrapSTLAllocator() : unused(0) {}
    void* allocate(size_t size)
    {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        return ScrapHeap_Allocate(MemoryManager_GetThreadScrapHeap(DAT_1438cc980), size, 8);
    }
    volatile uint32_t unused;
};

// The stored function object: the vtable followed by the lambda's four captures.
struct ScriptArrayCallbackImpl4 {
    const void* vtable;
    void* capture0;
    void* capture1;
    void* capture2;
    void* capture3;
    ThreadScrapSTLAllocator allocator;
};

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_b71d28fc0f58e163d52c746c9185a6bc>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Copy): copies the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl4* ThreadScrapFunction_b71d28fc_Copy(const ScriptArrayCallbackImpl4* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl4* copy = static_cast<ScriptArrayCallbackImpl4*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl4*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl4)));
    }
    if (copy) {
        copy->vtable = &DAT_142d8f748;
        copy->capture0 = impl->capture0;
        copy->capture1 = impl->capture1;
        copy->capture2 = impl->capture2;
        copy->capture3 = impl->capture3;
    }
    return copy;
}
}   // namespace f4m_14131b870

// @f4 0x14131b8f0
// std::_Func_impl<std::_Callable_obj<<lambda_b71d28fc0f58e163d52c746c9185a6bc>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_N   functional:239
namespace f4m_14131b900 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_b71d28fc...>, BSTThreadScrapSTLAllocator<void>, ...>,
// virtual slot 4: _Delete_this (VS2012 <functional>: destroy through the virtual destructor, then hand
// the block back to the thread scrap heap).

extern int DAT_1438cce00;           // MemoryManager singleton init state
extern char DAT_1438cc980;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void* MemoryManager_GetThreadScrapHeap(void* manager);
void ScrapHeap_Deallocate(void* heap, void* block);

struct BSTThreadScrapSTLAllocator
{
    BSTThreadScrapSTLAllocator() : state(0) {}
    BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator&) {}
    ~BSTThreadScrapSTLAllocator() {}
    template <class T> void destroy(T* object) { object->~T(); }
    void deallocate(void* block, size_t)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        ScrapHeap_Deallocate(MemoryManager_GetThreadScrapHeap(&DAT_1438cc980), block);
    }
    int state;   // set by the default constructor; copies leave it unset
};

struct Lambdab71d28fcFuncImpl
{
    virtual Lambdab71d28fcFuncImpl* _Copy(void* where) = 0;
    virtual Lambdab71d28fcFuncImpl* _Move(void* where) = 0;
    virtual int _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~Lambdab71d28fcFuncImpl() {}

    void* callee;
    BSTThreadScrapSTLAllocator allocator;
};

void Lambdab71d28fcFuncImpl::_Delete_this(bool deallocate)
{
    BSTThreadScrapSTLAllocator al = allocator;
    al.destroy(this);
    if (deallocate)
        al.deallocate(this, 1);
}
}   // namespace f4m_14131b900

// @f4 0x14131b950
// std::_Func_impl<std::_Callable_obj<<lambda_b71d28fc0f58e163d52c746c9185a6bc>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_N   functional:239
namespace f4m_14131b960 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void lambda_b71d28fc_op_call(void*);

void std_Func_impl_Do_call(Object* apArg1)
{
    lambda_b71d28fc_op_call(&apArg1->m8);
}
}   // namespace f4m_14131b960

// @f4 0x14131b960
// std::_Callable_base<<lambda_b71d28fc0f58e163d52c746c9185a6bc>,0>::_Get   xrefwrap:326
namespace f4m_14131b970 {
void* std_Callable_base_Get(void* value)
{
    return value;
}
}   // namespace f4m_14131b970

// @f4 0x14131b970
// std::_Callable_base<<lambda_b71d28fc0f58e163d52c746c9185a6bc>,0>::_Get   xrefwrap:321
namespace f4m_14131b980 {
void* std_Callable_base_Get_2(void* value)
{
    return value;
}
}   // namespace f4m_14131b980

// @f4 0x14131b980
// std::_Func_impl<std::_Callable_obj<<lambda_b71d28fc0f58e163d52c746c9185a6bc>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_N   functional:239
namespace f4m_14131b990 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_14131b990

// @f4 0x14131b990
// std::_Func_impl<std::_Callable_obj<<lambda_b71d28fc0f58e163d52c746c9185a6bc>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_N   functional:239
namespace f4m_14131b9a0 {
// vtable of the _Func_impl for this lambda
extern const void* const DAT_142d8f748;

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

void MemoryManager_UpdateInitState(void* pool, int* initState);
void* MemoryManager_GetThreadScrapHeap(void* pool);
void* ScrapHeap_Allocate(void* scrapHeap, size_t size, size_t alignment);

// The thread scrap-heap STL allocator the function object was built with.
struct ThreadScrapSTLAllocator {
    ThreadScrapSTLAllocator() : unused(0) {}
    void* allocate(size_t size)
    {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        return ScrapHeap_Allocate(MemoryManager_GetThreadScrapHeap(DAT_1438cc980), size, 8);
    }
    volatile uint32_t unused;
};

// The stored function object: the vtable followed by the lambda's four captures.
struct ScriptArrayCallbackImpl4 {
    const void* vtable;
    void* capture0;
    void* capture1;
    void* capture2;
    void* capture3;
    ThreadScrapSTLAllocator allocator;
};

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_b71d28fc0f58e163d52c746c9185a6bc>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Move): moves the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl4* ThreadScrapFunction_b71d28fc_Move(const ScriptArrayCallbackImpl4* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl4* copy = static_cast<ScriptArrayCallbackImpl4*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl4*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl4)));
    }
    if (copy) {
        copy->vtable = &DAT_142d8f748;
        copy->capture0 = impl->capture0;
        copy->capture1 = impl->capture1;
        copy->capture2 = impl->capture2;
        copy->capture3 = impl->capture3;
    }
    return copy;
}
}   // namespace f4m_14131b9a0

// @f4 0x14131ba20
// std::_Func_impl<std::_Callable_obj<<lambda_b71d28fc0f58e163d52c746c9185a6bc>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_N   functional:239
namespace f4m_14131ba30 {
// src: reasoned name

extern unsigned char DAT_14380db30[];

void* std_Func_impl_Target_type()
{
    return DAT_14380db30;
}
}   // namespace f4m_14131ba30

// @f4 0x14131ba30
// BSTThreadScrapSTLAllocator<std::_Func_impl<std::_Callable_obj<<lambda_b71d28fc0f58e163d52c746c9185a6bc>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,   bstscrapstlallocator.h:105
namespace f4m_14131ba40 {
struct MemoryManager;
struct ScrapHeap;

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
void* ScrapHeap_Allocate(ScrapHeap* heap, size_t bytes, size_t alignment);

struct ScratchEntryAllocator
{
    void* BSTThreadScrapSTLAllocator_allocate(size_t count);
};

void* ScratchEntryAllocator::BSTThreadScrapSTLAllocator_allocate(size_t count)
{
    const size_t entrySize = 48;
    const size_t entryAlignment = 8;
    const size_t bytes = count * entrySize;

    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&DAT_1438cc980);
    return ScrapHeap_Allocate(heap, bytes, entryAlignment);
}
}   // namespace f4m_14131ba40

// @f4 0x14131ba80
// BSTThreadScrapSTLAllocator<std::_Func_impl<std::_Callable_obj<<lambda_b71d28fc0f58e163d52c746c9185a6bc>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,   bstscrapstlallocator.h:114
namespace f4m_14131ba90 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void ScrapHeap_Deallocate(ScrapHeap* heap, void* block);

void BSTThreadScrapSTLAllocator_deallocate(ScrapAllocator*, void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&DAT_1438cc980);
    ScrapHeap_Deallocate(heap, block);
}
}   // namespace f4m_14131ba90

// @f4 0x142ad3250
// BSScript::Constants::`dynamic initializer for 'sBaseObjectNameC''   bsscriptconstants.h:46
namespace f4m_142ad3260 {
class BSFixedString;

extern BSFixedString sBaseObjectNameC_f;
extern void BSFixedString_ctor(BSFixedString* value, const char* text);
extern void BSScript_Constants_destroy_sBaseObjectNameC();
extern int atexit_f(void (*cleanup)());

void BSScript_Constants_init_sBaseObjectNameC()
{
    BSFixedString_ctor(&sBaseObjectNameC_f, "ScriptObject");
    atexit_f(BSScript_Constants_destroy_sBaseObjectNameC);
}
}   // namespace f4m_142ad3260

// @f4 0x142ad3280
// BSScript::Constants::`dynamic initializer for 'sEmptyStateNameC''   bsscriptconstants.h:42
namespace f4m_142ad3290 {
extern unsigned char DAT_142c4bb83[];
extern unsigned char sEmptyStateNameC_f[];
void BSFixedString_ctor(void*, void*);
void atexit_f(void (*)());
void BSScript_Constants_destroy_sEmptyStateNameC();

void BSScript_Constants_init_sEmptyStateNameC()
{
    BSFixedString_ctor(sEmptyStateNameC_f, DAT_142c4bb83);
    atexit_f(BSScript_Constants_destroy_sEmptyStateNameC);
}
}   // namespace f4m_142ad3290

// @f4 0x142ad32b0
// BSScript::Constants::`dynamic initializer for 'sSelfVarNameC''   bsscriptconstants.h:45
namespace f4m_142ad32c0 {
class BSFixedString;

extern BSFixedString sSelfVarNameC_f;
extern void BSFixedString_ctor(BSFixedString* value, const char* text);
extern void BSScript_Constants_destroy_sSelfVarNameC();
extern int atexit_f(void (*cleanup)());

void BSScript_Constants_init_sSelfVarNameC()
{
    BSFixedString_ctor(&sSelfVarNameC_f, "self");
    atexit_f(BSScript_Constants_destroy_sSelfVarNameC);
}
}   // namespace f4m_142ad32c0

// @f4 0x142ad32e0
// BSScript::Constants::`dynamic initializer for 'sStateVarNameC''   bsscriptconstants.h:44
namespace f4m_142ad32f0 {
class BSFixedString;

extern BSFixedString sStateVarNameC_f;
extern void BSFixedString_ctor(BSFixedString* value, const char* text);
extern void BSScript_Constants_destroy_sStateVarNameC();
extern int atexit_f(void (*cleanup)());

void BSScript_Constants_init_sStateVarNameC()
{
    BSFixedString_ctor(&sStateVarNameC_f, "::State");
    atexit_f(BSScript_Constants_destroy_sStateVarNameC);
}
}   // namespace f4m_142ad32f0

// @f4 0x142ad3310
// BSScript::Constants::`dynamic initializer for 'sUngroupedPropertyGroupNameC''   bsscriptconstants.h:43
namespace f4m_142ad3320 {
struct FixedString;
extern FixedString sUngroupedPropertyGroupNameC_f;

void BSFixedString_ctor(FixedString* string, const char* text);
void BSScript_Constants_destroy_sUngroupedPropertyGroupNameC();
int atexit_f(void (*cleanup)());

int BSScript_Constants_init_sUngroupedPropertyGroupNameC()
{
    BSFixedString_ctor(&sUngroupedPropertyGroupNameC_f, "");
    return atexit_f(BSScript_Constants_destroy_sUngroupedPropertyGroupNameC);
}
}   // namespace f4m_142ad3320

// @f4 0x142ad3340
// ScriptShared::`dynamic initializer for 'sUserFlagConditional''   bgsgamescriptutils.h:49
namespace f4m_142ad3350 {
class BSFixedString;

extern BSFixedString sUserFlagConditional_f;
extern void BSFixedString_ctor(BSFixedString* value, const char* text);
extern void ScriptShared_destroy_sUserFlagConditional();
extern int atexit_f(void (*cleanup)());

void ScriptShared_init_sUserFlagConditional()
{
    BSFixedString_ctor(&sUserFlagConditional_f, "conditional");
    atexit_f(ScriptShared_destroy_sUserFlagConditional);
}
}   // namespace f4m_142ad3350

// @f4 0x142bf73c0
// BSScript::Constants::`dynamic atexit destructor for 'sBaseObjectNameC''
namespace f4m_142bf73d0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sBaseObjectNameC_f;
void BSFixedString_dtor(void *object);

void BSScript_Constants_destroy_sBaseObjectNameC() { BSFixedString_dtor(&sBaseObjectNameC_f); }
}   // namespace f4m_142bf73d0

// @f4 0x142bf73d0
// BSScript::Constants::`dynamic atexit destructor for 'sEmptyStateNameC''
namespace f4m_142bf73e0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sEmptyStateNameC_f;
void BSFixedString_dtor(void *object);

void BSScript_Constants_destroy_sEmptyStateNameC() { BSFixedString_dtor(&sEmptyStateNameC_f); }
}   // namespace f4m_142bf73e0

// @f4 0x142bf73e0
// BSScript::Constants::`dynamic atexit destructor for 'sSelfVarNameC''
namespace f4m_142bf73f0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sSelfVarNameC_f;
void BSFixedString_dtor(void *object);

void BSScript_Constants_destroy_sSelfVarNameC() { BSFixedString_dtor(&sSelfVarNameC_f); }
}   // namespace f4m_142bf73f0

// @f4 0x142bf73f0
// BSScript::Constants::`dynamic atexit destructor for 'sStateVarNameC''
namespace f4m_142bf7400 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sStateVarNameC_f;
void BSFixedString_dtor(void *object);

void BSScript_Constants_destroy_sStateVarNameC() { BSFixedString_dtor(&sStateVarNameC_f); }
}   // namespace f4m_142bf7400

// @f4 0x142bf7400
// BSScript::Constants::`dynamic atexit destructor for 'sUngroupedPropertyGroupNameC''
namespace f4m_142bf7410 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sUngroupedPropertyGroupNameC_f;
void BSFixedString_dtor(void *object);

void BSScript_Constants_destroy_sUngroupedPropertyGroupNameC_2() { BSFixedString_dtor(&sUngroupedPropertyGroupNameC_f); }
}   // namespace f4m_142bf7410

// @f4 0x142bf7410
// ScriptShared::`dynamic atexit destructor for 'sUserFlagConditional''
namespace f4m_142bf7420 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sUserFlagConditional_f;
void BSFixedString_dtor(void *object);

void ScriptShared_destroy_sUserFlagConditional() { BSFixedString_dtor(&sUserFlagConditional_f); }
}   // namespace f4m_142bf7420
