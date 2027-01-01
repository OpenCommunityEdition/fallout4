#include "f4_common.h"
#include <stdio.h>
#include <stdarg.h>
#include <string.h>
#include <stdint.h>
#include <intrin.h>
#include "BSTArray.h"
#include "BSIntrusiveRefCounted.h"
#include <memory>
#include "BSSpinLock.h"
#include <new>
#include "MemoryManager.h"

// @f4 0x14134d6a0
// BSTArray<TESQuestStageItem *,BSTArrayHeapAllocator>::ForEach<<lambda_9e2af23db2933c55cf8e6bebb29c49af> >   bstarray.h:712
namespace f4m_14134d6b0 {
struct Item;
struct Context;

uint32_t lambda_9e2af23d_op_call(Context* context, Item* item);

// The engine array as the shared header lays it out: allocator (data, capacity), then the count.
struct ItemArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    Item** begin() const { return base.size == 0 ? 0 : static_cast<Item**>(allocator.data); }
    Item** end() const { return base.size == 0 ? 0 : static_cast<Item**>(allocator.data) + base.size; }
};

// Calls a function on each element until one returns something other than 1.
uint32_t BSTArray_ForEach_2(ItemArray* items, Context* context)
{
    Item** it = items->begin();
    Item** end = items->end();
    uint32_t result = 1;
    while (it != end) {
        result = lambda_9e2af23d_op_call(context, *it);
        if (result != 1)
            break;
        ++it;
    }
    return result;
}
}   // namespace f4m_14134d6b0

// @f4 0x14134e4f0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BSTSmartPointer<GameScript::QuestMgrInternal::WaitingOnProcessEventScripts,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BS   bstscattertable.h:438
namespace f4m_14134e500 {
struct RefObj_14134e500 {
    volatile long refCount;
    uint32_t unk04;
    uint64_t member08;
};

extern "C" {
extern uint32_t DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
void MemoryManager_UpdateInitState(MemoryManager* mm, uint32_t* state);
void BSTArray_dtor(uint64_t* m);
}

struct SmartPtr_14134e500 {
    RefObj_14134e500* ptr;

    __forceinline SmartPtr_14134e500& operator=(const SmartPtr_14134e500& other) {
        RefObj_14134e500* old = ptr;
        RefObj_14134e500* p = other.ptr;
        if (p != old) {
            if (p) {
                _InterlockedIncrement(&p->refCount);
            }
            ptr = p;
            if (old && _InterlockedDecrement(&old->refCount) == 0) {
                BSTArray_dtor(&old->member08);
                if (DAT_1438cce00 != 2) {
                    MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
                }
                DAT_1438cc980.Deallocate(old, false);
            }
        }
        return *this;
    }

    SmartPtr_14134e500(const SmartPtr_14134e500& other) : ptr(other.ptr) {
        if (other.ptr) {
            _InterlockedIncrement(&other.ptr->refCount);
        }
    }
};

struct ScatterEntry_14134e500 {
    uint32_t key;
    SmartPtr_14134e500 value;
    ScatterEntry_14134e500* next;

    ScatterEntry_14134e500(const uint32_t& newKey, const SmartPtr_14134e500& newValue, ScatterEntry_14134e500* nextEntry)
        : key(newKey), value(newValue), next(nextEntry) {}
};

struct ScatterTable_14134e500;
extern ScatterEntry_14134e500* BSTScatterTableKernel_GetNewEntry(ScatterTable_14134e500* table, ScatterEntry_14134e500* entries);
extern void BSCRC32_GenerateCRC(uint32_t* outHash, uint32_t key, uint32_t seed);

struct ScatterTable_14134e500 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_14134e500* sentinel;

    bool SetAt(ScatterEntry_14134e500* entries, uint32_t hash, const uint32_t* key, const SmartPtr_14134e500* value);
};

// src: PC_PDB_2019 0x14134e500
bool ScatterTable_14134e500::SetAt(ScatterEntry_14134e500* entries, uint32_t hash, const uint32_t* key, const SmartPtr_14134e500* value) {
    bool result = false;
    if (entries) {
        ScatterEntry_14134e500* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry_14134e500(*key, *value, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterEntry_14134e500* cur = entry;
            do {
                if (cur->key == *key) {
                    cur->value = *value;
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);

            if (!result) {
                ScatterEntry_14134e500* freeEntry = BSTScatterTableKernel_GetNewEntry(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC(&existingHash, entry->key, 0);
                    ScatterEntry_14134e500* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        new (freeEntry) ScatterEntry_14134e500(*key, *value, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry_14134e500), entry, sizeof(ScatterEntry_14134e500));
                        home->next = freeEntry;
                        new (entry) ScatterEntry_14134e500(*key, *value, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_14134e500

// @f4 0x14134e9f0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BSTSmartPointer<GameScript::QuestMgrInternal::WaitingOnQuestStartScripts,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTS   bstscattertable.h:438
namespace f4m_14134ea00 {
struct RefObj_14134ea00 {
    volatile long refCount;
    uint32_t unk04;
    uint64_t member08;
};

extern "C" {
extern uint32_t DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
void MemoryManager_UpdateInitState(MemoryManager* mm, uint32_t* state);
void BSTArray_dtor(uint64_t* m);
}

struct SmartPtr_14134ea00 {
    RefObj_14134ea00* ptr;

    __forceinline SmartPtr_14134ea00& operator=(const SmartPtr_14134ea00& other) {
        RefObj_14134ea00* old = ptr;
        RefObj_14134ea00* p = other.ptr;
        if (p != old) {
            if (p) {
                _InterlockedIncrement(&p->refCount);
            }
            ptr = p;
            if (old && _InterlockedDecrement(&old->refCount) == 0) {
                BSTArray_dtor(&old->member08);
                if (DAT_1438cce00 != 2) {
                    MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
                }
                DAT_1438cc980.Deallocate(old, false);
            }
        }
        return *this;
    }

    SmartPtr_14134ea00(const SmartPtr_14134ea00& other) : ptr(other.ptr) {
        if (other.ptr) {
            _InterlockedIncrement(&other.ptr->refCount);
        }
    }
};

struct ScatterEntry_14134ea00 {
    uint32_t key;
    SmartPtr_14134ea00 value;
    ScatterEntry_14134ea00* next;

    ScatterEntry_14134ea00(const uint32_t& newKey, const SmartPtr_14134ea00& newValue, ScatterEntry_14134ea00* nextEntry)
        : key(newKey), value(newValue), next(nextEntry) {}
};

struct ScatterTable_14134ea00;
extern ScatterEntry_14134ea00* BSTScatterTableKernel_GetNewEntry_2(ScatterTable_14134ea00* table, ScatterEntry_14134ea00* entries);
extern void BSCRC32_GenerateCRC(uint32_t* outHash, uint32_t key, uint32_t seed);

struct ScatterTable_14134ea00 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_14134ea00* sentinel;

    bool SetAt(ScatterEntry_14134ea00* entries, uint32_t hash, const uint32_t* key, const SmartPtr_14134ea00* value);
};

// src: PC_PDB_2019 0x14134ea00
bool ScatterTable_14134ea00::SetAt(ScatterEntry_14134ea00* entries, uint32_t hash, const uint32_t* key, const SmartPtr_14134ea00* value) {
    bool result = false;
    if (entries) {
        ScatterEntry_14134ea00* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry_14134ea00(*key, *value, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterEntry_14134ea00* cur = entry;
            do {
                if (cur->key == *key) {
                    cur->value = *value;
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);

            if (!result) {
                ScatterEntry_14134ea00* freeEntry = BSTScatterTableKernel_GetNewEntry_2(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC(&existingHash, entry->key, 0);
                    ScatterEntry_14134ea00* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        new (freeEntry) ScatterEntry_14134ea00(*key, *value, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry_14134ea00), entry, sizeof(ScatterEntry_14134ea00));
                        home->next = freeEntry;
                        new (entry) ScatterEntry_14134ea00(*key, *value, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_14134ea00
