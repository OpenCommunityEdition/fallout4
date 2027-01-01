#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include <stdint.h>
#include "BSSpinLock.h"
#include "BSFixedString.h"
#include <cstring>
#include "MemoryManager.h"
#include <string.h>
#include <new>
#include "hkPlanarPrelude.h"

// @f4 0x141476100
// <lambda_0fa7dd753f229b0e18f1ea16305e2c7a>::operator()   bgsgamescripttrackedstatseventhandler.cpp:417
namespace f4m_141476110 {
uint64_t BSFixedString_QString(uint64_t);
uint64_t Internal_StatsEventList_DumpEventInformationToLog(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t);

extern unsigned char DAT_142c4bb83[];

uint32_t lambda_0fa7dd75_op_call(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg3);
    if (!(value1 == 0)) {
        const uint64_t callResult1 = BSFixedString_QString(arg2);
        const uint64_t value3 = *reinterpret_cast<const uint64_t*>(arg1 + 0x18);
        const uint64_t value4 = *reinterpret_cast<const uint64_t*>(arg1 + 0x10);
        const uint64_t value5 = *reinterpret_cast<const uint64_t*>(value3 + 0x40);
        const uint64_t value6 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
        const uint64_t value7 = *reinterpret_cast<const uint64_t*>(arg3);
        const uint64_t value8 = *reinterpret_cast<const uint64_t*>(arg1);
        Internal_StatsEventList_DumpEventInformationToLog(value7, (value5 != 0) ? value5 : reinterpret_cast<uintptr_t>(DAT_142c4bb83), callResult1, value8, value6, value4);
        return 1;
    }
    return 1;
}
}   // namespace f4m_141476110

// @f4 0x141476a30
// BSTArray<BSTTuple<BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount>,int>,BSTArrayHeapAllocator>::ConditionalRemove<<lambda_ef2178286cf8ea5b696cc80449437bd4> >   bstarray.h:614
namespace f4m_141476a40 {
// Removes the first entry of a keyed list whose object matches, keeping the order or swapping the last entry in.

// A reference-counted object; the class is not identified yet.
class Unknown141476a40Object;

int BSScript_Object_DecRef(Unknown141476a40Object* object);
void BSScript_Object_dtor(Unknown141476a40Object* object);

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);

// Holds a reference to an Unknown141476a40Object.
class Unknown141476a40Ref {
public:
    ~Unknown141476a40Ref()
    {
        Unknown141476a40Object* held = object;
        if (held && !BSScript_Object_DecRef(held)) {
            BSScript_Object_dtor(held);
            if (DAT_1438cce00 != 2) {
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            }
            DAT_1438cc980.Deallocate(held, false);
        }
    }

    Unknown141476a40Object* object;
};

struct Unknown141476a40Entry
{
    Unknown141476a40Ref key;
    uint64_t value;
};

struct Unknown141476a40Iterator
{
    Unknown141476a40Iterator(Unknown141476a40Entry* data, uint32_t size, uint32_t index) : ptr(size == 0 ? 0 : data + index) {}
    ~Unknown141476a40Iterator() {}

    bool operator!=(const Unknown141476a40Iterator& other) const { return ptr != other.ptr; }
    Unknown141476a40Iterator& operator++()
    {
        ++ptr;
        return *this;
    }

    Unknown141476a40Entry* ptr;
};

class Unknown141476a40List
{
public:
    void BSTArray_ConditionalRemove(const Unknown141476a40Ref* const& key, bool unordered);

    Unknown141476a40Entry* Data() { return static_cast<Unknown141476a40Entry*>(allocator.data); }

    void BSTArray_Remove(uint32_t index, uint32_t count);

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

void Unknown141476a40List::BSTArray_ConditionalRemove(const Unknown141476a40Ref* const& key, bool unordered)
{
    Unknown141476a40Iterator it(Data(), base.size, 0);
    int searching = 1;
    for (; it != Unknown141476a40Iterator(Data(), base.size, base.size) && searching == 1;) {
        bool found = it.ptr->key.object == key->object;
        searching = !found;
        if (found) {
            if (unordered) {
                uint32_t index = (uint32_t)(it.ptr - Data());
                uint32_t count = base.size - index - 1;
                uint32_t moved = count < 1 ? count : 1;
                Data()[index].~Unknown141476a40Entry();
                base.MoveItems(allocator.data, index, base.size - moved, moved, sizeof(Unknown141476a40Entry));
                --base.size;
                it = Unknown141476a40Iterator(Data(), base.size, index);
            } else {
                uint32_t index = (uint32_t)(it.ptr - Data());
                BSTArray_Remove(index, 1);
                it = Unknown141476a40Iterator(Data(), base.size, index);
            }
        } else {
            ++it;
        }
    }
}
}   // namespace f4m_141476a40

// @f4 0x141476d20
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,BSTSmartPointer<GameScript::Internal::StatsEventList,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHas   bstscattertable.h:1181
namespace f4m_141476d30 {
namespace GameScript {
namespace Internal {
struct StatsEventList {
  long references;
  unsigned pad04;
  char registrations[0x10];
  unsigned size;
};
} // namespace Internal
} // namespace GameScript
using GameScript::Internal::StatsEventList;
struct Entry {
  BSFixedString key;
  StatsEventList *value;
  Entry *next;
};
extern void BSTArray_ConditionalRemove(void *, const unsigned __int64 &, bool);
extern void BSCRC32_GenerateCRC(unsigned &, unsigned __int64, unsigned);
extern void BSFixedString_op_assign(BSFixedString *, const BSFixedString &);
extern void BSFixedString_dtor(BSFixedString *);
extern void BSTSmartPointerIntrusiveRefCount_Release(StatsEventList *);
struct UnregisterFilter {
  unsigned __int64 handle;
  bool Unregister(StatsEventList *const &aspList) const {
    unsigned __int64 uiHandle = handle;
    BSTArray_ConditionalRemove(aspList->registrations, uiHandle, true);
    return aspList->size == 0;
  }
  bool operator()(const BSFixedString &, StatsEventList *const &aspList) const {
    bool bremove = !aspList;
    if (!bremove)
      bremove = Unregister(aspList);
    return bremove;
  }
};
struct Cursor {
  Entry *p, *limit;
  Cursor() : p(0), limit(0) {}
};
static inline bool IsEmpty(Entry *p, Entry *end) { return p < end && !p->next; }
static inline Entry *Seek(Entry *p, Entry *end) {
  while (IsEmpty(p, end))
    ++p;
  return p;
}
class StatsEventTable {
public:
  unsigned policy, capacity, freeCount, lastFree;
  Entry *sentinel;
  void *allocator;
  Entry *pTable;
};
// src: PC_PDB_2019 0x141476d30
void BSTScatterTableBase_ConditionalRemoveImpl(StatsEventTable *table, const UnregisterFilter &aFunctor) {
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
            BSCRC32_GenerateCRC(hash, reinterpret_cast<unsigned __int64>(curr->key.pData), 0);
            Entry *chain = table->pTable + (hash & (table->capacity - 1));
            if (chain != curr) {
              while (chain->next != curr)
                chain = chain->next;
              chain->next = table->sentinel;
            }
            removed = curr;
          } else {
            BSFixedString_op_assign(&curr->key, next->key);
            StatsEventList *replacement = next->value;
            StatsEventList *old = curr->value;
            if (replacement != old) {
              if (replacement)
                _InterlockedIncrement(&replacement->references);
              curr->value = replacement;
              BSTSmartPointerIntrusiveRefCount_Release(old);
            }
            curr->next = next->next;
            removed = next;
            if (next >= curr)
              goto clearEntry;
          }
          ++following;
        clearEntry:
          removed->next = 0;
          BSTSmartPointerIntrusiveRefCount_Release(removed->value);
          BSFixedString_dtor(&removed->key);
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
}   // namespace f4m_141476d30

// @f4 0x1414770a0
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,BSTSmartPointer<GameScript::Internal::StatsEventList,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHas   bstscattertable.h:1505
namespace f4m_1414770b0 {
// src: PC_PDB_2019 0x1414770b0

struct BSFixedString_1414770b0 {
    uint64_t data;
    const char* QString() const;
};

struct Entry_1414770b0 {
    BSFixedString_1414770b0 key;
    void* val;
    Entry_1414770b0* next;
};

struct Iter_1414770b0 {
    Entry_1414770b0* cur;
    Entry_1414770b0* end;

    Iter_1414770b0(Entry_1414770b0* entries, uint32_t cap) : cur(0), end(0) {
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

struct Table_1414770b0 {
    uint32_t pad0;
    uint32_t cap;
    uint8_t pad1[0x18];
    Entry_1414770b0* entries;

    Iter_1414770b0 Begin() const {
        return Iter_1414770b0(entries, cap);
    }

    Entry_1414770b0* End() const {
        return entries ? entries + cap : 0;
    }
};

struct Holder_1414770b0 {
    uint8_t pad00[0x40];
    const char* name;
};

struct Visitor_1414770b0 {
    uint64_t f00;
    void* f08;
    void* f10;
    Holder_1414770b0* f18;
};

extern "C" {
const char* __fastcall BSFixedString_QString(const BSFixedString_1414770b0* s);
void __fastcall Internal_StatsEventList_DumpEventInformationToLog(void* obj, const char* name, const char* keyStr, uint64_t f00, void* f08, void* f10);
}

void BSTScatterTableBase_ForEachImpl(Table_1414770b0* table, Visitor_1414770b0* vis) {
    Iter_1414770b0 it = table->Begin();
    Entry_1414770b0* end = table->End();
    while (it.cur != end) {
        if (it.cur->val) {
            const char* keyStr = BSFixedString_QString(&it.cur->key);
            const char* name = vis->f18->name ? vis->f18->name : "";
            Internal_StatsEventList_DumpEventInformationToLog(it.cur->val, name, keyStr, vis->f00, vis->f08, vis->f10);
        }
        it.Advance();
    }
}
}   // namespace f4m_1414770b0

// @f4 0x141479810
// BSTArray<BSTTuple<BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount>,int>,BSTArrayHeapAllocator>::Remove   bstarray.inl:1040
namespace f4m_141479820 {
struct Entry { void* ptr; void* value; };
struct Array { BSTArrayHeapAllocator allocator; BSTArrayBase base; };
extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(void*, void*);
int BSScript_Object_DecRef(void*);
void BSScript_Object_dtor(void*);
void BSTArray_DestructItems(Array*, uint32_t, uint32_t);
void BSTArray_Remove(Array* array, uint32_t start, uint32_t count)
{
    if (count == array->base.size) {
        Entry* items = static_cast<Entry*>(array->allocator.data);
        if (items) {
            if (array->base.size) {
                uint64_t remaining = array->base.size;
                do {
                void* item = items->ptr;
                if (item && BSScript_Object_DecRef(item) == 0) {
                    BSScript_Object_dtor(item);
                    if (DAT_1438cce00 != 2) MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
                    DAT_1438cc980.Deallocate(item, false);
                }
                ++items;
                } while (--remaining);
            }
            array->base.size = 0;
        }
    } else {
        BSTArray_DestructItems(array, start, count);
        array->base.MoveItems(array->allocator.data, start, start + count, array->base.size - start - count, sizeof(Entry));
        array->base.size -= count;
    }
}
}   // namespace f4m_141479820
