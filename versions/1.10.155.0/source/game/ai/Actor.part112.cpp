#include "f4_common.h"
#include "NiPoint3.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <intrin.h>
#include <new>
#include "TESObjectREFR.h"
#include "TESForm.h"
#include <string.h>
#include "BSSimpleList.h"
#include "Setting.h"
#include <type_traits>
#include <stddef.h>
#include <stdint.h>
#include "NiRefObject.h"
#include "BSHandleRefObject.h"
#include <xmmintrin.h>
#include <algorithm>
#include "BSFixedString.h"
#include "BSScrapArray.h"
#include <emmintrin.h>
#include <atomic>
#include "MemoryManager.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "BSExtraData.h"
#include "Actor.h"
#include <float.h>
#include "BSPathingLocation.h"
#include "NiPoint3A.h"
#include <math.h>
#include "IMovementState.h"
#include "WEAPON_STATE.h"
#include "BSTEventSink.h"
#include "BSTEventSource.h"
#include "IPostAnimationChannelUpdateFunctor.h"
#include "MagicTarget.h"
#include "AIProcess.h"
#include <DirectXMath.h>
#include "NiObject.h"
#include <cstdint>
#include <stdlib.h>

// @f4 0x140dd0370
// BSTArray<IKeywordFormBase const *,BSScrapArrayAllocator>::Add<BGSKeywordForm const *>   bstarray.inl:629
namespace f4m_140dd0380 {
class Primary_140dd0380
{
public:
    virtual void Primary0();
};

class Secondary_140dd0380
{
public:
    virtual void Secondary0();
};

class Object_140dd0380 : public Primary_140dd0380, public Secondary_140dd0380
{
};

// src: RTTI, ??_7?$BSTArrayAllocatorFunctor@VBSScrapArrayAllocator@@@@6B@
class BSScrapArrayAllocator
{
public:
    void* heap;                 // 0x00
    Secondary_140dd0380** data; // 0x08
    uint32_t capacity;          // 0x10
};

class ScrapArray_140dd0380 : public BSScrapArrayAllocator
{
public:
    uint32_t BSTArray_Add_21(Object_140dd0380* object);

    BSTArrayBase base;          // 0x18
};

uint32_t ScrapArray_140dd0380::BSTArray_Add_21(Object_140dd0380* object)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    uint32_t index = base.AddUninitialized(functor, capacity, sizeof(void*));
    if (index != 0xffffffff)
    {
        Secondary_140dd0380** slot = data + index;
        if (slot)
            *slot = object;
    }
    return index;
}
}   // namespace f4m_140dd0380

// @f4 0x140dd0510
// AddUnique<TESPackage *,BSScrapArrayAllocator>   bstarrayalg.h:351
namespace f4m_140dd0520 {
class ScrapHeap;

struct BSScrapArrayOfPointers_140dd0520 {
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;

    void** Items() { return static_cast<void**>(allocator.data); }

    uint32_t Find(void* const& item)
    {
        uint32_t index = 0xFFFFFFFF;
        uint32_t count = base.size;
        for (uint32_t i = 0; i < count && index == 0xFFFFFFFF; ++i) {
            if (Items()[i] == item) {
                index = i;
            }
        }
        return index;
    }

    uint32_t Push(void* const& item)
    {
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
        uint32_t index = base.AddUninitialized(functor, allocator.capacity, sizeof(void*));
        if (index != 0xFFFFFFFF) {
            new (&Items()[index]) void*(item);
        }
        return index;
    }

    uint32_t AddUnique(void* const& item);
};

// Returns the index of the item, appending it when the array does not hold it yet.
uint32_t BSScrapArrayOfPointers_140dd0520::AddUnique(void* const& item)
{
    uint32_t index = Find(item);
    if (index == 0xFFFFFFFF) {
        index = Push(item);
    }
    return index;
}
}   // namespace f4m_140dd0520

// @f4 0x140dd05c0
// AllocateSufficient<SpellItem *,BSTSmallArrayHeapAllocator<8> >   bstarrayalg.h:162
namespace f4m_140dd05d0 {
uint64_t BSTArrayBase_SetAllocSize(uint64_t, uint64_t, uint32_t, uint32_t, uint32_t);

extern unsigned char DAT_142c4b9d0[];

void AllocateSufficient_f(uint64_t arg1, uint64_t arg2)
{
    struct LocalHelperState1 {
        uint64_t value1;
        uint64_t value2;
    };
    LocalHelperState1 localState1;
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg1 + 0x10);
    const uint32_t value2 = *reinterpret_cast<const uint32_t*>(arg1);
    if ((value1 + static_cast<uint32_t>(arg2)) <= (value2 & ~(1u << 31))) {
        return;
    }
    localState1.value2 = arg1;
    localState1.value1 = reinterpret_cast<uintptr_t>(DAT_142c4b9d0);
    BSTArrayBase_SetAllocSize((arg1 + 16), reinterpret_cast<uintptr_t>(&localState1), (value2 & ~(1u << 31)), (value1 + static_cast<uint32_t>(arg2)), 8);
    return;
}
}   // namespace f4m_140dd05d0

// @f4 0x140dd0800
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BSTFreeListElem<ActorMovementMessageMap<16>::RawMessageHandlerWrapperType> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<u   bstscattertable.h:606
namespace f4m_140dd0810 {
struct ScatterTableEntry140dd0810
{
    uint32_t key;
    uint64_t value;
    ScatterTableEntry140dd0810* next;
};

struct ScatterTable140dd0810
{
    uint32_t pad00;
    uint32_t capacity;
    uint32_t free;
    uint32_t good;
    ScatterTableEntry140dd0810* sentinel;
};

// src: reasoned name (BSTScatterTable remove: finds the key in its bucket chain, hands the value out, unlinks it)
bool ScatterTable_Remove_140dd0810(ScatterTable140dd0810* table, ScatterTableEntry140dd0810* entries, uint32_t hash, const uint32_t* key, uint64_t** value)
{
    bool removed = false;
    if (entries) {
        ScatterTableEntry140dd0810* entry = &entries[hash & (table->capacity - 1)];
        if (entry->next) {
            ScatterTableEntry140dd0810* previous = 0;
            do {
                if (entry->key == *key) {
                    removed = true;
                    **value = entry->value;
                    ScatterTableEntry140dd0810* next = entry->next;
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
}   // namespace f4m_140dd0810

// @f4 0x140dd1730
// Find<TESPackage *,ArrayEqualFunctor<TESPackage *,TESPackage *>,BSScrapArrayAllocator,TESPackage *>   bstarrayalg.h:197
namespace f4m_140dd1740 {
// src: reasoned (an array of pointers at 0x08, its size at 0x18)
struct PointerList_140dd1740
{
    uint32_t Find_26(void* const* item, uint32_t start) const;

    uint64_t unk00;
    void**   items; // 0x08
    uint64_t unk10;
    uint32_t size;  // 0x18
};

// The index of the item at or after the start, or 0xFFFFFFFF.
uint32_t PointerList_140dd1740::Find_26(void* const* item, uint32_t start) const
{
    uint32_t index = 0xFFFFFFFF;
    for (uint32_t i = start; i < size && index == 0xFFFFFFFF; ++i)
    {
        if (items[i] == *item)
            index = i;
    }
    return index;
}
}   // namespace f4m_140dd1740

// @f4 0x140dd1780
// Find<TESPackage *,ArrayEqualFunctor<TESPackage *,TESPackage const *>,BSTArrayHeapAllocator,TESPackage const *>   bstarrayalg.h:197
namespace f4m_140dd1790 {
struct PointerArray {
    void** entries;
    void* allocator;
    uint32_t count;
};

uint32_t Find_27(const PointerArray* array, void* const* value, uint32_t start)
{
    uint32_t index = UINT32_MAX;
    for (uint32_t current = start; current < array->count && index == UINT32_MAX; ++current) {
        if (array->entries[current] == *value)
            index = current;
    }
    return index;
}
}   // namespace f4m_140dd1790

// @f4 0x140dd17d0
// Find<TESPackage *,BSScrapArrayAllocator,TESPackage *>   bstarrayalg.h:220
namespace f4m_140dd17e0 {
struct LookupKey {
    const void* object;
};

struct PointerArray {
    void* vtbl;
    const void** items;
    signed char pad10[8];
    uint32_t size;
};

int Find_28(PointerArray* array, LookupKey* key)
{
    int found = -1;
    for (unsigned int index = 0; index < array->size; ++index)
    {
        if (found != -1)
            break;
        const void** slot = array->items + index;
        if (*slot == key->object)
            found = index;
    }
    return found;
}
}   // namespace f4m_140dd17e0

// @f4 0x140dd4610
// BSTArray<BGSInventoryItem,BSTArrayHeapAllocator>::ForEach<BGSInventoryList::IsQuestObjectFunctor>   bstarray.h:688
namespace f4m_140dd4620 {
// A 16-byte element; its fields are not used by this function.
struct Entry {
    uint64_t field_00;
    uint64_t field_08;
};

// The engine array as the shared header lays it out: allocator (data, capacity), then the count.
struct EntryArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    Entry* begin() const { return base.size == 0 ? 0 : static_cast<Entry*>(allocator.data); }
    Entry* end() const { return base.size == 0 ? 0 : static_cast<Entry*>(allocator.data) + base.size; }
};

uint32_t BGSInventoryList_IsQuestObjectFunctor_op_call(void* context, Entry* entry);

// Calls the check for each entry in order and stops at the first result other than 1.
uint32_t BSTArray_ForEach_53(EntryArray* entries, void* context)
{
    uint32_t result = 1;
    for (Entry& entry : *entries) {
        result = BGSInventoryList_IsQuestObjectFunctor_op_call(context, &entry);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_140dd4620

// @f4 0x140dd4680
// BGSInventoryList::ForEach<BGSInventoryList::IsQuestObjectFunctor>   bgsinventorylist.h:147
namespace f4m_140dd4690 {
struct Visitor;
struct Entry;
struct EntryArray
{
    Entry* entries;
    uint32_t capacity;
    uint32_t allocatorFlags;
    uint32_t count;
    void* allocator;
};

struct ReadWriteLock
{
    uint32_t writerThread;
    uint32_t state;
};

void BSReadWriteLock_LockForRead(ReadWriteLock* lock);
void BSReadWriteLock_UnlockRead(ReadWriteLock* lock);
uint32_t BSTArray_ForEach_53(EntryArray* entries, Visitor* visitor);

struct ReadScope
{
    ReadWriteLock* lock;

    void Enter(ReadWriteLock* target)
    {
        lock = target;
        BSReadWriteLock_LockForRead(lock);
    }

    void Leave()
    {
        if (lock)
            BSReadWriteLock_UnlockRead(lock);
    }
};

struct GuardedEntries
{
    uint8_t ownerState[0x58];
    EntryArray entries;
    ReadWriteLock lock;

    void BGSInventoryList_ForEach_10(Visitor* visitor);
};

void GuardedEntries::BGSInventoryList_ForEach_10(Visitor* visitor)
{
    ReadScope scope;
    scope.Enter(&lock);
    BSTArray_ForEach_53(&entries, visitor);
    scope.Leave();
}
}   // namespace f4m_140dd4690

// @f4 0x140dda520
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BSTFreeListElem<ActorMovementMessageMap<16>::RawMessageHandlerWrapperType> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<u   bstscattertable.h:342
namespace f4m_140dda530 {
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
}   // namespace f4m_140dda530

// @f4 0x140dda590
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,IBSTCreator<BSPathingRequest> const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTStaticHashMapBase<unsig   bstscattertable.h:342
namespace f4m_140dda5a0 {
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
bool BSTScatterTableKernel_GetAt_2(TableHeader* table, TableEntry* entries, uint32_t hash, const uint32_t* key, void** value)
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
}   // namespace f4m_140dda5a0

// @f4 0x140ddb150
// IsInArray<TESBoundObject *,ArrayEqualFunctor<TESBoundObject *,TESBoundObject *>,BSScrapArrayAllocator,TESBoundObject *>   bstarrayalg.h:305
namespace f4m_140ddb160 {
// Returns whether the owner's pointer array holds the given pointer.

struct PointerArray
{
	uint32_t IndexOf(void* const& a_item) const
	{
		uint32_t found = 0xFFFFFFFF;
		for (uint32_t i = 0; i < base.size && found == 0xFFFFFFFF; ++i) {
			if (static_cast<void**>(allocator.data)[i] == a_item)
				found = i;
		}
		return found;
	}

	BSTArrayHeapAllocator allocator;  // 00
	BSTArrayBase base;                // 10
};

struct PointerArrayOwner
{
	bool IsInArray_f(void* const& a_item);

	uint64_t unk00;        // 00
	PointerArray items;    // 08
};

bool PointerArrayOwner::IsInArray_f(void* const& a_item)
{
	return items.IndexOf(a_item) != 0xFFFFFFFF;
}
}   // namespace f4m_140ddb160

// @f4 0x140ddb1b0
// IsInArray<TESBoundObject *,BSScrapArrayAllocator,TESBoundObject *>   bstarrayalg.h:310
namespace f4m_140ddb1c0 {
// A holder with a pointer array at +0x08 (BSTArray<T*> layout).
struct PointerArrayHolder_140ddb1c0 {
    void* header;
    BSTArrayHeapAllocator items;
    BSTArrayBase count;

    bool IsInArray_2(void* const& item);
};

// src: reasoned name (linear search of the pointer array, true when found)
bool PointerArrayHolder_140ddb1c0::IsInArray_2(void* const& item)
{
    uint32_t size = count.size;
    int32_t index = -1;
    for (uint32_t i = 0; i < size && index == -1; ++i) {
        if (static_cast<void**>(items.data)[i] == item) {
            index = i;
        }
    }
    return index != -1;
}
}   // namespace f4m_140ddb1c0

// @f4 0x140ddb210
// IsInArray<TESPackage *,ArrayEqualFunctor<TESPackage *,TESPackage *>,BSScrapArrayAllocator,TESPackage *>   bstarrayalg.h:305
namespace f4m_140ddb220 {
// A holder with a pointer array at +0x08 (BSTArray<T*> layout).
struct PointerArrayHolder_140ddb220 {
    void* header;
    BSTArrayHeapAllocator items;
    BSTArrayBase count;

    bool IsInArray_3(void* const& item);
};

// src: reasoned name (linear search of the pointer array, true when found)
bool PointerArrayHolder_140ddb220::IsInArray_3(void* const& item)
{
    uint32_t size = count.size;
    int32_t index = -1;
    for (uint32_t i = 0; i < size && index == -1; ++i) {
        if (static_cast<void**>(items.data)[i] == item) {
            index = i;
        }
    }
    return index != -1;
}
}   // namespace f4m_140ddb220

// @f4 0x140ddb270
// IsInArray<TESPackage *,ArrayEqualFunctor<TESPackage *,TESPackage const *>,BSTArrayHeapAllocator,TESPackage const *>   bstarrayalg.h:305
namespace f4m_140ddb280 {
struct TESPackage;  // TESPackage

// BSTArray<TESPackage*, BSTArrayHeapAllocator>
struct TESPackagePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<TESPackage*, TESPackage*>: tells whether two items are the same.
struct TESPackageEqualFunctor {
    bool operator()(const TESPackage* a, const TESPackage* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray(TESPackagePtrArray& array, TESPackage*& key, TESPackageEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<TESPackage**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_140ddb280

// @f4 0x140ddb2d0
// IsInArray<TESPackage *,BSScrapArrayAllocator,TESPackage *>   bstarrayalg.h:310
namespace f4m_140ddb2e0 {
// A holder with a pointer array at +0x08 (BSTArray<T*> layout).
struct PointerArrayHolder_140ddb2e0 {
    void* header;
    BSTArrayHeapAllocator items;
    BSTArrayBase count;

    bool IsInArray_4(void* const& item);
};

// src: reasoned name (linear search of the pointer array, true when found)
bool PointerArrayHolder_140ddb2e0::IsInArray_4(void* const& item)
{
    uint32_t size = count.size;
    int32_t index = -1;
    for (uint32_t i = 0; i < size && index == -1; ++i) {
        if (static_cast<void**>(items.data)[i] == item) {
            index = i;
        }
    }
    return index != -1;
}
}   // namespace f4m_140ddb2e0

// @f4 0x140ddb330
// IsInArray<TESPackage *,BSTArrayHeapAllocator,TESPackage const *>   bstarrayalg.h:310
namespace f4m_140ddb340 {
struct TESPackage;  // TESPackage

// BSTArray<TESPackage*, BSTArrayHeapAllocator>
struct TESPackagePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray(TESPackagePtrArray& array, TESPackage*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<TESPackage**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_140ddb340

// @f4 0x140ddb390
// IsInObjectArena<BSFixedString,ArrayEqualFunctor<BSFixedString,BSFixedString>,BSTObjectArenaScrapAlloc,BSFixedString,32>   bstarrayalg.h:315
namespace f4m_140ddb3a0 {
// Segmented pointer array: blocks of 32 pointers, the next block's address stored right after the last slot.
// src: reasoned layout (block walk at +0x100, cursors at +0x28/+0x30)
struct PointerBlock140ddb3a0 {
    void* items[32];
    PointerBlock140ddb3a0* next;
};

struct SegmentIterator140ddb3a0 {
    void** current;
    PointerBlock140ddb3a0* block;

    SegmentIterator140ddb3a0(void** position, PointerBlock140ddb3a0* owner) : current(position), block(owner) {}
    SegmentIterator140ddb3a0(const SegmentIterator140ddb3a0& other) : current(other.current), block(other.block) {}
};

struct SegmentedPointerArray140ddb3a0 {
    void* unk00;
    PointerBlock140ddb3a0* readBlock;
    void* unk10;
    PointerBlock140ddb3a0* lastBlock;
    void* unk20;
    void** writeCursor;
    void** readCursor;

    inline void** Normalize(void** position) const
    {
        PointerBlock140ddb3a0* block = lastBlock;
        if (block && position >= block->items + 32) {
            if (block->next)
                position = (void**)block->next;
        }
        return position;
    }

    inline SegmentIterator140ddb3a0 Begin() const
    {
        return readCursor == writeCursor ? SegmentIterator140ddb3a0(Normalize(writeCursor), 0)
                                         : SegmentIterator140ddb3a0(readBlock ? readCursor : 0, readBlock);
    }
};

// src: reasoned name (true when an element equal to *value is in the array)
bool SegmentedPointerArray_Contains_140ddb3a0(SegmentedPointerArray140ddb3a0* array, void* const* value)
{
    SegmentIterator140ddb3a0 it = array->Begin();
    void** end = array->Normalize(array->writeCursor);
    void** current = it.current;
    PointerBlock140ddb3a0* block = it.block;
    while (current != end) {
        if (*current == *value)
            return true;
        ++current;
        if (current >= block->items + 32) {
            block = block->next;
            if (block)
                current = (void**)block;
        }
    }
    return false;
}
}   // namespace f4m_140ddb3a0

// @f4 0x140ddb470
// IsInObjectArena<enum BGSBodyPartDefs::LIMB_ENUM,ArrayEqualFunctor<enum BGSBodyPartDefs::LIMB_ENUM,enum BGSBodyPartDefs::LIMB_ENUM>,BSTObjectArenaScrapAlignAlloc<16>,enum BGSBodyPartDefs::LIMB_ENUM,32>   bstarrayalg.h:315
namespace f4m_140ddb480 {
// Segmented dword array: blocks of 32 dwords, the next block's address stored right after the last slot.
// src: reasoned layout (block walk at +0x100, cursors at +0x28/+0x30)
struct DwordBlock140ddb480 {
    uint32_t items[32];
    DwordBlock140ddb480* next;
};

struct SegmentIterator140ddb480 {
    uint32_t* current;
    DwordBlock140ddb480* block;

    SegmentIterator140ddb480(uint32_t* position, DwordBlock140ddb480* owner) : current(position), block(owner) {}
    SegmentIterator140ddb480(const SegmentIterator140ddb480& other) : current(other.current), block(other.block) {}
};

struct SegmentedDwordArray140ddb480 {
    void* unk00;
    DwordBlock140ddb480* readBlock;
    void* unk10;
    DwordBlock140ddb480* lastBlock;
    void* unk20;
    uint32_t* writeCursor;
    uint32_t* readCursor;

    inline uint32_t* Normalize(uint32_t* position) const
    {
        DwordBlock140ddb480* block = lastBlock;
        if (block && position >= block->items + 32) {
            if (block->next)
                position = (uint32_t*)block->next;
        }
        return position;
    }

    inline SegmentIterator140ddb480 Begin() const
    {
        return readCursor == writeCursor ? SegmentIterator140ddb480(Normalize(writeCursor), 0)
                                         : SegmentIterator140ddb480(readBlock ? readCursor : 0, readBlock);
    }
};

// src: reasoned name (true when an element equal to *value is in the array)
bool SegmentedDwordArray_Contains_140ddb480(SegmentedDwordArray140ddb480* array, const uint32_t* value)
{
    SegmentIterator140ddb480 it = array->Begin();
    uint32_t* end = array->Normalize(array->writeCursor);
    uint32_t* current = it.current;
    DwordBlock140ddb480* block = it.block;
    while (current != end) {
        if (*current == *value)
            return true;
        ++current;
        if (current >= block->items + 32) {
            block = block->next;
            if (block)
                current = (uint32_t*)block;
        }
    }
    return false;
}
}   // namespace f4m_140ddb480

// @f4 0x140de7590
// BSTScatterTableEntry<unsigned int,BSTFreeListElem<ActorMovementMessageMap<16>::RawMessageHandlerWrapperType> *,BSTScatterTableDefaultKVStorage>::`scalar deleting destructor'
namespace f4m_140de75a0 {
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
}   // namespace f4m_140de75a0

// @f4 0x140de8a10
// BSTArray<TESPackage *,BSScrapArrayAllocator>::Add   bstarray.inl:584
namespace f4m_140de8a20 {
// The scrap-heap array allocator (src: RTTI, ??_7?$BSTArrayAllocatorFunctor@VBSScrapArrayAllocator@@@@6B@).
class BSScrapArrayAllocator
{
public:
    void* heap;                 // 0x00
    void** data;                // 0x08
    uint32_t capacity;          // 0x10
};

class ScrapArray_140de8a20 : public BSScrapArrayAllocator
{
public:
    uint32_t BSTArray_Add_37(void* const* value);

    BSTArrayBase base;          // 0x18
};

// Appends a pointer; returns its index (0xFFFFFFFF on failure).
uint32_t ScrapArray_140de8a20::BSTArray_Add_37(void* const* value)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    uint32_t index = base.AddUninitialized(functor, capacity, sizeof(void*));
    if (index != 0xffffffff)
    {
        void** item = data + index;
        if (item)
            *item = *value;
    }
    return index;
}
}   // namespace f4m_140de8a20

// @f4 0x140de8f00
// BSTArray<TESPackage *,BSScrapArrayAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_140de8f10 {
struct TESPackage;  // TESPackage
class ScrapHeap;

// BSTArray<TESPackage*, BSScrapArrayAllocator>
struct TESPackagePtrArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t TESPackagePtrArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(TESPackage*));
}
}   // namespace f4m_140de8f10

// @f4 0x140de9090
// BSTObjectArena<enum BGSBodyPartDefs::LIMB_ENUM,BSTObjectArenaScrapAlignAlloc<16>,32>::Begin   bstobjectarena.h:554
namespace f4m_140de90a0 {
// src: REASONED constructs the iterator state, following a next chunk at the end of the current one.
uint64_t* BuildChunkIteratorAtBoundary80_140de90a0(const uintptr_t* fields, uint64_t* result) {
    const uintptr_t end = fields[6];
    uintptr_t current = fields[5];
    uint64_t empty[2];
    uint64_t occupied[2];
    const uint64_t* selected;
    if (end == current) {
        const uintptr_t chunk = fields[3];
        if (chunk && current >= chunk + 0x80) {
            const uintptr_t next = *reinterpret_cast<const uintptr_t*>(chunk + 0x80);
            current = next ? next : current;
        }
        empty[0] = current;
        empty[1] = 0;
        selected = empty;
    } else {
        occupied[1] = fields[1];
        occupied[0] = occupied[1] ? end : 0;
        selected = occupied;
    }
    result[0] = selected[0];
    result[1] = selected[1];
    return result;
}
}   // namespace f4m_140de90a0

// @f4 0x140deaa30
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BSTFreeListElem<ActorMovementMessageMap<16>::RawMessageHandlerWrapperType> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<u   bstscattertable.h:301
namespace f4m_140deaa40 {
struct TableEntry {
    uint32_t key;
    uint32_t pad04;
    uint64_t value;
    TableEntry* next;
};

struct HashTable {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    TableEntry* sentinel;

    TableEntry* BSTScatterTableKernel_GetAt_5(TableEntry* table, uint32_t hash, const uint32_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::BSTScatterTableKernel_GetAt_5(TableEntry* table, uint32_t hash, const uint32_t& key) const {
    TableEntry* res = 0;
    if (table) {
        TableEntry* entry = &table[hash & (capacity - 1)];
        if (entry && entry->next) {
            uint32_t k = key;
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
}   // namespace f4m_140deaa40

// @f4 0x140deaa90
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,IBSTCreator<BSPathingRequest> const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTStaticHashMapBase<unsig   bstscattertable.h:301
namespace f4m_140deaaa0 {
struct TableEntry {
    uint32_t key;
    uint32_t pad04;
    uint64_t value;
    TableEntry* next;
};

struct HashTable {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    TableEntry* sentinel;

    TableEntry* BSTScatterTableKernel_GetAt_6(TableEntry* table, uint32_t hash, const uint32_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::BSTScatterTableKernel_GetAt_6(TableEntry* table, uint32_t hash, const uint32_t& key) const {
    TableEntry* res = 0;
    if (table) {
        TableEntry* entry = &table[hash & (capacity - 1)];
        if (entry && entry->next) {
            uint32_t k = key;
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
}   // namespace f4m_140deaaa0

// @f4 0x140deb920
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BSTFreeListElem<ActorMovementMessageMap<16>::RawMessageHandlerWrapperType> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<u   bstscattertable.h:217
namespace f4m_140deb930 {
extern "C" uint64_t BSTScatterTableKernel_HashToEntry(void* rcx, uint64_t rdx, uint32_t r8) {
    uint32_t val = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(rcx) + 4);
    
    uint64_t mask = static_cast<uint64_t>(r8);
    uint64_t intermediate = static_cast<uint64_t>(val - 1) & mask;
    
    uint64_t offset = intermediate + (intermediate * 2);
    
    return rdx + (offset * 8);
}
}   // namespace f4m_140deb930

// @f4 0x140deb940
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BSTFreeListElem<ActorMovementMessageMap<16>::RawMessageHandlerWrapperType> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<u   bstscattertable.h:215
namespace f4m_140deb950 {
extern "C" uint64_t BSTScatterTableKernel_HashToEntry_2(void* rcx, uint64_t rdx, uint32_t r8) {
    uint32_t val = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(rcx) + 4);
    
    uint64_t mask = static_cast<uint64_t>(r8);
    uint64_t intermediate = static_cast<uint64_t>(val - 1) & mask;
    
    uint64_t offset = intermediate + (intermediate * 2);
    
    return rdx + (offset * 8);
}
}   // namespace f4m_140deb950

// @f4 0x140deb960
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,IBSTCreator<BSPathingRequest> const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTStaticHashMapBase<unsig   bstscattertable.h:215
namespace f4m_140deb970 {
extern "C" uint64_t BSTScatterTableKernel_HashToEntry_3(void* rcx, uint64_t rdx, uint32_t r8) {
    uint32_t val = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(rcx) + 4);
    
    uint64_t mask = static_cast<uint64_t>(r8);
    uint64_t intermediate = static_cast<uint64_t>(val - 1) & mask;
    
    uint64_t offset = intermediate + (intermediate * 2);
    
    return rdx + (offset * 8);
}
}   // namespace f4m_140deb970

// @f4 0x140deb9e0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BSTFreeListElem<ActorMovementMessageMap<16>::RawMessageHandlerWrapperType> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<u   bstscattertable.h:213
namespace f4m_140deb9f0 {
// Maps an index onto this ring's live slot range (wrap size stored at +0x04).
unsigned int BSTScatterTableKernel_HashToIndex(unsigned int* ring, unsigned int index)
{
    return (ring[1] - 1) & index;
}
}   // namespace f4m_140deb9f0

// @f4 0x140df04a0
// BSTScatterTableDefaultKVStorage<unsigned int,BSTFreeListElem<ActorMovementMessageMap<16>::RawMessageHandlerWrapperType> *>::QValue   bstscattertable.h:1616
namespace f4m_140df04b0 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableDefaultKVStorage_QValue(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_140df04b0

// @f4 0x140df04e0
// BSTScatterTableEntry<unsigned int,BSTFreeListElem<ActorMovementMessageMap<16>::RawMessageHandlerWrapperType> *,BSTScatterTableDefaultKVStorage>::QValue   bstscattertable.h:78
namespace f4m_140df04f0 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableEntry_QValue(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_140df04f0

// @f4 0x140df2ad0
// BSTArray<SpellItem *,BSTSmallArrayHeapAllocator<8> >::SetAllocSize   bstarray.inl:451
namespace f4m_140df2ae0 {
struct SpellItem;  // SpellItem

// A BSTArray block that keeps up to LocalSize bytes in the object itself.  src: RTTI
template <uint32_t LocalSize>
class BSTSmallArrayHeapAllocator {
public:
    // The capacity without the "items are local" flag (the top bit).  src: reasoned
    uint32_t GetCapacity() const { return capacityAndFlag & 0x7FFFFFFF; }

    uint32_t capacityAndFlag;
    union {
        void* heapData;
        uint8_t localData[LocalSize];
    };
};
// BSTArrayBase::SetAllocSize  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_SetAllocSize(BSTArrayBase& array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t newSize, uint32_t itemSize);

// BSTArray<SpellItem*, BSTSmallArrayHeapAllocator<8>>
struct SpellItemPtrArraySmall8 : BSTSmallArrayHeapAllocator<8>, BSTArrayBase {
    void SetAllocSize(uint32_t newSize);  // BSTArray::SetAllocSize  // src: modding community (Buffout 4 PDB)
};

// Grows or shrinks the block to room for newSize items.
void SpellItemPtrArraySmall8::SetAllocSize(uint32_t newSize)
{
    uint32_t currentCapacity = GetCapacity();
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<8>> allocator(this);
    BSTArrayBase_SetAllocSize(*this, allocator, currentCapacity, newSize, sizeof(SpellItem*));
}
}   // namespace f4m_140df2ae0

// @f4 0x140df57e0
// BSTObjectArena<enum BGSBodyPartDefs::LIMB_ENUM,BSTObjectArenaScrapAlignAlloc<16>,32>::begin   bstobjectarena.h:555
namespace f4m_140df57f0 {
// src: REASONED constructs the iterator state, following a next chunk at the end of the current one.
uint64_t* BuildChunkIteratorAtBoundary80_140df57f0(const uintptr_t* fields, uint64_t* result) {
    const uintptr_t end = fields[6];
    uintptr_t current = fields[5];
    uint64_t empty[2];
    uint64_t occupied[2];
    const uint64_t* selected;
    if (end == current) {
        const uintptr_t chunk = fields[3];
        if (chunk && current >= chunk + 0x80) {
            const uintptr_t next = *reinterpret_cast<const uintptr_t*>(chunk + 0x80);
            current = next ? next : current;
        }
        empty[0] = current;
        empty[1] = 0;
        selected = empty;
    } else {
        occupied[1] = fields[1];
        occupied[0] = occupied[1] ? end : 0;
        selected = occupied;
    }
    result[0] = selected[0];
    result[1] = selected[1];
    return result;
}
}   // namespace f4m_140df57f0
