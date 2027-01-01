#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <atomic>
#include <intrin.h>
#include <stdint.h>
#include "TESForm.h"
#include <string.h>
#include <new>
#include <memory>
#include <utility>
#include "BSFixedString.h"
#include "Setting.h"
#include "MemoryManager.h"
#include "BSIntrusiveRefCounted.h"
#include "BSTArray_inst.h"
#include <cstdint>

// @f4 0x1412ec820
// GameScript::`anonymous namespace'::HitFilter::PassesFilter   bgsgamescriptcombateventhandler.cpp:347
namespace f4m_1412ec830 {
struct Filter_1412ec830
{
    void* source;
    uint32_t primaryId;
    uint32_t secondaryId;
    uint32_t firstMode;
    uint32_t secondMode;
    uint32_t thirdMode;
    uint32_t fourthMode;
    uint8_t invertResult;
};

struct FormObject_1412ec830
{
    uint8_t unk00[0x1a];
    uint8_t formType;
};

struct FilterLambda_1412ec830
{
    bool* matched;
    void** target;
};

bool GameScript_FormPassesFilter_2(void* context, void* source, void* extra);
FormObject_1412ec830* TESForm_GetFormByNumericID(uint32_t formId);
bool GameScript_SimpleFormPassesFilter(void* target, void* form);
void BGSListForm_ForEachIDAndItemInList(void* form, const FilterLambda_1412ec830& lambda);

static __forceinline bool ModeMatches_1412ec830(uint32_t mode, bool flag)
{
    if (mode == 0)
        return true;
    if (flag)
    {
        if (mode == 1)
            return true;
        return false;
    }
    if (mode == 2)
        return true;
    return false;
}

static __forceinline bool TargetMatches_1412ec830(uint32_t formId, void* target)
{
    FormObject_1412ec830* form = TESForm_GetFormByNumericID(formId);
    void* targetSlot = target;
    bool matched = (form == 0);
    if (matched)
        return true;
    if (target == 0)
        return false;
    if (form->formType == 0x5e)
    {
        FilterLambda_1412ec830 lambda;
        lambda.matched = &matched;
        lambda.target = &targetSlot;
        BGSListForm_ForEachIDAndItemInList(form, lambda);
        return matched;
    }
    return GameScript_SimpleFormPassesFilter(target, form);
}

bool GameScript_HitFilter_PassesFilter(Filter_1412ec830* filter, void* context, void* firstTarget, void* secondTarget,
                   bool firstFlag, bool secondFlag, bool thirdFlag, bool fourthFlag, void* extra)
{
    bool matched = ModeMatches_1412ec830(filter->firstMode, firstFlag)
        && ModeMatches_1412ec830(filter->secondMode, secondFlag)
        && ModeMatches_1412ec830(filter->thirdMode, thirdFlag)
        && ModeMatches_1412ec830(filter->fourthMode, fourthFlag)
        && GameScript_FormPassesFilter_2(context, filter->source, extra)
        && TargetMatches_1412ec830(filter->primaryId, firstTarget)
        && TargetMatches_1412ec830(filter->secondaryId, secondTarget);
    return filter->invertResult ? matched : !matched;
}
}   // namespace f4m_1412ec830

// @f4 0x1412f0ae0
// <lambda_7afa60fa4da988fe1a0e7577cf1a647a>::operator()   bgsgamescriptcombateventhandler.cpp:1945
namespace f4m_1412f0af0 {
extern __declspec(thread) uint32_t etMemContextS;

struct Context1412f0af0 {
    uint8_t unk00[0x20];
    void* owner;  // 20
};

void* TESHitEvent_GetMaterial(void* source) throw();

struct Target1412f0af0 {
    uint8_t unk00[0x10];
    struct Queue {
        void BSTScatterTableBase_ConditionalRemoveImpl(const void* job) throw();

        // Queues a job given as a callable.
        template <class Fn> void Push(const Fn& job) { BSTScatterTableBase_ConditionalRemoveImpl(&job); }
    } queue;  // 10
};

// The values this callback was given: the context, a pointer passed on as is, then values by address.
struct Callback1412f0af0 {
    Context1412f0af0* context;   // 00
    void* extra;                 // 08
    uint64_t* first;             // 10
    uint64_t* second;            // 18
    uint64_t* third;             // 20
    uint8_t* flagA;              // 28
    uint8_t* flagB;              // 30
    uint8_t* flagC;              // 38
    uint8_t* flagD;              // 40
    void* source;                // 48

    void lambda_7afa60fa_op_call(Target1412f0af0*& target);
};

// Copies the captured values and queues a job holding them (copies by address, the rest by value) on the target,
// with the thread's allocation context set to 0x12 meanwhile.
void Callback1412f0af0::lambda_7afa60fa_op_call(Target1412f0af0*& target)
{
    void* owner = context->owner;
    Target1412f0af0* destination = target;
    void* result = TESHitEvent_GetMaterial(source);
    uint8_t d = *flagD;
    uint8_t c = *flagC;
    uint8_t b = *flagB;
    uint8_t a = *flagA;
    uint64_t t = *third;
    uint64_t s = *second;
    uint64_t f = *first;
    void* forwarded = extra;
    uint32_t previous = etMemContextS;
    etMemContextS = 0x12;
    destination->queue.Push([&f, &s, &t, &a, &b, &c, &d, owner, forwarded, result]() {
        // The job's work runs in its own function; this body only names the captures.
        (void)f, (void)s, (void)t, (void)a, (void)b, (void)c, (void)d, (void)owner, (void)forwarded, (void)result;
    });
    etMemContextS = previous;
}
}   // namespace f4m_1412f0af0

// @f4 0x1412f1000
// <lambda_8673ede6cff7838b2b7aa00f320930a1>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1412f1010 {
extern unsigned char* DAT_1458cd0a0;
void BSResource_Streamer_RescheduleEntry(void* apList, void* apObject, unsigned int auiValue);

bool lambda_8673ede6_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_1412f1010

// @f4 0x1412f1a20
// <lambda_c9fd2939ae2795e9ae2687b1d8128b17>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1412f1a30 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_c9fd2939_op_call(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458cd0a0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_1412f1a30

// @f4 0x1412f5330
// BSTScatterTableBase<BSTScatterTableTraits<unsigned __int64,BSTSmartPointer<GameScript::Internal::HitRegistrationList,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDe   bstscattertable.h:1181
namespace f4m_1412f5340 {
namespace BSCRC32
{
    void GenerateCRC(unsigned int& crc, uint64_t key, unsigned int seed); // src: PC_PDB_2019 0x141b10830
}

struct HitFilterEntry;
struct HitFilterValue;

struct HitFilterTable
{
    uint32_t growthSize;
    uint32_t capacity;
    uint32_t freeCount;
};

struct HitFilterFunctor
{
    uint64_t targetHandle;
};

void BSTScatterTableBase_ConditionalRemoveImpl_2(HitFilterTable* table, const HitFilterFunctor& functor);
void BSTScatterTableKernel_NoOpFunctor_5(HitFilterEntry* entry, HitFilterValue* value);
void BSTScatterTableBase_KillTable_4(HitFilterTable* table, void (*destroy)(HitFilterEntry*, HitFilterValue*), bool freeStorage);

namespace GameScript
{
    namespace Internal
    {
        // src: PC_PDB_2019 0x1412ffea0
        class HitRegistrationList
        {
        public:
            long refCount;
            uint32_t flags;
            void* context;
            HitFilterTable filters;

            void Release()
            {
                if (_InterlockedDecrement(&refCount) == 0)
                {
                    BSTScatterTableBase_KillTable_4(&filters, BSTScatterTableKernel_NoOpFunctor_5, true);
                    MemoryManager::Instance().Deallocate(this, false);
                }
            }
        };
    }
}

struct BSTSmartPointerIntrusiveRefCount {};

template <class T, class RefCountPolicy>
class BSTSmartPointer
{
public:
    const BSTSmartPointer& operator=(const BSTSmartPointer& other);

    T* pObject;

    void Release()
    {
        T* old = pObject;
        if (old)
        {
            old->Release();
        }
    }
};

typedef BSTSmartPointer<GameScript::Internal::HitRegistrationList, BSTSmartPointerIntrusiveRefCount>
    HitRegistrationListPtr;

struct HitRegistrationEntry
{
    uint64_t key;
    HitRegistrationListPtr value;
    HitRegistrationEntry* next;
};

struct HitRegistrationFunctor
{
    uint64_t targetHandle;

    uint32_t operator()(const uint64_t& key, const HitRegistrationListPtr& value, bool& shouldDelete) const
    {
        uint64_t target = targetHandle;
        shouldDelete = (key == target);
        if (!shouldDelete)
        {
            GameScript::Internal::HitRegistrationList* list = value.pObject;
            if (list)
            {
                HitFilterFunctor filter = { target };
                BSTScatterTableBase_ConditionalRemoveImpl_2(&list->filters, filter);
                HitFilterTable& filters = value.pObject->filters;
                shouldDelete = (filters.capacity - filters.freeCount == 0);
            }
        }
        return 1;
    }
};

// src: PC_PDB_2019 0x1412f5340
struct HitRegistrationTable
{
    uint32_t growthSize;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    HitRegistrationEntry* sentinel;
    uint8_t minCapacity;
    HitRegistrationEntry* pTable;

    struct Iterator
    {
        HitRegistrationEntry* current;
        HitRegistrationEntry* end;

        Iterator() : current(0), end(0) {}

        void SkipEmpty()
        {
            bool occupied = false;
            while (!occupied && current < end)
            {
                if (current->next)
                    occupied = true;
                else
                    ++current;
            }
        }
    };

    Iterator Begin()
    {
        Iterator it;
        if (pTable)
        {
            it.current = pTable;
            it.end = pTable + capacity;
            it.SkipEmpty();
        }
        return it;
    }

    HitRegistrationEntry* EndPtr() const
    {
        return pTable ? pTable + capacity : 0;
    }

    void ConditionalRemoveImpl(const HitRegistrationFunctor& aFunctor);
};

// src: PC_PDB_2019 0x1412f5340
void HitRegistrationTable::ConditionalRemoveImpl(const HitRegistrationFunctor& aFunctor)
{
    Iterator initial = Begin();
    Iterator curr;
    curr.current = initial.current;
    HitRegistrationEntry* tableEnd = initial.end;
    HitRegistrationEntry* endPtr = EndPtr();
    uint32_t result = 1;

    while (curr.current != endPtr && result == 1)
    {
        HitRegistrationEntry* const& currentEntry = curr.current;
        bool bshouldDelete = false;
        result = aFunctor(currentEntry->key, currentEntry->value, bshouldDelete);
        if (bshouldDelete)
        {
            HitRegistrationEntry* entry = curr.current;
            HitRegistrationEntry* next = entry->next;
            if (next)
            {
                HitRegistrationEntry* toClear;
                if (next == sentinel)
                {
                    uint32_t hash;
                    BSCRC32::GenerateCRC(hash, entry->key, 0);
                    HitRegistrationEntry* bucket = pTable + (hash & (capacity - 1));
                    if (bucket != entry)
                    {
                        while (bucket->next != entry)
                        {
                            bucket = bucket->next;
                        }
                        bucket->next = sentinel;
                    }
                    toClear = entry;
                    ++entry;
                }
                else
                {
                    *entry = *next;
                    if (next < entry)
                    {
                        ++entry;
                    }
                    toClear = next;
                }
                toClear->next = 0;
                toClear->value.Release();
                ++freeCount;
            }
            bool occupied = false;
            while (!occupied && entry < tableEnd)
            {
                if (entry->next)
                    occupied = true;
                else
                    ++entry;
            }
            curr.current = entry;
        }
        else
        {
            do
            {
                ++curr.current;
            } while (curr.current < tableEnd ? !curr.current->next : false);
        }
    }
}
}   // namespace f4m_1412f5340

// @f4 0x1412f5ae0
// BSTScatterTableBase<BSTScatterTableTraits<unsigned __int64,BSTSmartPointer<GameScript::Internal::HitRegistrationList,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDe   bstscattertable.h:1181
namespace f4m_1412f5530 {
namespace GameScript {
namespace Internal {
struct MagicEffectApplyRegistrationList;
}
} // namespace GameScript
using GameScript::Internal::MagicEffectApplyRegistrationList;
struct Entry {
  unsigned __int64 key;
  MagicEffectApplyRegistrationList *value;
  Entry *next;
};
struct MemoryManager;
extern char DAT_1438cc980[];
extern unsigned DAT_1438cce00;
extern void BSCRC32_GenerateCRC(unsigned &, unsigned __int64, unsigned);
extern bool BSTScatterTableKernel_ConditionalRemoveAt_3(void *, Entry *, unsigned, const unsigned __int64 *,
                          void *);
extern void *BSTSmartPointer_op_assign_2(void *, void *);
extern void BSTScatterTableBase_KillTable_6(void *, void (*)(void *, void *), bool);
extern void BSTScatterTableKernel_NoOpFunctor_6(void *, void *);
extern void MemoryManager_UpdateInitState(char *, unsigned *);
extern void MemoryManager_Deallocate(char *, void *, bool);
struct InnerTable {
  unsigned policy, capacity, freeCount, lastFree;
  Entry *sentinel;
  void *allocator;
  Entry *pTable;
  bool Remove(const unsigned __int64 &k) {
    unsigned hash;
    BSCRC32_GenerateCRC(hash, k, 0);
    char always;
    return BSTScatterTableKernel_ConditionalRemoveAt_3(this, pTable, hash, &k, &always);
  }
  unsigned size() const { return capacity - freeCount; }
  bool empty() const { return size() == 0; }
};
namespace GameScript {
namespace Internal {
struct MagicEffectApplyRegistrationList {
  long references;
  long pad[3];
  InnerTable table;
};
} // namespace Internal
} // namespace GameScript
struct RemoveKey {
  const unsigned __int64 &key;
  bool operator()(const unsigned __int64 &, MagicEffectApplyRegistrationList *const &value) const {
    if (!value)
      return true;
    value->table.Remove(key);
    return value->table.empty();
  }
};
static inline bool IsEmpty(Entry *p, Entry *end) { return p < end && !p->next; }
static inline Entry *Seek(Entry *p, Entry *end) {
  while (IsEmpty(p, end))
    ++p;
  return p;
}
struct Cursor {
  Entry *p, *limit;
  Cursor() : p(0), limit(0) {}
};
struct Table {
  unsigned policy, capacity, freeCount, lastFree;
  Entry *sentinel;
  void *allocator;
  Entry *pTable;
};
void BSTScatterTableBase_ConditionalRemoveImpl_6(Table *table, const RemoveKey &aFunctor) {
  Entry *first = 0, *bound = 0;
  if (table->pTable) {
    bound = table->pTable + table->capacity;
    first = Seek(table->pTable, bound);
  }
  Cursor iter;
  iter.p = first;
  iter.limit = bound;
  Entry *&curr = iter.p;
  Entry *limit = iter.limit;
  Entry *end = table->pTable ? table->pTable + table->capacity : 0;
  while (curr != end) {
    if (aFunctor(curr->key, curr->value)) {
      Entry *following = curr;
      if (curr) {
        Entry *next = curr->next;
        if (next) {
          Entry *removed;
          if (next == table->sentinel) {
            unsigned hash;
            BSCRC32_GenerateCRC(hash, curr->key, 0);
            Entry *chain = table->pTable + (hash & (table->capacity - 1));
            if (chain != curr) {
              while (chain->next != curr)
                chain = chain->next;
              chain->next = table->sentinel;
            }
            removed = curr;
          } else {
            curr->key = next->key;
            BSTSmartPointer_op_assign_2(&curr->value, &next->value);
            curr->next = next->next;
            removed = next;
            if (next >= curr)
              goto clearEntry;
          }
          ++following;
        clearEntry:
          removed->next = 0;
          MagicEffectApplyRegistrationList *old = removed->value;
          if (old) {
            if (!_InterlockedDecrement(&old->references)) {
              BSTScatterTableBase_KillTable_6(&old->table, BSTScatterTableKernel_NoOpFunctor_6, true);
              if (DAT_1438cce00 != 2)
                MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
              MemoryManager_Deallocate(DAT_1438cc980, old, false);
            }
          }
          ++table->freeCount;
        }
        following = Seek(following, limit);
      }
      curr = following;
    } else {
      do {
        ++curr;
      } while (IsEmpty(curr, limit));
    }
  }
}
}   // namespace f4m_1412f5530

// @f4 0x1412f5d10
// BSTScatterTableBase<BSTScatterTableTraits<unsigned __int64,BSTSmartPointer<GameScript::Internal::RadiationDamageRegistrationList,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTSc   bstscattertable.h:1181
namespace f4m_1412f5760 {
namespace GameScript {
namespace Internal {
struct RadiationDamageRegistrationList;
}
} // namespace GameScript
using GameScript::Internal::RadiationDamageRegistrationList;
struct Entry {
  unsigned __int64 key;
  RadiationDamageRegistrationList *value;
  Entry *next;
};
struct MemoryManager;
extern char DAT_1438cc980[];
extern unsigned DAT_1438cce00;
extern void BSCRC32_GenerateCRC(unsigned &, unsigned __int64, unsigned);
extern bool BSTScatterTableKernel_ConditionalRemoveAt(void *, Entry *, unsigned, const unsigned __int64 *,
                          void *);
extern void *BSTSmartPointer_op_assign_3(void *, void *);
extern void BSTScatterTableBase_KillTable_5(void *, void (*)(void *, void *), bool);
extern void BSTScatterTableKernel_NoOpFunctor_4(void *, void *);
extern void MemoryManager_UpdateInitState(char *, unsigned *);
extern void MemoryManager_Deallocate(char *, void *, bool);
struct InnerTable {
  unsigned policy, capacity, freeCount, lastFree;
  Entry *sentinel;
  void *allocator;
  Entry *pTable;
  bool Remove(const unsigned __int64 &k) {
    unsigned hash;
    BSCRC32_GenerateCRC(hash, k, 0);
    char always;
    return BSTScatterTableKernel_ConditionalRemoveAt(this, pTable, hash, &k, &always);
  }
  unsigned size() const { return capacity - freeCount; }
  bool empty() const { return size() == 0; }
};
namespace GameScript {
namespace Internal {
struct RadiationDamageRegistrationList {
  long references;
  long pad[3];
  InnerTable table;
};
} // namespace Internal
} // namespace GameScript
struct RemoveKey {
  const unsigned __int64 &key;
  bool operator()(const unsigned __int64 &, RadiationDamageRegistrationList *const &value) const {
    if (!value)
      return true;
    value->table.Remove(key);
    return value->table.empty();
  }
};
static inline bool IsEmpty(Entry *p, Entry *end) { return p < end && !p->next; }
static inline Entry *Seek(Entry *p, Entry *end) {
  while (IsEmpty(p, end))
    ++p;
  return p;
}
struct Cursor {
  Entry *p, *limit;
  Cursor() : p(0), limit(0) {}
};
struct Table {
  unsigned policy, capacity, freeCount, lastFree;
  Entry *sentinel;
  void *allocator;
  Entry *pTable;
};
void BSTScatterTableBase_ConditionalRemoveImpl_7(Table *table, const RemoveKey &aFunctor) {
  Entry *first = 0, *bound = 0;
  if (table->pTable) {
    bound = table->pTable + table->capacity;
    first = Seek(table->pTable, bound);
  }
  Cursor iter;
  iter.p = first;
  iter.limit = bound;
  Entry *&curr = iter.p;
  Entry *limit = iter.limit;
  Entry *end = table->pTable ? table->pTable + table->capacity : 0;
  while (curr != end) {
    if (aFunctor(curr->key, curr->value)) {
      Entry *following = curr;
      if (curr) {
        Entry *next = curr->next;
        if (next) {
          Entry *removed;
          if (next == table->sentinel) {
            unsigned hash;
            BSCRC32_GenerateCRC(hash, curr->key, 0);
            Entry *chain = table->pTable + (hash & (table->capacity - 1));
            if (chain != curr) {
              while (chain->next != curr)
                chain = chain->next;
              chain->next = table->sentinel;
            }
            removed = curr;
          } else {
            curr->key = next->key;
            BSTSmartPointer_op_assign_3(&curr->value, &next->value);
            curr->next = next->next;
            removed = next;
            if (next >= curr)
              goto clearEntry;
          }
          ++following;
        clearEntry:
          removed->next = 0;
          RadiationDamageRegistrationList *old = removed->value;
          if (old) {
            if (!_InterlockedDecrement(&old->references)) {
              BSTScatterTableBase_KillTable_5(&old->table, BSTScatterTableKernel_NoOpFunctor_4, true);
              if (DAT_1438cce00 != 2)
                MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
              MemoryManager_Deallocate(DAT_1438cc980, old, false);
            }
          }
          ++table->freeCount;
        }
        following = Seek(following, limit);
      }
      curr = following;
    } else {
      do {
        ++curr;
      } while (IsEmpty(curr, limit));
    }
  }
}
}   // namespace f4m_1412f5760

// @f4 0x1412f6350
// BSTScatterTableBase<BSTScatterTableTraits<unsigned __int64,BSTSmartPointer<GameScript::Internal::MagicEffectApplyRegistrationList,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTS   bstscattertable.h:1181
namespace f4m_1412f6360 {
namespace GameScript {
namespace Internal {
struct MagicEffectApplyRegistrationList;
}
} // namespace GameScript
using GameScript::Internal::MagicEffectApplyRegistrationList;
struct Entry {
  unsigned __int64 key;
  MagicEffectApplyRegistrationList *value;
  Entry *next;
};
struct MemoryManager;
extern char DAT_1438cc980[];
extern unsigned DAT_1438cce00;
extern void BSCRC32_GenerateCRC(unsigned &, unsigned __int64, unsigned);
extern bool BSTScatterTableKernel_ConditionalRemoveAt_2(void *, Entry *, unsigned, const unsigned __int64 *,
                          void *);
extern void *BSTSmartPointer_op_assign_4(void *, void *);
extern void BSTScatterTableBase_KillTable_4(void *, void (*)(void *, void *), bool);
extern void BSTScatterTableKernel_NoOpFunctor_5(void *, void *);
extern void MemoryManager_UpdateInitState(char *, unsigned *);
extern void MemoryManager_Deallocate(char *, void *, bool);
struct InnerTable {
  unsigned policy, capacity, freeCount, lastFree;
  Entry *sentinel;
  void *allocator;
  Entry *pTable;
  bool Remove(const unsigned __int64 &k) {
    unsigned hash;
    BSCRC32_GenerateCRC(hash, k, 0);
    char always;
    return BSTScatterTableKernel_ConditionalRemoveAt_2(this, pTable, hash, &k, &always);
  }
  unsigned size() const { return capacity - freeCount; }
  bool empty() const { return size() == 0; }
};
namespace GameScript {
namespace Internal {
struct MagicEffectApplyRegistrationList {
  long references;
  long pad[3];
  InnerTable table;
};
} // namespace Internal
} // namespace GameScript
struct RemoveKey {
  const unsigned __int64 &key;
  bool operator()(const unsigned __int64 &, MagicEffectApplyRegistrationList *const &value) const {
    if (!value)
      return true;
    value->table.Remove(key);
    return value->table.empty();
  }
};
static inline bool IsEmpty(Entry *p, Entry *end) { return p < end && !p->next; }
static inline Entry *Seek(Entry *p, Entry *end) {
  while (IsEmpty(p, end))
    ++p;
  return p;
}
struct Cursor {
  Entry *p, *limit;
  Cursor() : p(0), limit(0) {}
};
struct BSTScatterTableDefaultKVStorage;
struct BSTSmartPointerIntrusiveRefCount;
template <class T, class Policy> class BSTSmartPointer;
template <class K> struct BSTScatterTableDefaultHashPolicy;
template <class K, class V, class Storage> struct BSTScatterTableEntry;
template <class EntryType> struct BSTScatterTableHeapAllocator;
template <class K, class V, class Storage, class Hash, class Alloc,
          unsigned Alignment>
struct BSTScatterTableTraits;
typedef BSTSmartPointer<MagicEffectApplyRegistrationList,
                        BSTSmartPointerIntrusiveRefCount>
    ListPtr;
typedef BSTScatterTableEntry<unsigned __int64, ListPtr,
                             BSTScatterTableDefaultKVStorage>
    ListTableEntry;
typedef BSTScatterTableTraits<unsigned __int64, ListPtr,
                              BSTScatterTableDefaultKVStorage,
                              BSTScatterTableDefaultHashPolicy<unsigned __int64>,
                              BSTScatterTableHeapAllocator<ListTableEntry>, 8>
    ListTableTraits;
template <class Traits> class BSTScatterTableBase {
public:
  unsigned policy, capacity, freeCount, lastFree;
  Entry *sentinel;
  void *allocator;
  Entry *pTable;
  template <class Predicate>
  void ConditionalRemoveImpl(const Predicate &aFunctor);
};
template <>
template <>
// src: PC_PDB_2019 0x1412f6360
void BSTScatterTableBase<ListTableTraits>::ConditionalRemoveImpl(
    const RemoveKey &aFunctor) {
  Entry *first = 0, *bound = 0;
  if (pTable) {
    bound = pTable + capacity;
    first = Seek(pTable, bound);
  }
  Cursor iter;
  iter.p = first;
  iter.limit = bound;
  Entry *&curr = iter.p;
  Entry *limit = iter.limit;
  Entry *end = pTable ? pTable + capacity : 0;
  while (curr != end) {
    if (aFunctor(curr->key, curr->value)) {
      Entry *following = curr;
      if (curr) {
        Entry *next = curr->next;
        if (next) {
          Entry *removed;
          if (next == sentinel) {
            unsigned hash;
            BSCRC32_GenerateCRC(hash, curr->key, 0);
            Entry *chain = pTable + (hash & (capacity - 1));
            if (chain != curr) {
              while (chain->next != curr)
                chain = chain->next;
              chain->next = sentinel;
            }
            removed = curr;
          } else {
            curr->key = next->key;
            BSTSmartPointer_op_assign_4(&curr->value, &next->value);
            curr->next = next->next;
            removed = next;
            if (next >= curr)
              goto clearEntry;
          }
          ++following;
        clearEntry:
          removed->next = 0;
          MagicEffectApplyRegistrationList *old = removed->value;
          if (old) {
            if (!_InterlockedDecrement(&old->references)) {
              BSTScatterTableBase_KillTable_4(&old->table, BSTScatterTableKernel_NoOpFunctor_5, true);
              if (DAT_1438cce00 != 2)
                MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
              MemoryManager_Deallocate(DAT_1438cc980, old, false);
            }
          }
          ++freeCount;
        }
        following = Seek(following, limit);
      }
      curr = following;
    } else {
      do {
        ++curr;
      } while (IsEmpty(curr, limit));
    }
  }
}
}   // namespace f4m_1412f6360

// @f4 0x1412f6580
// BSTScatterTableBase<BSTScatterTableTraits<unsigned __int64,BSTSmartPointer<GameScript::Internal::MagicEffectApplyRegistrationList,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTS   bstscattertable.h:1181
namespace f4m_1412f6590 {
namespace BSCRC32
{
    void GenerateCRC(unsigned int& crc, uint64_t key, unsigned int seed); // src: PC_PDB_2019 0x141b10830
}

struct HitFilterEntry;
struct HitFilterValue;

struct HitFilterTable
{
    uint32_t growthSize;
    uint32_t capacity;
    uint32_t freeCount;
};

struct HitFilterFunctor
{
    uint64_t targetHandle;
};

void BSTScatterTableBase_ConditionalRemoveImpl_4(HitFilterTable* table, const HitFilterFunctor& functor);
void BSTScatterTableKernel_NoOpFunctor_6(HitFilterEntry* entry, HitFilterValue* value);
void BSTScatterTableBase_KillTable_6(HitFilterTable* table, void (*destroy)(HitFilterEntry*, HitFilterValue*), bool freeStorage);

namespace GameScript
{
    namespace Internal
    {
        // src: PC_PDB_2019 0x141300020
        class MagicEffectApplyRegistrationList
        {
        public:
            long refCount;
            uint32_t flags;
            void* context;
            HitFilterTable filters;

            void Release()
            {
                if (_InterlockedDecrement(&refCount) == 0)
                {
                    BSTScatterTableBase_KillTable_6(&filters, BSTScatterTableKernel_NoOpFunctor_6, true);
                    MemoryManager::Instance().Deallocate(this, false);
                }
            }
        };
    }
}

struct BSTSmartPointerIntrusiveRefCount {};

template <class T, class RefCountPolicy>
class BSTSmartPointer
{
public:
    const BSTSmartPointer& operator=(const BSTSmartPointer& other);

    T* pObject;

    void Release()
    {
        T* old = pObject;
        if (old)
        {
            old->Release();
        }
    }
};

typedef BSTSmartPointer<GameScript::Internal::MagicEffectApplyRegistrationList, BSTSmartPointerIntrusiveRefCount>
    MagicEffectApplyRegistrationListPtr;

struct EffectRegistrationEntry
{
    uint64_t key;
    MagicEffectApplyRegistrationListPtr value;
    EffectRegistrationEntry* next;
};

struct RemoveTargetFunctor
{
    uint64_t targetHandle;

    uint32_t operator()(const uint64_t& key, const MagicEffectApplyRegistrationListPtr& value, bool& shouldDelete) const
    {
        uint64_t target = targetHandle;
        shouldDelete = (key == target);
        if (!shouldDelete)
        {
            GameScript::Internal::MagicEffectApplyRegistrationList* list = value.pObject;
            if (list)
            {
                HitFilterFunctor filter = { target };
                BSTScatterTableBase_ConditionalRemoveImpl_4(&list->filters, filter);
                HitFilterTable& filters = value.pObject->filters;
                shouldDelete = (filters.capacity - filters.freeCount == 0);
            }
        }
        return 1;
    }
};

// src: PC_PDB_2019 0x1412f6590
struct EffectRegistrationTable
{
    uint32_t growthSize;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    EffectRegistrationEntry* sentinel;
    uint8_t minCapacity;
    EffectRegistrationEntry* pTable;

    struct Iterator
    {
        EffectRegistrationEntry* current;
        EffectRegistrationEntry* end;

        Iterator() : current(0), end(0) {}

        void SkipEmpty()
        {
            bool occupied = false;
            while (!occupied && current < end)
            {
                if (current->next)
                    occupied = true;
                else
                    ++current;
            }
        }
    };

    Iterator Begin()
    {
        Iterator it;
        if (pTable)
        {
            it.current = pTable;
            it.end = pTable + capacity;
            it.SkipEmpty();
        }
        return it;
    }

    EffectRegistrationEntry* EndPtr() const
    {
        return pTable ? pTable + capacity : 0;
    }

    void ConditionalRemoveImpl(const RemoveTargetFunctor& aFunctor);
};

// src: PC_PDB_2019 0x1412f6590
void EffectRegistrationTable::ConditionalRemoveImpl(const RemoveTargetFunctor& aFunctor)
{
    Iterator initial = Begin();
    Iterator curr;
    curr.current = initial.current;
    EffectRegistrationEntry* tableEnd = initial.end;
    EffectRegistrationEntry* endPtr = EndPtr();
    uint32_t result = 1;

    while (curr.current != endPtr && result == 1)
    {
        EffectRegistrationEntry* const& currentEntry = curr.current;
        bool bshouldDelete = false;
        result = aFunctor(currentEntry->key, currentEntry->value, bshouldDelete);
        if (bshouldDelete)
        {
            EffectRegistrationEntry* entry = curr.current;
            EffectRegistrationEntry* next = entry->next;
            if (next)
            {
                EffectRegistrationEntry* toClear;
                if (next == sentinel)
                {
                    uint32_t hash;
                    BSCRC32::GenerateCRC(hash, entry->key, 0);
                    EffectRegistrationEntry* bucket = pTable + (hash & (capacity - 1));
                    if (bucket != entry)
                    {
                        while (bucket->next != entry)
                        {
                            bucket = bucket->next;
                        }
                        bucket->next = sentinel;
                    }
                    toClear = entry;
                    ++entry;
                }
                else
                {
                    *entry = *next;
                    if (next < entry)
                    {
                        ++entry;
                    }
                    toClear = next;
                }
                toClear->next = 0;
                toClear->value.Release();
                ++freeCount;
            }
            bool occupied = false;
            while (!occupied && entry < tableEnd)
            {
                if (entry->next)
                    occupied = true;
                else
                    ++entry;
            }
            curr.current = entry;
        }
        else
        {
            do
            {
                ++curr.current;
            } while (curr.current < tableEnd ? !curr.current->next : false);
        }
    }
}
}   // namespace f4m_1412f6590

// @f4 0x1412f6ab0
// BSCore::CreateThreadScrapFunction<bool __cdecl(BSScrapArray<BSScript::Variable> &),<lambda_5d8681848633998c5ca861884ca1c57f> >   bstscrapfunction.h:51
namespace f4m_1412f6b60 {
// BSCore::CreateThreadScrapFunction<bool __cdecl(BSScrapArray<BSScript::Variable>&),
//     lambda_5d8681848633998c5ca861884ca1c57f>  // src: PC_PDB_2019 0x1412f6b60

extern "C"
{
    extern const unsigned char DAT_142d8ebf8[];
    extern unsigned char DAT_1438cc980[];
    extern unsigned DAT_1438cce00;
}

extern void MemoryManager_UpdateInitState(void* cbuffer, unsigned* fence);
extern void* MemoryManager_GetThreadScrapHeap(void* cbuffer);
extern void* ScrapHeap_Allocate(void* heap, unsigned __int64 size, unsigned alignment);

// Guard whose zeroed state must be published before the init check.
struct Guard
{
    volatile int state;
};

// The captured functor copied into the scrap function.
struct Lambda_5d8681848633998c5ca861884ca1c57f
{
    unsigned char data[0x50];     // 0x00
};

// Result std::function object; the implementation pointer sits at 0x18.
struct ScrapFunctionResult
{
    unsigned char pad0[0x18];     // 0x00
    void* pImpl;                  // 0x18
};

ScrapFunctionResult* BSCore_CreateThreadScrapFunction_2(
    ScrapFunctionResult* result,
    const Lambda_5d8681848633998c5ca861884ca1c57f* arFunctor)
{
    Guard guard;
    guard.state = 0;

    // 16-byte aligned local copy of the functor.
    __declspec(align(16)) Lambda_5d8681848633998c5ca861884ca1c57f v10 = *arFunctor;

    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);

    void* heap = MemoryManager_GetThreadScrapHeap(DAT_1438cc980);
    void* impl = ScrapHeap_Allocate(heap, 0x60, 8);
    if (impl != nullptr)
    {
        *(const void**)impl = (const void*)DAT_142d8ebf8;
        *(Lambda_5d8681848633998c5ca861884ca1c57f*)((unsigned char*)impl + 8) = v10;
        result->pImpl = impl;
    }
    else
    {
        result->pImpl = nullptr;
    }
    return result;
}
}   // namespace f4m_1412f6b60

// @f4 0x1412facb0
// GameScript::LoadMap<unsigned __int64,GameScript::Internal::RadiationDamageRegistrationList,<lambda_f23f4b21db41f4456935e4761e2e3cbc> >   bgsgamescriptutils.h:221
namespace f4m_1412facc0 {
class BSStorage;

namespace BSCRC32 {
void GenerateCRC(uint32_t& aruiCRC, unsigned __int64 auiData, uint32_t auiSeed) throw();
}

struct BSTSmartPointerIntrusiveRefCount;


template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer() : pPtr(0) {}
    explicit BSTSmartPointer(T* apPtr) : pPtr(apPtr)
    {
        if (pPtr)
            _InterlockedIncrement(reinterpret_cast<long*>(&pPtr->uiRefCount));
    }
    BSTSmartPointer(const BSTSmartPointer& arOther) : pPtr(arOther.pPtr)
    {
        if (arOther.pPtr)
            _InterlockedIncrement(reinterpret_cast<long*>(&arOther.pPtr->uiRefCount));
    }
    const BSTSmartPointer& operator=(const BSTSmartPointer& arOther);
    const BSTSmartPointer& operator=(T* apPtr)
    {
        if (pPtr != apPtr) {
            T* pOld = pPtr;
            if (apPtr)
                _InterlockedIncrement(reinterpret_cast<long*>(&apPtr->uiRefCount));
            pPtr = apPtr;
            if (pOld) {
                if (_InterlockedDecrement(reinterpret_cast<long*>(&pOld->uiRefCount)) == 0)
                    delete pOld;
            }
        }
        return *this;
    }
    T* operator->() const { return pPtr; }
    T& operator*() const { return *pPtr; }
    operator bool() const { return pPtr != 0; }

    // no destructor of its own: the loader drops the reference it took, through the pointer it allocated
    T* pPtr;
};

namespace GameScript {
namespace Internal {
class RadiationDamageRegistrationList;
}
}  // namespace GameScript

typedef BSTSmartPointer<GameScript::Internal::RadiationDamageRegistrationList, BSTSmartPointerIntrusiveRefCount> ListPtr;

struct BSTScatterTableDefaultKVStorage;
template <class K>
struct BSTScatterTableDefaultHashPolicy;
template <class K, class V, class Storage>
struct BSTScatterTableEntry {
    BSTScatterTableEntry(const K& arKey, const V& arValue, BSTScatterTableEntry* apNext) :
        kKey(arKey), kValue(arValue), pNext(apNext)
    {
    }

    K kKey;
    V kValue;
    BSTScatterTableEntry* pNext;
};
template <class Entry>
struct BSTScatterTableHeapAllocator;
template <class K, class V, class Storage, class Hash, class Allocator, int N>
struct BSTScatterTableTraits {
    typedef K key_type;
    typedef V mapped_type;
    typedef BSTScatterTableEntry<K, V, Storage> entry_type;
};

extern const uint32_t DAT_14380b50c;

void BSTScatterTableKernel_NoOpFunctor_4(void* apEntry, void* apValue) throw();
void BSTScatterTableBase_Rehash(void* apTable) throw();
void BSTScatterTableBase_KillTable_5(void* apTable, void (*apFunctor)(void*, void*), bool abFree) throw();
void BSTScatterTableBase_ReserveImpl(void* apTable, uint32_t auiCount) throw();
bool BSTScatterTableKernel_SetAt(void* apTable, void* apEntries, uint32_t auiHash, const unsigned __int64& arKey, const ListPtr& arValue,
    void* apPreviousValueFunctor) throw();

template <class Traits>
class BSTScatterTableKernel {
public:
    struct NoOpPreviousValueFunctor {
        void operator()(const typename Traits::mapped_type&) const {}
    };
    typedef typename Traits::entry_type entry_type;

    BSTScatterTableKernel() :
        uiSize(0), uiFree(0), uiGood(0), pSentinel(reinterpret_cast<const entry_type*>(&DAT_14380b50c))
    {
    }

    bool QEmpty() const { return (uiSize - uiFree) == 0; }

    entry_type* GetAt(entry_type* apEntries, uint32_t auiHash, const typename Traits::key_type& arKey) const
    {
        entry_type* pFound = 0;
        if (apEntries) {
            entry_type* pEntry = &apEntries[auiHash & (uiSize - 1)];
            if (pEntry && pEntry->pNext) {
                do {
                    if (pEntry->kKey == arKey) {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                } while (pEntry && pEntry != pSentinel);
            }
        }
        return pFound;
    }

    uint32_t unk00;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiGood;
    const entry_type* pSentinel;
};

// Q14: stand-in for the table's hash policy
inline uint32_t HashKey(unsigned __int64 auiKey)
{
    // Q14: align(8) is shaping: the game keeps this 4-byte hash in its own 8-byte stack unit
    __declspec(align(8)) uint32_t uiHash;
    BSCRC32::GenerateCRC(uiHash, auiKey, 0);
    return uiHash;
}

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits> {
public:
    typedef typename Traits::entry_type entry_type;
    typedef typename BSTScatterTableKernel<Traits>::NoOpPreviousValueFunctor NoOpPreviousValueFunctor;

    BSTScatterTableBase() : pEntries(0) {}

    void Reserve(uint32_t auiCount) { ReserveImpl(auiCount); }

    bool GetAtImpl(const typename Traits::key_type& arKey, typename Traits::mapped_type& arValue) const
    {
        uint32_t uiHash;
        BSCRC32::GenerateCRC(uiHash, arKey, 0);
        const entry_type* pEntry = this->GetAt(pEntries, uiHash, arKey);
        const bool bFound = pEntry != 0;
        if (bFound)
            arValue = pEntry->kValue;
        return bFound;
    }

    // The hash is a by-value parameter here: that keeps it in a register across the Rehash loop
    __forceinline void SetAtHash(uint32_t auiHash, const typename Traits::key_type& arKey,
        const typename Traits::mapped_type& arValue)
    {
        NoOpPreviousValueFunctor functor;
        while (!BSTScatterTableKernel_SetAt(this, pEntries, auiHash, arKey, arValue, &functor))
            BSTScatterTableBase_Rehash(this);
    }
    __forceinline void SetAtImpl(const typename Traits::key_type& arKey, const typename Traits::mapped_type& arValue)
    {
        SetAtHash(HashKey(arKey), arKey, arValue);
    }

    void* unk18;
    entry_type* pEntries;

    void Clear(void (*apFunctor)(void*, void*), bool abFree) { BSTScatterTableBase_KillTable_5(this, apFunctor, abFree); }

protected:
    void ReserveImpl(uint32_t auiCount) { BSTScatterTableBase_ReserveImpl(this, auiCount); }
};

// Q14: stand-in for BSTHashMap, with only the calls this function has inline
template <class K, class V>
class BSTHashMap {
public:
    typedef BSTScatterTableBase<BSTScatterTableTraits<K, V, BSTScatterTableDefaultKVStorage,
        BSTScatterTableDefaultHashPolicy<K>,
        BSTScatterTableHeapAllocator<BSTScatterTableEntry<K, V, BSTScatterTableDefaultKVStorage> >, 8> >
        table_type;

    void SetAt(const K& arKey, const V& arValue) { kTable.SetAtImpl(arKey, arValue); }
    void Reserve(uint32_t auiCount) { kTable.Reserve(auiCount); }

    void* unk00;
    table_type kTable;
};

namespace BSStorageDefs {
enum ErrorCode {
    kErrorNone = 0
};
}

class BSStorage {
public:
    virtual ~BSStorage();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual BSStorageDefs::ErrorCode Read(unsigned __int64 auiSize, void* apBuffer) const;

    template <class T>
    BSStorageDefs::ErrorCode Read(T& arValue) const
    {
        // Q14: align(8) is shaping: the game keeps this 4-byte temporary in its own 8-byte stack unit
        __declspec(align(8)) T temp;
        BSStorageDefs::ErrorCode eError = Read(sizeof(T), &temp);
        if (eError == BSStorageDefs::kErrorNone)
            arValue = temp;
        return eError;
    }
};

namespace BSScript {
class Object;
class IVMSaveLoadInterface;
struct IHandleReaderWriter {
    virtual ~IHandleReaderWriter();
    virtual void Unk01();
    virtual void Unk02();
    virtual bool ReadHandle(const BSStorage& arStorage, unsigned __int64& aruiHandle) const;
};
}  // namespace BSScript

extern __declspec(thread) int32_t etMemContextS;   // per-thread marker at .tls + 0x9c0

struct MemoryContextScope {
    MemoryContextScope(int32_t aiContext)
    {
        iPrevious = etMemContextS;
        etMemContextS = aiContext;
    }
    ~MemoryContextScope() { etMemContextS = iPrevious; }

    int32_t iPrevious;
};

typedef BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> ObjectPtr;

// Q14: stand-in for the set the registration list holds: one table behind eight bytes of state
template <class Traits>
class RegistrationSetTable {
public:
    typedef typename Traits::entry_type entry_type;
    typedef BSTScatterTableBase<Traits> table_type;

    RegistrationSetTable() : kTable() {}
    ~RegistrationSetTable() { kTable.Clear(BSTScatterTableKernel_NoOpFunctor_4, true); }

    bool QEmpty() const { return kTable.QEmpty(); }

    void* unk00;
    table_type kTable;
};

// Q14: stand-in for the key-loading closure the set loader is given
struct SetLoadFunctor {
    SetLoadFunctor(const BSStorage& arStorage, const BSScript::IVMSaveLoadInterface& arSaveLoadInterface) :
        rStorage(arStorage), rSaveLoadInterface(arSaveLoadInterface)
    {
    }

    const BSStorage& rStorage;
    const BSScript::IVMSaveLoadInterface& rSaveLoadInterface;
};

namespace GameScript {
namespace Internal {

typedef BSTScatterTableTraits<ObjectPtr, ObjectPtr, BSTScatterTableDefaultKVStorage,
    BSTScatterTableDefaultHashPolicy<ObjectPtr>,
    BSTScatterTableHeapAllocator<BSTScatterTableEntry<ObjectPtr, ObjectPtr, BSTScatterTableDefaultKVStorage> >, 8>
    set_traits;

typedef RegistrationSetTable<set_traits> RegistrationSet;

// Q14: noalias on this out-of-line callee is shaping: the game's compiler knew it keeps no address of entryValid,
// so the store of that flag stays where the game has it, right before the key reader's call.
__declspec(noalias) bool __declspec(nothrow) GameScript_LoadSet(RegistrationSet& arSet, const SetLoadFunctor& arKeyFunctor,
    const BSStorage& arStorage, bool& arDataValid);

class RadiationDamageRegistrationList {
public:
    RadiationDamageRegistrationList() : uiRefCount(0) {}

    static void* operator new(size_t auiSize) { return MemoryManager::Instance().Allocate(auiSize, 0, false); }
    static void operator delete(void* apMemory) { MemoryManager::Instance().Deallocate(apMemory, false); }

    bool Load(const BSScript::IVMSaveLoadInterface& arSaveLoadInterface,
        const BSScript::IHandleReaderWriter& arHandleReaderWriter, const BSStorage& arStorage, bool& arDataValid)
    {
        MemoryContextScope context(0x12);
        return GameScript_LoadSet(RegistrationSet, SetLoadFunctor(arStorage, arSaveLoadInterface), arStorage, arDataValid);
    }

    uint32_t uiRefCount;
    RegistrationSet RegistrationSet;
};
}  // namespace Internal
}  // namespace GameScript

// Q14: stand-in for the key-loading closure
struct LoadKeyFunctor {
    bool operator()(unsigned __int64& aruiKey) const { return rHandleReaderWriter.ReadHandle(rStorage, aruiKey); }

    const BSScript::IHandleReaderWriter& rHandleReaderWriter;
    const BSStorage& rStorage;
};

// src: PC_PDB_2019 0x1412facc0
bool GameScript_LoadMap_3(BSTHashMap<unsigned __int64, ListPtr>& aMapToLoad, const LoadKeyFunctor& aLoadKeyFunctor,
    const BSScript::IVMSaveLoadInterface& aSaveLoadInterface, const BSScript::IHandleReaderWriter& aHandleReaderWriter,
    const BSStorage& aStorage, bool& arDataValid)
{
    unsigned __int64 key;
    uint32_t uiCount = 0;
    bool bResult = aStorage.Read(uiCount) == BSStorageDefs::kErrorNone;
    aMapToLoad.Reserve(uiCount);
    for (uint32_t i = 0; bResult && i < uiCount; ++i) {
        bool entryValid = true;
        bResult = aLoadKeyFunctor(key);
        if (bResult) {
            GameScript::Internal::RadiationDamageRegistrationList* pnewValue =
                new GameScript::Internal::RadiationDamageRegistrationList;
            ListPtr spnewValue(pnewValue);
            bResult = pnewValue->Load(aSaveLoadInterface, aHandleReaderWriter, aStorage, entryValid);
            if (bResult && entryValid && !pnewValue->RegistrationSet.QEmpty())
                aMapToLoad.SetAt(key, spnewValue);
            // the map holds its own reference to the new list; drop the one taken for loading
            if (pnewValue && _InterlockedDecrement(reinterpret_cast<long*>(&pnewValue->uiRefCount)) == 0)
                delete pnewValue;
        }
        arDataValid = arDataValid && entryValid;
    }
    return bResult;
}
}   // namespace f4m_1412facc0

// @f4 0x1412fd500
// std::_Func_class<bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil>::_Reset_alloc<<lambda_39ffcfa6da85b565c1035d777af94bf4> &,BSTThreadScrapSTLAllocat   functional:515
namespace f4m_1412fd510 {
// vtable of the _Func_impl for this lambda
extern const void* const DAT_142d8ec78;

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

void MemoryManager_UpdateInitState(void* pool, int* initState);
void* MemoryManager_GetThreadScrapHeap(void* pool);
void* ScrapHeap_Allocate(void* scrapHeap, size_t size, size_t alignment);

// The thread scrap-heap STL allocator the function object is built with.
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

// The empty BSTThreadScrapSTLAllocator<void> copy the function object keeps.
struct ThreadScrapAllocatorCopy {
};

// The lambda's three captures.
struct ScriptArrayCallbackLambda3 {
    void* capture0;
    void* capture1;
    void* capture2;
};

// The stored function object for this lambda: the vtable followed by a copy of the lambda.
struct ScriptArrayCallbackImpl_39ffcfa6 {
    explicit ScriptArrayCallbackImpl_39ffcfa6(const ScriptArrayCallbackLambda3& lambda)
        : vtable(&DAT_142d8ec78), callee(lambda) {}
    const void* vtable;
    ScriptArrayCallbackLambda3 callee;
    ThreadScrapAllocatorCopy allocator;
};

// std::function<bool(BSScrapArray<BSScript::Variable>&)> with BSTThreadScrapSTLAllocator: the impl pointer is at 0x18.
struct ScriptArrayCallbackFunction {
    void* storage[3];
    void* impl;
};

// src: RTTI (vtable std::_Func_impl<_Callable_obj<lambda_39ffcfa6da85b565c1035d777af94bf4>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>; std::function::_Reset_alloc): stores a copy of the lambda in a block from
// the thread's scrap heap as the function's target
void ThreadScrapFunction_39ffcfa6_ResetAlloc_1412fd510(ScriptArrayCallbackFunction* function, const ScriptArrayCallbackLambda3* lambda)
{
    ThreadScrapSTLAllocator allocator;
    void* block = allocator.allocate(sizeof(ScriptArrayCallbackImpl_39ffcfa6));
    function->impl = new (block) ScriptArrayCallbackImpl_39ffcfa6(*lambda);
}
}   // namespace f4m_1412fd510

// @f4 0x1412fe5c0
// BSScript::Internal::CachedErrorMessageImpl<<lambda_5f801f6d325daef8830fe3a0b0f34d4f> >::CachedErrorMessageImpl<<lambda_5f801f6d325daef8830fe3a0b0f34d4f> >   bsscripterrorlogger.h:159
namespace f4m_1412fe5d0 {
extern char DAT_142d8ebc0;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSFixedString_ctor(void* object);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void* Internal_CachedErrorMessageImpl_ctor_5(CachedErrorMessageImpl* object, void* lambda)
{
    BSScript_ICachedErrorMessage_ctor(object);
    object->lambda = lambda;
    object->vtable = &DAT_142d8ebc0;
    BSFixedString_ctor(&object->cachedMessage);
    return object;
}
}   // namespace f4m_1412fe5d0

// @f4 0x1413012a0
// std::_Func_impl<std::_Callable_obj<<lambda_7afa60fa4da988fe1a0e7577cf1a647a>,0>,BSTThreadScrapSTLAllocator<void>,void,BSTSmartPointer<GameScript::Internal::HitRegistrationList,BSTSmartPointerIntrusive
namespace f4m_1413012b0 {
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

void* std_Func_impl_scalar_deleting_destructor_5(void** self, uint32_t flags) {
    *self = DAT_142ca2068;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_1413012b0

// @f4 0x1413068a0
// std::_Func_impl<std::_Callable_obj<<lambda_898abd2961a84fe7b4220d0b27c32717>,0>,BSTThreadScrapSTLAllocator<void>,void,BSTSmartPointer<GameScript::Internal::RadiationDamageRegistrationList,BSTSmartPoin   functional:239
namespace f4m_1413068b0 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_c09462a9...>, BSTThreadScrapSTLAllocator<void>, ...>,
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

struct Lambdac09462a9FuncImpl
{
    virtual Lambdac09462a9FuncImpl* _Copy(void* where) = 0;
    virtual Lambdac09462a9FuncImpl* _Move(void* where) = 0;
    virtual int _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~Lambdac09462a9FuncImpl() {}

    void* callee;
    BSTThreadScrapSTLAllocator allocator;
};

void Lambdac09462a9FuncImpl::_Delete_this(bool deallocate)
{
    BSTThreadScrapSTLAllocator al = allocator;
    al.destroy(this);
    if (deallocate)
        al.deallocate(this, 1);
}
}   // namespace f4m_1413068b0

// @f4 0x141306900
// std::_Func_impl<std::_Callable_obj<<lambda_39ffcfa6da85b565c1035d777af94bf4>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_N   functional:239
namespace f4m_141306910 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void lambda_39ffcfa6_op_call(void*);

void std_Func_impl_Do_call(Object* apArg1)
{
    lambda_39ffcfa6_op_call(&apArg1->m8);
}
}   // namespace f4m_141306910

// @f4 0x141306910
// std::_Func_impl<std::_Callable_obj<<lambda_5d8681848633998c5ca861884ca1c57f>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_N   functional:239
namespace f4m_141306920 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void lambda_6ceeec5b_op_call(void*);

void std_Func_impl_Do_call_2(Object* apArg1)
{
    lambda_6ceeec5b_op_call(&apArg1->m8);
}
}   // namespace f4m_141306920

// @f4 0x141306920
// std::_Func_impl<std::_Callable_obj<<lambda_6b2cf2e771362b4cc24788c5c0674dbe>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_N   functional:239
namespace f4m_141306930 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void lambda_7afa60fa_op_call(void*);

void std_Func_impl_Do_call_3(Object* apArg1)
{
    lambda_7afa60fa_op_call(&apArg1->m8);
}
}   // namespace f4m_141306930

// @f4 0x141306930
// std::_Func_impl<std::_Callable_obj<<lambda_6ceeec5bb504410218d413efc75d68ec>,0>,BSTThreadScrapSTLAllocator<void>,void,BSTSmartPointer<GameScript::Internal::MagicEffectApplyRegistrationList,BSTSmartPoi   functional:239
namespace f4m_141306970 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void lambda_5d868184_op_call(void*);

void std_Func_impl_Do_call_4(Object* apArg1)
{
    lambda_5d868184_op_call(&apArg1->m8);
}
}   // namespace f4m_141306970

// @f4 0x141306940
// std::_Func_impl<std::_Callable_obj<<lambda_7afa60fa4da988fe1a0e7577cf1a647a>,0>,BSTThreadScrapSTLAllocator<void>,void,BSTSmartPointer<GameScript::Internal::HitRegistrationList,BSTSmartPointerIntrusive   functional:239
namespace f4m_141306960 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void lambda_6b2cf2e7_op_call(void*);

void std_Func_impl_Do_call_5(Object* apArg1)
{
    lambda_6b2cf2e7_op_call(&apArg1->m8);
}
}   // namespace f4m_141306960

// @f4 0x141306980
// std::_Callable_base<<lambda_39ffcfa6da85b565c1035d777af94bf4>,0>::_Get   xrefwrap:321
namespace f4m_141306990 {
void* std_Callable_base_Get_2(void* value)
{
    return value;
}
}   // namespace f4m_141306990

// @f4 0x141306990
// std::_Callable_base<<lambda_5d8681848633998c5ca861884ca1c57f>,0>::_Get   xrefwrap:326
namespace f4m_1413069a0 {
void* std_Callable_base_Get_3(void* value)
{
    return value;
}
}   // namespace f4m_1413069a0

// @f4 0x1413069a0
// std::_Callable_base<<lambda_5d8681848633998c5ca861884ca1c57f>,0>::_Get   xrefwrap:321
namespace f4m_1413069b0 {
void* std_Callable_base_Get_4(void* value)
{
    return value;
}
}   // namespace f4m_1413069b0

// @f4 0x1413069b0
// std::_Callable_base<<lambda_6b2cf2e771362b4cc24788c5c0674dbe>,0>::_Get   xrefwrap:326
namespace f4m_1413069c0 {
void* std_Callable_base_Get_5(void* value)
{
    return value;
}
}   // namespace f4m_1413069c0

// @f4 0x1413069c0
// std::_Callable_base<<lambda_6b2cf2e771362b4cc24788c5c0674dbe>,0>::_Get   xrefwrap:321
namespace f4m_1413069d0 {
void* std_Callable_base_Get_6(void* value)
{
    return value;
}
}   // namespace f4m_1413069d0

// @f4 0x1413069d0
// std::_Callable_base<<lambda_6ceeec5bb504410218d413efc75d68ec>,0>::_Get   xrefwrap:326
namespace f4m_1413069e0 {
void* std_Callable_base_Get_7(void* value)
{
    return value;
}
}   // namespace f4m_1413069e0

// @f4 0x1413069e0
// std::_Callable_base<<lambda_6ceeec5bb504410218d413efc75d68ec>,0>::_Get   xrefwrap:321
namespace f4m_1413069f0 {
void* std_Callable_base_Get_8(void* value)
{
    return value;
}
}   // namespace f4m_1413069f0

// @f4 0x1413069f0
// std::_Callable_base<<lambda_7afa60fa4da988fe1a0e7577cf1a647a>,0>::_Get   xrefwrap:326
namespace f4m_141306a00 {
void* std_Callable_base_Get_9(void* value)
{
    return value;
}
}   // namespace f4m_141306a00

// @f4 0x141306a00
// std::_Callable_base<<lambda_7afa60fa4da988fe1a0e7577cf1a647a>,0>::_Get   xrefwrap:321
namespace f4m_141306a10 {
void* std_Callable_base_Get_10(void* value)
{
    return value;
}
}   // namespace f4m_141306a10

// @f4 0x141306a10
// std::_Callable_base<<lambda_898abd2961a84fe7b4220d0b27c32717>,0>::_Get   xrefwrap:326
namespace f4m_141306a20 {
void* std_Callable_base_Get_11(void* value)
{
    return value;
}
}   // namespace f4m_141306a20

// @f4 0x141306a20
// std::_Callable_base<<lambda_898abd2961a84fe7b4220d0b27c32717>,0>::_Get   xrefwrap:321
namespace f4m_141306a30 {
void* std_Callable_base_Get_12(void* value)
{
    return value;
}
}   // namespace f4m_141306a30

// @f4 0x141306a80
// std::_Func_impl<std::_Callable_obj<<lambda_898abd2961a84fe7b4220d0b27c32717>,0>,BSTThreadScrapSTLAllocator<void>,void,BSTSmartPointer<GameScript::Internal::RadiationDamageRegistrationList,BSTSmartPoin   functional:239
namespace f4m_141306a90 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_6(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_141306a90

// @f4 0x141306ac0
// std::_Func_impl<std::_Callable_obj<<lambda_39ffcfa6da85b565c1035d777af94bf4>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_N   functional:239
namespace f4m_141306ad0 {
// vtable of the _Func_impl for this lambda
extern const void* const DAT_142d8ec78;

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

// The stored function object: the vtable followed by the lambda's three captures.
struct ScriptArrayCallbackImpl3 {
    const void* vtable;
    void* capture0;
    void* capture1;
    void* capture2;
    ThreadScrapSTLAllocator allocator;
};

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_39ffcfa6da85b565c1035d777af94bf4>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Move): moves the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl3* ThreadScrapFunction_39ffcfa6_Move(const ScriptArrayCallbackImpl3* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl3* copy = static_cast<ScriptArrayCallbackImpl3*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl3*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl3)));
    }
    if (copy) {
        copy->vtable = &DAT_142d8ec78;
        copy->capture0 = impl->capture0;
        copy->capture1 = impl->capture1;
        copy->capture2 = impl->capture2;
    }
    return copy;
}
}   // namespace f4m_141306ad0

// @f4 0x141306ee0
// std::_Func_impl<std::_Callable_obj<<lambda_6ceeec5bb504410218d413efc75d68ec>,0>,BSTThreadScrapSTLAllocator<void>,void,BSTSmartPointer<GameScript::Internal::MagicEffectApplyRegistrationList,BSTSmartPoi   functional:239
namespace f4m_141306ef0 {
// src: reasoned name

extern unsigned char DAT_14380b670[];

void* std_Func_impl_Target_type_4()
{
    return DAT_14380b670;
}
}   // namespace f4m_141306ef0

// @f4 0x141306ef0
// std::_Func_impl<std::_Callable_obj<<lambda_7afa60fa4da988fe1a0e7577cf1a647a>,0>,BSTThreadScrapSTLAllocator<void>,void,BSTSmartPointer<GameScript::Internal::HitRegistrationList,BSTSmartPointerIntrusive   functional:239
namespace f4m_141306f00 {
// src: reasoned name

extern unsigned char DAT_14380b570[];

void* std_Func_impl_Target_type_5()
{
    return DAT_14380b570;
}
}   // namespace f4m_141306f00

// @f4 0x141306f00
// std::_Func_impl<std::_Callable_obj<<lambda_898abd2961a84fe7b4220d0b27c32717>,0>,BSTThreadScrapSTLAllocator<void>,void,BSTSmartPointer<GameScript::Internal::RadiationDamageRegistrationList,BSTSmartPoin   functional:239
namespace f4m_141306f10 {
// src: reasoned name

extern unsigned char DAT_14380b530[];

void* std_Func_impl_Target_type_6()
{
    return DAT_14380b530;
}
}   // namespace f4m_141306f10

// @f4 0x1413070e0
// BSTThreadScrapSTLAllocator<std::_Func_impl<std::_Callable_obj<<lambda_7afa60fa4da988fe1a0e7577cf1a647a>,0>,BSTThreadScrapSTLAllocator<void>,void,BSTSmartPointer<GameScript::Internal::HitRegistrationLi   bstscrapstlallocator.h:105
namespace f4m_141307140 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void* ScrapHeap_Allocate(ScrapHeap* heap, size_t bytes, uint32_t alignment);

void* BSTThreadScrapSTLAllocator_allocate_5(ScrapAllocator*, size_t count)
{
    const size_t bytes = count * 96;
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&DAT_1438cc980);
    return ScrapHeap_Allocate(heap, bytes, 8);
}
}   // namespace f4m_141307140

// @f4 0x141307390
// BSTThreadScrapSTLAllocator<std::_Func_impl<std::_Callable_obj<<lambda_898abd2961a84fe7b4220d0b27c32717>,0>,BSTThreadScrapSTLAllocator<void>,void,BSTSmartPointer<GameScript::Internal::RadiationDamageRe   bstscrapstlallocator.h:114
namespace f4m_1413073a0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void ScrapHeap_Deallocate(ScrapHeap* heap, void* block);

void BSTThreadScrapSTLAllocator_deallocate_6(ScrapAllocator*, void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&DAT_1438cc980);
    ScrapHeap_Deallocate(heap, block);
}
}   // namespace f4m_1413073a0
