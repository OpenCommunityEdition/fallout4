#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include "Actor.h"
#include "BSHandleRefObject.h"
#include "TESObjectREFR.h"
#include "TESForm.h"
#include <new>
#include "NiRefObject.h"
#include <algorithm>
#include <type_traits>
#include "NiPoint3A.h"
#include "MemoryManager.h"
#include "BSSpinLock.h"
#include <float.h>
#include "NiPoint3.h"
#include "BSPathingLocation.h"
#include "Setting.h"
#include <math.h>
#include <emmintrin.h>
#include "BSScrapArray.h"
#include <stdint.h>
#include <cstdint>
#include <string.h>
#include <atomic>
#include <stddef.h>
#include "BSFixedString.h"
#include <stdlib.h>
#include <cstring>

// @f4 0x140856980
// BSTArray<BSTTuple<float,BSTTuple<unsigned int,bool> >,BSScrapArrayAllocator>::ConstructItems<BSTTuple<float,BSTTuple<unsigned int,bool> > const &>   bstarray.inl:1352
namespace f4m_140856990 {
template<class First, class Second>
struct BSTTuple {
    First first;
    Second second;

    BSTTuple(const BSTTuple& other) : first(other.first), second(other.second) {}
};

typedef BSTTuple<float, BSTTuple<unsigned, bool>> MovementEntry;

class ScrapHeap;
class BSScrapArrayAllocator {
public:
    ScrapHeap* pScrapHeap;
    void* data;
    unsigned capacity;
};

template <class T, class A>
class BSTArray : public A, public BSTArrayBase {
    template <class P>
    void ConstructItems(unsigned aiStartIndex, unsigned aiCount, P aP0);
};

template <> template <>
// src: PC_PDB_2019 0x140856990
void BSTArray<MovementEntry, BSScrapArrayAllocator>::ConstructItems<const MovementEntry&>(unsigned aiStartIndex, unsigned aiCount, const MovementEntry& aP0)
{
    MovementEntry* next = static_cast<MovementEntry*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        new (next) MovementEntry(aP0);
}
}   // namespace f4m_140856990

// @f4 0x140858f80
// FindFirstGreaterEqualSorted<BSTTuple<float,BSTTuple<unsigned int,bool> >,TupleUtils::FirstObjectSortingFunctor<float,BSTTuple<unsigned int,bool> >,BSScrapArrayAllocator,BSTTuple<float,BSTTuple<unsigne   bstarrayalg.inl:262
namespace f4m_140858f90 {
// A pair of values.  src: modding community (Buffout 4 PDB)
template <class T1, class T2>
struct BSTTuple {
    T1 first;
    T2 second;
};

class ScrapHeap;

template <class T, class Allocator>
class BSTArray;

// BSTArray<BSTTuple<float, BSTTuple<uint32_t, bool>>, BSScrapArrayAllocator>
template <>
class BSTArray<BSTTuple<float, BSTTuple<uint32_t, bool>>, BSScrapArrayAllocator> : public BSScrapArrayAllocator, public BSTArrayBase {
};

namespace TupleUtils {
// Orders two pairs by their first values.  src: modding community (Buffout 4 PDB)
template <class T1, class T2>
struct FirstObjectSortingFunctor {
    int32_t operator()(const BSTTuple<T1, T2>& a, const BSTTuple<T1, T2>& b) const
    {
        if (a.first > b.first) {
            return 1;
        }
        if (b.first > a.first) {
            return -1;
        }
        return 0;
    }
};
}

// FindFirstGreaterEqualSorted  // src: modding community (Buffout 4 PDB)
template <class T, class Functor, class Allocator, class Key>
uint32_t FindFirstGreaterEqualSorted(BSTArray<T, Allocator>& array, Key& key, Functor& compare);

// Returns the index of the item that compares equal to key in a sorted array, or else the index where key would go.
// src: modding community (Buffout 4 PDB)
template <>
uint32_t FindFirstGreaterEqualSorted<BSTTuple<float, BSTTuple<uint32_t, bool>>, TupleUtils::FirstObjectSortingFunctor<float, BSTTuple<uint32_t, bool>>, BSScrapArrayAllocator, BSTTuple<float, BSTTuple<uint32_t, bool>>>(BSTArray<BSTTuple<float, BSTTuple<uint32_t, bool>>, BSScrapArrayAllocator>& array, BSTTuple<float, BSTTuple<uint32_t, bool>>& key, TupleUtils::FirstObjectSortingFunctor<float, BSTTuple<uint32_t, bool>>& compare)
{
    int32_t found = -1;
    int32_t low = 0;
    if (array.size) {
        int32_t high = array.size - 1;
        while (low <= high && found == -1) {
            uint32_t mid = low + ((high - low) >> 1);
            BSTTuple<float, BSTTuple<uint32_t, bool>>& item = static_cast<BSTTuple<float, BSTTuple<uint32_t, bool>>*>(array.data)[mid];
            int32_t order = compare(key, item);
            if (order < 0) {
                high = mid - 1;
            } else if (order > 0) {
                low = mid + 1;
            } else {
                found = mid;
            }
        }
    }
    if (found == -1) {
        found = low;
    }
    return found;
}
}   // namespace f4m_140858f90

// @f4 0x140859000
// FindFirstGreaterEqualSorted<BSTTuple<float,BSTTuple<unsigned int,bool> >,TupleUtils::FirstObjectSortingFunctor<float,BSTTuple<unsigned int,bool> >,BSScrapArrayAllocator,BSTTuple<float,BSTTuple<unsigne   bstarrayalg.inl:210
namespace f4m_140859010 {
template <class First, class Second>
struct BSTTuple {
    First first;
    Second second;
};

class ScrapHeap;

// The block of a BSTArray that lives on a scrap heap.
class BSScrapArrayAllocator {
public:
    ScrapHeap* m_pHeap;
    void* m_pData;
    uint32_t m_uiCapacity;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    uint32_t QSize() const { return size; }
    bool QEmpty() const { return size == 0; }
    const T& operator[](uint32_t auiIndex) const { return static_cast<const T*>(this->m_pData)[auiIndex]; }
};

namespace TupleUtils {
// Orders tuples by their first member.
template <class First, class Second>
struct FirstObjectSortingFunctor {
    bool operator()(const BSTTuple<First, Second>& arLeft, const BSTTuple<First, Second>& arRight) const
    {
        return arRight.first > arLeft.first;
    }
};
}

// The search itself; the caller has already cleared the exact-match flag.
template <class T, class Functor, class Allocator, class Value>
__forceinline unsigned int FindFirstGreaterEqualSortedImpl(const BSTArray<T, Allocator>& arArray, const Value& arValue, const Functor& arFunctor,
                                                           bool& arbFoundExact)
{
    int iFound = -1;
    int iLow = 0;
    if (arArray.QEmpty()) {
        return iLow;
    }
    int iHigh = arArray.QSize() - 1;
    while (iLow <= iHigh && iFound == -1) {
        const int iMid = iLow + ((iHigh - iLow) >> 1);
        if (!arFunctor(arArray[iMid], arValue)) {
            if (arFunctor(arValue, arArray[iMid])) {
                iHigh = iMid - 1;
            } else {
                iFound = iMid;
                arbFoundExact = true;
            }
        } else {
            iLow = iMid + 1;
        }
    }
    if (iFound != -1) {
        return iFound;
    }
    return iLow;
}

// Finds the place of a value in a sorted array: the index of an equal item when there is one, otherwise the index
// of the first greater item.
// src: PC_PDB_2019 0x140859010
template <class T, class Functor, class Allocator, class Value>
unsigned int FindFirstGreaterEqualSorted(const BSTArray<T, Allocator>& arArray, const Value& arValue, const Functor& arFunctor, bool& arbFoundExact)
{
    arbFoundExact = false;
    return FindFirstGreaterEqualSortedImpl(arArray, arValue, arFunctor, arbFoundExact);
}

typedef BSTTuple<unsigned int, bool> SearchValue;
typedef BSTTuple<float, SearchValue> FloatTuple;

template unsigned int FindFirstGreaterEqualSorted<FloatTuple, TupleUtils::FirstObjectSortingFunctor<float, SearchValue>, BSScrapArrayAllocator, FloatTuple>(
    const BSTArray<FloatTuple, BSScrapArrayAllocator>&, const FloatTuple&, const TupleUtils::FirstObjectSortingFunctor<float, SearchValue>&, bool&);


}   // namespace f4m_140859010

// @f4 0x140859490
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BSTSmallArray<CombatDelegateBase,2> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocat   bstscattertable.h:342
namespace f4m_1408594a0 {
struct TableEntry
{
	uint32_t key;
	void* value;
	TableEntry* next;
};

struct TableHeader
{
	uint32_t unk00;
	uint32_t capacity;
	uint64_t unk08;
	TableEntry* sentinel;
};

// Finds the entry for key in the bucket chain and copies its value out.
bool BSTScatterTableKernel_GetAt(TableHeader* table, TableEntry* entries, uint32_t hash, const uint32_t* key, void** value)
{
	TableEntry* found = NULL;
	if (entries)
	{
		TableEntry* entry = &entries[hash & (table->capacity - 1)];
		if (entry && entry->next)
		{
			do
			{
				if (entry->key == *key)
				{
					found = entry;
					break;
				}
				entry = entry->next;
			} while (entry && entry != table->sentinel);
		}
	}
	bool ok = found != NULL;
	if (ok)
		*value = found->value;
	return ok;
}
}   // namespace f4m_1408594a0

// @f4 0x14085a890
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BSTTuple<unsigned char,bool>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatt   bstscattertable.h:962
namespace f4m_14085a8a0 {
extern "C" void MemoryManager_UpdateInitState(void *pool, int *state);
extern "C" void MemoryManager_Deallocate(void *pool, void *block, unsigned int mode);
extern "C" int DAT_1438cce00;
extern "C" unsigned char DAT_1438cc980[8];

struct NodeStub
{
    unsigned int unk00;
    unsigned int field4;
    void *field8;
};

struct OwnerStub
{
    unsigned int unk00;
    unsigned int count;
    unsigned int field8;
    unsigned int fieldC;
    void *unk10;
    void *unk18;
    NodeStub *list;

    void BSTScatterTableBase_KillTable_2(void (*callback)(NodeStub *, unsigned int *), unsigned char freeFlag);
};

// src: reasoned name - runs a callback over each list node, optionally frees the block, and resets the counts.
void OwnerStub::BSTScatterTableBase_KillTable_2(void (*callback)(NodeStub *, unsigned int *), unsigned char freeFlag)
{
    NodeStub *node = this->list;

    if (node != 0) {
        unsigned int count = this->count;
        while (count != 0) {
            --count;
            if (node->field8 != 0) {
                callback(node, &node->field4);
                node->field8 = 0;
            }
            ++node;
        }

        if (freeFlag) {
            void *block = this->list;
            if (DAT_1438cce00 != 2)
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            MemoryManager_Deallocate(&DAT_1438cc980, block, 0);
            this->count = 0;
            this->list = 0;
        }
    } else {
        this->count = 0;
    }

    unsigned int c = this->count;
    this->field8 = c;
    this->fieldC = c;
}
}   // namespace f4m_14085a8a0

// @f4 0x14085af80
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BSTSmallArray<CombatDelegateBase,2> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocat   bstscattertable.h:438
namespace f4m_14085af90 {
struct HashEntry
{
    uint32_t key;
    uintptr_t value;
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
extern void BSCRC32_GenerateCRC(uint32_t* result, uint32_t key, uint32_t seed);

inline void Fill(HashEntry* entry, HashEntry* next, const uint32_t* key, const uintptr_t* value)
{
    entry->key = *key;
    entry->value = *value;
    entry->next = next;
}

inline HashEntry* Find(HashTable* table, HashEntry* start, const uint32_t* key)
{
    HashEntry* entry = start;
    do {
        if (entry->key == *key) {
            return entry;
        }
        entry = entry->next;
    } while (entry != table->chainEnd);
    return 0;
}

// Inserts a key and value into a chained scatter table, or updates the value of an existing key.
bool BSTScatterTableKernel_SetAt_2(HashTable* table, HashEntry* entries, uint32_t hash, const uint32_t* key, const uintptr_t* value)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            Fill(bucket, table->chainEnd, key, value);
            --table->freeCount;
            inserted = true;
        } else {
            HashEntry* found = Find(table, bucket, key);
            if (found) {
                found->value = *value;
                inserted = true;
            } else {
                HashEntry* freeEntry = BSTScatterTableKernel_GetNewEntry(table, entries);
                if (freeEntry) {
                    uint32_t residentHash;
                    BSCRC32_GenerateCRC(&residentHash, bucket->key, 0);
                    HashEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
                    if (bucket == home) {
                        Fill(freeEntry, bucket->next, key, value);
                        bucket->next = freeEntry;
                    } else {
                        while (home->next != bucket) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                        home->next = freeEntry;
                        Fill(bucket, table->chainEnd, key, value);
                    }
                    inserted = true;
                }
            }
        }
    }
    return inserted;
}
}   // namespace f4m_14085af90

// @f4 0x14085b420
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BSTSmallArray<CombatDelegateBase,2> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator   bstscattertable.h:1058
namespace f4m_14085b430 {
struct Key {
    uint32_t value;
};

struct Object {
    char field_00[0x20];
    void* field_20;
};

void BSCRC32_GenerateCRC(Key* key, uint32_t id, uint32_t flag);
bool BSTScatterTableKernel_SetAt_2(Object* object, void* first, uint32_t key, uint32_t* id, void* arg, void* extra);
void BSTScatterTableBase_Rehash_2(Object* object);

// Retries an operation until it succeeds.
void BSTScatterTableBase_SetAtImpl(Object* object, uint32_t* id, void* arg, void* extra)
{
    Key key;
    BSCRC32_GenerateCRC(&key, *id, 0);
    uint32_t value = key.value;
    while (!BSTScatterTableKernel_SetAt_2(object, object->field_20, value, id, arg, extra))
        BSTScatterTableBase_Rehash_2(object);
}
}   // namespace f4m_14085b430

// @f4 0x14085b550
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BSTTuple<unsigned char,bool>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatt   bstscattertable.h:1058
namespace f4m_14085b560 {
struct Key {
    uint32_t value;
};

struct Object {
    char field_00[0x20];
    void* field_20;
};

void BSCRC32_GenerateCRC(Key* key, uint32_t id, uint32_t flag);
bool BSTScatterTableKernel_SetAt(Object* object, void* first, uint32_t key, uint32_t* id, void* arg, void* extra);
void BSTScatterTableBase_Rehash(Object* object);

// Retries an operation until it succeeds.
void BSTScatterTableBase_SetAtImpl_2(Object* object, uint32_t* id, void* arg, void* extra)
{
    Key key;
    BSCRC32_GenerateCRC(&key, *id, 0);
    uint32_t value = key.value;
    while (!BSTScatterTableKernel_SetAt(object, object->field_20, value, id, arg, extra))
        BSTScatterTableBase_Rehash(object);
}
}   // namespace f4m_14085b560

// @f4 0x14085b5e0
// SortedInsert<BSTTuple<float,BSTTuple<unsigned int,bool> >,TupleUtils::FirstObjectSortingFunctor<float,BSTTuple<unsigned int,bool> >,BSScrapArrayAllocator>   bstarrayalg.inl:336
namespace f4m_14085b5f0 {
class SortedArray;
struct ArrayEntry;

extern int32_t FindFirstGreaterEqualSorted_f(const SortedArray* entries, const ArrayEntry& entry);
extern void BSTArray_Insert(SortedArray* entries, uint32_t index, const ArrayEntry& entry);

int32_t SortedInsert_f(SortedArray* entries, const ArrayEntry& entry)
{
    const int32_t index = FindFirstGreaterEqualSorted_f(entries, entry);
    if (index != -1)
        BSTArray_Insert(entries, index, entry);
    return index;
}
}   // namespace f4m_14085b5f0

// @f4 0x14085ca30
// BSScrapArray<BSTTuple<float,BSTTuple<unsigned int,bool> > >::BSScrapArray<BSTTuple<float,BSTTuple<unsigned int,bool> > >   bsscraparray.inl:35
namespace f4m_14085ca40 {
// A BSTArray of 0xc-byte items on a scrap heap (allocator at +0, count at +0x18).
struct ScrapArrayC : public BSScrapArrayAllocator, public BSTArrayBase {
};

void BSTArrayBase_ctor(BSTArrayBase* base);  // BSTArrayBase's constructor (empty)
void BSTArrayBase_InitialReserve(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count,
                   uint32_t itemSize);  // reserves room for count items

// src: reasoned name (BSScrapArray<T>::BSScrapArray(uint32_t), one instance of the template, written out as a
// free function). Starts empty on the scrap heap and reserves room for the given number of 0xc-byte items.
ScrapArrayC* BSScrapArray_ctor(ScrapArrayC* array, uint32_t count)
{
    array->heap = 0;
    array->data = 0;
    array->capacity = 0;
    BSTArrayBase_ctor(array);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(array);
    BSTArrayBase_InitialReserve(array, allocator, count, 0xc);
    return array;
}
}   // namespace f4m_14085ca40

// @f4 0x14085cb30
// BSTArray<BSTTuple<float,BSTTuple<unsigned int,bool> >,BSScrapArrayAllocator>::BSTArray<BSTTuple<float,BSTTuple<unsigned int,bool> >,BSScrapArrayAllocator>   bstarray.inl:56
namespace f4m_14085cb40 {
// A BSTArray of 0xc-byte items on a scrap heap (allocator at +0, count at +0x18).
struct ScrapArrayC : public BSScrapArrayAllocator, public BSTArrayBase {
};

void BSTArrayBase_ctor(BSTArrayBase* base);  // BSTArrayBase's constructor (empty)
void BSTArrayBase_InitialReserve(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count,
                   uint32_t itemSize);  // reserves room for count items

// src: reasoned name (BSScrapArray<T>::BSScrapArray(uint32_t), one instance of the template, written out as a
// free function). Starts empty on the scrap heap and reserves room for the given number of 0xc-byte items.
ScrapArrayC* BSTArray_ctor_2(ScrapArrayC* array, uint32_t count)
{
    array->heap = 0;
    array->data = 0;
    array->capacity = 0;
    BSTArrayBase_ctor(array);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(array);
    BSTArrayBase_InitialReserve(array, allocator, count, 0xc);
    return array;
}
}   // namespace f4m_14085cb40

// @f4 0x14085cc10
// BSTArray<CombatDelegateBase,BSTSmallArrayHeapAllocator<48> >::BSTArray<CombatDelegateBase,BSTSmallArrayHeapAllocator<48> >   bstarray.inl:43
namespace f4m_14085cc20 {
void BSTArrayBase_ctor(uint32_t*);

struct Object {
    uint32_t flags;
};

void* BSTArray_ctor_4(Object* obj)
{
    obj->flags = 0x80000000;
    BSTArrayBase_ctor(reinterpret_cast<uint32_t*>(reinterpret_cast<uintptr_t>(obj) + 0x38));
    return obj;
}
}   // namespace f4m_14085cc20

// @f4 0x14085cd00
// BSTDefaultScatterTable<unsigned int,BSTTuple<unsigned char,bool> >::BSTDefaultScatterTable<unsigned int,BSTTuple<unsigned char,bool> >   bstscattertable.h:1679
namespace f4m_14085cd10 {
void BSTScatterTableBase_ctor(void* apThis);

void* BSTDefaultScatterTable_ctor(void* apThis)
{
	BSTScatterTableBase_ctor(apThis);
	return apThis;
}
}   // namespace f4m_14085cd10

// @f4 0x14085cf30
// BSTScatterTable<unsigned int,BSTTuple<unsigned char,bool>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy,BSTScatterTableHeapAllocator,8>::BSTScatterTable<unsigned int,BSTTuple<unsign   bstscattertable.h:1593
namespace f4m_14085cf40 {
void BSTScatterTableBase_ctor(void* apThis);

void* BSTScatterTable_ctor(void* apThis)
{
	BSTScatterTableBase_ctor(apThis);
	return apThis;
}
}   // namespace f4m_14085cf40

// @f4 0x14085cf90
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BSTTuple<unsigned char,bool>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatt   bstscattertable.h:1012
namespace f4m_14085cfa0 {
struct HashEntry
{
    uint64_t key;
    HashEntry* next;
};

struct HashTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    HashEntry* chainEnd;
    uint64_t field_18;
    HashEntry* entries;
};

extern char DAT_14374dd40;
extern char DAT_1438cc980;
extern int DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void* heap, int* state);
extern void* MemoryManager_Allocate(void* heap, size_t size, uint32_t alignment, bool aligned);

// Initializes an empty scatter table with its capacity rounded up to a power of two and every entry marked free.
HashTable* BSTScatterTableBase_ctor(HashTable* table, uint32_t count)
{
    uint32_t capacity;
    if (count != 0) {
        capacity = 1;
        int bits = 31;
        while (capacity < count) {
            if (bits-- == 0)
                break;
            capacity += capacity;
        }
    } else {
        capacity = 0;
    }
    table->capacity = capacity;
    table->freeCount = capacity;
    table->freeCursor = capacity;
    table->chainEnd = reinterpret_cast<HashEntry*>(&DAT_14374dd40);
    HashEntry* entries;
    if (count != 0) {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        entries = static_cast<HashEntry*>(MemoryManager_Allocate(&DAT_1438cc980, size_t(capacity) << 4, 0, false));
    } else {
        entries = 0;
    }
    table->entries = entries;
    if (count != 0 && entries && table->capacity) {
        uint32_t remaining = table->capacity;
        for (HashEntry* entry = entries; remaining; --remaining, ++entry)
            entry->next = 0;
    }
    return table;
}
}   // namespace f4m_14085cfa0

// @f4 0x14085d1f0
// BSTSmallArray<CombatDelegateBase,2>::BSTSmallArray<CombatDelegateBase,2>   bstsmallarray.inl:129
namespace f4m_14085d200 {
// BSTSmallArray_ctor: initialises an entry: marks its handle as unset (0x80000000) and initialises
// the element count of its array.

void BSTArrayBase_ctor(BSTArrayBase* a_base);

struct HandleEntry
{
    HandleEntry* BSTSmallArray_ctor();

    unsigned int handle;
    unsigned char pad04[0x34];
    BSTArrayBase base;
};

HandleEntry* HandleEntry::BSTSmallArray_ctor()
{
    handle = 0x80000000;
    BSTArrayBase_ctor(&base);
    return this;
}
}   // namespace f4m_14085d200

// @f4 0x140861850
// BSTArray<BSPathingNode,BSTArrayHeapAllocator>::~BSTArray<BSPathingNode,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_140861860 {
void BSPathingNode_dtor(uint64_t);
void BSTArrayHeapAllocator_Deallocate(uint64_t);
void BSTArrayBase_dtor(uint64_t);
void BSTArrayHeapAllocator_dtor(uint64_t);

void BSTArray_dtor_5(int64_t *argument1)

{
  int64_t value1;
  uint64_t value2;
  
  value1 = *argument1;
  if (value1 != 0) {
    if (*(uint32_t *)(argument1 + 2) != 0) {
      value2 = (uint64_t)*(uint32_t *)(argument1 + 2);
      do {
        BSPathingNode_dtor((uint64_t)(value1));
        value1 = value1 + 0x48;
        value2 = value2 - 1;
      } while (value2 != 0);
    }
    BSTArrayHeapAllocator_Deallocate((uint64_t)(argument1));
    *(uint32_t *)(argument1 + 2) = 0;
  }
  BSTArrayBase_dtor((uint64_t)(argument1 + 2));
  BSTArrayHeapAllocator_dtor((uint64_t)(argument1));
  return;
}
}   // namespace f4m_140861860

// @f4 0x1408618c0
// BSTArray<CombatDelegateBase,BSTSmallArrayHeapAllocator<48> >::~BSTArray<CombatDelegateBase,BSTSmallArrayHeapAllocator<48> >   bstarray.inl:155
namespace f4m_1408618d0 {
// src: RTTI (BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<N>>): the allocator of small arrays that keep
// up to N bytes inline. The top bit of the capacity word says the items are stored inline at +8; otherwise +8
// points at a heap block.
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacityAndFlag;  // 00
    uint32_t pad04;            // 04
    union {
        void* heapData;      // 08
        char inlineData[N];  // 08
    };
};

// A small array keeping up to 0x30  bytes inline (count after the inline space).
struct SmallArray30  : public BSTSmallArrayHeapAllocator<0x30 >, public BSTArrayBase {
};

void BSTSmallArrayHeapAllocatorCore_Deallocate(void* allocator);      // frees the heap block of a small array
void BSTArrayBase_dtor(BSTArrayBase* base);  // BSTArrayBase's destructor

// src: reasoned name (BSTSmallArray<T>::~BSTSmallArray, one instance of the template, written out as a free
// function; the items need no destructor). Frees the heap block when there is one, then runs the base destructor.
void BSTArray_dtor_6(SmallArray30 * array)
{
    void* data = (array->capacityAndFlag & 0x80000000) ? array->inlineData : array->heapData;
    if (data) {
        BSTSmallArrayHeapAllocatorCore_Deallocate(array);
        array->size = 0;
    }
    BSTArrayBase_dtor(array);
}
}   // namespace f4m_1408618d0

// @f4 0x140861d70
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BSTTuple<unsigned char,bool>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatt   bstscattertable.h:1024
namespace f4m_140861d80 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct Key {
    uint32_t value;
};

struct Entry {
    uint32_t field_00;
    Key key;
    void* item;
};

struct CountPair {
    uint32_t used;
    uint32_t field_08;
};

struct EntryTable {
    uint32_t field_00;
    CountPair counts;
    uint32_t field_0c;
    uint32_t field_10;
    uint32_t field_14;
    uint32_t field_18;
    uint32_t field_1c;
    Entry* entries;
};

void BSTScatterTableKernel_NoOpFunctor(Entry* entry, Key* key);

// Releases every entry's item, frees the entry block and resets the counters.
void BSTScatterTableBase_dtor(EntryTable* table)
{
    Entry* entry = table->entries;
    if (entry) {
        uint32_t count = table->counts.used;
        if (count != 0) {
            do {
                --count;
                if (entry->item) {
                    BSTScatterTableKernel_NoOpFunctor(entry, &entry->key);
                    entry->item = 0;
                }
                ++entry;
            } while (count != 0);
        }
        void* memory = table->entries;
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, memory, 0);
        table->counts.used = 0;
        table->counts.field_08 = 0;
        table->entries = 0;
        table->field_0c = 0;
    } else {
        table->counts.used = 0;
        table->counts.field_08 = 0;
        table->field_0c = 0;
    }
}
}   // namespace f4m_140861d80

// @f4 0x1408649a0
// BSTHashMapBase<BSTHashMapTraits<unsigned int,BSTTuple<unsigned char,bool>,BSTDefaultScatterTable<unsigned int,BSTTuple<unsigned char,bool> > > >::CopyKV<BSTHashMapTraits<unsigned int,BSTTuple<unsigned   bsthashmap.h:435
namespace f4m_1408649b0 {
void BSTScatterTableBase_SetAtImpl_5(void*);

int BSTHashMapBase_CopyKV_op_call(void* apArg1)
{
    void* v1 = *(void**)apArg1;
    v1 = (void*)((uintptr_t)v1 + 8);
    BSTScatterTableBase_SetAtImpl_5(v1);
    return 1;
}
}   // namespace f4m_1408649b0

// @f4 0x140868ca0
// BSTArray<CombatDelegateBase,BSTSmallArrayHeapAllocator<48> >::Add   bstarray.inl:584
namespace f4m_140868cb0 {
extern uint8_t DAT_142c5bf48;
uint32_t BSTArrayBase_AddUninitialized(uint8_t *, uint8_t *, uint32_t, uint32_t);

uint32_t BSTArray_Add_4(uint8_t *self,uint8_t *a1)
{
    uint32_t v1;
    uint8_t *v2;
    struct { uint8_t **f0; uint8_t *f1; } m_s18;

    m_s18.f0 = (uint8_t **)(&DAT_142c5bf48);
    m_s18.f1 = self;
    v1 = BSTArrayBase_AddUninitialized((uint8_t *)(self + 0x38),(uint8_t *)&m_s18.f0, *(uint32_t *)self & 0x7fffffff,0x18);
    if (v1 != 0xffffffff) {
        if ((*(uint32_t *)self & 0x80000000) != 0) {
            v2 = self + 8;
        }
        else {
            v2 = *(uint8_t **)(self + 8);
        }
        v2 = v2 + (uint64_t)v1 * 0x18;
        if (v2 != (uint8_t *)0x0) {
            *(uint64_t *)v2 = *(uint64_t *)a1;
            *(uint64_t *)(v2 + 8) = *(uint64_t *)(a1 + 8);
            *(uint64_t *)(v2 + 0x10) = *(uint64_t *)(a1 + 0x10);
        }
    }
    return v1;
}
}   // namespace f4m_140868cb0

// @f4 0x14086a670
// BSTArray<CombatDelegateBase,BSTSmallArrayHeapAllocator<48> >::AddUninitialized   bstarray.inl:731
namespace f4m_14086a680 {
// src: RTTI (BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<N>>): the allocator of small arrays that keep
// up to N bytes inline. The top bit of the capacity word says the items are stored inline at +8; otherwise +8
// points at a heap block.
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacityAndFlag;  // 00
    uint32_t pad04;            // 04
    union {
        void* heapData;      // 08
        char inlineData[N];  // 08
    };
};

// A small array keeping up to 0x30 bytes inline (count after the inline space).
struct SmallArray30 : public BSTSmallArrayHeapAllocator<0x30>, public BSTArrayBase {
};

// src: reasoned name (BSTSmallArray<T>::AddUninitialized, one instance of the template). Makes room for one more
// 0x18-byte item through the small-array allocator's functor and returns its index, or -1.
uint32_t BSTArray_AddUninitialized_3(SmallArray30* array)
{
    uint32_t capacity = array->capacityAndFlag & 0x7fffffff;
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<0x30>> allocator(array);
    return array->AddUninitialized(allocator, capacity, 0x18);
}
}   // namespace f4m_14086a680

// @f4 0x14086a810
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int,BSTSmallArray<CombatDelegateBase,2> *,BSTScatterTableDefaultKVStorage> >::Allocate   bstscattertable.h:1665
namespace f4m_14086a820 {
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
}   // namespace f4m_14086a820

// @f4 0x14086a860
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int,BSTTuple<unsigned char,bool>,BSTScatterTableDefaultKVStorage> >::Allocate   bstscattertable.h:1665
namespace f4m_14086a870 {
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

    const size_t elementSize = 16;
    return MemoryManager_Allocate(&DAT_1438cc980, count * elementSize, 0, false);
}
}   // namespace f4m_14086a870

// @f4 0x14086c4b0
// BSTArray<BSTTuple<float,BSTTuple<unsigned int,bool> >,BSScrapArrayAllocator>::Clear   bstarray.inl:1188
namespace f4m_14086c4c0 {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void BSScrapArrayAllocator_Deallocate(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void BSTArray_Clear_2(bool enable);
};

void NiCamera::BSTArray_Clear_2(bool enable)
{
    if (unk08) {
        if (enable) {
            BSScrapArrayAllocator_Deallocate(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace f4m_14086c4c0

// @f4 0x14086c510
// BSTArray<CombatDelegateBase,BSTSmallArrayHeapAllocator<48> >::Clear   bstarray.inl:1188
namespace f4m_14086c520 {
// src: RTTI (BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<N>>): the allocator of small arrays that keep
// up to N bytes inline. The top bit of the capacity word says the items are stored inline at +8; otherwise +8
// points at a heap block.
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacityAndFlag;  // 00
    uint32_t pad04;            // 04
    union {
        void* heapData;      // 08
        char inlineData[N];  // 08
    };
};

// A small array keeping up to 0x30 bytes inline (count after the inline space).
struct SmallArrayClr30 : public BSTSmallArrayHeapAllocator<0x30>, public BSTArrayBase {
};

void BSTSmallArrayHeapAllocatorCore_Deallocate(void* allocator);  // frees the heap block of a small array

// src: reasoned name (BSTSmallArray<T>::clear, one instance of the template, written out as a free function; the
// items need no destructor). Empties the array, freeing the heap block when asked to.
void BSTArray_Clear_4(SmallArrayClr30* array, bool freeMemory)
{
    void* data = (array->capacityAndFlag & 0x80000000) ? array->inlineData : array->heapData;
    if (data) {
        if (freeMemory) {
            BSTSmallArrayHeapAllocatorCore_Deallocate(array);
        }
        array->size = 0;
    }
}
}   // namespace f4m_14086c520

// @f4 0x14086cf00
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BSTSmallArray<CombatDelegateBase,2> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocat   bstscattertable.h:209
namespace f4m_14086cf10 {
// src: reasoned name. A small record built in place from a value, a pointer and an owner.
struct PlacedRecord {
    uint32_t value;  // 00
    uint32_t pad04;  // 04
    void* pointer;   // 08
    void* owner;     // 10
};

// src: reasoned name (one instance of a construct-in-place helper). Fills the record at place, if any.
void BSTScatterTableKernel_ConstructEntry(PlacedRecord* place, void* owner, const uint32_t* value, void* const* pointer)
{
    if (place) {
        place->value = *value;
        place->pointer = *pointer;
        place->owner = owner;
    }
}
}   // namespace f4m_14086cf10

// @f4 0x14086cf40
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BSTTuple<unsigned char,bool>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTSca   bstscattertable.h:209
namespace f4m_14086cf50 {
// name: placement copy

// src: reasoned name (null-checked copy of a small value struct into a destination)
void ConstructIdFlagsRecord_14086cf50(void* dest, void* value, const uint32_t* id, const uint8_t* flags)
{
    if (dest) {
        *static_cast<uint32_t*>(dest) = *id;
        static_cast<uint8_t*>(dest)[4] = flags[0];
        static_cast<uint8_t*>(dest)[5] = flags[1];
        *reinterpret_cast<void**>(static_cast<uint8_t*>(dest) + 8) = value;
    }
}
}   // namespace f4m_14086cf50

// @f4 0x14086e8b0
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int,BSTSmallArray<CombatDelegateBase,2> *,BSTScatterTableDefaultKVStorage> >::Deallocate   bstscattertable.h:1666
namespace f4m_14086e8c0 {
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
}   // namespace f4m_14086e8c0

// @f4 0x14086e8f0
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int,BSTTuple<unsigned char,bool>,BSTScatterTableDefaultKVStorage> >::Deallocate   bstscattertable.h:1666
namespace f4m_14086e900 {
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
}   // namespace f4m_14086e900

// @f4 0x14086eb20
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BSTSmallArray<CombatDelegateBase,2> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocat   bstscattertable.h:211
namespace f4m_14086eb30 {
void BSTScatterTableKernel_DestructEntry(void* rcx)
{
    *(void**)((char*)rcx + 0x10) = nullptr;
}
}   // namespace f4m_14086eb30

// @f4 0x14086eb40
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BSTTuple<unsigned char,bool>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTSca   bstscattertable.h:211
namespace f4m_14086eb50 {
void BSTScatterTableKernel_DestructEntry_3(void *object) {
  char *bytes = static_cast<char *>(object);
  *reinterpret_cast<uint64_t *>(bytes + 8) = 0;
}
}   // namespace f4m_14086eb50

// @f4 0x14086eb80
// BSTArray<BSTTuple<float,BSTTuple<unsigned int,bool> >,BSScrapArrayAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_14086eb90 {
// Does nothing (an empty override or callback).
void BSTArray_DestructItems_4()
{
}
}   // namespace f4m_14086eb90

// @f4 0x14086eba0
// BSTArray<CombatDelegateBase,BSTSmallArrayHeapAllocator<48> >::DestructItems   bstarray.inl:1452
namespace f4m_14086ebb0 {
// Does nothing (an empty override or callback).
void BSTArray_DestructItems_6()
{
}
}   // namespace f4m_14086ebb0

// @f4 0x14086ebd0
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BSTTuple<unsigned char,bool>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatt   bstscattertable.h:1340
namespace f4m_14086ebe0 {
// src: modding community (BSTScatterTable entry, 0x10 bytes).
struct ScatterEntry10 {
    char bytes[0x10];
};

// src: reasoned name. A BSTScatterTable iterator: the current entry and the end of the entries.
struct ScatterIterator10 {
    ScatterIterator10(ScatterEntry10* entry, ScatterEntry10* end) : entry(entry), end(end) {}

    ScatterEntry10* entry;  // 00
    ScatterEntry10* end;    // 08
};

// src: modding community (BSTScatterTable with 0x10-byte entries).
struct ScatterTable10 {
    uint32_t unk00;            // 00
    uint32_t capacity;         // 04
    char unk08[0x18];          // 08
    ScatterEntry10* entries;   // 20
};

class ScatterTable10Ends_14086ebe0 : public ScatterTable10 {
public:
    ScatterIterator10 BSTScatterTableBase_EndImpl();
};

// src: reasoned name (BSTScatterTable::end, one instance of the template; the class exists only to make it a
// member). The past-the-end iterator, or a null one when no entries are allocated.
ScatterIterator10 ScatterTable10Ends_14086ebe0::BSTScatterTableBase_EndImpl()
{
    if (entries) {
        ScatterEntry10* end = entries + capacity;
        return ScatterIterator10(end, end);
    }
    return ScatterIterator10(0, 0);
}
}   // namespace f4m_14086ebe0

// @f4 0x1408704e0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BSTSmallArray<CombatDelegateBase,2> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocat   bstscattertable.h:301
namespace f4m_1408704f0 {
// One entry of the hash map: key, value, chain link.
struct Entry1408704f0 {
    uint32_t key;            // 00
    void* value;             // 08
    Entry1408704f0* next;    // 10 (null when the slot is empty)
};

// A BSTScatterTable keyed by uint32_t.
struct ScatterTable1408704f0 {
    char pad00[4];
    uint32_t capacity;          // 04
    char pad08[8];
    Entry1408704f0* sentinel;   // 10 (end of chain)

    Entry1408704f0* BSTScatterTableKernel_GetAt_2(Entry1408704f0* entries, uint32_t hash, const uint32_t& key);
};

// BSTScatterTable::find: the entry for `key` in the chain of its bucket, or null.
Entry1408704f0* ScatterTable1408704f0::BSTScatterTableKernel_GetAt_2(Entry1408704f0* entries, uint32_t hash, const uint32_t& key)
{
    Entry1408704f0* result = NULL;
    if (entries != NULL)
    {
        Entry1408704f0* entry = &entries[hash & (capacity - 1)];
        if (entry != NULL && entry->next != NULL)
        {
            do
            {
                if (entry->key == key)
                {
                    result = entry;
                    break;
                }
                entry = entry->next;
            } while (entry != NULL && entry != sentinel);
        }
    }
    return result;
}
}   // namespace f4m_1408704f0

// @f4 0x140870660
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BSTSmallArray<CombatDelegateBase,2> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator   bstscattertable.h:1133
namespace f4m_140870670 {
// One 24-byte slot of the table's bucket array, also used as the node of a
// collision chain.
struct TableBucket
{
    uint32_t key;       // 0x00
    uint32_t unk04;     // 0x04
    uint64_t value;     // 0x08
    TableBucket* next;  // 0x10
};

struct HashTable
{
    uint32_t unk00;        // 0x00
    uint32_t mask;         // 0x04
    uint64_t unk08;        // 0x08
    TableBucket* end;      // 0x10
    uint64_t unk18;        // 0x18
    TableBucket* buckets;  // 0x20
};

// Hashes a key into the table's bucket index space.
void BSCRC32_GenerateCRC(uint32_t* hash, uint32_t key, uint32_t seed);

// Looks a key up in the hash table and reports its stored value.
bool BSTScatterTableBase_GetAtImpl(HashTable* table, const uint32_t* key, uint64_t* out)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);

    TableBucket* found = nullptr;
    if (table->buckets != nullptr)
    {
        TableBucket* bucket = &table->buckets[hash & (table->mask - 1)];
        if (bucket != nullptr && bucket->next != nullptr)
        {
            do
            {
                if (bucket->key == *key)
                {
                    found = bucket;
                    break;
                }
                bucket = bucket->next;
            } while (bucket != nullptr && bucket != table->end);
        }
    }

    bool any = found != nullptr;
    if (any)
        *out = found->value;
    return any;
}
}   // namespace f4m_140870670

// @f4 0x1408706f0
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BSTTuple<unsigned char,bool>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatt   bstscattertable.h:1133
namespace f4m_140870700 {
void BSCRC32_GenerateCRC(uint32_t* hash, uint32_t key, uint32_t seed);

struct SmallHashEntry_140870700 {
    uint32_t key;       
    uint8_t flagA;      
    uint8_t flagB;      
    uint8_t pad06[2];   
    uint64_t unk08;     
};

struct SmallHashTable_140870700 {
    uint32_t unk00;     
    uint32_t mask;      
    uint64_t unk08;     
    SmallHashEntry_140870700* end;   
    uint64_t unk18;     
    SmallHashEntry_140870700* buckets; 
};

bool BSTScatterTableBase_GetAtImpl_2(SmallHashTable_140870700* table, const uint32_t* key, uint8_t* out)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);

    SmallHashEntry_140870700* found = 0;
    SmallHashEntry_140870700* buckets = table->buckets;
    if (buckets) {
        uint64_t index = (uint64_t)(table->mask - 1) & (uint64_t)hash;
        SmallHashEntry_140870700* entry = &buckets[index];
        if (entry && entry->unk08) {
            do {
                if (entry->key == *key) {
                    found = entry;
                    break;
                }
                entry = (SmallHashEntry_140870700*)entry->unk08;
                if (!entry)
                    break;
            } while (entry != table->end);
        }
    }

    bool result = found != 0;
    if (result) {
        uint8_t* src = (uint8_t*)found + 4;
        if (src != out) {
            out[0] = src[0];
            out[1] = src[1];
        }
    }

    return result;
}
}   // namespace f4m_140870700

// @f4 0x1408728a0
// BSTArray<CombatDelegateBase,BSTSmallArrayHeapAllocator<48> >::GetIndex   bstarray.inl:865
namespace f4m_1408728b0 {
struct BSSmallString_1408728b0 {
    unsigned int flags;
    unsigned int unk04;
    union {
        const char* heapData;
        char inlineData[0x30];
    };
    unsigned int length;
};

int64_t BSTArray_GetIndex(BSSmallString_1408728b0* self, const char** ptr)
{
    const char* data;
    if ((self->flags & 0x80000000u) != 0)
        data = self->inlineData;
    else
        data = self->heapData;

    return (*ptr - data) / 24;
}
}   // namespace f4m_1408728b0

// @f4 0x140872960
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BSTSmallArray<CombatDelegateBase,2> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocat   bstscattertable.h:236
namespace f4m_140872970 {
// BSTScatterTableEntry<uint, BSTSmallArray<CombatDelegateBase,2>*>: one slot of the hash table.
struct UintBSTSmallArrayCombatDelegateBase2Entry {
    uint32_t key;
    void* value;
    UintBSTSmallArrayCombatDelegateBase2Entry* next;
};

// BSTScatterTableKernel for keys uint and values BSTSmallArray<CombatDelegateBase,2>*: the counts of a hash table.
struct UintBSTSmallArrayCombatDelegateBase2EntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    UintBSTSmallArrayCombatDelegateBase2Entry* GetNewEntry(UintBSTSmallArrayCombatDelegateBase2Entry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
UintBSTSmallArrayCombatDelegateBase2Entry* UintBSTSmallArrayCombatDelegateBase2EntryKernel::GetNewEntry(UintBSTSmallArrayCombatDelegateBase2Entry* entries)
{
    UintBSTSmallArrayCombatDelegateBase2Entry* entry = nullptr;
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
}   // namespace f4m_140872970

// @f4 0x140872a20
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BSTTuple<unsigned char,bool>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTSca   bstscattertable.h:236
namespace f4m_140872a30 {
struct HashEntry_140872a30
{
    uint64_t value;     // 00
    HashEntry_140872a30* next;    // 08
};

struct HashTable_140872a30
{
    uint32_t unk00;       // 00
    uint32_t capacity;    // 04
    uint32_t freeCount;   // 08
    uint32_t freeOffset;  // 0C
};

// Finds an unused entry in the table's storage, scanning down from the last free slot.
HashEntry_140872a30* BSTScatterTableKernel_GetNewEntry_3(HashTable_140872a30* table, HashEntry_140872a30* entries)
{
    HashEntry_140872a30* result = 0;
    if (table->freeCount != 0) {
        uint32_t mask = table->capacity - 1;
        do {
            table->freeOffset = (table->freeOffset - 1) & mask;
            HashEntry_140872a30* entry = &entries[table->freeOffset];
            if (entry->next == 0) {
                result = entry;
            }
        } while (result == 0);
        --table->freeCount;
    }
    return result;
}
}   // namespace f4m_140872a30

// @f4 0x140876790
// BSTArray<BSTTuple<float,BSTTuple<unsigned int,bool> >,BSScrapArrayAllocator>::InitialReserve   bstarray.inl:1486
namespace f4m_1408767a0 {
// A BSTArray on a scrap heap, seen as its allocator and base parts.
struct ScrapArrayParts {
    BSScrapArrayAllocator allocator;  // 00
    BSTArrayBase base;                // 18
};

void BSTArrayBase_InitialReserve(BSTArrayBase* base, const BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count,
                   uint32_t itemSize);  // reserves room for count items

// src: reasoned name (BSScrapArray<T>::reserve, one instance of the template). Makes room for count items of
// 0xc bytes through a temporary scrap-allocator functor.
void BSTArray_InitialReserve(ScrapArrayParts* array, uint32_t count)
{
    BSTArrayBase_InitialReserve(&array->base, BSTArrayAllocatorFunctor<BSScrapArrayAllocator>(&array->allocator), count, 0xc);
}
}   // namespace f4m_1408767a0

// @f4 0x140876870
// BSTArray<BSTTuple<float,BSTTuple<unsigned int,bool> >,BSScrapArrayAllocator>::Insert   bstarray.inl:745
namespace f4m_140876880 {
// addr: 0x140876880
// src: PC_PDB_2019 0x140876880
// src: reasoned layouts from the disassembly
// BSTArray<BSTTuple<float,BSTTuple<unsigned int,bool> >,BSScrapArrayAllocator>::Insert

extern unsigned char DAT_142c49db8[];

struct AllocatorFunctor_140876880 {
    void* vtbl;
    void* allocator;
};

bool BSTArrayBase_InsertUninitialized(void* base, AllocatorFunctor_140876880& allocator, void* items,
                   uint32_t capacity, uint32_t position, uint32_t itemSize);

struct InnerTuple_140876880 {
    InnerTuple_140876880(const InnerTuple_140876880& rhs) : first(rhs.first), second(rhs.second)  // memberwise
    {
    }
    uint32_t first;
    bool second;
};

struct OuterTuple_140876880 {
    OuterTuple_140876880(const OuterTuple_140876880& rhs) : first(rhs.first), second(rhs.second)  // memberwise
    {
    }
    float first;
    InnerTuple_140876880 second;
};

struct ScrapTupleArray_140876880 {
    void* heap;
    OuterTuple_140876880* data;
    uint32_t capacity;
    uint32_t pad;
    uint32_t size;
};

bool BSTArray_Insert(ScrapTupleArray_140876880* self, uint32_t aiIndex, const OuterTuple_140876880& aValue) {
    AllocatorFunctor_140876880 functor;
    functor.vtbl = DAT_142c49db8;
    functor.allocator = self;
    OuterTuple_140876880* p = self->data;
    bool result = BSTArrayBase_InsertUninitialized(&self->size, functor, p, self->capacity, aiIndex, sizeof(OuterTuple_140876880));
    if (result) {
        p = &self->data[aiIndex];
        new (p) OuterTuple_140876880(aValue);
    }
    return result;
}
}   // namespace f4m_140876880

// @f4 0x140876a50
// BSTArray<BSTTuple<float,BSTTuple<unsigned int,bool> >,BSScrapArrayAllocator>::InsertUninitialized   bstarray.inl:1024
namespace f4m_140876a60 {
// A BSTArray on the scrap heap (allocator first, then the count).
struct ScrapArrayForResize : public BSScrapArrayAllocator, public BSTArrayBase {
};

void BSTArrayBase_InsertUninitialized(BSTArrayBase* base, const BSTArrayBase::IAllocatorFunctor& allocator, void* data,
                   uint32_t capacity, uint32_t count, uint32_t itemSize);  // sets the item count, growing the block

// src: reasoned name (BSScrapArray<T>::resize, one instance of the template). Sets the count to the given number of
// 0xc-byte items, passing the current block and capacity with a scrap-allocator functor.
void BSTArray_InsertUninitialized(ScrapArrayForResize* array, uint32_t count)
{
    uint32_t capacity = array->capacity;
    void* data = array->data;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(array);
    BSTArrayBase_InsertUninitialized(&static_cast<BSTArrayBase&>(*array), allocator, data, capacity, count, 0xc);
}
}   // namespace f4m_140876a60

// @f4 0x140876a90
// BSTArray<BSFastNavmeshEdgeHandle,BSTArrayHeapAllocator>::InsertUninitialized   bstarray.inl:1024
namespace f4m_140876aa0 {
// A BSTArray on the engine heap (allocator first, then the count).
struct HeapArrayForResize : public BSTArrayHeapAllocator, public BSTArrayBase {
};

void BSTArrayBase_InsertUninitialized(BSTArrayBase* base, const BSTArrayBase::IAllocatorFunctor& allocator, void* data,
                   uint32_t capacity, uint32_t count, uint32_t itemSize);  // sets the item count, growing the block

// src: reasoned name (BSTArray<T>::resize, one instance of the template). Sets the count to the given number of
// 0x18-byte items, passing the current block and capacity with a heap-allocator functor.
void BSTArray_InsertUninitialized_2(HeapArrayForResize* array, uint32_t count)
{
    uint32_t capacity = array->capacity;
    void* data = array->data;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(array);
    BSTArrayBase_InsertUninitialized(&static_cast<BSTArrayBase&>(*array), allocator, data, capacity, count, 0x18);
}
}   // namespace f4m_140876aa0

// @f4 0x140876e60
// BSSpinLock::IsLockedByUs   bsspinlock.h:156
namespace f4m_140876e70 {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

// src: reasoned name. Whether the recorded thread id is the calling thread's.
bool BSSpinLock_IsLockedByUs(const uint32_t* threadId)
{
    return *threadId == GetCurrentThreadId();
}
}   // namespace f4m_140876e70

// @f4 0x140878cd0
// BSTArray<CombatDelegateBase,BSTSmallArrayHeapAllocator<48> >::MoveItems   bstarray.inl:1478
namespace f4m_140878ce0 {
// src: RTTI (BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<N>>): the allocator of small arrays that keep
// up to N bytes inline. The top bit of the capacity word says the items are stored inline at +8; otherwise +8
// points at a heap block.
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacityAndFlag;  // 00
    uint32_t pad04;            // 04
    union {
        void* heapData;      // 08
        char inlineData[N];  // 08
    };
};

// A small array keeping up to 0x30 bytes inline (count after the inline space).
struct SmallArray30 : public BSTSmallArrayHeapAllocator<0x30>, public BSTArrayBase {
};

// src: reasoned name (BSTSmallArray<T>::MoveItems, one instance of the template). Moves count 0x18-byte items
// from srcIndex to destIndex within the array's storage (inline or heap).
void BSTArray_MoveItems(SmallArray30* array, uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    void* data = (array->capacityAndFlag & 0x80000000) ? static_cast<void*>(array->inlineData) : array->heapData;
    array->MoveItems(data, destIndex, srcIndex, count, 0x18);
}
}   // namespace f4m_140878ce0

// @f4 0x140878e40
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BSTTuple<unsigned char,bool>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTSca   bstscattertable.h:148
namespace f4m_140878e50 {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor()
{
}
}   // namespace f4m_140878e50

// @f4 0x140878f70
// BSTSmallArrayHeapAllocator<256>::QBuffer   bstsmallarray.inl:77
namespace f4m_140878f80 {
// Stand-in (Q5 flagged until include/ has the class).
class Cls140878f80 {
public:
    uint32_t f00;           // +0x00 flag word (0x80000000 = embedded form)
    uint32_t unk04;         // +0x04 (Q4 debt)
    void* f08;              // +0x08 embedded base or pointer

    void* BSTSmallArrayHeapAllocator_QBuffer();
};

void* Cls140878f80::BSTSmallArrayHeapAllocator_QBuffer()
{
    if (f00 & 0x80000000u) {
        return &f08;
    }
    return f08;
}
}   // namespace f4m_140878f80

// @f4 0x140878f90
// BSTSmallArrayHeapAllocator<320>::QBuffer   bstsmallarray.inl:77
namespace f4m_140878fa0 {
// Stand-in (Q5 flagged until include/ has the class).
class Cls140878fa0 {
public:
    uint32_t f00;           // +0x00 flag word (0x80000000 = embedded form)
    uint32_t unk04;         // +0x04 (Q4 debt)
    void* f08;              // +0x08 embedded base or pointer

    void* BSTSmallArrayHeapAllocator_QBuffer_2();
};

void* Cls140878fa0::BSTSmallArrayHeapAllocator_QBuffer_2()
{
    if (f00 & 0x80000000u) {
        return &f08;
    }
    return f08;
}
}   // namespace f4m_140878fa0

// @f4 0x140879030
// IMovementQueryStaticAvoider::QClassType   imovementstaticavoider.h:74
namespace f4m_140879040 {
struct StaticObject;

extern StaticObject IMovementQueryStaticAvoider_TypeString;  // a static object

// src: reasoned name (one instance of a singleton getter). Returns the static object.
StaticObject* IMovementQueryStaticAvoider_QClassType()
{
    return &IMovementQueryStaticAvoider_TypeString;
}
}   // namespace f4m_140879040

// @f4 0x140879050
// CombatBehaviorController::QCombatController   combatbehaviorcontroller.h:42
namespace f4m_140879060 {
// src: reasoned name. An object with a void* field at +0x68.
struct FieldHolder_ptr_68 {
    char unk00[0x68];
    void* field;  // 68
};

// src: reasoned name (one instance of a field getter). Returns the field.
void* CombatBehaviorController_QCombatController(const FieldHolder_ptr_68* holder)
{
    return holder->field;
}
}   // namespace f4m_140879060

// @f4 0x1408790a0
// BSTHashMapBase<BSTHashMapTraits<unsigned int,BSTTuple<unsigned char,bool>,BSTDefaultScatterTable<unsigned int,BSTTuple<unsigned char,bool> > > >::QContainsKey   bsthashmap.h:216
namespace f4m_1408790b0 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void BSTScatterTableBase_QContainsKeyImpl(void*);

void BSTHashMapBase_QContainsKey(Object* apArg1)
{
    BSTScatterTableBase_QContainsKeyImpl(&apArg1->m8);
}
}   // namespace f4m_1408790b0

// @f4 0x1408790b0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BSTTuple<unsigned char,bool>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTSca   bstscattertable.h:360
namespace f4m_1408790c0 {
struct BSTTuple8790c0 {
    uint8_t first;
    bool second;
};

struct BSTScatterTableEntry8790c0 {
    uint32_t key;
    BSTTuple8790c0 value;
    BSTScatterTableEntry8790c0* next;
};

struct BSTScatterTableKernel8790c0 {
    int32_t unk00;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    BSTScatterTableEntry8790c0* pTerminator;

    bool QContainsKey(BSTScatterTableEntry8790c0 const* apTable, unsigned int auiHashValue, unsigned int const& aKey) const;
};

// src: PC_PDB_2019 0x1408790c0
bool BSTScatterTableKernel8790c0::QContainsKey(BSTScatterTableEntry8790c0 const* apTable, unsigned int auiHashValue, unsigned int const& aKey) const
{
    BSTScatterTableEntry8790c0 const* result = 0;
    if (apTable) {
        BSTScatterTableEntry8790c0 const* entry = &apTable[(uiSize - 1) & auiHashValue];
        if (entry && entry->next) {
            unsigned int wanted;
            wanted = aKey;
            do {
                if (entry->key == wanted) {
                    result = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != pTerminator);
        }
    }
    return result ? true : false;
}
}   // namespace f4m_1408790c0

// @f4 0x140879100
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BSTTuple<unsigned char,bool>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatt   bstscattertable.h:1138
namespace f4m_140879110 {
extern "C" void BSCRC32_GenerateCRC(uint32_t* hash, uint32_t key, uint32_t seed);

struct Entry_140879110 { uint32_t key; Entry_140879110* next; };

struct Table_140879110 {
    uint8_t pad0[0x4];
    uint32_t capacity;
    uint8_t pad8[0x8];
    Entry_140879110* sentinel;
    uint8_t pad18[0x8];
    Entry_140879110* entries;

    __forceinline Entry_140879110* find(const uint32_t& key)
    {
        uint32_t hash;
        BSCRC32_GenerateCRC(&hash, key, 0);
        Entry_140879110* result = 0;
        if (entries) {
            Entry_140879110* e = &entries[hash & (capacity - 1)];
            if (e && e->next) {
                do {
                    if (e->key == key) { result = e; break; }
                    e = e->next;
                } while (e && e != sentinel);
            }
        }
        return result;
    }
};

// src: reasoned name (hash-table membership test)
bool ScatterSetContains_140879110(Table_140879110* table, const uint32_t& key)
{
    return table->find(key) ? true : false;
}
}   // namespace f4m_140879110

// @f4 0x14087a560
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BSTSmallArray<CombatDelegateBase,2> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator   bstscattertable.h:916
namespace f4m_14087a570 {
// Resizes a scatter table and re-inserts the occupied entries of the old table.
// src: PDB 1.10.155 (BSTScatterTableBase<...>::Rehash)

extern unsigned char DAT_1438cc980[];  // memory manager buffer
extern unsigned DAT_1438cce00;         // memory manager init fence

void MemoryManager_UpdateInitState(void* buffer, unsigned* fence);                         // MemoryManager::UpdateInitState
void* MemoryManager_Allocate(void* buffer, size_t bytes, unsigned align, bool aligned); // MemoryManager::Allocate
void MemoryManager_Deallocate(void* buffer, const void* memory, bool aligned);        // MemoryManager::Deallocate
void BSCRC32_GenerateCRC(unsigned* crc, unsigned key, unsigned seed);            // BSCRC32::GenerateCRC
void BSTScatterTableKernel_SetAt_6(void* table, void* entries, unsigned crc, void* entry); // SetAt

// BSTScatterTableEntry<unsigned, BSTSmallArray<CombatDelegateBase, 2> *, ...>  src: PDB 1.10.155
struct RehashEntry
{
    unsigned Key;
    void* Value;
    RehashEntry* pNext;
};

// BSTScatterTableBase<...>  src: PDB 1.10.155
struct RehashTable
{
    unsigned char gap0;
    unsigned uiSize;
    unsigned uiFree;
    unsigned uiLastFree;
    unsigned char gap10[0x10];
    RehashEntry* pTable;
};

void BSTScatterTableBase_Rehash_2(RehashTable* table)
{
    unsigned uiSize = table->uiSize;
    RehashEntry* pTable = table->pTable;
    unsigned newSize = uiSize ? 2 * uiSize : 8;

    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);

    RehashEntry* newTable = (RehashEntry*)MemoryManager_Allocate(DAT_1438cc980, (size_t)newSize * 24, 0, false);
    table->uiSize = newSize;
    table->uiFree = newSize;
    table->pTable = newTable;
    table->uiLastFree = newSize;

    if (newTable != nullptr && newSize != 0)
    {
        RehashEntry** pNext = &newTable->pNext;
        do
        {
            *pNext = nullptr;
            pNext += 3;
            --newSize;
        } while (newSize != 0);
    }

    if (pTable != nullptr)
    {
        for (RehashEntry* entry = pTable; uiSize != 0; ++entry)
        {
            --uiSize;
            if (entry->pNext != nullptr)
            {
                unsigned crc;
                BSCRC32_GenerateCRC(&crc, entry->Key, 0);
                BSTScatterTableKernel_SetAt_6(table, table->pTable, crc, entry);
            }
        }

        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(DAT_1438cc980, pTable, false);
    }
}
}   // namespace f4m_14087a570

// @f4 0x14087aa10
// BSTArray<CombatDelegateBase,BSTSmallArrayHeapAllocator<48> >::Remove   bstarray.inl:1040
namespace f4m_14087aa20 {
// 0x18-byte array element.
struct Item
{
    uint8_t bytes[0x18];
};

// Small-buffer allocator: two items inline, heap block once grown (top bit of the capacity word marks inline).
struct SmallArrayAllocator
{
    uint32_t capacity;
    uint32_t pad04;
    union
    {
        void* heap;
        uint8_t local[2 * sizeof(Item)];
    };  // 0x08

    void* GetData() { return (capacity & 0x80000000) ? local : heap; }
};

// BSTSmallArray of 0x18-byte items.
struct SmallItemArray : SmallArrayAllocator
{
    BSTArrayBase base;  // 0x38

    void BSTArray_Remove(uint32_t index, uint32_t count);
};

// Removes count items starting at index, shifting the rest down.
void SmallItemArray::BSTArray_Remove(uint32_t index, uint32_t count)
{
    if (count == base.size)
    {
        if (GetData())
            base.size = 0;
    }
    else
    {
        uint32_t tailCount = base.size - index - count;
        base.MoveItems(GetData(), index, index + count, tailCount, sizeof(Item));
        base.size -= count;
    }
}
}   // namespace f4m_14087aa20

// @f4 0x14087ab60
// BSTArray<CombatDelegateBase,BSTSmallArrayHeapAllocator<48> >::RemoveAt   bstarray.inl:1076
namespace f4m_14087ab70 {
// An element of the array; its fields are not identified yet.  src: PC_PDB_2019 (class name)
class CombatDelegateBase
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
};

// The block of a BSTArray that keeps up to N bytes of elements inside the object.  src: RTTI (class key)
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    void* GetData() { return local ? static_cast<void*>(localData) : heapData; }

    uint32_t capacity : 31;
    uint32_t local : 1;
    union {
        void* heapData;
        char localData[N];
    };
};

// Points at one element of a BSTArray.  src: PC_PDB_2019 (class name)
template <class T>
class BSTArrayIterator
{
public:
    BSTArrayIterator(T* item) : ptr(item) {}
    BSTArrayIterator(const BSTArrayIterator& other) : ptr(other.ptr) {}
    ~BSTArrayIterator() {}

    T* ptr;
};

// The engine's dynamic array.  src: PC_PDB_2019 (class name)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    // src: PC_PDB_2019
    void Remove(uint32_t index, uint32_t count);

    uint32_t IndexOf(BSTArrayIterator<T> it) { return static_cast<uint32_t>(it.ptr - static_cast<T*>(this->GetData())); }

    BSTArrayIterator<T> RemoveAt(BSTArrayIterator<T> it);
};

// Removes the element the iterator points at; returns an iterator to the element now at that index.
// src: PC_PDB_2019 0x14087ab70
template <class T, class Allocator>
BSTArrayIterator<T> BSTArray<T, Allocator>::RemoveAt(BSTArrayIterator<T> it)
{
    uint32_t index = IndexOf(it);
    Remove(index, 1);
    return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->GetData()) + index);
}

template BSTArrayIterator<CombatDelegateBase> BSTArray<CombatDelegateBase, BSTSmallArrayHeapAllocator<48 > >::RemoveAt(BSTArrayIterator<CombatDelegateBase>);
}   // namespace f4m_14087ab70

// @f4 0x14087d200
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BSTSmallArray<CombatDelegateBase,2> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocat   bstscattertable.h:370
namespace f4m_14087d210 {
struct HashEntry
{
    uint32_t key;
    uintptr_t value;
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
extern void BSCRC32_GenerateCRC(uint32_t* result, uint32_t key, uint32_t seed);

bool BSTScatterTableKernel_SetAt_6(HashTable* table, HashEntry* entries, uint32_t hash, const HashEntry* entry)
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
}   // namespace f4m_14087d210

// @f4 0x14087d770
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BSTSmallArray<CombatDelegateBase,2> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator   bstscattertable.h:1077
namespace f4m_14087d780 {
// A hash map whose entry table sits at +0x20.
struct HashMap_14087d780
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC(uint32_t* hash, uint32_t key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_2(HashMap_14087d780* map, void* entries, uint32_t hash, const uint32_t* key, void* value, bool* existed);
void BSTScatterTableBase_Rehash_2(HashMap_14087d780* map);

inline uint32_t CalcHash(const uint32_t& key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, key, 0);
    return hash;
}

void BSTScatterTableBase_SetAtImpl_6(HashMap_14087d780* map, const uint32_t* key, void* value)
{
    uint32_t hash = CalcHash(*key);
    bool existed;
    while (!BSTScatterTableKernel_SetAt_2(map, map->entries, hash, key, value, &existed))
    {
        BSTScatterTableBase_Rehash_2(map);
    }
}
}   // namespace f4m_14087d780

// @f4 0x14087d890
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BSTTuple<unsigned char,bool>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatt   bstscattertable.h:1077
namespace f4m_14087d8a0 {
// A hash map whose entry table sits at +0x20.
struct HashMap_14087d8a0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC(uint32_t* hash, uint32_t key, uint32_t seed);
bool BSTScatterTableKernel_SetAt(HashMap_14087d8a0* map, void* entries, uint32_t hash, const uint32_t* key, void* value, bool* existed);
void BSTScatterTableBase_Rehash(HashMap_14087d8a0* map);

inline uint32_t CalcHash(const uint32_t& key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, key, 0);
    return hash;
}

void BSTScatterTableBase_SetAtImpl_5(HashMap_14087d8a0* map, const uint32_t* key, void* value)
{
    uint32_t hash = CalcHash(*key);
    bool existed;
    while (!BSTScatterTableKernel_SetAt(map, map->entries, hash, key, value, &existed))
    {
        BSTScatterTableBase_Rehash(map);
    }
}
}   // namespace f4m_14087d8a0

// @f4 0x1408821f0
// BSTArray<BSFastNavmeshTriLocation,BSScrapArrayAllocator>::begin   bstarray.inl:276
namespace f4m_140882200 {
struct SourceStruct
{
    uint8_t unk00[24];
};

extern "C" uint64_t* BSTArray_begin(SourceStruct* self, uint64_t* dest)
{
    SourceStruct* pSelf = self;
    uint32_t* pUnk18 = (uint32_t*)((uint8_t*)pSelf + 0x18);

    if (*pUnk18 == 0)
    {
        *dest = 0;
    }
    else
    {
        uint64_t* pUnk08 = (uint64_t*)((uint8_t*)pSelf + 0x8);
        uint64_t val = *pUnk08;
        *dest = val;
    }
    return dest;
}
}   // namespace f4m_140882200

// @f4 0x140882210
// BSTArray<CombatDelegateBase,BSTSmallArrayHeapAllocator<48> >::begin   bstarray.inl:286
namespace f4m_140882220 {
// src: reasoned name (a small string container: the high flag bit selects the inline buffer)

// A string body that keeps short contents inside the object and long ones on the heap.
struct BSSmallString {
    unsigned int flags;
    unsigned int unk04;
    union {
        const char* heapData;
        char inlineData[0x30];
    };
    unsigned int length;
};

// Hands out a pointer to the characters, or null when the string is empty.
const char** BSTArray_begin_2(BSSmallString* self, const char** out)
{
    if (self->length == 0) {
        *out = nullptr;
        return out;
    }

    if ((self->flags & 0x80000000u) != 0) {
        *out = self->inlineData;
    } else {
        *out = self->heapData;
    }
    return out;
}
}   // namespace f4m_140882220

// @f4 0x140882290
// BSTArray<BSFastNavmeshTriLocation,BSScrapArrayAllocator>::end   bstarray.inl:297
namespace f4m_1408822a0 {
// src: reasoned name. One 0x20-byte item of the array.
struct ArrayItem20 {
    char unk[0x20];
};

// src: reasoned name. An array of 0x20-byte items: the block at +8, the count at +0x18.
struct ItemArray20 {
    char unk00[8];
    ArrayItem20* items;  // 08
    char unk10[8];
    uint32_t count;      // 18
};

// src: reasoned name. A position in the array.
struct ItemArray20Iterator {
    ArrayItem20* item;  // 00
};

// src: reasoned name (one instance of an end() template). The position past the last item (null when empty).
ItemArray20Iterator* BSTArray_end(ItemArray20* array, ItemArray20Iterator* result)
{
    uint32_t count = array->count;
    if (!count) {
        result->item = 0;
        return result;
    }
    result->item = array->items + count;
    return result;
}
}   // namespace f4m_1408822a0

// @f4 0x1408822c0
// BSTArray<CombatDelegateBase,BSTSmallArrayHeapAllocator<48> >::end   bstarray.inl:308
namespace f4m_1408822d0 {
struct FUN_1403725e0_Array {
    uint32_t flags;
    uint32_t pad04;
    void* data;
    uint32_t pad10;
    uint32_t pad14;
    uint32_t pad18;
    uint32_t pad1c;
    uint32_t pad20;
    uint32_t pad24;
    uint32_t pad28;
    uint32_t pad2c;
    uint32_t pad30;
    uint32_t pad34;
    uint32_t size;
};

extern "C" void** BSTArray_end_2(FUN_1403725e0_Array* self, void** out)
{
    uint32_t size = self->size;
    if (size == 0) {
        *out = nullptr;
        return out;
    }
    uint8_t* base;
    if ((self->flags & 0x80000000U) != 0) {
        base = reinterpret_cast<uint8_t*>(&self->data);
    } else {
        base = reinterpret_cast<uint8_t*>(self->data);
    }
    *out = base + static_cast<uint64_t>(size) * 24;
    return out;
}
}   // namespace f4m_1408822d0
