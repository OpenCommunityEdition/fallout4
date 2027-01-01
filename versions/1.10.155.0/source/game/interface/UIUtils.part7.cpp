#include "f4_common.h"
#include "NiAVObject.h"
#include <stdint.h>
#include <stdlib.h>
#include <string>
#include "TESForm.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <new>
#include <type_traits>
#include <string.h>
#include "MemoryManager.h"
#include "BSFixedString.h"

// @f4 0x1412c35c0
// BSTArray<BSTSmartPointer<ActiveEffect,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>::ForEach<UpdateHPGainFunctor>   bstarray.h:676
namespace f4m_1412c35d0 {
struct ElementList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void** begin() const { return base.size == 0 ? 0 : static_cast<void**>(allocator.data); }
    void** end() const { return base.size == 0 ? 0 : static_cast<void**>(allocator.data) + base.size; }
};

int UpdateHPGainFunctor_op_call(void* context, void** element);

// Applies a check to every element of a list; stops at the first result that is not 1.
int BSTArray_ForEach_3(ElementList* list, void* context)
{
    int result = 1;
    for (void*& element : *list) {
        result = UpdateHPGainFunctor_op_call(context, &element);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_1412c35d0

// @f4 0x1412c3d10
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedStringCS,char,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedStringCS>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSF   bstscattertable.h:438
namespace f4m_1412c3d20 {
struct KeyObj_1412c3d20 { void* pData; };
extern "C" void BSFixedStringCS_ctor_2(KeyObj_1412c3d20* dst, const KeyObj_1412c3d20* src);

struct ScatterEntry_1412c3d20;
extern "C" void BSTScatterTableKernel_ConstructEntry(ScatterEntry_1412c3d20* dst, ScatterEntry_1412c3d20* next, const KeyObj_1412c3d20* key, const uint8_t* value);

struct ScatterEntry_1412c3d20 {
    KeyObj_1412c3d20 key;
    uint8_t value;
    ScatterEntry_1412c3d20* next;
    __forceinline ScatterEntry_1412c3d20(ScatterEntry_1412c3d20* nextEntry, const KeyObj_1412c3d20& newKey, const uint8_t& newValue) {
        BSFixedStringCS_ctor_2(&key, &newKey);
        value = newValue;
        next = nextEntry;
    }
};

struct ScatterTable_1412c3d20;
extern ScatterEntry_1412c3d20* BSTScatterTableKernel_GetNewEntry(ScatterTable_1412c3d20* table, ScatterEntry_1412c3d20* entries);
extern void BSCRC32_GenerateCRC(uint32_t* outHash, void* key, uint32_t seed);

struct ScatterTable_1412c3d20 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_1412c3d20* sentinel;
    bool SetAt(ScatterEntry_1412c3d20* entries, uint32_t hash, const KeyObj_1412c3d20* key, const uint8_t* value);
};

// src: PC_PDB_2019 0x1412c3d20
bool ScatterTable_1412c3d20::SetAt(ScatterEntry_1412c3d20* entries, uint32_t hash, const KeyObj_1412c3d20* key, const uint8_t* value) {
    bool result = false;
    if (entries) {
        ScatterEntry_1412c3d20* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry_1412c3d20(sentinel, *key, *value);
            --freeCount;
            result = true;
        } else {
            ScatterEntry_1412c3d20* cur = entry;
            do {
                if (cur->key.pData == key->pData) {
                    cur->value = *value;
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);
            if (!result) {
                ScatterEntry_1412c3d20* freeEntry = BSTScatterTableKernel_GetNewEntry(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC(&existingHash, entry->key.pData, 0);
                    ScatterEntry_1412c3d20* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        BSTScatterTableKernel_ConstructEntry(freeEntry, entry->next, key, value);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry_1412c3d20), entry, sizeof(ScatterEntry_1412c3d20));
                        home->next = freeEntry;
                        BSTScatterTableKernel_ConstructEntry(entry, sentinel, key, value);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_1412c3d20

// @f4 0x1412c3e80
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedStringCS,char,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedStringCS>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFix   bstscattertable.h:1058
namespace f4m_1412c3e90 {
struct ScatterTable {
    uint64_t state;
    uint64_t count;
    uint64_t capacity;
    uint64_t flags;
    void* entries;
};

void BSTScatterTableBase_Rehash(ScatterTable* table);
void BSCRC32_GenerateCRC(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt(table, table->entries, keyHash, key, value, extra)) {
        BSTScatterTableBase_Rehash(table);
    }
}
}   // namespace f4m_1412c3e90
