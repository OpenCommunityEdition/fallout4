#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include "NiRefObject.h"
#include "TESForm.h"
#include "Actor.h"
#include "BSTArray_inst.h"
#include <stdint.h>
#include <stdlib.h>
#include "BSUntypedPointerHandle_21_5.h"
#include "BSExtraData.h"
#include <new>
#include <intrin.h>
#include <cstdint>
#include <string.h>
#include <stddef.h>
#include "MemoryManager.h"

// @f4 0x140b02640
// InventoryUpdateData::InventoryUpdateData   uimessagedata.h:293
namespace f4m_140b02650 {
extern "C" void UIMessage_ctor(void* self);
extern "C" int BSUntypedPointerHandle_hNull;

struct __declspec(novtable) UIMessage
{
    virtual void MessageVirtual();
    uint8_t m_auGap08[0x10];
    __forceinline UIMessage() { UIMessage_ctor(this); }
};

struct InventoryUpdateData : UIMessage
{
    uint32_t m_uField18;    // 0x18
    uint8_t  m_auGap1c[4];
    void*    m_pField20;    // 0x20

    InventoryUpdateData();
    virtual void UpdateVirtual();
};

InventoryUpdateData::InventoryUpdateData()
{
    m_uField18 = BSUntypedPointerHandle_hNull;
    void** slot = &m_pField20;
    *slot = NULL;
}
}   // namespace f4m_140b02650

// @f4 0x140b031f0
// InventoryUpdateData::`scalar deleting destructor'
namespace f4m_140b03200 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

// The base class destructor, called on this object.
void UIMessage_dtor(void* object);

// src: RTTI (IUIMessageData, vtable slot 0 is its scalar deleting destructor)
class IUIMessageData
{
public:
	virtual ~IUIMessageData() { UIMessage_dtor(this); }

	void* InventoryUpdateData_scalar_deleting_destructor(unsigned int flags);
};

void* IUIMessageData::InventoryUpdateData_scalar_deleting_destructor(unsigned int flags)
{
	this->IUIMessageData::~IUIMessageData();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_140b03200

// @f4 0x140b033d0
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int,int,BSTScatterTableDefaultKVStorage> >::Allocate   bstscattertable.h:1665
namespace f4m_140b033e0 {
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
}   // namespace f4m_140b033e0

// @f4 0x140b03870
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int   bstscattertable.h:1133
namespace f4m_140b03880 {
extern void BSCRC32_GenerateCRC(uint32_t* outHash, uint32_t key, uint32_t seed);

bool BSTScatterTableBase_GetAtImpl_2(const void* table, const uint32_t* key, uint32_t* outValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);

    const uint8_t* base = static_cast<const uint8_t*>(table);
    const uint8_t* entries = *reinterpret_cast<const uint8_t* const*>(base + 0x20);
    const uint8_t* found = nullptr;

    if (entries != nullptr) {
        uint32_t capacity = *reinterpret_cast<const uint32_t*>(base + 0x4);
        const uint8_t* entry = entries + (static_cast<size_t>(hash & (capacity - 1)) << 4);
        if (entry != nullptr && *reinterpret_cast<const uint8_t* const*>(entry + 0x8) != nullptr) {
            do {
                if (*reinterpret_cast<const uint32_t*>(entry) == *key) {
                    found = entry;
                    break;
                }
                entry = *reinterpret_cast<const uint8_t* const*>(entry + 0x8);
            } while (entry != nullptr && entry != *reinterpret_cast<const uint8_t* const*>(base + 0x10));
        }
    }

    bool ok = (found != nullptr);
    if (ok) {
        *outValue = *reinterpret_cast<const uint32_t*>(found + 0x4);
    }
    return ok;
}
}   // namespace f4m_140b03880

// @f4 0x140b03980
// Scaleform::GFx::Value::GetBool   gfx_player.h:924
namespace f4m_140b03990 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint8_t unk10;
};

unsigned int GFx_Value_GetBool(UnkObject* self) {
    return self->unk10;
}
}   // namespace f4m_140b03990

// @f4 0x140b03a00
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned i   bstscattertable.h:236
namespace f4m_140b03a10 {
struct HashEntry_140b03a10
{
    uint64_t value;     // 00
    HashEntry_140b03a10* next;    // 08
};

struct HashTable_140b03a10
{
    uint32_t unk00;       // 00
    uint32_t capacity;    // 04
    uint32_t freeCount;   // 08
    uint32_t freeOffset;  // 0C
};

// Finds an unused entry in the table's storage, scanning down from the last free slot.
HashEntry_140b03a10* BSTScatterTableKernel_GetNewEntry_2(HashTable_140b03a10* table, HashEntry_140b03a10* entries)
{
    HashEntry_140b03a10* result = 0;
    if (table->freeCount != 0) {
        uint32_t mask = table->capacity - 1;
        do {
            table->freeOffset = (table->freeOffset - 1) & mask;
            HashEntry_140b03a10* entry = &entries[table->freeOffset];
            if (entry->next == 0) {
                result = entry;
            }
        } while (result == 0);
        --table->freeCount;
    }
    return result;
}
}   // namespace f4m_140b03a10

// @f4 0x140b03a70
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned i   bstscattertable.h:171
namespace f4m_140b03a80 {
// 16-byte scatter-table entry: an entry is in use when its chain link is set.
struct ScatterEntry
{
    void* value;         // 00
    ScatterEntry* next;  // 08
};

// Returns the first entry in [entry, end) that is in use, or end.
ScatterEntry* BSTScatterTableKernel_GetOccupied_2(ScatterEntry* entry, ScatterEntry* end)
{
    bool found = false;
    while (!found && entry < end)
    {
        if (entry->next)
            found = true;
        else
            ++entry;
    }
    return entry;
}
}   // namespace f4m_140b03a80

// @f4 0x140b03b50
// BSTSingletonSDM<UI,BSTSingletonSDMOpStaticBuffer>::InitSDM   bstsingleton.h:184
namespace f4m_140b03b60 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_1458d0898;
extern SingletonSource DAT_145a66dd0;
Singleton* UI_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDM_InitSDM()
{
    if (!DAT_1458d0898)
        DAT_1458d0898 = UI_ctor(&DAT_145a66dd0);
}
}   // namespace f4m_140b03b60

// @f4 0x140b03b80
// BSTSingletonSDMBase<BSTSDMTraits<UI,BSTSingletonSDMOpStaticBuffer<UI> > >::InitSDM   bstsingleton.h:101
namespace f4m_140b03b90 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_1458d0898;
extern SingletonSource DAT_145a66dd0;
Singleton* UI_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDMBase_InitSDM()
{
    if (!DAT_1458d0898)
        DAT_1458d0898 = UI_ctor(&DAT_145a66dd0);
}
}   // namespace f4m_140b03b90

// @f4 0x140b03d30
// BSTArray<unsigned short,BSTSmallArrayHeapAllocator<8> >::MoveItems   bstarray.inl:1478
namespace f4m_140b03d40 {
// src: REASONED chooses inline or heap data using the storage flag, then moves the requested elements.
void MoveInlineArrayItemsOfSize2(uint8_t* array, uint32_t dest, uint32_t source, uint32_t count) {
    void* items = (*reinterpret_cast<const uint32_t*>(array) & 0x80000000u)
        ? array + 8 : *reinterpret_cast<void**>(array + 8);
    reinterpret_cast<BSTArrayBase*>(array + 0x10)->MoveItems(items, dest, source, count, 0x2);
}
}   // namespace f4m_140b03d40

// @f4 0x140b03d90
// IMenu::PostDisplay   imenu.h:78
namespace f4m_140b03da0 {
class BarterMenu;

// src: RTTI (slot 6 of BarterMenu's vtable, shared with 54 other vtables); the function's name is not known. It does nothing (an empty virtual function).
void IMenu_PostDisplay(BarterMenu* object)
{
}
}   // namespace f4m_140b03da0

// @f4 0x140b03da0
// BSTSingletonSDMOpStaticBuffer<UI>::QBuffer   bstsingleton.h:212
namespace f4m_140b03db0 {
extern char DAT_145a66dd0;

class BGSProcedureRangeExecState
{
public:
    const void* BSTSingletonSDMOpStaticBuffer_QBuffer() const;
};

const void* BGSProcedureRangeExecState::BSTSingletonSDMOpStaticBuffer_QBuffer() const
{
    return &DAT_145a66dd0;
}
}   // namespace f4m_140b03db0

// @f4 0x140b04350
// BSTArray<unsigned short,BSTSmallArrayHeapAllocator<8> >::Remove   bstarray.inl:1040
namespace f4m_140b04360 {
// src: REASONED chooses inline or heap data, fills the removed range, and updates the element count.
void EraseOrderedInlineRangeOfItemSize2(uint8_t* fields, uint32_t first, uint32_t count) {
    BSTArrayBase* entries = reinterpret_cast<BSTArrayBase*>(fields + 0x10);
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
    entries->MoveItems(items, first, first + count, remaining, 0x2);
    entries->size -= count;
}
}   // namespace f4m_140b04360

// @f4 0x140b044c0
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int   bstscattertable.h:1442
namespace f4m_140b044d0 {
struct ScatterEntry {
    uint32_t key;
    uint32_t value;
    ScatterEntry* next;
};

struct ScatterRange {
    ScatterEntry* current;
    ScatterEntry* end;
};

struct ScatterTable {
    uint32_t field_00;
    uint32_t hashSize;
    uint32_t count;
    uint32_t field_0c;
    ScatterEntry* sentinel;
    uint64_t field_18;
    ScatterEntry* entries;
};

void BSCRC32_GenerateCRC(uint32_t* hash, uint32_t key, uint32_t seed);

static bool IsEmptyEntry(const ScatterEntry* entry, const ScatterEntry* end) {
    return entry < end && entry->next == 0;
}

// Removes the current entry from its chain (or moves a later entry into its place), then advances the range
// past empty slots.
ScatterRange* BSTScatterTableBase_RemoveAtImpl_2(ScatterTable* table, ScatterRange* __restrict result, ScatterRange* __restrict in) {
    ScatterEntry* current = in->current;
    if (current != 0) {
        ScatterEntry* next = current->next;
        if (next != 0) {
            ScatterEntry* vacated;
            if (next == table->sentinel) {
                uint32_t hash;
                BSCRC32_GenerateCRC(&hash, current->key, 0);
                ScatterEntry* bucket = &table->entries[(table->hashSize - 1) & hash];
                if (bucket != current) {
                    ScatterEntry* previous = bucket;
                    while (previous->next != current) {
                        previous = previous->next;
                    }
                    previous->next = table->sentinel;
                }
                vacated = current;
                ++current;
            } else {
                current->key = next->key;
                current->value = next->value;
                current->next = next->next;
                if (next < current) {
                    ++current;
                }
                vacated = next;
            }
            vacated->next = 0;
            ++table->count;
        }
        while (IsEmptyEntry(current, in->end)) {
            ++current;
        }
    }
    result->current = current;
    result->end = in->end;
    return result;
}
}   // namespace f4m_140b044d0

// @f4 0x140b047f0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned i   bstscattertable.h:370
namespace f4m_140b04800 {
struct SetEntry
{
    uint32_t key;
    SetEntry* next;
};

struct SetTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    SetEntry* chainEnd;
};

extern void BSCRC32_GenerateCRC(uint32_t* result, uint32_t key, uint32_t seed);

inline SetEntry* GetFreeEntry(SetTable* table, SetEntry* entries)
{
    SetEntry* result = 0;
    if (table->freeCount) {
        do {
            table->freeCursor = (table->freeCursor - 1) & (table->capacity - 1);
            SetEntry* entry = &entries[table->freeCursor];
            if (!entry->next) {
                result = entry;
            }
        } while (!result);
        --table->freeCount;
    }
    return result;
}

// Inserts a copy of value at its hash slot; a slot held by another chain's entry is moved to a free slot first.
bool BSTScatterTableKernel_SetAt_5(SetTable* table, SetEntry* entries, uint32_t hash, const SetEntry* value)
{
    if (entries) {
    SetEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
    if (!bucket->next) {
        memcpy_s(bucket, sizeof(*bucket), value, sizeof(*value));
        bucket->next = table->chainEnd;
        --table->freeCount;
        return true;
    }
    SetEntry* freeEntry = GetFreeEntry(table, entries);
    uint32_t residentHash;
    BSCRC32_GenerateCRC(&residentHash, bucket->key, 0);
    SetEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
    if (bucket == home) {
        memcpy_s(freeEntry, sizeof(*freeEntry), value, sizeof(*value));
        freeEntry->next = bucket->next;
        bucket->next = freeEntry;
    } else {
        while (home->next != bucket) {
            home = home->next;
        }
        memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
        home->next = freeEntry;
        memcpy_s(bucket, sizeof(*bucket), value, sizeof(*value));
        bucket->next = table->chainEnd;
    }
    return true;
    }
    return false;
}
}   // namespace f4m_140b04800

// @f4 0x140b04a10
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int   bstscattertable.h:1077
namespace f4m_140b04a20 {
// A hash map whose entry table sits at +0x20.
struct HashMap_140b04a20
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC(uint32_t* hash, uint32_t key, uint32_t seed);
bool BSTScatterTableKernel_SetAt(HashMap_140b04a20* map, void* entries, uint32_t hash, const uint32_t* key, void* value, bool* existed);
void BSTScatterTableBase_Rehash(HashMap_140b04a20* map);

inline uint32_t CalcHash(const uint32_t& key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, key, 0);
    return hash;
}

void BSTScatterTableBase_SetAtImpl_4(HashMap_140b04a20* map, const uint32_t* key, void* value)
{
    uint32_t hash = CalcHash(*key);
    bool existed;
    while (!BSTScatterTableKernel_SetAt(map, map->entries, hash, key, value, &existed))
    {
        BSTScatterTableBase_Rehash(map);
    }
}
}   // namespace f4m_140b04a20
