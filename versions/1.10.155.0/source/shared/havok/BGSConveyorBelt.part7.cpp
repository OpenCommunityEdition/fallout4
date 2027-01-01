#include "f4_common.h"
#include <typeinfo>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "TESObjectREFR.h"
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"
#include <type_traits>
#include <stdint.h>
#include <intrin.h>
#include <atomic>
#include "BSFixedString.h"
#include "BSExtraData.h"

// @f4 0x1400589e0
// IBSTCreator<InitActionI>::`scalar deleting destructor'
#pragma push_macro("IBST_CREATOR_DECLARED")
namespace f4m_1400589e0 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);

class InitActionI;
#ifndef IBST_CREATOR_DECLARED
#define IBST_CREATOR_DECLARED
template<class Product>
class IBSTCreator {
public:
    virtual ~IBSTCreator() {}
};
#endif

IBSTCreator<InitActionI>* IBSTCreator_scalar_deleting_destructor(IBSTCreator<InitActionI>* object, unsigned int flags)
{
    object->IBSTCreator<InitActionI>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_1400589e0
#pragma pop_macro("IBST_CREATOR_DECLARED")

// @f4 0x140058c40
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,IBSTCreator<InitActionI> const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTStaticHashMapBase<unsigned i   bstscattertable.h:236
namespace f4m_140058c40 {
// BSTScatterTableEntry<uint, IBSTCreator<InitActionI>*>: one slot of the hash table.
struct UintIBSTCreatorInitActionIEntry {
    uint32_t key;
    void* value;
    UintIBSTCreatorInitActionIEntry* next;
};

// BSTScatterTableKernel for keys uint and values IBSTCreator<InitActionI>*: the counts of a hash table.
struct UintIBSTCreatorInitActionIEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    UintIBSTCreatorInitActionIEntry* BSTScatterTableKernel_GetNewEntry(UintIBSTCreatorInitActionIEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
UintIBSTCreatorInitActionIEntry* UintIBSTCreatorInitActionIEntryKernel::BSTScatterTableKernel_GetNewEntry(UintIBSTCreatorInitActionIEntry* entries)
{
    UintIBSTCreatorInitActionIEntry* entry = nullptr;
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
}   // namespace f4m_140058c40

// @f4 0x140058cc0
// InitActionI::GetType   extrainitactions.h:70
namespace f4m_140058cc0 {
class InitActionI {
public:
    uint32_t InitActionI_GetType() const;
};

uint32_t InitActionI::InitActionI_GetType() const
{
    return 0;
}
}   // namespace f4m_140058cc0

// @f4 0x140058cd0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,IBSTCreator<InitActionI> const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTStaticHashMapBase<unsigned i   bstscattertable.h:217
namespace f4m_140058cd0 {
struct T58cd0 {
    char pad[4];
    uint32_t count;
};

void* BSTScatterTableKernel_HashToEntry(T58cd0* self, void* base, uint32_t arg) {
    uint64_t idx = (uint64_t)(self->count - 1) & (uint64_t)arg;
    return (char*)base + idx * 24;
}
}   // namespace f4m_140058cd0

// @f4 0x140058cf0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,IBSTCreator<InitActionI> const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTStaticHashMapBase<unsigned i   bstscattertable.h:701
namespace f4m_140058cf0 {
struct ArrayObject
{
    int32_t unk0;   
    int32_t count;  
};

void BSTScatterTableKernel_InitializeTable(ArrayObject* obj, void** data)
{
    if (!data)
        return;
    if (obj->count == 0)
        return;

    void** p = (void**)((uint8_t*)data + 0x10);
    int count = obj->count;
    while (count--)
    {
        *p = nullptr;
        p = (void**)((uint8_t*)p + 0x18);
    }
}
}   // namespace f4m_140058cf0

// @f4 0x140058e20
// InitActionI::LoadGame   extrainitactions.h:66
namespace f4m_140058e20 {
// Does nothing (an empty override or callback).
void InitActionI_LoadGame()
{
}
}   // namespace f4m_140058e20

// @f4 0x140059010
// BSTFactoryManager<unsigned int,IBSTCreator<InitActionI>,16,BSTSingletonImplicit>::RegisterFactory   bstfactory.h:100
namespace f4m_140059010 {
// BSTFactoryManager<unsigned int,IBSTCreator<InitActionI>,16,BSTSingletonImplicit>::RegisterFactory  // src: PDB 1.10.155

struct BSTFactoryManagerInitAction // src: PDB 1.10.155
{
    char header[8];
    char factories; // scatter table begins at offset 8  // src: PDB 1.10.155
};

// BSTScatterTableBase<...>::SetAtImpl  // src: PDB 1.10.155
extern void BSTScatterTableBase_SetAtImpl_2(void* aTable, const unsigned int* aKey, const void** aCreator);

char BSTFactoryManager_RegisterFactory(BSTFactoryManagerInitAction* aThis, const unsigned int* arName, const void* apFactory)
{
    BSTScatterTableBase_SetAtImpl_2(&aThis->factories, arName, &apFactory);
    return 1;
}
}   // namespace f4m_140059010

// @f4 0x140059030
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,IBSTCreator<InitActionI> const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTStaticHashMapBase<unsigned int   bstscattertable.h:916
namespace f4m_140059030 {
void BSCRC32_GenerateCRC(uint32_t& crc, uint32_t key, uint32_t seed);

struct ScatterEntry {
    uint32_t key;
    uint32_t unk04;
    void* value;
    ScatterEntry* next;
};

// Scatter table with a fixed inline buffer of 16 entries.
struct FixedScatterTable {
    uint32_t unk00;
    uint32_t capacity;
    uint32_t free;
    uint32_t good;
    ScatterEntry* sentinel;
    ScatterEntry storage[16];
    ScatterEntry* entries;

    bool BSTScatterTableKernel_SetAt_2(ScatterEntry* table, uint32_t hash, const ScatterEntry& entry);
    void BSTScatterTableBase_Rehash();
};

// Rebuilds the table in its buffer at the next capacity and re-inserts the old entries.
void FixedScatterTable::BSTScatterTableBase_Rehash()
{
    uint32_t oldCapacity = capacity;
    ScatterEntry* oldEntries = entries;
    uint32_t newCapacity = oldCapacity ? oldCapacity * 2 : 16;
    ScatterEntry* newEntries = storage;
    capacity = newCapacity;
    free = newCapacity;
    entries = newEntries;
    good = newCapacity;
    if (newEntries) {
        ScatterEntry* entry = newEntries;
        uint32_t remaining = newCapacity;
        while (remaining) {
            --remaining;
            entry->next = 0;
            ++entry;
        }
    }
    if (oldEntries) {
        ScatterEntry* entry = oldEntries;
        uint32_t remaining = oldCapacity;
        while (remaining) {
            --remaining;
            if (entry->next) {
                uint32_t hash;
                BSCRC32_GenerateCRC(hash, entry->key, 0);
                BSTScatterTableKernel_SetAt_2(entries, hash, *entry);
            }
            ++entry;
        }
    }
}
}   // namespace f4m_140059030

// @f4 0x140059330
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,IBSTCreator<InitActionI> const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTStaticHashMapBase<unsigned i   bstscattertable.h:370
namespace f4m_140059330 {
struct ScatterEntry
{
    uint32_t key;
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
extern void BSCRC32_GenerateCRC(uint32_t* result, uint32_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool BSTScatterTableKernel_SetAt_2(ScatterTable* table, ScatterEntry* entries, uint32_t hash, const ScatterEntry* source)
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
}   // namespace f4m_140059330

// @f4 0x140059480
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,IBSTCreator<InitActionI> const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTStaticHashMapBase<unsigned int   bstscattertable.h:1077
namespace f4m_140059480 {
// addr: 0x140df2ed0
// src: public symbol PC_PDB_2019 0x140df2ed0
// BSTScatterTableBase<...ActorMovementMessageMap<16>...>::SetAtImpl(aKey, aValue)

struct RawMessageHandlerElem_140df2ed0;
struct BSTScatterTableEntry_140df2ed0;
struct NoOpPreviousValueFunctor_140df2ed0 {};

class BSTScatterTableBase_140df2ed0;

// BSCRC32::GenerateCRC
extern void BSCRC32_GenerateCRC(uint32_t& result, uint32_t value, uint32_t seed);

inline uint32_t CalculateHash_140df2ed0(const uint32_t& aKey)
{
    uint32_t result;
    BSCRC32_GenerateCRC(result, aKey, 0);
    return result;
}

// BSTScatterTableKernel::SetAt, BSTScatterTableBase::Rehash
extern bool BSTScatterTableKernel_SetAt(BSTScatterTableBase_140df2ed0* self, BSTScatterTableEntry_140df2ed0* entries, uint32_t hash, const uint32_t& key, RawMessageHandlerElem_140df2ed0* const& value, NoOpPreviousValueFunctor_140df2ed0& functor);
extern void BSTScatterTableBase_Rehash(BSTScatterTableBase_140df2ed0* self);

class BSTScatterTableBase_140df2ed0 {
public:
    void BSTScatterTableBase_SetAtImpl_2(const uint32_t& aKey, RawMessageHandlerElem_140df2ed0* const& aValue);

    char pad000[0x198];
    BSTScatterTableEntry_140df2ed0* entries;
};

void BSTScatterTableBase_140df2ed0::BSTScatterTableBase_SetAtImpl_2(const uint32_t& aKey, RawMessageHandlerElem_140df2ed0* const& aValue)
{
    const uint32_t hash = CalculateHash_140df2ed0(aKey);
    NoOpPreviousValueFunctor_140df2ed0 functor;
    while (!BSTScatterTableKernel_SetAt(this, entries, hash, aKey, aValue, functor)) {
        BSTScatterTableBase_Rehash(this);
    }
}
}   // namespace f4m_140059480
