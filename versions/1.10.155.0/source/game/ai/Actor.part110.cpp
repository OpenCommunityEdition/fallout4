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

// @f4 0x140ddfe10
// BSScrapArray<TESBoundObject *>::BSScrapArray<TESBoundObject *>   bsscraparray.inl:48
namespace f4m_140ddfe20 {
void BSTArray_ctor(void* apThis);

void* BSScrapArray_ctor(void* apThis)
{
	BSTArray_ctor(apThis);
	return apThis;
}
}   // namespace f4m_140ddfe20

// @f4 0x140ddfe30
// BSScrapArray<TESPackage *>::BSScrapArray<TESPackage *>   bsscraparray.inl:23
namespace f4m_140ddfe40 {
// Object whose fields are anonymous in the game's type information.
struct UnkObject_140ddfe40 {
    void* unk00;      // +0x00
    void* unk08;      // +0x08
    uint32_t unk10;   // +0x10
    void* unk18;      // +0x18
};

extern void BSTArrayBase_ctor(void*);

UnkObject_140ddfe40* BSScrapArray_ctor_2(UnkObject_140ddfe40* obj)
{
    obj->unk00 = 0;
    obj->unk08 = 0;
    obj->unk10 = 0;
    BSTArrayBase_ctor(&obj->unk18);
    return obj;
}
}   // namespace f4m_140ddfe40

// @f4 0x140ddfe60
// BSScrapArray<BSTTuple<unsigned int,unsigned int> >::BSScrapArray<BSTTuple<unsigned int,unsigned int> >   bsscraparray.inl:23
namespace f4m_140ddfe70 {
// Object whose fields are anonymous in the game's type information.
struct UnkObject_140ddfe70 {
    void* unk00;      // +0x00
    void* unk08;      // +0x08
    uint32_t unk10;   // +0x10
    void* unk18;      // +0x18
};

extern void BSTArrayBase_ctor(void*);

UnkObject_140ddfe70* BSScrapArray_ctor_3(UnkObject_140ddfe70* obj)
{
    obj->unk00 = 0;
    obj->unk08 = 0;
    obj->unk10 = 0;
    BSTArrayBase_ctor(&obj->unk18);
    return obj;
}
}   // namespace f4m_140ddfe70

// @f4 0x140ddfec0
// BSScrapArray<AnimationSpeedInformationTypes::RequestedSpeed>::BSScrapArray<AnimationSpeedInformationTypes::RequestedSpeed>   bsscraparray.inl:35
namespace f4m_140ddfed0 {
class ScrapHeap;

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(BSTArrayBase* array);
// BSTArrayBase::InitialReserve  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

// BSScrapArray<AnimationSpeedInformationTypes::RequestedSpeed>: a BSTArray<AnimationSpeedInformationTypes::RequestedSpeed, BSScrapArrayAllocator>.
class AnimationSpeedInformationTypes_RequestedSpeedScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    // BSScrapArray::BSScrapArray(uint)  // src: modding community (Buffout 4 PDB)
    AnimationSpeedInformationTypes_RequestedSpeedScrapArray* BSScrapArray(uint32_t count);
};

// Constructs an empty array and reserves room for count items.
AnimationSpeedInformationTypes_RequestedSpeedScrapArray* AnimationSpeedInformationTypes_RequestedSpeedScrapArray::BSScrapArray(uint32_t count)
{
    heap = nullptr;
    data = nullptr;
    capacity = 0;
    BSTArrayBase_ctor(this);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    BSTArrayBase_InitialReserve(this, functor, count, 4  /* sizeof(AnimationSpeedInformationTypes::RequestedSpeed) */);
    return this;
}
}   // namespace f4m_140ddfed0

// @f4 0x140ddff30
// BSScrapArray<BGSObjectInstance>::BSScrapArray<BGSObjectInstance>   bsscraparray.inl:35
namespace f4m_140ddff40 {
class ScrapHeap;

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(BSTArrayBase* array);
// BSTArrayBase::InitialReserve  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

// BSScrapArray<BGSObjectInstance>: a BSTArray<BGSObjectInstance, BSScrapArrayAllocator>.
class BGSObjectInstanceScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    // BSScrapArray::BSScrapArray(uint)  // src: modding community (Buffout 4 PDB)
    BGSObjectInstanceScrapArray* BSScrapArray(uint32_t count);
};

// Constructs an empty array and reserves room for count items.
BGSObjectInstanceScrapArray* BGSObjectInstanceScrapArray::BSScrapArray(uint32_t count)
{
    heap = nullptr;
    data = nullptr;
    capacity = 0;
    BSTArrayBase_ctor(this);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    BSTArrayBase_InitialReserve(this, functor, count, 16  /* sizeof(BGSObjectInstance) */);
    return this;
}
}   // namespace f4m_140ddff40

// @f4 0x140de07b0
// BSTArray<BSTEventSink<MovementMessageUpdateRequestImmediate> *,BSTArrayHeapAllocator>::BSTArray<BSTEventSink<MovementMessageUpdateRequestImmediate> *,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_140de07c0 {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_13(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace f4m_140de07c0

// @f4 0x140de0870
// BSTArray<TESBoundObject *,BSScrapArrayAllocator>::BSTArray<TESBoundObject *,BSScrapArrayAllocator>   bstarray.inl:72
namespace f4m_140de0880 {
void BSTArrayBase_ctor(void* self) throw();

// BSTArrayBase member (not declared in BSTArray.h yet): sizes the block for count items.
bool BSTArrayBase_InitialReserve(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

class ScrapArray_140de0880 : public BSScrapArrayAllocator
{
public:
    ScrapArray_140de0880* BSTArray_ctor(uint32_t minCount, uint32_t count);

    BSTArrayBase base;      // 0x18
};

ScrapArray_140de0880* ScrapArray_140de0880::BSTArray_ctor(uint32_t minCount, uint32_t count)
{
    heap = 0;
    data = 0;
    capacity = 0;
    BSTArrayBase_ctor(&base);
    base.size = 0;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    uint32_t reserve = count;
    if (minCount > count)
        reserve = minCount;
    if (BSTArrayBase_InitialReserve(&base, functor, reserve, 8) && count)
        base.size = count;
    return this;
}
}   // namespace f4m_140de0880

// @f4 0x140de0900
// BSTArray<TESPackage *,BSScrapArrayAllocator>::BSTArray<TESPackage *,BSScrapArrayAllocator>   bstarray.inl:43
namespace f4m_140de0910 {
// Object whose leading fields are anonymous in the game's type information;
// its last member is the element-count block of a dynamic array.
struct UnkObject_140de0910 {
    void* unk00;             // +0x00
    void* unk08;             // +0x08
    uint32_t unk10;          // +0x10
    uint32_t unk14;          // +0x14
    BSTArrayBase unk18;      // +0x18
};

void* BSTArrayBase_ctor(BSTArrayBase*);

UnkObject_140de0910* BSTArray_ctor_16(UnkObject_140de0910* obj)
{
    obj->unk00 = 0;
    obj->unk08 = 0;
    obj->unk10 = 0;
    BSTArrayBase_ctor(&obj->unk18);
    return obj;
}
}   // namespace f4m_140de0910

// @f4 0x140de0930
// BSTArray<BSTTuple<unsigned int,unsigned int>,BSScrapArrayAllocator>::BSTArray<BSTTuple<unsigned int,unsigned int>,BSScrapArrayAllocator>   bstarray.inl:43
namespace f4m_140de0940 {
// Object whose leading fields are anonymous in the game's type information;
// its last member is the element-count block of a dynamic array.
struct UnkObject_140de0940 {
    void* unk00;             // +0x00
    void* unk08;             // +0x08
    uint32_t unk10;          // +0x10
    uint32_t unk14;          // +0x14
    BSTArrayBase unk18;      // +0x18
};

void* BSTArrayBase_ctor(BSTArrayBase*);

UnkObject_140de0940* BSTArray_ctor_17(UnkObject_140de0940* obj)
{
    obj->unk00 = 0;
    obj->unk08 = 0;
    obj->unk10 = 0;
    BSTArrayBase_ctor(&obj->unk18);
    return obj;
}
}   // namespace f4m_140de0940

// @f4 0x140de0960
// BSTArray<BSTTuple<BSPathingRequest *,BSTSmartPointer<BSPathingRequest,BSTSmartPointerIntrusiveRefCount> >,BSScrapArrayAllocator>::BSTArray<BSTTuple<BSPathingRequest *,BSTSmartPointer<BSPathingRequest,   bstarray.inl:43
namespace f4m_140de0970 {
// Zeroes the three plain fields and constructs the embedded array.
// src: reasoned name (list constructor)

struct PointerListB {
    void* unk00;                      // 0x00
    BSTArrayHeapAllocator allocator;  // 0x08 data, 0x10 capacity
    BSTArrayBase base;                // 0x18 size
};

void* BSTArrayBase_ctor(BSTArrayBase* base);

PointerListB* BSTArray_ctor_18(PointerListB* self)
{
    self->unk00 = 0;
    self->allocator.data = 0;
    self->allocator.capacity = 0;
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace f4m_140de0970

// @f4 0x140de09c0
// BSTArray<BSTTuple<IMovementPlayIdleResult *,BSTSmartPointer<IMovementPlayIdleResult,BSTSmartPointerIntrusiveRefCount> >,BSScrapArrayAllocator>::BSTArray<BSTTuple<IMovementPlayIdleResult *,BSTSmartPoin   bstarray.inl:43
namespace f4m_140de09d0 {
struct InitializedOwner140de09d0 { void* first; void* second; uint32_t count; uintptr_t childStorage; };
void BSTArrayBase_ctor(void* child);

InitializedOwner140de09d0* BSTArray_ctor_20(InitializedOwner140de09d0* self)
{
    self->first = nullptr;
    self->second = nullptr;
    self->count = 0;
    BSTArrayBase_ctor(&self->childStorage);
    return self;
}
}   // namespace f4m_140de09d0

// @f4 0x140de09f0
// BSTArray<InteractionUtils::InteractionData,BSScrapArrayAllocator>::BSTArray<InteractionUtils::InteractionData,BSScrapArrayAllocator>   bstarray.inl:43
namespace f4m_140de0a00 {
struct InitializedOwner140de0a00 { void* first; void* second; uint32_t count; uintptr_t childStorage; };
void BSTArrayBase_ctor(void* child);

InitializedOwner140de0a00* BSTArray_ctor_21(InitializedOwner140de0a00* self)
{
    self->first = nullptr;
    self->second = nullptr;
    self->count = 0;
    BSTArrayBase_ctor(&self->childStorage);
    return self;
}
}   // namespace f4m_140de0a00

// @f4 0x140de0a20
// BSTArray<AnimationSpeedInformationTypes::RequestedSpeed,BSScrapArrayAllocator>::BSTArray<AnimationSpeedInformationTypes::RequestedSpeed,BSScrapArrayAllocator>   bstarray.inl:56
namespace f4m_140de0a30 {
// The scrap heap a scratch array takes its blocks from.
class ScrapHeap;

void* BSTArrayBase_ctor(BSTArrayBase* base);
bool BSTArrayBase_InitialReserve(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor* functor,
                   uint32_t count, uint32_t itemSize);

// An array of 32-bit items taken from a scrap heap.
class UintScrapBSTArray : public BSScrapArrayAllocator, public BSTArrayBase
{
};

// Builds an empty array with room for count items and returns it.
UintScrapBSTArray* BSTArray_ctor_22(UintScrapBSTArray* array, uint32_t count)
{
    array->heap = nullptr;
    array->data = nullptr;
    array->capacity = 0;
    BSTArrayBase_ctor(static_cast<BSTArrayBase*>(array));
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(array);
    BSTArrayBase_InitialReserve(static_cast<BSTArrayBase*>(array), &functor, count, sizeof(uint32_t));
    return array;
}
}   // namespace f4m_140de0a30

// @f4 0x140de0a90
// BSTArray<BGSObjectInstance,BSScrapArrayAllocator>::BSTArray<BGSObjectInstance,BSScrapArrayAllocator>   bstarray.inl:56
namespace f4m_140de0aa0 {
class ScrapHeap;

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(BSTArrayBase* array);
// BSTArrayBase::InitialReserve  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

// BSTArray<BGSObjectInstance, BSScrapArrayAllocator>
class BGSObjectInstanceScrapBSTArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    // BSTArray::BSTArray(uint)  // src: modding community (Buffout 4 PDB)
    BGSObjectInstanceScrapBSTArray* BSTArray(uint32_t count);
};

// Constructs an empty array and reserves room for count items.
BGSObjectInstanceScrapBSTArray* BGSObjectInstanceScrapBSTArray::BSTArray(uint32_t count)
{
    heap = nullptr;
    data = nullptr;
    capacity = 0;
    BSTArrayBase_ctor(this);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    BSTArrayBase_InitialReserve(this, functor, count, 16  /* sizeof(BGSObjectInstance) */);
    return this;
}
}   // namespace f4m_140de0aa0

// @f4 0x140de1250
// BSTEventSource<MovementMessageUpdateRequestImmediate>::BSTEventSource<MovementMessageUpdateRequestImmediate>   bstevent.h:126
namespace f4m_140de1260 {
// The array halves' constructors.  src: BSTArray.h note
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);

// A heap array: the block, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    Array()
    {
        BSTArrayHeapAllocator_ctor(&heap);
        BSTArrayBase_ctor(&base);
    }
};

// A spin lock whose fields are shared between threads.  src: modding community (BSSpinLock)
struct Lock {
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;

    Lock() : owningThread(0), lockCount(0) {}
};

// Three lists behind one lock.  src: reasoned name
struct LockedLists140DE1260 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140DE1260();
};

// Starts unlocked with empty lists.
LockedLists140DE1260::LockedLists140DE1260() : flag(false)
{
}
}   // namespace f4m_140de1260

// @f4 0x140de1330
// BSTObjectArena<NiAVObject *,BSTObjectArenaScrapAlloc,32>::BSTObjectArena<NiAVObject *,BSTObjectArenaScrapAlloc,32>   bstobjectarena.h:145
namespace f4m_140de1340 {
void BSTObjectArenaScrapAllocBase_ctor(void*);

struct Object
{
    uint8_t pad0[0x8];
    void* field1;
    void* field2;
    void* field3;
    void* field4;
    void* field5;
    void* field6;
    int32_t field7;
};

void* BSTObjectArena_ctor(void* apArg1)
{
    BSTObjectArenaScrapAllocBase_ctor(apArg1);
    Object* obj = static_cast<Object*>(apArg1);
    obj->field3 = nullptr;
    obj->field4 = nullptr;
    obj->field1 = nullptr;
    obj->field2 = (uint8_t*)apArg1 + 8;
    obj->field5 = nullptr;
    obj->field6 = nullptr;
    obj->field7 = 0;
    return apArg1;
}
}   // namespace f4m_140de1340

// @f4 0x140de1370
// BSTObjectArena<BSTTuple<BSFixedString,float>,BSTObjectArenaScrapAlloc,32>::BSTObjectArena<BSTTuple<BSFixedString,float>,BSTObjectArenaScrapAlloc,32>   bstobjectarena.h:145
namespace f4m_140de1380 {
void BSTObjectArenaScrapAllocBase_ctor(void*);

struct Object
{
    uint8_t pad0[0x8];
    void* field1;
    void* field2;
    void* field3;
    void* field4;
    void* field5;
    void* field6;
    int32_t field7;
};

void* BSTObjectArena_ctor_2(void* apArg1)
{
    BSTObjectArenaScrapAllocBase_ctor(apArg1);
    Object* obj = static_cast<Object*>(apArg1);
    obj->field3 = nullptr;
    obj->field4 = nullptr;
    obj->field1 = nullptr;
    obj->field2 = (uint8_t*)apArg1 + 8;
    obj->field5 = nullptr;
    obj->field6 = nullptr;
    obj->field7 = 0;
    return apArg1;
}
}   // namespace f4m_140de1380

// @f4 0x140de13f0
// BSTObjectArena<enum BGSBodyPartDefs::LIMB_ENUM,BSTObjectArenaScrapAlignAlloc<16>,32>::BSTObjectArena<enum BGSBodyPartDefs::LIMB_ENUM,BSTObjectArenaScrapAlignAlloc<16>,32>   bstobjectarena.h:145
namespace f4m_140de1400 {
void BSTObjectArenaScrapAllocBase_ctor(void*);

struct Object
{
    uint8_t pad0[0x8];
    void* field1;
    void* field2;
    void* field3;
    void* field4;
    void* field5;
    void* field6;
    int32_t field7;
};

void* BSTObjectArena_ctor_4(void* apArg1)
{
    BSTObjectArenaScrapAllocBase_ctor(apArg1);
    Object* obj = static_cast<Object*>(apArg1);
    obj->field3 = nullptr;
    obj->field4 = nullptr;
    obj->field1 = nullptr;
    obj->field2 = (uint8_t*)apArg1 + 8;
    obj->field5 = nullptr;
    obj->field6 = nullptr;
    obj->field7 = 0;
    return apArg1;
}
}   // namespace f4m_140de1400

// @f4 0x140de17a0
// BSTValueEvent<enum COMMAND_TYPE>::BSTValueEvent<enum COMMAND_TYPE>   bstvalueevent.h:133
namespace f4m_140de17b0 {
// Reasoned: an optional 32-bit value; assignment resets it, then stores and engages.
struct FUN_140de17b0_Optional
{
    FUN_140de17b0_Optional* BSTValueEvent_ctor(const uint32_t& v);

    uint32_t value;   // 0x00
    bool     engaged; // 0x04
};

FUN_140de17b0_Optional* FUN_140de17b0_Optional::BSTValueEvent_ctor(const uint32_t& v)
{
    engaged = false;
    new (&value) uint32_t(v);
    engaged = true;
    return this;
}
}   // namespace f4m_140de17b0

// @f4 0x140de17b0
// BSTValueEvent<enum COMMAND_TYPE>::BSTValueEvent<enum COMMAND_TYPE>   bstvalueevent.h:132
namespace f4m_140de17c0 {
struct Object_140de17c0
{
    Object_140de17c0* BSTValueEvent_ctor_2();

    uint8_t unk00[0x4];
    uint8_t value; // 0x04
};

// Constructor: sets the field at 0x4 to 0.
Object_140de17c0* Object_140de17c0::BSTValueEvent_ctor_2()
{
    value = 0;
    return this;
}
}   // namespace f4m_140de17c0

// @f4 0x140de3300
// BSTArray<BSTEventSink<MovementMessageUpdateRequestImmediate> *,BSTArrayHeapAllocator>::~BSTArray<BSTEventSink<MovementMessageUpdateRequestImmediate> *,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_140de3310 {
struct BSTEventSinkMovementMessageUpdateRequestImmediate;  // BSTEventSink<MovementMessageUpdateRequestImmediate>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<MovementMessageUpdateRequestImmediate>*, BSTArrayHeapAllocator>
struct BSTEventSinkMovementMessageUpdateRequestImmediatePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_12();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkMovementMessageUpdateRequestImmediatePtrArray::BSTArray_dtor_12()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_140de3310

// @f4 0x140de3380
// BSTArray<TESPackage *,BSScrapArrayAllocator>::~BSTArray<TESPackage *,BSScrapArrayAllocator>   bstarray.inl:155
namespace f4m_140de3390 {
// An array with an allocator pointer in front: data at +0x08, count at +0x18.  src: reasoned name
struct ArrayCount {
    uint32_t size;
};

struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void BSTArray_dtor_14();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSTArray_dtor_14()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace f4m_140de3390

// @f4 0x140de33b0
// BSTArray<BSTTuple<BSPathingRequest *,BSTSmartPointer<BSPathingRequest,BSTSmartPointerIntrusiveRefCount> >,BSScrapArrayAllocator>::~BSTArray<BSTTuple<BSPathingRequest *,BSTSmartPointer<BSPathingRequest   bstarray.inl:155
namespace f4m_140de33c0 {
extern "C" long _InterlockedDecrement(long* value);

struct RefCounted
{
    virtual void unknown000(int value);
    long refCount;
};

struct Entry
{
    uint8_t unknown000[8];
    RefCounted* ref;
};

struct Object
{
    uint8_t unknown000[8];
    Entry* entries;
    uint8_t unknown010[8];
    uint32_t count;
};

void BSScrapArrayAllocator_Deallocate(Object* object);
void BSTArrayBase_dtor(uint32_t* count);

void BSTArray_dtor_15(Object* object)
{
    Entry* entries = object->entries;
    if (entries != NULL)
    {
        uint32_t count = object->count;
        if (count != 0)
        {
            uint64_t remaining = count;
            do
            {
                RefCounted* ref = entries->ref;
                if (ref != NULL && _InterlockedDecrement(&ref->refCount) == 0)
                    ref->unknown000(1);
                ++entries;
            } while (--remaining != 0);
        }
        BSScrapArrayAllocator_Deallocate(object);
        object->count = 0;
    }
    BSTArrayBase_dtor(&object->count);
}
}   // namespace f4m_140de33c0

// @f4 0x140de34d0
// BSTArray<AnimationSpeedInformationTypes::RequestedSpeed,BSScrapArrayAllocator>::~BSTArray<AnimationSpeedInformationTypes::RequestedSpeed,BSScrapArrayAllocator>   bstarray.inl:155
namespace f4m_140de34e0 {
// An array with an allocator pointer in front: data at +0x08, count at +0x18.  src: reasoned name
struct ArrayCount {
    uint32_t size;
};

struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void BSTArray_dtor_18();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSTArray_dtor_18()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace f4m_140de34e0

// @f4 0x140de3500
// BSTArray<BGSObjectInstance,BSScrapArrayAllocator>::~BSTArray<BGSObjectInstance,BSScrapArrayAllocator>   bstarray.inl:155
namespace f4m_140de3510 {
extern "C" long _InterlockedDecrement(long* value);

struct RefCounted
{
    virtual void unknown000(int value);
    long refCount;
};

struct Entry
{
    uint8_t unknown000[8];
    RefCounted* ref;
};

struct Object
{
    uint8_t unknown000[8];
    Entry* entries;
    uint8_t unknown010[8];
    uint32_t count;
};

void BSScrapArrayAllocator_Deallocate(Object* object);
void BSTArrayBase_dtor(uint32_t* count);

void BSTArray_dtor_19(Object* object)
{
    Entry* entries = object->entries;
    if (entries != NULL)
    {
        uint32_t count = object->count;
        if (count != 0)
        {
            uint64_t remaining = count;
            do
            {
                RefCounted* ref = entries->ref;
                if (ref != NULL && _InterlockedDecrement(&ref->refCount) == 0)
                    ref->unknown000(1);
                ++entries;
            } while (--remaining != 0);
        }
        BSScrapArrayAllocator_Deallocate(object);
        object->count = 0;
    }
    BSTArrayBase_dtor(&object->count);
}
}   // namespace f4m_140de3510

// @f4 0x140de3ff0
// BSTObjectArena<NiAVObject *,BSTObjectArenaScrapAlloc,32>::~BSTObjectArena<NiAVObject *,BSTObjectArenaScrapAlloc,32>   bstobjectarena.h:149
namespace f4m_140de4000 {
// One block of the arena: 32 slots, then the link to the next block.
struct ArenaPage
{
    void* slots[32];
    ArenaPage* next;
};

struct ObjectArena
{
    void* unknown00;
    ArenaPage* head;        // 08: oldest block
    ArenaPage** tailLink;   // 10
    ArenaPage* current;     // 18: block being filled
    ArenaPage* freePages;   // 20
    void** writePos;        // 28
    void** readPos;         // 30
    uint32_t count;         // 38
};

void BSTObjectArenaScrapAlloc_Deallocate(ObjectArena* arena, ArenaPage* page);
void BSTObjectArenaScrapAllocBase_dtor(ObjectArena* arena);

inline void ReleaseHead(ObjectArena* arena, ArenaPage* page, ArenaPage* next)
{
    if (page == arena->current) {
        arena->writePos = 0;
        arena->readPos = 0;
        arena->tailLink = &arena->head;
        arena->current = 0;
    } else {
        arena->readPos = next->slots;
    }
    BSTObjectArenaScrapAlloc_Deallocate(arena, page);
    arena->head = next;
}

// Drops every queued slot, frees all blocks (used and spare), then finishes the clear.
void BSTObjectArena_dtor(ObjectArena* arena)
{
    while (arena->count) {
        ArenaPage* page = arena->head;
        ++arena->readPos;
        if (arena->readPos >= page->slots + 32) {
            ArenaPage* next = page->next;
            ReleaseHead(arena, page, next);
        }
        --arena->count;
    }
    while (arena->head) {
        ArenaPage* next = arena->head->next;
        ReleaseHead(arena, arena->head, next);
    }
    arena->current = 0;
    arena->writePos = 0;
    arena->readPos = 0;
    arena->tailLink = &arena->head;
    while (arena->freePages) {
        ArenaPage* next = arena->freePages->next;
        BSTObjectArenaScrapAlloc_Deallocate(arena, arena->freePages);
        arena->freePages = next;
    }
    BSTObjectArenaScrapAllocBase_dtor(arena);
}
}   // namespace f4m_140de4000

// @f4 0x140de4110
// BSTObjectArena<BSTTuple<BSFixedString,float>,BSTObjectArenaScrapAlloc,32>::~BSTObjectArena<BSTTuple<BSFixedString,float>,BSTObjectArenaScrapAlloc,32>   bstobjectarena.h:149
namespace f4m_140de4120 {
extern "C" void BSFixedString_dtor(void* str);
extern "C" void BSTObjectArenaScrapAlloc_Deallocate(void* q, void* page);
extern "C" void BSTObjectArenaScrapAllocBase_dtor(void* q);

struct Item_140de4120 {
    void* str;
    uint64_t val;
    ~Item_140de4120() {
        BSFixedString_dtor(this);
    }
};

struct Page_140de4120 {
    Item_140de4120 items[32];
    Page_140de4120* next;
};

struct ChunkQueue_140de4120 {
    uint64_t unk00;
    Page_140de4120* head;
    Page_140de4120** tailNext;
    Page_140de4120* tail;
    Page_140de4120* freeList;
    Item_140de4120* headPtr;
    Item_140de4120* curItem;
    uint32_t count;

    void PopFrontPage(Page_140de4120* cur, Page_140de4120* next) {
        if (cur == tail) {
            headPtr = NULL;
            curItem = NULL;
            tailNext = &head;
            tail = NULL;
        } else {
            curItem = next->items;
        }
        BSTObjectArenaScrapAlloc_Deallocate(this, cur);
        head = next;
    }

    ~ChunkQueue_140de4120();
};

// Destroys remaining items and releases active and free-list pages.
// src: reasoned name
ChunkQueue_140de4120::~ChunkQueue_140de4120() {
    while (count != 0) {
        curItem->~Item_140de4120();
        Page_140de4120* cur = head;
        ++curItem;
        if (curItem >= &cur->items[32]) {
            PopFrontPage(cur, cur->next);
        }
        --count;
    }
    while (head != NULL) {
        PopFrontPage(head, head->next);
    }
    tail = NULL;
    headPtr = NULL;
    curItem = NULL;
    tailNext = &head;
    while (freeList != NULL) {
        Page_140de4120* next = freeList->next;
        BSTObjectArenaScrapAlloc_Deallocate(this, freeList);
        freeList = next;
    }
    BSTObjectArenaScrapAllocBase_dtor(this);
}
}   // namespace f4m_140de4120

// @f4 0x140de4370
// BSTObjectArena<enum BGSBodyPartDefs::LIMB_ENUM,BSTObjectArenaScrapAlignAlloc<16>,32>::~BSTObjectArena<enum BGSBodyPartDefs::LIMB_ENUM,BSTObjectArenaScrapAlignAlloc<16>,32>   bstobjectarena.h:149
namespace f4m_140de4380 {
extern "C" void ScrapHeap_Deallocate(void* alloc, void* page);
extern "C" void BSTObjectArenaScrapAllocBase_dtor(void* q);

struct Page_140de4380 {
    uint32_t items[32];
    Page_140de4380* next;
};

struct ChunkQueue_140de4380 {
    void* alloc;
    Page_140de4380* head;
    Page_140de4380** tailNext;
    Page_140de4380* tail;
    Page_140de4380* freeList;
    uint32_t* headPtr;
    uint32_t* curItem;
    uint32_t count;

    void PopFrontPage(Page_140de4380* cur, Page_140de4380* next) {
        if (cur == tail) {
            headPtr = NULL;
            curItem = NULL;
            tailNext = &head;
            tail = NULL;
        } else {
            curItem = next->items;
        }
        ScrapHeap_Deallocate(alloc, cur);
        head = next;
    }

    ~ChunkQueue_140de4380();
};

// Drains remaining uint32 items and releases active and free-list pages.
// src: reasoned name
ChunkQueue_140de4380::~ChunkQueue_140de4380() {
    while (count != 0) {
        Page_140de4380* cur = head;
        ++curItem;
        if (curItem >= &cur->items[32]) {
            PopFrontPage(cur, cur->next);
        }
        --count;
    }
    while (head != NULL) {
        PopFrontPage(head, head->next);
    }
    tail = NULL;
    headPtr = NULL;
    curItem = NULL;
    tailNext = &head;
    while (freeList != NULL) {
        Page_140de4380* next = freeList->next;
        ScrapHeap_Deallocate(alloc, freeList);
        freeList = next;
    }
    BSTObjectArenaScrapAllocBase_dtor(this);
}
}   // namespace f4m_140de4380

// @f4 0x140de4f60
// BSTSmartPointer<IMovementParameters,BSTSmartPointerIntrusiveRefCount>::operator=   bstsmartpointer.h:175
namespace f4m_140de4f70 {
// A reference-counted object with a virtual destructor; the count lives at +0x8.  src: modding community (BSIntrusiveRefCounted)
struct RefObject {
    virtual ~RefObject();
    volatile long refCount;
};

// A counted pointer.  src: modding community (BSTSmartPointer)
struct RefPtr {
    RefObject* object;

    RefPtr* BSTSmartPointer_op_assign_4(RefObject* other);
};

// Takes a reference to the new object and releases the old one.
RefPtr* RefPtr::BSTSmartPointer_op_assign_4(RefObject* other)
{
    RefObject* old = object;
    if (other != old) {
        if (other)
            _InterlockedIncrement(&other->refCount);
        object = other;
        if (old && _InterlockedDecrement(&old->refCount) == 0)
            delete old;
    }
    return this;
}
}   // namespace f4m_140de4f70

// @f4 0x140de4fe0
// BSTSmartPointer<PathingRequestClosePoint,BSTSmartPointerIntrusiveRefCount>::operator=   bstsmartpointer.h:175
namespace f4m_140de4ff0 {
// A reference-counted object with a virtual destructor; the count lives at +0x8.  src: modding community (BSIntrusiveRefCounted)
struct RefObject {
    virtual ~RefObject();
    volatile long refCount;
};

// A counted pointer.  src: modding community (BSTSmartPointer)
struct RefPtr {
    RefObject* object;

    RefPtr* BSTSmartPointer_op_assign_6(RefObject* other);
};

// Takes a reference to the new object and releases the old one.
RefPtr* RefPtr::BSTSmartPointer_op_assign_6(RefObject* other)
{
    RefObject* old = object;
    if (other != old) {
        if (other)
            _InterlockedIncrement(&other->refCount);
        object = other;
        if (old && _InterlockedDecrement(&old->refCount) == 0)
            delete old;
    }
    return this;
}
}   // namespace f4m_140de4ff0

// @f4 0x140de7630
// BSTTuple<BSPathingRequest *,BSTSmartPointer<BSPathingRequest,BSTSmartPointerIntrusiveRefCount> >::`scalar deleting destructor'
namespace f4m_140de7640 {
// Releases a held reference-counted object and optionally frees the holder.

extern MemoryManager DAT_1438cc980;

struct RefCountedObject
{
    virtual void DeleteThis(unsigned int a_flags);
    long refCount;
};

struct RefHolder
{
    void* owner;
    RefCountedObject* object;
};

extern unsigned int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* a_manager, unsigned int* a_state);

RefHolder* BSTTuple_scalar_deleting_destructor(RefHolder* a_this, unsigned int a_flags)
{
    RefCountedObject* object = a_this->object;
    if (object && _InterlockedDecrement(&object->refCount) == 0)
        object->DeleteThis(1);
    if (a_flags & 1) {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        DAT_1438cc980.Deallocate(a_this, false);
    }
    return a_this;
}
}   // namespace f4m_140de7640

// @f4 0x140de77c0
// BSTTuple<BSFixedString,float>::`scalar deleting destructor'
namespace f4m_140de77d0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSFixedString_dtor(void*, int);

void* BSTTuple_scalar_deleting_destructor_4(void* apArg1, int apArg2)
{
    BSFixedString_dtor(apArg1, apArg2);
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
}   // namespace f4m_140de77d0

// @f4 0x140de84a0
// BSTArray<float,BSTSmallArrayHeapAllocator<24> >::Add   bstarray.inl:602
namespace f4m_140de84b0 {
extern void* DAT_142c6ca70;
extern uint32_t BSTArrayBase_AddUninitialized(void* pThis, void* pFunctor, uint32_t uiCapacity, uint32_t uiElemSize);

struct Functor_140de84b0 {
    void* vftable;
    void* ptr;
};

struct Struct_140de84b0 {
    uint32_t m_o00;
    uint32_t m_o04;
    void* m_o08;
    uint8_t m_o10[16];
    uint32_t m_o20;
};

uint32_t BSTArray_Add_23(Struct_140de84b0* pThis, const uint32_t* pVal) {
    Functor_140de84b0 functor;
    functor.vftable = &DAT_142c6ca70;
    functor.ptr = pThis;
    uint32_t idx = BSTArrayBase_AddUninitialized(&pThis->m_o20, &functor, pThis->m_o00 & 0x7FFFFFFF, 4);
    uint32_t* pData = (pThis->m_o00 & 0x80000000) ? (uint32_t*)&pThis->m_o08 : (uint32_t*)pThis->m_o08;
    uint32_t* pElem = &pData[idx];
    if (pElem) {
        *pElem = *pVal;
    }
    return idx;
}
}   // namespace f4m_140de84b0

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

// @f4 0x140de8a70
// BSTArray<BGSObjectInstance,BSScrapArrayAllocator>::Add   bstarray.inl:602
namespace f4m_140de8a80 {
extern void* DAT_142c49db8;
extern void* DAT_142c496c8;
extern uint32_t BSTArrayBase_AddUninitialized(void* a_base, void* a_functor, uint32_t a_capacity, uint32_t a_elemSize);
extern void BGSObjectInstance_ctor_2(void* a_elem, const void* a_src);

struct Functor_140de8a80 {
    void* vftable;
    void* m_allocator;
};

struct Array_140de8a80 {
    uint64_t m_o00;
    uint8_t* m_o08;
    uint32_t m_o10;
    uint32_t m_o14;
    uint8_t m_o18[8];
};

uint32_t BSTArray_Add_4(Array_140de8a80* a_this, const void* a_src) {
    Functor_140de8a80 functor;
    functor.vftable = &DAT_142c49db8;
    functor.m_allocator = a_this;
    uint32_t idx = BSTArrayBase_AddUninitialized(a_this->m_o18, &functor, a_this->m_o10, 0x10);
    functor.vftable = &DAT_142c496c8;
    uint8_t* elem = a_this->m_o08 + (static_cast<uint64_t>(idx) << 4);
    if (elem) {
        BGSObjectInstance_ctor_2(elem, a_src);
    }
    return idx;
}
}   // namespace f4m_140de8a80

// @f4 0x140de8af0
// BSTObjectArena<NiAVObject *,BSTObjectArenaScrapAlloc,32>::Add   bstobjectarena.h:176
namespace f4m_140de8b00 {
// A block pool that counts its slots at +0x38.  src: reasoned name (PointerBlockPool)
struct PointerBlockPool {
    char unknown000[0x38];
    uint32_t count;
};

void** BSTObjectArena_Reserve_2(PointerBlockPool* pool);

// Stores the pointer in a fresh slot and returns the slot's index.
uint32_t BSTObjectArena_Add(PointerBlockPool* pool, void* const* value)
{
    void** slot = BSTObjectArena_Reserve_2(pool);
    if (slot)
        *slot = *value;
    return pool->count - 1;
}
}   // namespace f4m_140de8b00

// @f4 0x140de8b80
// BSTArray<float,BSTSmallArrayHeapAllocator<24> >::AddUninitialized   bstarray.inl:731
namespace f4m_140de8b90 {
// The block of a BSTSmallArray: a few items inline, the top bit of the capacity says which storage is live.
// src: RTTI (class key and template argument); layout: modding community
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacity;
    uint32_t unknown004;
    char storage[N];
};

// src: modding community (BSTSmallArray layout)
class Array : public BSTSmallArrayHeapAllocator<0x18>, public BSTArrayBase {
public:
    uint32_t BSTArray_AddUninitialized();
};

// Makes room for one more item; returns its index.
uint32_t Array::BSTArray_AddUninitialized()
{
    uint32_t oldCapacity = capacity & 0x7fffffff;
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<0x18> > functor(this);
    return AddUninitialized(functor, oldCapacity, 4);
}
}   // namespace f4m_140de8b90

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

// @f4 0x140de8f40
// BSTArray<BGSObjectInstance,BSScrapArrayAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_140de8f50 {
struct BGSObjectInstance;  // BGSObjectInstance
class ScrapHeap;

// BSTArray<BGSObjectInstance, BSScrapArrayAllocator>
struct BGSObjectInstanceArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BGSObjectInstanceArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 16  /* sizeof(BGSObjectInstance) */);
}
}   // namespace f4m_140de8f50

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

// @f4 0x140de9220
// BSTArray<float,BSTSmallArrayHeapAllocator<24> >::Clear   bstarray.inl:1188
namespace f4m_140de9230 {
// BSTArray_Clear_2: empties a small array that has a block: frees the block when asked, and zeroes the count.
// src: reasoned (the shape of BSTArray with a small-array allocator; BSTArrayBase from the shared header)

// The allocator: bit 31 of its word says the inline buffer is in use; otherwise +0x08 holds the heap block.
struct SmallArrayAllocator_140de9230 {
    void* Data() { return (flags & 0x80000000) ? static_cast<void*>(&local) : heap; }
    void  BSTSmallArrayHeapAllocatorCore_Deallocate();  // frees the block

    uint32_t flags;  // 00
    uint32_t unk04;  // 04
    union {
        void*    heap;   // 08
        uint64_t local;  // 08, the start of the inline buffer
    };
    uint64_t buffer10;  // 10
    uint64_t buffer18;  // 18
};

struct SmallArray_140de9230 {
    void BSTArray_Clear_2(bool a_freeMemory);

    SmallArrayAllocator_140de9230 allocator;  // 00
    BSTArrayBase              base;       // 20
};

void SmallArray_140de9230::BSTArray_Clear_2(bool a_freeMemory)
{
    if (allocator.Data()) {
        if (a_freeMemory) {
            allocator.BSTSmallArrayHeapAllocatorCore_Deallocate();
        }
        base.size = 0;
    }
}
}   // namespace f4m_140de9230

// @f4 0x140de9290
// BSTArray<BSTEventSink<BGSFootstepEvent> *,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_140de92a0 {
struct BSTEventSinkBGSFootstepEvent;  // BSTEventSink<BGSFootstepEvent>

// BSTArray<BSTEventSink<BGSFootstepEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBGSFootstepEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkBGSFootstepEventPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140de92a0

// @f4 0x140de9470
// BSTArray<BSTEventSink<MovementMessageUpdateRequestImmediate> *,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_140de9480 {
struct BSTEventSinkMovementMessageUpdateRequestImmediate;  // BSTEventSink<MovementMessageUpdateRequestImmediate>

// BSTArray<BSTEventSink<MovementMessageUpdateRequestImmediate>*, BSTArrayHeapAllocator>
struct BSTEventSinkMovementMessageUpdateRequestImmediatePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkMovementMessageUpdateRequestImmediatePtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140de9480

// @f4 0x140de9510
// BSTArray<TESPackage *,BSScrapArrayAllocator>::Clear   bstarray.inl:1188
namespace f4m_140de9520 {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void BSScrapArrayAllocator_Deallocate(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void BSTArray_Clear_5(bool enable);
};

void NiCamera::BSTArray_Clear_5(bool enable)
{
    if (unk08) {
        if (enable) {
            BSScrapArrayAllocator_Deallocate(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace f4m_140de9520

// @f4 0x140de9540
// BSTArray<BSTTuple<BSPathingRequest *,BSTSmartPointer<BSPathingRequest,BSTSmartPointerIntrusiveRefCount> >,BSScrapArrayAllocator>::Clear   bstarray.inl:1188
namespace f4m_140de9550 {
// A reference-counted object: vtable at +0x00, count at +0x08.
// src: reasoned name
struct RefObject {
    virtual void Delete(int freeMemory);
    long refCount;   // +0x08
};

// One 0x10-byte slot in the tracked array; the object is at +0x08.
// src: reasoned name
struct Slot {
    uint64_t  pad000;
    RefObject* object;   // +0x08
};

// The owner holding the tracked array at +0x08 and its count at +0x18.
// src: reasoned name
struct Owner {
    uint64_t pad000;
    Slot*    slots;     // +0x08
    uint64_t pad010;
    uint32_t count;     // +0x18
};

extern "C" void BSScrapArrayAllocator_Deallocate(Owner* self);

// Releases every tracked object and optionally frees the array.
// src: reasoned name
void BSTArray_Clear_6(Owner* self, bool a2)
{
    if (self->slots != NULL)
    {
        uint32_t count = self->count;
        Slot* slots = self->slots;
        for (uint32_t i = 0; i < count; ++i)
        {
            RefObject* object = slots[i].object;
            if (object != NULL && _InterlockedDecrement(&object->refCount) == 0)
                object->Delete(1);
        }

        if (a2)
            BSScrapArrayAllocator_Deallocate(self);

        self->count = 0;
    }
}
}   // namespace f4m_140de9550

// @f4 0x140de9720
// BSTArray<IDLE_REPLAY_DELAY,BSTSmallArrayHeapAllocator<16> >::Clear   bstarray.inl:1188
namespace f4m_140de9730 {
struct Object
{
    uint32_t flags;
    uint8_t unknown004[0x4];
    void* pointer;
    uint8_t unknown010[0x8];
    uint32_t value;
};

void BSTSmallArrayHeapAllocatorCore_Deallocate(Object* object);

void BSTArray_Clear_7(Object* object, bool notify)
{
    void* target = (object->flags & 0x80000000) != 0 ? (void*)&object->pointer : object->pointer;
    if (target != NULL)
    {
        if (notify)
        {
            BSTSmallArrayHeapAllocatorCore_Deallocate(object);
        }
        object->value = 0;
    }
}
}   // namespace f4m_140de9730

// @f4 0x140de9760
// BSTArray<AnimationSpeedInformationTypes::RequestedSpeed,BSScrapArrayAllocator>::Clear   bstarray.inl:1188
namespace f4m_140de9770 {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void BSScrapArrayAllocator_Deallocate(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void BSTArray_Clear_8(bool enable);
};

void NiCamera::BSTArray_Clear_8(bool enable)
{
    if (unk08) {
        if (enable) {
            BSScrapArrayAllocator_Deallocate(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace f4m_140de9770

// @f4 0x140de9790
// BSTArray<BGSObjectInstance,BSScrapArrayAllocator>::Clear   bstarray.inl:1188
namespace f4m_140de97a0 {
class NiRefObject {
public:
    virtual void DeleteThis(uint32_t flags);

    volatile long refCount;
};

// A counted pointer.  src: modding community (NiPointer)
class NiObjectPointer {
public:
    ~NiObjectPointer() {
        NiRefObject* held = object;
        if (held && _InterlockedDecrement(&held->refCount) == 0) {
            held->DeleteThis(1);
        }
    }

    NiRefObject* object;
};

struct PointerEntry {
    uint64_t key;
    NiObjectPointer object;
};

struct PointerEntryArray;
void BSScrapArrayAllocator_Deallocate(PointerEntryArray* array);

struct PointerEntryArray {
    void BSTArray_Clear_9(bool freeMemory);

    uint64_t unk00;
    PointerEntry* data;
    uint32_t capacity;
    uint32_t unk14;
    uint32_t size;
};

// Releases every entry, optionally frees the storage, and empties the array.
void PointerEntryArray::BSTArray_Clear_9(bool freeMemory) {
    PointerEntry* entry = data;
    if (entry) {
        uint32_t count = size;
        if (count) {
            size_t remaining = count;
            do {
                entry->~PointerEntry();
                ++entry;
            } while (--remaining);
        }
        if (freeMemory) {
            BSScrapArrayAllocator_Deallocate(this);
        }
        size = 0;
    }
}
}   // namespace f4m_140de97a0

// @f4 0x140de98a0
// BSTObjectArena<NiAVObject *,BSTObjectArenaScrapAlloc,32>::Clear   bstobjectarena.h:367
namespace f4m_140de98b0 {
struct Block {
    void* items[32];
    Block* next;
};

struct BlockList {
    uint64_t field_00;
    Block* head;
    Block** headSlot;
    Block* current;
    Block* freeList;
    void** field_28;
    void** cursor;
    uint32_t count;
};

void BSTObjectArenaScrapAlloc_Deallocate(BlockList* list, Block* block);

inline void DiscardBlock(BlockList* list, Block* block, Block* next, bool release)
{
    if (block == list->current) {
        list->field_28 = 0;
        list->cursor = 0;
        list->headSlot = &list->head;
        list->current = 0;
    } else {
        list->cursor = reinterpret_cast<void**>(next);
    }
    if (release) {
        BSTObjectArenaScrapAlloc_Deallocate(list, block);
    } else {
        block->next = list->freeList;
        list->freeList = list->head;
    }
    list->head = next;
}

// Releases the chained blocks of a list, optionally freeing them.
void BSTObjectArena_Clear(BlockList* list, bool release)
{
    if (list->count != 0) {
        do {
            Block* block = list->head;
            list->cursor += 1;
            if (list->cursor >= block->items + 32)
                DiscardBlock(list, block, block->next, release);
            --list->count;
        } while (list->count != 0);
    }
    if (list->head != 0) {
        do {
            DiscardBlock(list, list->head, list->head->next, release);
        } while (list->head != 0);
    }
    list->current = 0;
    list->field_28 = 0;
    list->cursor = 0;
    list->headSlot = &list->head;
    if (release) {
        while (list->freeList != 0) {
            Block* next = list->freeList->next;
            BSTObjectArenaScrapAlloc_Deallocate(list, list->freeList);
            list->freeList = next;
        }
    }
}
}   // namespace f4m_140de98b0

// @f4 0x140de99f0
// BSTObjectArena<BSTTuple<BSFixedString,float>,BSTObjectArenaScrapAlloc,32>::Clear   bstobjectarena.h:367
namespace f4m_140de9a00 {
extern "C" void BSFixedString_dtor(void* str);
extern "C" void BSTObjectArenaScrapAlloc_Deallocate(void* q, void* page);

struct Item_140de9a00 {
    void* str;
    uint64_t unk08;

    ~Item_140de9a00() {
        BSFixedString_dtor(this);
    }
};

struct Page_140de9a00 {
    Item_140de9a00 items[32];
    Page_140de9a00* next;
};

struct ChunkQueue_140de9a00 {
    uint64_t unk00;
    Page_140de9a00* head;
    Page_140de9a00** tailNext;
    Page_140de9a00* tail;
    Page_140de9a00* freeList;
    Item_140de9a00* headPtr;
    Item_140de9a00* curItem;
    uint32_t count;

    void PopFrontPage(Page_140de9a00* cur, Page_140de9a00* next, bool freePages) {
        if (cur == tail) {
            headPtr = NULL;
            curItem = NULL;
            tailNext = &head;
            tail = NULL;
        } else {
            curItem = next->items;
        }
        if (freePages) {
            BSTObjectArenaScrapAlloc_Deallocate(this, cur);
        } else {
            cur->next = freeList;
            freeList = head;
        }
        head = next;
    }

    void Clear(bool freePages);
};

// Destroys remaining 16-byte items and clears or frees backing queue pages.
// src: reasoned name
void ChunkQueue_140de9a00::Clear(bool freePages) {
    while (count != 0) {
        curItem->~Item_140de9a00();
        Page_140de9a00* cur = head;
        ++curItem;
        if (curItem >= &cur->items[32]) {
            PopFrontPage(cur, cur->next, freePages);
        }
        --count;
    }
    while (head != NULL) {
        PopFrontPage(head, head->next, freePages);
    }
    tail = NULL;
    headPtr = NULL;
    curItem = NULL;
    tailNext = &head;
    if (freePages) {
        while (freeList != NULL) {
            Page_140de9a00* next = freeList->next;
            BSTObjectArenaScrapAlloc_Deallocate(this, freeList);
            freeList = next;
        }
    }
}
}   // namespace f4m_140de9a00

// @f4 0x140de9cb0
// BSTObjectArena<enum BGSBodyPartDefs::LIMB_ENUM,BSTObjectArenaScrapAlignAlloc<16>,32>::Clear   bstobjectarena.h:367
namespace f4m_140de9cc0 {
extern "C" void ScrapHeap_Deallocate(void* alloc, void* page);

struct Page_140de9cc0 {
    uint32_t items[32];
    Page_140de9cc0* next;
};

struct ChunkQueue_140de9cc0 {
    void* alloc;
    Page_140de9cc0* head;
    Page_140de9cc0** tailNext;
    Page_140de9cc0* tail;
    Page_140de9cc0* freeList;
    uint32_t* headPtr;
    uint32_t* curItem;
    uint32_t count;

    void PopFrontPage(Page_140de9cc0* cur, Page_140de9cc0* next, bool freePages) {
        if (cur == tail) {
            headPtr = NULL;
            curItem = NULL;
            tailNext = &head;
            tail = NULL;
        } else {
            curItem = next->items;
        }
        if (freePages) {
            ScrapHeap_Deallocate(alloc, cur);
        } else {
            cur->next = freeList;
            freeList = head;
        }
        head = next;
    }

    void Clear(bool freePages);
};

// Clears queued uint32 entries and optionally frees active and free-list pages.
// src: reasoned name
void ChunkQueue_140de9cc0::Clear(bool freePages) {
    while (count != 0) {
        Page_140de9cc0* cur = head;
        ++curItem;
        if (curItem >= &cur->items[32]) {
            PopFrontPage(cur, cur->next, freePages);
        }
        --count;
    }
    while (head != NULL) {
        PopFrontPage(head, head->next, freePages);
    }
    tail = NULL;
    headPtr = NULL;
    curItem = NULL;
    tailNext = &head;
    if (freePages) {
        while (freeList != NULL) {
            Page_140de9cc0* next = freeList->next;
            ScrapHeap_Deallocate(alloc, freeList);
            freeList = next;
        }
    }
}
}   // namespace f4m_140de9cc0

// @f4 0x140de9fc0
// BSTObjectArena<BSTTuple<BSFixedString,float>,BSTObjectArenaScrapAlloc,32>::ClearFront   bstobjectarena.h:346
namespace f4m_140de9fd0 {
struct BSFixedString
{
    uint8_t unknown000[0x10];
    ~BSFixedString();
};

struct Object
{
    uint8_t unknown000[0x8];
    BSFixedString* strings;
    uint8_t unknown010[0x20];
    BSFixedString* cursor;
    uint32_t count;
};

void BSTObjectArena_RemoveHeadPage(Object* object, bool flag);

void BSTObjectArena_ClearFront_2(Object* object, bool flag)
{
    object->cursor->~BSFixedString();
    ++object->cursor;
    if (object->cursor >= object->strings + 32)
        BSTObjectArena_RemoveHeadPage(object, flag);
    --object->count;
}
}   // namespace f4m_140de9fd0

// @f4 0x140dea480
// BSTArray<TESPackage *,BSScrapArrayAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_140dea490 {
// Does nothing (an empty override or callback).
void BSTArray_DestructItems_12()
{
}
}   // namespace f4m_140dea490

// @f4 0x140dea490
// BSTArray<BSTTuple<BSPathingRequest *,BSTSmartPointer<BSPathingRequest,BSTSmartPointerIntrusiveRefCount> >,BSScrapArrayAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_140dea4a0 {
class BSPathingRequest {
public:
    virtual ~BSPathingRequest();
    long refCount;
};

struct BSTSmartPointerIntrusiveRefCount;
template<class T, class Policy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    ~BSTSmartPointer()
    {
        T* object = ptr;
        if (object && _InterlockedDecrement(&object->refCount) == 0)
            delete object;
    }
    T* ptr;
};

template<class First, class Second>
struct BSTTuple {
    First first;
    Second second;
};

typedef BSTTuple<BSPathingRequest*, BSTSmartPointer<BSPathingRequest> > RequestEntry;

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    void DestructItems(unsigned aiStartIndex, unsigned aiCount);
};

template<>
// src: PC_PDB_2019 0x140dea4a0
void BSTArray<RequestEntry, BSScrapArrayAllocator>::DestructItems(unsigned aiStartIndex, unsigned aiCount)
{
    RequestEntry* first = static_cast<RequestEntry*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i)
        first[i].~RequestEntry();
}
}   // namespace f4m_140dea4a0

// @f4 0x140dea600
// BSTArray<BGSObjectInstance,BSScrapArrayAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_140dea610 {
class TESBoundObject;
class TBO_InstanceData {
public:
    virtual ~TBO_InstanceData();
    long refCount;
};

class BGSObjectInstance {
public:
    TESBoundObject* object;
    TBO_InstanceData* instanceData;

    ~BGSObjectInstance()
    {
        TBO_InstanceData* instance = instanceData;
        if (instance && _InterlockedDecrement(&instance->refCount) == 0)
            delete instance;
    }
};

class ScrapHeap;
template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    void DestructItems(unsigned aiStartIndex, unsigned aiCount);
};

template<>
// src: PC_PDB_2019 0x140dea610
void BSTArray<BGSObjectInstance, BSScrapArrayAllocator>::DestructItems(unsigned aiStartIndex, unsigned aiCount)
{
    BGSObjectInstance* first = static_cast<BGSObjectInstance*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i)
        first[i].~BGSObjectInstance();
}
}   // namespace f4m_140dea610

// @f4 0x140dea960
// BSTHashMapBase<BSTHashMapTraits<unsigned int,IBSTCreator<BSPathingRequest> const *,BSTStaticHashMapBase<unsigned int,IBSTCreator<BSPathingRequest> const *,64,BSTScatterTableDefaultHashPolicy>::Scatter   bsthashmap.h:211
namespace f4m_140dea970 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void BSTScatterTableBase_GetAtImpl_2(void*);

void BSTHashMapBase_GetAt_2(Object* apArg1)
{
    BSTScatterTableBase_GetAtImpl_2(&apArg1->m8);
}
}   // namespace f4m_140dea970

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

// @f4 0x140deac50
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,IBSTCreator<BSPathingRequest> const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTStaticHashMapBase<unsigne   bstscattertable.h:1133
namespace f4m_140deac60 {
extern void BSCRC32_GenerateCRC(uint32_t* outHash, uint32_t key, uint32_t seed);

bool BSTScatterTableBase_GetAtImpl_2(const void* table, const uint32_t* key, uint64_t* outValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);

    const uint8_t* base = static_cast<const uint8_t*>(table);
    const uint8_t* entries = *reinterpret_cast<const uint8_t* const*>(base + 0x618);
    const uint8_t* found = nullptr;

    if (entries != nullptr) {
        uint32_t capacity = *reinterpret_cast<const uint32_t*>(base + 0x4);
        const uint8_t* entry = entries + static_cast<size_t>(hash & (capacity - 1)) * 0x18;
        if (entry != nullptr && *reinterpret_cast<const uint8_t* const*>(entry + 0x10) != nullptr) {
            do {
                if (*reinterpret_cast<const uint32_t*>(entry) == *key) {
                    found = entry;
                    break;
                }
                entry = *reinterpret_cast<const uint8_t* const*>(entry + 0x10);
            } while (entry != nullptr && entry != *reinterpret_cast<const uint8_t* const*>(base + 0x10));
        }
    }

    bool ok = (found != nullptr);
    if (ok) {
        *outValue = *reinterpret_cast<const uint64_t*>(found + 0x8);
    }
    return ok;
}
}   // namespace f4m_140deac60

// @f4 0x140deb1f0
// BSTFactoryManager<unsigned int,IBSTCreator<BSPathingRequest>,64,BSTSingletonImplicit>::GetFactory   bstfactory.h:124
namespace f4m_140deb200 {
extern "C" void BSCRC32_GenerateCRC(uint32_t* hash, uint32_t key, uint32_t seed);

struct ScatterEntry_140deb200 { uint32_t key; void* value; ScatterEntry_140deb200* next; };

struct ScatterTable_140deb200 {
    uint32_t pad0;
    uint32_t capacity;
    uint8_t pad8[8];
    ScatterEntry_140deb200* sentinel;
    uint8_t pad18[0x600];
    ScatterEntry_140deb200* entries;

    __forceinline ScatterEntry_140deb200* find(const uint32_t& key)
    {
        uint32_t hash;
        BSCRC32_GenerateCRC(&hash, key, 0);
        ScatterEntry_140deb200* result = 0;
        if (entries) {
            ScatterEntry_140deb200* e = &entries[hash & (capacity - 1)];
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

struct Owner_140deb200 {
    uint8_t pad0[0x8];
    ScatterTable_140deb200 table;
};

// src: reasoned name (hash-table find returning the mapped value, or 0)
void* ScatterTableFindValue_140deb200(Owner_140deb200* self, const uint32_t& key)
{
    void* value = 0;
    ScatterEntry_140deb200* e = self->table.find(key);
    if (e)
        value = e->value;
    return value;
}
}   // namespace f4m_140deb200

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

// @f4 0x140debb30
// BSTArray<TESBoundObject *,BSScrapArrayAllocator>::InitialReserve   bstarray.inl:1486
namespace f4m_140debb40 {
// Reserve the first block through the allocator functor.
bool BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t itemSize);

// A BSScrapArray of pointers: the allocator, then the element count.
struct ScrapPointerArray140debb40 {
    BSScrapArrayAllocator allocator;  // 00
    BSTArrayBase base;                // 18

    bool BSTArray_InitialReserve_2(uint32_t capacity);
};

// Reserve room for `capacity` pointers.
bool ScrapPointerArray140debb40::BSTArray_InitialReserve_2(uint32_t capacity)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    return BSTArrayBase_InitialReserve(&base, functor, capacity, sizeof(void*));
}
}   // namespace f4m_140debb40

// @f4 0x140debb70
// BSTArray<AnimationSpeedInformationTypes::RequestedSpeed,BSScrapArrayAllocator>::InitialReserve   bstarray.inl:1486
namespace f4m_140debb80 {
// The scrap-heap block of an array.  src: RTTI (class key); layout: modding community
class BSScrapArrayAllocator {
public:
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
};

// An array: the allocator, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;

    void BSTArray_InitialReserve_3(uint32_t count);
};

void BSTArrayBase_InitialReserve(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t count, uint32_t itemSize);

// Reserves room for the count, growing through the allocator.
void Array::BSTArray_InitialReserve_3(uint32_t count)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    BSTArrayBase_InitialReserve(&base, functor, count, 4);
}
}   // namespace f4m_140debb80

// @f4 0x140debbb0
// BSTArray<BGSObjectInstance,BSScrapArrayAllocator>::InitialReserve   bstarray.inl:1486
namespace f4m_140debbc0 {
// The scrap-heap block of an array.  src: RTTI (class key); layout: modding community
class BSScrapArrayAllocator {
public:
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
};

// An array: the allocator, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;

    void BSTArray_InitialReserve_4(uint32_t count);
};

void BSTArrayBase_InitialReserve(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t count, uint32_t itemSize);

// Reserves room for the count, growing through the allocator.
void Array::BSTArray_InitialReserve_4(uint32_t count)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    BSTArrayBase_InitialReserve(&base, functor, count, 16);
}
}   // namespace f4m_140debbc0

// @f4 0x140debbf0
// BSTArray<TESBoundObject *,BSScrapArrayAllocator>::InitialSetup   bstarray.inl:1495
namespace f4m_140debc00 {
extern const void* const DAT_142c49db8[];
extern bool BSTArrayBase_InitialReserve(BSTArrayBase*, void*, uint32_t, uint32_t);

// src: REASONED resets the count and reserves at least the new count before restoring it on success.
void ResetAndReserveScrapArrayFor8ByteEntries_140debc00(uint8_t* fields, uint32_t minimum, uint32_t count) {
    uint32_t capacity = minimum > count ? minimum : count;
    BSTArrayBase* entries = reinterpret_cast<BSTArrayBase*>(fields + 0x18);
    entries->size = 0;
    const void* callback[] = {DAT_142c49db8, fields};
    if (BSTArrayBase_InitialReserve(entries, callback, capacity, 0x8) && count) {
        entries->size = count;
    }
}
}   // namespace f4m_140debc00

// @f4 0x140dec4f0
// BSTArray<TESPackage *,BSScrapArrayAllocator>::MoveItems   bstarray.inl:1478
namespace f4m_140dec500 {
extern "C" {
    void BSTArrayBase_MoveItems(BSTArrayBase* self, void* param_rdx, uint32_t param_r8, uint32_t param_r9, uint32_t param_rsp_20, uint32_t param_rsp_28);
}





void BSTArray_MoveItems_2(BSTArrayBase* param_rcx, uint32_t param_rdx, uint32_t param_r8, uint32_t param_r9)
{
    void* param_rax = (void*)param_rcx;
    void* param_rdx_deref = *(void**)((uint8_t*)param_rax + 8);
    
    
    
    
    
    
    
    
    
    uint32_t stack_28 = 8;
    uint32_t stack_20 = param_r9;
    uint32_t arg_r8 = param_r8;
    uint32_t arg_rdx = param_rdx;

    BSTArrayBase_MoveItems(
        (BSTArrayBase*)((uint8_t*)param_rcx + 0x18),
        param_rdx_deref,
        arg_rdx,
        arg_r8,
        stack_20,
        stack_28
    );
}
}   // namespace f4m_140dec500

// @f4 0x140dec520
// BSTArray<IDLE_REPLAY_DELAY,BSTSmallArrayHeapAllocator<16> >::MoveItems   bstarray.inl:1478
namespace f4m_140dec530 {
// src: REASONED chooses inline or heap data using the storage flag, then moves the requested elements.
void MoveInlineArrayItemsOfSize10(uint8_t* array, uint32_t dest, uint32_t source, uint32_t count) {
    void* items = (*reinterpret_cast<const uint32_t*>(array) & 0x80000000u)
        ? array + 8 : *reinterpret_cast<void**>(array + 8);
    reinterpret_cast<BSTArrayBase*>(array + 0x18)->MoveItems(items, dest, source, count, 0x10);
}
}   // namespace f4m_140dec530

// @f4 0x140dec570
// BSTEventSource<BGSFootstepEvent>::Notify   bstevent.h:207
namespace f4m_140dec580 {
void BSSpinLock_Lock(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown140dec580Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

template <class T>
inline T Min(T a, T b) { return a < b ? a : b; }

// A position in a BSTArray.
template <class T>
class BSTArrayIterator {
public:
    explicit BSTArrayIterator(T* item) : item(item) {}
    T*& Get() { return item; }
    T& operator*() const { return *item; }
    BSTArrayIterator& operator++()
    {
        ++Get();
        return *this;
    }
    bool operator!=(const BSTArrayIterator& other) const { return item != other.item; }

    T* item;
};

// A BSTArray of pointers on the heap allocator.  src: RTTI (BSTArray layout)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin()
    {
        T* first = nullptr;
        if (size) {
            first = static_cast<T*>(data);
        }
        return BSTArrayIterator<T>(first);
    }
    BSTArrayIterator<T> end()
    {
        T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<T*>(data) + size;
        }
        return BSTArrayIterator<T>(last);
    }

    uint32_t GetItemIndex(const T& item) const
    {
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < size && index == (uint32_t)-1; ++i) {
            if (static_cast<T*>(data)[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void Add(const T& item)
    {
        Unknown140dec580Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = DAT_142c496c8;
        if (index != (uint32_t)-1) {
            T* slot = static_cast<T*>(data) + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    void Clear()
    {
        if (data) {
            size = 0;
        }
    }

    void RemoveFast(uint32_t index)
    {
        uint32_t moved = 1;
        uint32_t count = size - index - 1;
        if (count < moved) {
            moved = count;
        }
        MoveItems(data, index, size - moved, moved, sizeof(T));
        --size;
    }
};

class UnknownEvent140dec580;
class Unknown140dec580;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink140dec580 {
public:
    virtual ~UnknownSink140dec580();
    virtual int ProcessEvent(const UnknownEvent140dec580* event, Unknown140dec580* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown140dec580 {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink140dec580*> sinks;
    BSTArray<UnknownSink140dec580*> pendingRegisters;
    BSTArray<UnknownSink140dec580*> pendingUnregisters;
    int8_t notifying;

    void BSTEventSource_Notify_12(const UnknownEvent140dec580* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown140dec580::BSTEventSource_Notify_12(const UnknownEvent140dec580* event)
{
    BSSpinLock_Lock(&lock, nullptr);
    if (!notifying && pendingRegisters.size) {
        for (auto& sink : pendingRegisters) {
            if (sinks.GetItemIndex(sink) == (uint32_t)-1) {
                sinks.Add(sink);
            }
        }
        pendingRegisters.Clear();
    }
    ++notifying;
    for (auto& sink : sinks) {
        if (!pendingUnregisters.size || pendingUnregisters.GetItemIndex(sink) == (uint32_t)-1) {
            if (sink->ProcessEvent(event, this)) {
                break;
            }
        }
    }
    if (!--notifying && pendingUnregisters.size) {
        for (auto& sink : pendingUnregisters) {
            uint32_t index = sinks.GetItemIndex(sink);
            if (index != (uint32_t)-1) {
                sinks.RemoveFast(index);
            }
        }
        pendingUnregisters.Clear();
    }
    lock.Unlock();
}
}   // namespace f4m_140dec580

// @f4 0x140dee370
// BSTEventSource<MovementMessageUpdateRequestImmediate>::Notify   bstevent.h:207
namespace f4m_140dee380 {
void BSSpinLock_Lock(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown140dee380Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

template <class T>
inline T Min(T a, T b) { return a < b ? a : b; }

// A position in a BSTArray.
template <class T>
class BSTArrayIterator {
public:
    explicit BSTArrayIterator(T* item) : item(item) {}
    T*& Get() { return item; }
    T& operator*() const { return *item; }
    BSTArrayIterator& operator++()
    {
        ++Get();
        return *this;
    }
    bool operator!=(const BSTArrayIterator& other) const { return item != other.item; }

    T* item;
};

// A BSTArray of pointers on the heap allocator.  src: RTTI (BSTArray layout)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin()
    {
        T* first = nullptr;
        if (size) {
            first = static_cast<T*>(data);
        }
        return BSTArrayIterator<T>(first);
    }
    BSTArrayIterator<T> end()
    {
        T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<T*>(data) + size;
        }
        return BSTArrayIterator<T>(last);
    }

    uint32_t GetItemIndex(const T& item) const
    {
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < size && index == (uint32_t)-1; ++i) {
            if (static_cast<T*>(data)[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void Add(const T& item)
    {
        Unknown140dee380Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = DAT_142c496c8;
        if (index != (uint32_t)-1) {
            T* slot = static_cast<T*>(data) + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    void Clear()
    {
        if (data) {
            size = 0;
        }
    }

    void RemoveFast(uint32_t index)
    {
        uint32_t moved = 1;
        uint32_t count = size - index - 1;
        if (count < moved) {
            moved = count;
        }
        MoveItems(data, index, size - moved, moved, sizeof(T));
        --size;
    }
};

class UnknownEvent140dee380;
class Unknown140dee380;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink140dee380 {
public:
    virtual ~UnknownSink140dee380();
    virtual int ProcessEvent(const UnknownEvent140dee380* event, Unknown140dee380* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown140dee380 {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink140dee380*> sinks;
    BSTArray<UnknownSink140dee380*> pendingRegisters;
    BSTArray<UnknownSink140dee380*> pendingUnregisters;
    int8_t notifying;

    void BSTEventSource_Notify_4(const UnknownEvent140dee380* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown140dee380::BSTEventSource_Notify_4(const UnknownEvent140dee380* event)
{
    BSSpinLock_Lock(&lock, nullptr);
    if (!notifying && pendingRegisters.size) {
        for (auto& sink : pendingRegisters) {
            if (sinks.GetItemIndex(sink) == (uint32_t)-1) {
                sinks.Add(sink);
            }
        }
        pendingRegisters.Clear();
    }
    ++notifying;
    for (auto& sink : sinks) {
        if (!pendingUnregisters.size || pendingUnregisters.GetItemIndex(sink) == (uint32_t)-1) {
            if (sink->ProcessEvent(event, this)) {
                break;
            }
        }
    }
    if (!--notifying && pendingUnregisters.size) {
        for (auto& sink : pendingUnregisters) {
            uint32_t index = sinks.GetItemIndex(sink);
            if (index != (uint32_t)-1) {
                sinks.RemoveFast(index);
            }
        }
        pendingUnregisters.Clear();
    }
    lock.Unlock();
}
}   // namespace f4m_140dee380

// @f4 0x140df1d40
// BSTArray<TESPackage *,BSScrapArrayAllocator>::Remove   bstarray.inl:1040
namespace f4m_140df1d50 {
void BSTArray_Remove_2(void* self, uint32_t index, uint32_t count)
{
    uint8_t* raw = static_cast<uint8_t*>(self);
    BSTArrayBase* base = reinterpret_cast<BSTArrayBase*>(raw + 0x18);
    if (count == base->size) {
        if (*reinterpret_cast<void**>(raw + 0x8) != nullptr) {
            base->size = 0;
        }
    } else {
        base->MoveItems(*reinterpret_cast<void**>(raw + 0x8), index, index + count, base->size - index - count, 0x8);
        base->size -= count;
    }
}
}   // namespace f4m_140df1d50

// @f4 0x140df1db0
// BSTArray<IDLE_REPLAY_DELAY,BSTSmallArrayHeapAllocator<16> >::Remove   bstarray.inl:1040
namespace f4m_140df1dc0 {
// src: REASONED chooses inline or heap data, fills the removed range, and updates the element count.
void EraseOrderedInlineRangeOfItemSize10(uint8_t* fields, uint32_t first, uint32_t count) {
    BSTArrayBase* entries = reinterpret_cast<BSTArrayBase*>(fields + 0x18);
    uint32_t oldCount = entries->size;
    if (count == oldCount) {
        void* items = (*reinterpret_cast<const uint32_t*>(fields) & 0x80000000u)
        ? fields + 8 : *reinterpret_cast<void**>(fields + 8);
        if (items) {
            entries->size = 0;
        }
        return;
    }
    uint32_t remaining = oldCount - first - count;
    void* items = (*reinterpret_cast<const uint32_t*>(fields) & 0x80000000u)
        ? fields + 8 : *reinterpret_cast<void**>(fields + 8);
    entries->MoveItems(items, first, first + count, remaining, 0x10);
    entries->size -= count;
}
}   // namespace f4m_140df1dc0

// @f4 0x140df1e30
// BSTArray<IDLE_REPLAY_DELAY,BSTSmallArrayHeapAllocator<16> >::RemoveAt   bstarray.inl:1076
namespace f4m_140df1e40 {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

struct LinkedRefChild_1400b4e40
{
    uint64_t unk00;
    uint64_t unk08;
};

struct BSTArrayIterator_1400b4e40
{
    explicit BSTArrayIterator_1400b4e40(LinkedRefChild_1400b4e40* p) : ptr(p) {}
    BSTArrayIterator_1400b4e40(const BSTArrayIterator_1400b4e40& other) : ptr(other.ptr) {}
    LinkedRefChild_1400b4e40* ptr;
};

struct SmallArray_1400b4e40
{
    uint32_t flags;
    uint32_t pad04;
    LinkedRefChild_1400b4e40* heapData;
    uint64_t inlineSlot1;
    BSTArrayBase base;

    LinkedRefChild_1400b4e40* Data()
    {
        if (flags & 0x80000000)
            return (LinkedRefChild_1400b4e40*)&heapData;
        return heapData;
    }
    BSTArrayIterator_1400b4e40 BSTArray_RemoveAt(BSTArrayIterator_1400b4e40 aWhere);
};

void BSTArray_Remove_3(SmallArray_1400b4e40* self, uint32_t index, uint32_t count);

BSTArrayIterator_1400b4e40 SmallArray_1400b4e40::BSTArray_RemoveAt(BSTArrayIterator_1400b4e40 aWhere)
{
    BSTArrayIterator_1400b4e40 where(aWhere);
    uint32_t index = (uint32_t)(where.ptr - Data());
    BSTArray_Remove_3(this, index, 1);
    if (base.size == 0)
        return BSTArrayIterator_1400b4e40(0);
    return BSTArrayIterator_1400b4e40(Data() + index);
}
}   // namespace f4m_140df1e40

// @f4 0x140df2430
// BSTArray<IDLE_REPLAY_DELAY,BSTSmallArrayHeapAllocator<16> >::RemoveFast   bstarray.inl:1121
namespace f4m_140df2440 {
struct IDLE_REPLAY_DELAY {
    unsigned char storage[16];
};

template<unsigned Bytes> class BSTSmallArrayHeapAllocator {
protected:
    unsigned capacity : 31;
    unsigned isLocal : 1;
    union {
        void* heap;
        unsigned char local[Bytes];
    };
    void* GetData() { return isLocal ? local : heap; }
};

template<class T> class BSTArrayIterator {
public:
    T* current;
    template<class A> BSTArrayIterator(A& a, unsigned i) {
        if (a.size == 0)
            current = 0;
        else
            current = a.GetData() + i;
    }
    BSTArrayIterator(const BSTArrayIterator& other) : current(other.current) {}
};

template<class T, class Allocator> class BSTArray : public Allocator, public BSTArrayBase {
public:
    T* GetData() { return static_cast<T*>(Allocator::GetData()); }
    unsigned IndexOf(BSTArrayIterator<T> it) {
        return static_cast<unsigned>(it.current - GetData());
    }
    BSTArrayIterator<T> RemoveFast(BSTArrayIterator<T> aWhere);
};
typedef BSTArray<IDLE_REPLAY_DELAY, BSTSmallArrayHeapAllocator<16>> DelayArray;
typedef BSTArrayIterator<IDLE_REPLAY_DELAY> DelayIterator;

template<>
// src: PC_PDB_2019 0x140df2440
DelayIterator DelayArray::RemoveFast(DelayIterator aWhere)
{
    unsigned index = IndexOf(aWhere);
    unsigned remaining = size - index - 1;
    unsigned moved = remaining < 1 ? remaining : 1;
    const unsigned srcIndex = size - moved;
    MoveItems(GetData(), index, srcIndex, moved, sizeof(IDLE_REPLAY_DELAY));
    --size;
    return DelayIterator(*this, index);
}
}   // namespace f4m_140df2440

// @f4 0x140df24f0
// BSTArray<IDLE_REPLAY_DELAY,BSTSmallArrayHeapAllocator<16> >::RemoveFast   bstarray.inl:1146
namespace f4m_140df2500 {
// src: REASONED chooses inline or heap data, fills the removed range, and updates the element count.
void EraseInlineRangeByMovingTailOfItemSize10(uint8_t* fields, uint32_t first, uint32_t count) {
    BSTArrayBase* entries = reinterpret_cast<BSTArrayBase*>(fields + 0x18);
    uint32_t oldCount = entries->size;
    uint32_t remaining = oldCount - first - count;
    uint32_t moved = remaining < count ? remaining : count;
    uint32_t from = oldCount - moved;
    void* items = (*reinterpret_cast<const uint32_t*>(fields) & 0x80000000u)
        ? fields + 8 : *reinterpret_cast<void**>(fields + 8);
    entries->MoveItems(items, first, from, moved, 0x10);
    entries->size -= count;
}
}   // namespace f4m_140df2500

// @f4 0x140df2550
// BSTObjectArena<NiAVObject *,BSTObjectArenaScrapAlloc,32>::RemoveHeadPage   bstobjectarena.h:105
namespace f4m_140df2560 {
struct QueueNode
{
	uint8_t unk00[0x100];
	QueueNode* next;
};

struct NodeQueue
{
	void* unk00;
	QueueNode* head;
	QueueNode** tailLink;
	QueueNode* tail;
	QueueNode* freeList;
	QueueNode* unk28;
	QueueNode* cursor;
};

void BSTObjectArenaScrapAlloc_Deallocate(NodeQueue* queue, QueueNode* node);

// Removes the head node; frees it, or keeps it on the free list for reuse.
void BSTObjectArena_RemoveHeadPage_3(NodeQueue* queue, bool release)
{
	QueueNode* node = queue->head;
	QueueNode* next = node->next;
	if (node == queue->tail)
	{
		queue->tailLink = &queue->head;
		queue->unk28 = NULL;
		queue->cursor = NULL;
		queue->tail = NULL;
	}
	else
	{
		queue->cursor = next;
	}
	if (release)
	{
		BSTObjectArenaScrapAlloc_Deallocate(queue, node);
		queue->head = next;
	}
	else
	{
		node->next = queue->freeList;
		QueueNode* reused = queue->head;
		queue->head = next;
		queue->freeList = reused;
	}
}
}   // namespace f4m_140df2560

// @f4 0x140df25d0
// BSTObjectArena<BSTTuple<BSFixedString,float>,BSTObjectArenaScrapAlloc,32>::RemoveHeadPage   bstobjectarena.h:105
namespace f4m_140df25e0 {
struct Node
{
    uint8_t unknown000[0x200];
    Node* unknown200;
};

struct Object
{
    uint8_t unknown000[0x08];
    Node* unknown008;
    Node** unknown010;
    Node* unknown018;
    Node* unknown020;
    void* unknown028;
    Node* unknown030;
};

void BSTObjectArenaScrapAlloc_Deallocate(Object* object, Node* node);

void BSTObjectArena_RemoveHeadPage(Object* object, bool flag)
{
    Node* node = object->unknown008;
    Node* next = node->unknown200;
    if (node == object->unknown018)
    {
        object->unknown010 = &object->unknown008;
        object->unknown028 = NULL;
        object->unknown030 = NULL;
        object->unknown018 = NULL;
    }
    else
    {
        object->unknown030 = next;
    }
    if (flag)
    {
        BSTObjectArenaScrapAlloc_Deallocate(object, node);
        object->unknown008 = next;
    }
    else
    {
        node->unknown200 = object->unknown020;
        Node* previousHead = object->unknown008;
        object->unknown008 = next;
        object->unknown020 = previousHead;
    }
}
}   // namespace f4m_140df25e0

// @f4 0x140df26d0
// BSTObjectArena<enum BGSBodyPartDefs::LIMB_ENUM,BSTObjectArenaScrapAlignAlloc<16>,32>::RemoveHeadPage   bstobjectarena.h:105
namespace f4m_140df26e0 {
// The scrap heap: a fast per-thread heap for short-lived blocks.  src: RTTI
class ScrapHeap {
public:
    // ScrapHeap::Deallocate  // src: modding community (Buffout 4 PDB)
    void ScrapHeap_Deallocate(void* block);
};

// The page allocator of an object arena: aligned pages from the scrap heap.  src: modding community (Buffout 4 PDB)
template <uint32_t ALIGN>
class BSTObjectArenaScrapAlignAlloc {
public:
    void Deallocate(void* block) { heap->ScrapHeap_Deallocate(block); }

    ScrapHeap* heap;  // src: reasoned (the pointer the free call is made on)
};

// A stand-in for BGSBodyPartDefs::LIMB_ENUM (4 bytes, read from the page size).  src: reasoned
struct BGSBodyPartDefs_LIMB_ENUMItem {
    uint8_t bytes[0x4];
};

// An arena of objects in pages of N items, used as a queue: items are added at the back and removed from the front.
// src: modding community (Buffout 4 PDB)
template <class T, class Allocator, uint32_t N>
class BSTObjectArena : public Allocator {
public:
    // One page: N items, then the link to the next page.  src: reasoned (the link follows the items)
    struct Page {
        T items[N];
        Page* next;
    };

    void RemoveHeadPage(bool freePage);

    // src: reasoned (the field offsets are read from the code)
    Page* head;
    Page** tail;
    Page* last;
    Page* freePages;
    T* back;
    T* front;
    uint32_t size;
};

// Removes the first page; frees it, or keeps it for reuse.  src: modding community (Buffout 4 PDB)
template <>
void BSTObjectArena<BGSBodyPartDefs_LIMB_ENUMItem, BSTObjectArenaScrapAlignAlloc<16>, 32>::RemoveHeadPage(bool freePage)
{
    Page* page = head;
    Page* next = page->next;
    if (page == last) {
        tail = &head;
        back = 0;
        front = 0;
        last = 0;
    } else {
        front = next->items;
    }
    if (freePage) {
        Deallocate(page);
        head = next;
    } else {
        page->next = freePages;
        freePages = head;
        head = next;
    }
}
}   // namespace f4m_140df26e0

// @f4 0x140df2770
// BSTObjectArena<NiAVObject *,BSTObjectArenaScrapAlloc,32>::Reserve   bstobjectarena.h:72
namespace f4m_140df2780 {
struct PoolBlock_140df2780
{
    void* items[32];
    PoolBlock_140df2780* next;
};

struct BlockPool_140df2780
{
    uint64_t unk00;
    uint64_t unk08;
    PoolBlock_140df2780** tailLink;
    PoolBlock_140df2780* current;
    PoolBlock_140df2780* freeList;
    void** cursor;
    PoolBlock_140df2780* first;
    uint32_t count;
};

void* BSTObjectArenaScrapAlloc_Allocate(BlockPool_140df2780* pool, size_t size);

void** BSTObjectArena_Reserve_2(BlockPool_140df2780* pool)
{
    if (!pool->current || pool->cursor == pool->current->items + 32) {
        PoolBlock_140df2780* block = pool->freeList;
        if (block) {
            pool->freeList = block->next;
        } else {
            block = (PoolBlock_140df2780*)BSTObjectArenaScrapAlloc_Allocate(pool, sizeof(PoolBlock_140df2780));
        }
        if (block) {
            block->next = 0;
            *pool->tailLink = block;
            pool->tailLink = &block->next;
        }
        pool->current = block;
        pool->cursor = block->items;
        if (!pool->first) {
            pool->first = block;
        }
    }
    void** slot = pool->cursor;
    ++pool->count;
    pool->cursor = slot + 1;
    return slot;
}
}   // namespace f4m_140df2780

// @f4 0x140df2b10
// BSTArray<BSTSmartPointer<BSAnimationGraphChannel,BSTSmartPointerIntrusiveRefCount>,BSScrapArrayAllocator>::SetAllocSize   bstarray.inl:451
namespace f4m_140df2b20 {
// The scrap-heap block of an array.  src: RTTI (class key); layout: modding community
class BSScrapArrayAllocator {
public:
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
};

// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    void BSTArray_SetAllocSize(uint32_t count);
};

void BSTArrayBase_SetAllocSize(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Resizes to the count, growing through the allocator.
void Array::BSTArray_SetAllocSize(uint32_t count)
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    BSTArrayBase_SetAllocSize(this, functor, oldCapacity, count, 8);
}
}   // namespace f4m_140df2b20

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

// @f4 0x142aa4ef0
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142aa4f00 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142aa4f00

// @f4 0x142aa5f10
// AnimationSpeedInformationConstants::`dynamic initializer for 'fMaxDirectionAngleDifferenceToDetermineAlignedSC''   animationspeedinformation.h:148
namespace f4m_142aa5f20 {
extern float DEG_15_f;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_f;

void AnimationSpeedInformationConstants_init_fMaxDirectionAngleDifferenceToDetermineAlignedSC()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_f = DEG_15_f;
}
}   // namespace f4m_142aa5f20
