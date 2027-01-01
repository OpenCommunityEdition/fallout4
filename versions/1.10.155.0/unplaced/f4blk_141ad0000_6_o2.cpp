#include "f4_common.h"
#include <string.h>
#include <intrin.h>
#include "MemoryManager.h"
#include <stdint.h>
#include <stddef.h>
#include "NiRefObject.h"
#include "BSTArray.h"


// 1.10.163: 0x141ad69a0
namespace f4m_141ad69a0 {
struct BSISoundCategory;
struct Entry {
  BSISoundCategory *key;
  struct CategoryFadeEntry *value;
  Entry *next;
};
struct MemoryManager;
extern char DAT_1438cc980[];
extern unsigned DAT_1438cce00;
extern void FUN_141b10830(unsigned &, unsigned __int64, unsigned);
extern void *FUN_141adf640(void *, void *);
extern void FUN_141ad94f0(void *, void (*)(void *, void *), bool);
extern void FUN_141ae5850(void *, void *);
extern void FUN_141b0f450(char *, unsigned *);
extern void FUN_141b0f2e0(char *, void *, bool);
struct InnerTable {
  unsigned policy, capacity, freeCount, lastFree;
  Entry *sentinel;
  void *allocator;
  Entry *pTable;
  unsigned size() const { return capacity - freeCount; }
  bool empty() const { return size() == 0; }
};
struct CategoryFadeEntry {
  long references;
  long pad[3];
  InnerTable table;
};
struct InnerFunctor {
  void *a;
  BSISoundCategory *const *key;
  const unsigned __int64 *b;
  void *c;
};
extern void FUN_141ad6bc0(void *, const InnerFunctor &);
struct RemoveKey {
  void *a;
  unsigned __int64 b;
  void *c;
  bool operator()(BSISoundCategory *const &k0,
                  CategoryFadeEntry *const &value) const {
    BSISoundCategory *key = k0;
    if (!value)
      return true;
    InnerFunctor f = {a, &key, &b, c};
    FUN_141ad6bc0(&value->table, f);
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
typedef BSTSmartPointer<CategoryFadeEntry, BSTSmartPointerIntrusiveRefCount>
    EntryPtr;
typedef BSTScatterTableEntry<BSISoundCategory *, EntryPtr,
                             BSTScatterTableDefaultKVStorage>
    TableEntry;
typedef BSTScatterTableTraits<BSISoundCategory *, EntryPtr,
                              BSTScatterTableDefaultKVStorage,
                              BSTScatterTableDefaultHashPolicy<BSISoundCategory *>,
                              BSTScatterTableHeapAllocator<TableEntry>, 8>
    TableTraits;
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
// src: PC_PDB_2019 0x141ad69a0
void BSTScatterTableBase<TableTraits>::ConditionalRemoveImpl(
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
      Entry *next = curr->next;
      if (next) {
        Entry *removed;
        if (next == sentinel) {
          unsigned hash;
          FUN_141b10830(hash, reinterpret_cast<unsigned __int64>(curr->key), 0);
          Entry *chain = pTable + (hash & (capacity - 1));
          if (chain != curr) {
            while (chain->next != curr)
              chain = chain->next;
            chain->next = sentinel;
          }
          removed = curr;
        } else {
          curr->key = next->key;
          FUN_141adf640(&curr->value, &next->value);
          curr->next = next->next;
          removed = next;
          if (next >= curr)
            goto clearEntry;
        }
        ++following;
      clearEntry:
        removed->next = 0;
        CategoryFadeEntry *entry = removed->value;
        if (entry) {
          if (!_InterlockedDecrement(&entry->references)) {
            FUN_141ad94f0(&entry->table, FUN_141ae5850, true);
            if (DAT_1438cce00 != 2)
              FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
            FUN_141b0f2e0(DAT_1438cc980, entry, false);
          }
        }
        ++freeCount;
      }
      following = Seek(following, limit);
      curr = following;
    } else {
      do {
        ++curr;
      } while (IsEmpty(curr, limit));
    }
  }
}
}   // namespace f4m_141ad69a0

// 1.10.163: 0x141ad6bc0
namespace f4m_141ad6bc0 {
extern char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;

namespace BSCRC32
{
    void GenerateCRC(unsigned int& crc, unsigned int key, unsigned int seed);
}

class MemoryManager
{
public:
    void Deallocate(void* ptr, bool aligned);

    static void Free(void* ptr)
    {
        if (DAT_1438cce00 != 2)
        {
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        reinterpret_cast<MemoryManager*>(DAT_1438cc980)->Deallocate(ptr, false);
    }

protected:
    static void UpdateInitState(char* buffer, unsigned int* initFence);
};

struct CategoryFadeDesc
{
    long refCount;
};

struct CategoryFadePtr
{
    CategoryFadeDesc* ptr;

    explicit CategoryFadePtr(CategoryFadeDesc* p) : ptr(p)
    {
        if (ptr)
        {
            _InterlockedIncrement(&ptr->refCount);
        }
    }

    CategoryFadePtr(const CategoryFadePtr& other) : ptr(other.ptr)
    {
        if (ptr)
        {
            _InterlockedIncrement(&ptr->refCount);
        }
    }

    void Release()
    {
        CategoryFadeDesc* old = ptr;
        if (old)
        {
            if (_InterlockedDecrement(&old->refCount) == 0)
            {
                MemoryManager::Free(old);
            }
        }
    }
};

struct FadeTableEntry
{
    uint32_t key;
    CategoryFadePtr value;
    FadeTableEntry* next;

    FadeTableEntry& FUN_141adf460(const FadeTableEntry& other);
};

struct ConditionalRemoveFunctor
{
    uint32_t FUN_141ad4580(uint32_t key, CategoryFadePtr value, bool& shouldDelete) const;
};

struct FadeScatterTable
{
    uint32_t pad00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    FadeTableEntry* sentinel;
    uint64_t pad18;
    FadeTableEntry* entries;

    struct Iterator
    {
        FadeTableEntry* current;
        FadeTableEntry* end;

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
        if (entries)
        {
            it.current = entries;
            it.end = entries + capacity;
            it.SkipEmpty();
        }
        return it;
    }

    FadeTableEntry* EndPtr() const
    {
        return entries ? entries + capacity : 0;
    }

    void FUN_141ad6bc0(const ConditionalRemoveFunctor& aFunctor);
};

void FadeScatterTable::FUN_141ad6bc0(const ConditionalRemoveFunctor& aFunctor)
{
    Iterator initial = Begin();
    Iterator curr;
    curr.current = initial.current;
    FadeTableEntry* tableEnd = initial.end;
    FadeTableEntry* endPtr = EndPtr();
    uint32_t result = 1;

    while (curr.current != endPtr && result == 1)
    {
        FadeTableEntry* const& currentEntry = curr.current;
        CategoryFadeDesc* fadeDesc = currentEntry->value.ptr;
        bool bshouldDelete = false;
        result = aFunctor.FUN_141ad4580(currentEntry->key, CategoryFadePtr(fadeDesc), bshouldDelete);
        if (bshouldDelete)
        {
            FadeTableEntry* entry = curr.current;
            FadeTableEntry* next = entry->next;
            if (next)
            {
                FadeTableEntry* toClear;
                if (next == sentinel)
                {
                    uint32_t hash;
                    BSCRC32::GenerateCRC(hash, entry->key, 0);
                    FadeTableEntry* bucket = entries + (hash & (capacity - 1));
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
                    entry->FUN_141adf460(*next);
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
            FadeTableEntry* entry = curr.current;
            do
            {
                ++entry;
            } while (entry < tableEnd && !entry->next);
            curr.current = entry;
        }
    }
}
}   // namespace f4m_141ad6bc0
