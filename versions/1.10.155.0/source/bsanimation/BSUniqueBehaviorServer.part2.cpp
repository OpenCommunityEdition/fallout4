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
