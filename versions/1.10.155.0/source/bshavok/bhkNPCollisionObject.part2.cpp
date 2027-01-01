#include "f4_common.h"
#include <stdint.h>
#include <intrin.h>
#include "NiRefObject.h"
#include "hkPlanarPrelude.h"

// @f4 0x141d83030
// NiCollisionObject::Convert   nicollisionobject.h:74
namespace f4m_141d83040 {
class bhkNPCollisionObjectBase;

void NiCollisionObject_Convert(bhkNPCollisionObjectBase*)
{
}
}   // namespace f4m_141d83040

// @f4 0x141d83040
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiPointer<bhkNPCollisionObjectUnlinked>,NiPointer<bhkNPCollisionObjectUnlinked>,BSTSetKeyValuePolicy> >::Deallocate   bstscattertable.h:1666
namespace f4m_141d83050 {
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
}   // namespace f4m_141d83050

// @f4 0x141d830d0
// BSTScatterTableKernel<BSTScatterTableTraits<NiPointer<bhkNPCollisionObjectUnlinked>,NiPointer<bhkNPCollisionObjectUnlinked>,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<NiPointer<bhkNPCollisi   bstscattertable.h:236
namespace f4m_141d830e0 {
struct HashEntry_141d830e0
{
    uint64_t value;     // 00
    HashEntry_141d830e0* next;    // 08
};

struct HashTable_141d830e0
{
    uint32_t unk00;       // 00
    uint32_t capacity;    // 04
    uint32_t freeCount;   // 08
    uint32_t freeOffset;  // 0C
};

// Finds an unused entry in the table's storage, scanning down from the last free slot.
HashEntry_141d830e0* BSTScatterTableKernel_GetNewEntry(HashTable_141d830e0* table, HashEntry_141d830e0* entries)
{
    HashEntry_141d830e0* result = 0;
    if (table->freeCount != 0) {
        uint32_t mask = table->capacity - 1;
        do {
            table->freeOffset = (table->freeOffset - 1) & mask;
            HashEntry_141d830e0* entry = &entries[table->freeOffset];
            if (entry->next == 0) {
                result = entry;
            }
        } while (result == 0);
        --table->freeCount;
    }
    return result;
}
}   // namespace f4m_141d830e0

// @f4 0x141d83120
// BSTScatterTableKernel<BSTScatterTableTraits<NiPointer<bhkNPCollisionObjectUnlinked>,NiPointer<bhkNPCollisionObjectUnlinked>,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<NiPointer<bhkNPCollisi   bstscattertable.h:171
namespace f4m_141d83130 {
// BSTScatterTableKernel_GetOccupied: the first entry in [a_begin, a_end) whose pointer at +0x08 is set (a_end when none is).
// src: reasoned (name unknown); the skip test as a call keeps the loop top-tested (chaosen3)
struct Entry_141d83130 {
    uint64_t unk00;  // 00
    void*    value;  // 08
};

// An entry is skipped while it is inside the range and its pointer is empty.
static bool IsEmpty_141d83130(const Entry_141d83130* a_it, const Entry_141d83130* a_end)
{
    return a_it < a_end && a_it->value == 0;
}

Entry_141d83130* BSTScatterTableKernel_GetOccupied(Entry_141d83130* a_begin, Entry_141d83130* a_end)
{
    while (IsEmpty_141d83130(a_begin, a_end)) {
        ++a_begin;
    }
    return a_begin;
}
}   // namespace f4m_141d83130

// @f4 0x141d83140
// bhkNPCollisionObject::GetRTTI   bhknpcollisionobject.h:122
namespace f4m_141d83150 {
class NiRTTI;
class bhkNPCollisionObject;
extern const NiRTTI bhkNPCollisionObject_ms_RTTI;

// src: RTTI identifies the receiver of bhkNPCollisionObject_GetRTTI_f. The modding community identifies slot 2 as GetRTTI.
const NiRTTI* bhkNPCollisionObject_GetRTTI(const bhkNPCollisionObject*)
{
    return &bhkNPCollisionObject_ms_RTTI;
}
}   // namespace f4m_141d83150

// @f4 0x141d83150
// bhkNPCollisionObjectBase::GetRTTI   bhknpcollisionobject.h:47
namespace f4m_141d83160 {
class NiRTTI;
class bhkNPCollisionObjectBase;
extern const NiRTTI bhkNPCollisionObjectBase_ms_RTTI;

// src: RTTI identifies the receiver of bhkNPCollisionObjectBase_GetRTTI_f. The modding community identifies slot 2 as GetRTTI.
const NiRTTI* bhkNPCollisionObjectBase_GetRTTI(const bhkNPCollisionObjectBase*)
{
    return &bhkNPCollisionObjectBase_ms_RTTI;
}
}   // namespace f4m_141d83160

// @f4 0x141d83160
// bhkNPCollisionObjectUnlinked::GetRTTI   bhknpcollisionobject.h:352
namespace f4m_141d83170 {
extern char bhkNPCollisionObjectUnlinked_ms_RTTI;

class BGSProcedureRangeExecState
{
public:
    const void* bhkNPCollisionObjectUnlinked_GetRTTI() const;
};

const void* BGSProcedureRangeExecState::bhkNPCollisionObjectUnlinked_GetRTTI() const
{
    return &bhkNPCollisionObjectUnlinked_ms_RTTI;
}
}   // namespace f4m_141d83170

// @f4 0x141d83170
// bhkNPCollisionProxyObject::GetRTTI   bhknpcollisionobject.h:375
namespace f4m_141d83180 {
class NiRTTI;
class bhkNPCollisionProxyObject;
extern const NiRTTI bhkNPCollisionProxyObject_ms_RTTI;

// src: RTTI identifies the receiver of bhkNPCollisionProxyObject_GetRTTI_f. The modding community identifies slot 2 as GetRTTI.
const NiRTTI* bhkNPCollisionProxyObject_GetRTTI(const bhkNPCollisionProxyObject*)
{
    return &bhkNPCollisionProxyObject_ms_RTTI;
}
}   // namespace f4m_141d83180

// @f4 0x141d83180
// BSTScatterTableDefaultHashPolicy<NiPointer<bhkNPCollisionObjectUnlinked> >::Hash   bstscattertable.h:1634
namespace f4m_141d83190 {
void BSCRC32_GenerateCRC(uint32_t* result, uint64_t value, uint32_t seed);

uint32_t BSTScatterTableDefaultHashPolicy_Hash(void* unused, const uint64_t* value)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *value, 0);
    return hash;
}
}   // namespace f4m_141d83190

// @f4 0x141d831d0
// NiCollisionObject::Initialize   nicollisionobject.h:70
namespace f4m_141d831e0 {
class bhkNPCollisionObjectBase;

void NiCollisionObject_Initialize(bhkNPCollisionObjectBase*)
{
}
}   // namespace f4m_141d831e0

// @f4 0x141d831e0
// BSTScatterTableKernel<BSTScatterTableTraits<NiPointer<bhkNPCollisionObjectUnlinked>,NiPointer<bhkNPCollisionObjectUnlinked>,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<NiPointer<bhkNPCollisi   bstscattertable.h:701
namespace f4m_141d831f0 {
// Stand-in for the owner object; only the entry count is named.
struct EntryCountOwner {
    uint32_t field_0;
    uint32_t count;
};

// One 16-byte entry of the holder's array; only the key is written here.
struct KeyedEntry {
    uint64_t key;
    uint64_t value;
};

// Stand-in for the holder: its entry array starts at offset 8.
struct EntryHolder {
    uint64_t field_0;
    KeyedEntry first;
};
// Clears the key of each of the owner's count entries in the holder's array.
void BSTScatterTableKernel_InitializeTable(EntryCountOwner* owner, EntryHolder* holder) {
    if (holder != 0) {
        uint32_t count = owner->count;
        if (count != 0) {
            for (KeyedEntry* entry = &holder->first; count != 0; ++entry) {
                entry->key = 0;
                --count;
            }
        }
    }
}
}   // namespace f4m_141d831f0

// @f4 0x141d83200
// bhkNPCollisionObjectBase::LockMotion   bhknpcollisionobject.h:89
namespace f4m_141d83210 {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf40();
    virtual void vf41();
    virtual void vf42();
    virtual void vf43();
    virtual void vf44();
};


void bhkNPCollisionObjectBase_LockMotion(Object* apArg1)
{
    apArg1->vf44();
}
}   // namespace f4m_141d83210

// @f4 0x141d83210
// BSTScatterTableKernel<BSTScatterTableTraits<NiPointer<bhkNPCollisionObjectUnlinked>,NiPointer<bhkNPCollisionObjectUnlinked>,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<NiPointer<bhkNPCollisi   bstscattertable.h:148
namespace f4m_141d83220 {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor()
{
}
}   // namespace f4m_141d83220

// @f4 0x141d83220
// bhkNPCollisionObjectBase::NotifyTransChange   bhknpcollisionobject.h:97
namespace f4m_141d83230 {
extern "C" {
    extern void* bhkNPCollisionObjectBase_pTransChangeFunc;
}

extern "C" void bhkNPCollisionObjectBase_NotifyTransChange()
{
    void* func_ptr = bhkNPCollisionObjectBase_pTransChangeFunc;

    if (func_ptr != nullptr)
    {
        void (*target_func)() = (void (*)())func_ptr;
        target_func();
    }
}
}   // namespace f4m_141d83230

// @f4 0x141d83240
// BSTScatterTableEntry<NiPointer<bhkNPCollisionObjectUnlinked>,NiPointer<bhkNPCollisionObjectUnlinked>,BSTSetKeyValuePolicy>::QKey   bstscattertable.h:77
namespace f4m_141d83250 {
// Returns its argument unchanged.
void* BSTScatterTableEntry_QKey(void* object)
{
    return object;
}
}   // namespace f4m_141d83250

// @f4 0x141d83250
// BSTSetKeyValuePolicy<NiPointer<bhkNPCollisionObjectUnlinked>,NiPointer<bhkNPCollisionObjectUnlinked> >::QKey   bstset.h:32
namespace f4m_141d83260 {
void* BSTSetKeyValuePolicy_QKey(void* value)
{
    return value;
}
}   // namespace f4m_141d83260

// @f4 0x141d83260
// BSTSetBase<BSTSetTraits<NiPointer<bhkNPCollisionObjectUnlinked>,BSTScatterTableDefaultHashPolicy,BSTScatterTableHeapAllocator> >::QSize   bstset.h:91
namespace f4m_141d83270 {
struct Obj {
    char m_pad_0x0[0xc];
    int m_a;
    int m_b;
};
int BSTSetBase_QSize(Obj* self) { return self->m_a - self->m_b; }
}   // namespace f4m_141d83270

// @f4 0x141d83270
// BSTScatterTableBase<BSTScatterTableTraits<NiPointer<bhkNPCollisionObjectUnlinked>,NiPointer<bhkNPCollisionObjectUnlinked>,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<NiPointer<bhkNPCollision   bstscattertable.h:1243
namespace f4m_141d83280 {
struct Record_141d83280
{
    unsigned int unk00;
    unsigned int unk04;
    unsigned int unk08;
};
unsigned int BSTScatterTableBase_QSizeImpl(const Record_141d83280* record)
{
    return record->unk04 - record->unk08;
}
}   // namespace f4m_141d83280

// @f4 0x141d83280
// BSTScatterTableKernel<BSTScatterTableTraits<NiPointer<bhkNPCollisionObjectUnlinked>,NiPointer<bhkNPCollisionObjectUnlinked>,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<NiPointer<bhkNPCollisi   bstscattertable.h:163
namespace f4m_141d83290 {
extern char DAT_143852cf8;

class BGSProcedureRangeExecState
{
public:
    const void* BSTScatterTableKernel_QTerminatorAddr() const;
};

const void* BGSProcedureRangeExecState::BSTScatterTableKernel_QTerminatorAddr() const
{
    return &DAT_143852cf8;
}
}   // namespace f4m_141d83290

// @f4 0x141d83290
// BSTScatterTableEntry<NiPointer<bhkNPCollisionObjectUnlinked>,NiPointer<bhkNPCollisionObjectUnlinked>,BSTSetKeyValuePolicy>::QValue   bstscattertable.h:78
namespace f4m_141d832a0 {
void* BSTScatterTableEntry_QValue(void* value)
{
    return value;
}
}   // namespace f4m_141d832a0

// @f4 0x141d832a0
// BSTSetKeyValuePolicy<NiPointer<bhkNPCollisionObjectUnlinked>,NiPointer<bhkNPCollisionObjectUnlinked> >::QValue   bstset.h:33
namespace f4m_141d832b0 {
void* BSTSetKeyValuePolicy_QValue(void* value)
{
    return value;
}
}   // namespace f4m_141d832b0

// @f4 0x141d832b0
// BSTScatterTableBase<BSTScatterTableTraits<NiPointer<bhkNPCollisionObjectUnlinked>,NiPointer<bhkNPCollisionObjectUnlinked>,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<NiPointer<bhkNPCollision   bstscattertable.h:916
namespace f4m_141d832c0 {
// Hash table grow: doubles the slot count (8 when empty), makes a new slot
// array, marks every slot empty, then re-inserts each used old slot and frees
// the old array.

extern int DAT_1438cce00;
extern char DAT_1438cc980;

void MemoryManager_UpdateInitState(void* heap, void* initState);
void* MemoryManager_Allocate(void* heap, size_t size, unsigned int alignment, bool aligned);
void MemoryManager_Deallocate(void* heap, void* memory, bool aligned);
void BSCRC32_GenerateCRC(unsigned int* hash, unsigned __int64 key, unsigned int seed);

struct Entry_FUN_141d832c0
{
    unsigned __int64 key;
    Entry_FUN_141d832c0* next;
};

struct Table_FUN_141d832c0
{
    unsigned int pad00;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int freeIndex;
    void* pad10;
    void* sentinel;
    Entry_FUN_141d832c0* entries;
};

void BSTScatterTableKernel_SetAt(Table_FUN_141d832c0* table, Entry_FUN_141d832c0* entries, unsigned int hash, Entry_FUN_141d832c0* source);

void BSTScatterTableBase_Rehash(Table_FUN_141d832c0* table)
{
    unsigned int oldCapacity = table->capacity;
    Entry_FUN_141d832c0* oldEntries = table->entries;
    unsigned int newCapacity = oldCapacity ? oldCapacity * 2 : 8;

    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    Entry_FUN_141d832c0* entries = (Entry_FUN_141d832c0*)MemoryManager_Allocate(&DAT_1438cc980, (size_t)newCapacity * sizeof(Entry_FUN_141d832c0), 0, false);
    table->capacity = newCapacity;
    table->freeCount = newCapacity;
    table->entries = entries;
    table->freeIndex = newCapacity;

    if (entries)
    {
        for (unsigned int n = newCapacity; n; --n)
        {
            entries->next = 0;
            ++entries;
        }
    }

    if (oldEntries)
    {
        Entry_FUN_141d832c0* e = oldEntries;
        while (oldCapacity)
        {
            --oldCapacity;
            if (e->next)
            {
                unsigned int hash;
                BSCRC32_GenerateCRC(&hash, e->key, 0);
                BSTScatterTableKernel_SetAt(table, table->entries, hash, e);
            }
            ++e;
        }
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, oldEntries, false);
    }
}
}   // namespace f4m_141d832c0

// @f4 0x141d833e0
// BSTScatterTableKernel<BSTScatterTableTraits<NiPointer<bhkNPCollisionObjectUnlinked>,NiPointer<bhkNPCollisionObjectUnlinked>,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<NiPointer<bhkNPCollisi   bstscattertable.h:691
namespace f4m_141d833f0 {
uintptr_t BSTScatterTableKernel_ConditionalRemoveAt(void* self, void* a, void* b, void* c, void* scratch);

uintptr_t BSTScatterTableKernel_Remove(void* self, void* a, void* b, void* c)
{
    uintptr_t scratch[1];
    return BSTScatterTableKernel_ConditionalRemoveAt(self, a, b, c, scratch);
}
}   // namespace f4m_141d833f0

// @f4 0x141d83400
// BSTSetBase<BSTSetTraits<NiPointer<bhkNPCollisionObjectUnlinked>,BSTScatterTableDefaultHashPolicy,BSTScatterTableHeapAllocator> >::RemoveElement   bstset.h:84
namespace f4m_141d83410 {
struct UnkTable_141d83410
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* unk20;
};

struct UnkOwner_141d83410
{
    uint64_t unk00;
    UnkTable_141d83410 table;
};

void BSCRC32_GenerateCRC(uint32_t* hash, uint64_t key, uint32_t seed);
void BSTScatterTableKernel_ConditionalRemoveAt(UnkTable_141d83410* table, void* entries, uint32_t hash, uint64_t* key, bool* result);

void BSTSetBase_RemoveElement(UnkOwner_141d83410* owner, uint64_t* key)
{
    UnkTable_141d83410* table = &owner->table;
    uint32_t hash;
    bool result;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    BSTScatterTableKernel_ConditionalRemoveAt(table, table->unk20, hash, key, &result);
}
}   // namespace f4m_141d83410

// @f4 0x141d83450
// BSTScatterTableBase<BSTScatterTableTraits<NiPointer<bhkNPCollisionObjectUnlinked>,NiPointer<bhkNPCollisionObjectUnlinked>,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<NiPointer<bhkNPCollision   bstscattertable.h:1159
namespace f4m_141d83460 {
void BSCRC32_GenerateCRC(uint32_t& crc, uint64_t data, uint32_t seed);    // CRC32 of a 64-bit value

inline uint32_t CalculateCRC_141d83460(uint64_t data)
{
    uint32_t crc;
    BSCRC32_GenerateCRC(crc, data, 0);
    return crc;
}

struct Entry_141d83460;

class ScatterTable_141d83460
{
public:
    void BSTScatterTableBase_RemoveImpl(const uint64_t* key);
    void BSTScatterTableKernel_ConditionalRemoveAt(Entry_141d83460* entries, uint32_t hash, const uint64_t* key, bool* removed);

    char pad00[0x20];
    Entry_141d83460* entries;   // 0x20
};

// Looks the key up (removing it) via BSTScatterTableKernel_ConditionalRemoveAt.
void ScatterTable_141d83460::BSTScatterTableBase_RemoveImpl(const uint64_t* key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(hash, *key, 0);
    bool removed;
    BSTScatterTableKernel_ConditionalRemoveAt(entries, hash, key, &removed);
}
}   // namespace f4m_141d83460

// @f4 0x141d834a0
// BSTScatterTableKernel<BSTScatterTableTraits<NiPointer<bhkNPCollisionObjectUnlinked>,NiPointer<bhkNPCollisionObjectUnlinked>,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<NiPointer<bhkNPCollisi   bstscattertable.h:370
namespace f4m_141d834b0 {
struct SetEntry
{
    uint64_t key;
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

extern void BSCRC32_GenerateCRC(uint32_t* result, uint64_t key, uint32_t seed);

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
bool BSTScatterTableKernel_SetAt(SetTable* table, SetEntry* entries, uint32_t hash, const SetEntry* value)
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
}   // namespace f4m_141d834b0

// @f4 0x141d83640
// BSTScatterTableBase<BSTScatterTableTraits<NiPointer<bhkNPCollisionObjectUnlinked>,NiPointer<bhkNPCollisionObjectUnlinked>,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<NiPointer<bhkNPCollision   bstscattertable.h:1077
namespace f4m_141d83650 {
struct HashMap_141d83650
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_2(HashMap_141d83650* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash(HashMap_141d83650* map);

void BSTScatterTableBase_SetAtImpl(HashMap_141d83650* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_2(map, map->entries, keyHash, key, value, &result))
        BSTScatterTableBase_Rehash(map);
}
}   // namespace f4m_141d83650
