#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <intrin.h>
#include <string.h>
#include "BSTArray.h"
#include <stdint.h>
#include <windows.h>
#include "BSPointerHandle.h"
#include "MemoryManager.h"
#include "TESObjectREFR.h"
#include <memory>
#include <new>
#include "NiRefObject.h"
#include "BSUntypedPointerHandle_21_5.h"
#include "BSSpinLock.h"
#include "Setting.h"
#include <type_traits>
#include <atomic>
#include "BSSimpleList.h"

// @f4 0x1403e5a40
// BSTScatterTableKernel<BSTScatterTableTraits<BSTTuple<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,unsigned int>,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashP   bstscattertable.h:342
namespace f4m_1403e5a50 {
// One bucket-chain entry: key (handle bits + tag), value, and the next entry.
// src: PDB 1.10.155
struct ScatterEntry
{
    unsigned int handleBits; // Key.First.iBits
    unsigned int keyTag;     // Key.Second
    unsigned int value;      // Value
    unsigned int reserved;   // aligns next to its natural boundary
    ScatterEntry* next;      // pNext
};

// Per-table kernel state. src: PDB 1.10.155
struct ScatterKernel
{
    unsigned int reserved0;
    unsigned int uiSize; // number of buckets, a power of two
    unsigned int reserved1;
    unsigned int reserved2;
    ScatterEntry* terminator; // pTerminator
};

// Finds a key in a scatter-table bucket chain and returns its value.
bool BSTScatterTableKernel_GetAt(ScatterKernel* table, const ScatterEntry* buckets,
                   unsigned int hashValue, const ScatterEntry* key,
                   unsigned int* outValue)
{
    const ScatterEntry* found = nullptr;
    if (buckets != nullptr)
    {
        const ScatterEntry* entry =
            &buckets[hashValue & (table->uiSize - 1)];
        if (entry != nullptr && entry->next != nullptr)
        {
            while (entry->handleBits != key->handleBits ||
                   entry->keyTag != key->keyTag)
            {
                entry = entry->next;
                if (entry == nullptr || entry == table->terminator)
                    goto finish;
            }
            found = entry;
        }
    }
finish:
    bool result = found != nullptr;
    if (result)
        *outValue = found->value;
    return result;
}
}   // namespace f4m_1403e5a50

// @f4 0x1403e5c90
// BSTScatterTableBase<BSTScatterTableTraits<BSTTuple<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,unsigned int>,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPol   bstscattertable.h:962
#pragma push_macro("SCATTER_TABLE_COUNTS_DECLARED")
namespace f4m_1403e5ca0 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);

#ifndef SCATTER_TABLE_COUNTS_DECLARED
#define SCATTER_TABLE_COUNTS_DECLARED
struct ScatterTableCounts {
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeOffset;
};
#endif

void BSTScatterTableBase_KillTable(unsigned char* table, void (*destroy)(void* key, void* value), bool releaseStorage)
{
    ScatterTableCounts& counts = *reinterpret_cast<ScatterTableCounts*>(table + 4);
    unsigned char*& entries = *reinterpret_cast<unsigned char**>(table + 32);
    if (entries) {
        unsigned char* entry = entries;
        for (uint32_t remaining = counts.capacity; remaining--; entry += 24) {
            void*& next = *reinterpret_cast<void**>(entry + 16);
            if (next) {
                destroy(entry, entry + 8);
                next = nullptr;
            }
        }
        if (releaseStorage) {
            unsigned char* storage = entries;
            if (DAT_1438cce00 != 2) {
                MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
            }
            MemoryManager_Deallocate(DAT_1438cc980, storage, false);
            counts.capacity = 0;
            entries = nullptr;
        }
    } else {
        counts.capacity = 0;
    }
    counts.freeCount = counts.capacity;
    counts.freeOffset = counts.capacity;
}
}   // namespace f4m_1403e5ca0
#pragma pop_macro("SCATTER_TABLE_COUNTS_DECLARED")

// @f4 0x1403e60a0
// BSTScatterTableKernel<BSTScatterTableTraits<BSMultiBoundNode *,BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSMultiBoun   bstscattertable.h:438
namespace f4m_1403e60b0 {
namespace BSCRC32 {
void GenerateCRC(unsigned int& arCRC, unsigned __int64 auiKey, unsigned int auiSeed);
}

struct BSMultiBoundNode;

struct PtrHandle { unsigned int uiBits; PtrHandle& operator=(const PtrHandle& arOther) { uiBits = arOther.uiBits; return *this; } };
struct HandleEntry {
    BSMultiBoundNode* key;
    PtrHandle value;
    HandleEntry* next;
};

struct NoOpFunctor {};

class HandleKernel {
public:
    char pad00[4];
    unsigned int uiCapacity;
    unsigned int uiFreeCount;
    unsigned int uiFreeIndex;
    HandleEntry* pSentinel;

    HandleEntry* BSTScatterTableKernel_GetNewEntry_2(HandleEntry* apEntries);
    bool BSTScatterTableKernel_SetAt_2(HandleEntry* apTable, unsigned int auiHashValue, BSMultiBoundNode* const& aKey, const PtrHandle& aValue, NoOpFunctor& arFunctor);
};

// src: PC_PDB_2019 0x1403e60b0
bool HandleKernel::BSTScatterTableKernel_SetAt_2(HandleEntry* apTable, unsigned int auiHashValue, BSMultiBoundNode* const& aKey, const PtrHandle& aValue, NoOpFunctor&)
{
    bool bResult = false;
    if (apTable) {
        HandleEntry* pEntry = &apTable[auiHashValue & (uiCapacity - 1)];
        if (!pEntry->next) {
            HandleEntry* pSent = pSentinel;
            pEntry->key = aKey;
            pEntry->value = aValue;
            pEntry->next = pSent;
            --uiFreeCount;
            bResult = true;
        } else {
            HandleEntry* pIter = pEntry;
            bool bFound = false;
            do {
                if (pIter->key == aKey) {
                    pIter->value = aValue;
                    bFound = true;
                    break;
                }
                pIter = pIter->next;
            } while (pIter != pSentinel);
            if (bFound) {
                bResult = true;
            } else {
                HandleEntry* pFree = BSTScatterTableKernel_GetNewEntry_2(apTable);
                if (pFree) {
                    unsigned int uiHash;
                    BSCRC32::GenerateCRC(uiHash, reinterpret_cast<unsigned __int64>(pEntry->key), 0);
                    HandleEntry* pHome = &apTable[uiHash & (uiCapacity - 1)];
                    if (pEntry == pHome) {
                        HandleEntry* pNext = pEntry->next;
                        pFree->key = aKey;
                        pFree->value = aValue;
                        pFree->next = pNext;
                        pEntry->next = pFree;
                    } else {
                        HandleEntry* pPrev = pHome;
                        while (pPrev->next != pEntry)
                            pPrev = pPrev->next;
                        memcpy_s(pFree, sizeof(HandleEntry), pEntry, sizeof(HandleEntry));
                        pPrev->next = pFree;
                        HandleEntry* pSent = pSentinel;
                        pEntry->key = aKey;
                        pEntry->value = aValue;
                        pEntry->next = pSent;
                    }
                    bResult = true;
                }
            }
        }
    }
    return bResult;
}
}   // namespace f4m_1403e60b0

// @f4 0x1403e6210
// BSTScatterTableKernel<BSTScatterTableTraits<TESObjectREFR *,TESObjectREFR *,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<TESObjectREFR *>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<TES   bstscattertable.h:438
namespace f4m_1403e6220 {
struct ScatterEntry_1403e6220 {
    uint64_t key;
    ScatterEntry_1403e6220* next;

    ScatterEntry_1403e6220(const uint64_t& newKey, ScatterEntry_1403e6220* nextEntry)
        : key(newKey), next(nextEntry) {}
};

struct ScatterTable_1403e6220;
extern ScatterEntry_1403e6220* BSTScatterTableKernel_GetNewEntry_3(ScatterTable_1403e6220* table, ScatterEntry_1403e6220* entries);
extern void BSCRC32_GenerateCRC(uint32_t* outHash, uint64_t key, uint32_t seed);

struct ScatterTable_1403e6220 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_1403e6220* sentinel;

    bool SetAt(ScatterEntry_1403e6220* entries, uint32_t hash, const uint64_t* key, const uint64_t* unusedVal);
};

// src: PC_PDB_2019 0x1403e6220
bool ScatterTable_1403e6220::SetAt(ScatterEntry_1403e6220* entries, uint32_t hash, const uint64_t* key, const uint64_t* unusedVal) {
    bool result = false;
    if (entries) {
        ScatterEntry_1403e6220* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry_1403e6220(*key, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterEntry_1403e6220* cur = entry;
            do {
                if (cur->key == *key) {
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);
            if (!result) {
                ScatterEntry_1403e6220* freeEntry = BSTScatterTableKernel_GetNewEntry_3(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC(&existingHash, entry->key, 0);
                    ScatterEntry_1403e6220* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        new (freeEntry) ScatterEntry_1403e6220(*key, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry_1403e6220), entry, sizeof(ScatterEntry_1403e6220));
                        home->next = freeEntry;
                        new (entry) ScatterEntry_1403e6220(*key, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_1403e6220

// @f4 0x1403e6340
// BSTScatterTableKernel<BSTScatterTableTraits<BSTTuple<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,unsigned int>,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashP   bstscattertable.h:438
namespace f4m_1403e6350 {
namespace BSCRC32 {
void GenerateCRC(unsigned int& arCRC, unsigned __int64 auiKey, unsigned int auiSeed);
}

struct HandleKey {
    unsigned int uiHandle;
    unsigned int uiIndex;
    bool operator==(const HandleKey& arOther) const { return uiHandle == arOther.uiHandle && uiIndex == arOther.uiIndex; }
    HandleKey& operator=(const HandleKey& arOther) { uiHandle = arOther.uiHandle; uiIndex = arOther.uiIndex; return *this; }
};
struct HandleEntry {
    HandleKey key;
    unsigned int value;
    HandleEntry* next;
};
struct NoOpFunctor {};

class HandleKernel {
public:
    char pad00[4];
    unsigned int uiCapacity;
    unsigned int uiFreeCount;
    unsigned int uiFreeIndex;
    HandleEntry* pSentinel;

    HandleEntry* BSTScatterTableKernel_GetNewEntry(HandleEntry* apEntries);
    bool BSTScatterTableKernel_SetAt_3(HandleEntry* apTable, unsigned int auiHashValue, const HandleKey& aKey, const unsigned int& aValue, NoOpFunctor& arFunctor);
};

// src: PC_PDB_2019 0x1403e6350
bool HandleKernel::BSTScatterTableKernel_SetAt_3(HandleEntry* apTable, unsigned int auiHashValue, const HandleKey& aKey, const unsigned int& aValue, NoOpFunctor&)
{
    bool bResult = false;
    if (apTable) {
        HandleEntry* pEntry = &apTable[auiHashValue & (uiCapacity - 1)];
        if (!pEntry->next) {
            HandleEntry* pSent = pSentinel;
            pEntry->key = aKey;
            pEntry->value = aValue;
            pEntry->next = pSent;
            --uiFreeCount;
            bResult = true;
        } else {
            HandleEntry* pIter = pEntry;
            bool bFound = false;
            do {
                if (pIter->key == aKey) {
                    pIter->value = aValue;
                    bFound = true;
                    break;
                }
                pIter = pIter->next;
            } while (pIter != pSentinel);
            if (bFound) {
                bResult = true;
            } else {
                HandleEntry* pFree = BSTScatterTableKernel_GetNewEntry(apTable);
                if (pFree) {
                    unsigned int uiHash;
                    BSCRC32::GenerateCRC(uiHash, *reinterpret_cast<const unsigned __int64*>(&pEntry->key), 0);
                    HandleEntry* pHome = &apTable[uiHash & (uiCapacity - 1)];
                    if (pEntry == pHome) {
                        HandleEntry* pNext = pEntry->next;
                        pFree->key = aKey;
                        pFree->value = aValue;
                        pFree->next = pNext;
                        pEntry->next = pFree;
                    } else {
                        HandleEntry* pPrev = pHome;
                        while (pPrev->next != pEntry)
                            pPrev = pPrev->next;
                        memcpy_s(pFree, sizeof(HandleEntry), pEntry, sizeof(HandleEntry));
                        pPrev->next = pFree;
                        HandleEntry* pSent = pSentinel;
                        pEntry->key = aKey;
                        pEntry->value = aValue;
                        pEntry->next = pSent;
                    }
                    bResult = true;
                }
            }
        }
    }
    return bResult;
}
}   // namespace f4m_1403e6350

// @f4 0x1403e64d0
// BSTScatterTableKernel<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,NiNode *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSPointerHandle<TESOb   bstscattertable.h:438
namespace f4m_1403e64e0 {
struct ScatterEntry_1403e64e0 {
    uint32_t key;
    uint64_t value;
    ScatterEntry_1403e64e0* next;

    ScatterEntry_1403e64e0(const uint32_t& newKey, const uint64_t& newValue, ScatterEntry_1403e64e0* nextEntry)
        : key(newKey), value(newValue), next(nextEntry) {}
};

struct ScatterTable_1403e64e0;
extern ScatterEntry_1403e64e0* BSTScatterTableKernel_GetNewEntry_4(ScatterTable_1403e64e0* table, ScatterEntry_1403e64e0* entries);
extern void BSCRC32_GenerateCRC_2(uint32_t* outHash, uint32_t key, uint32_t seed);

struct ScatterTable_1403e64e0 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_1403e64e0* sentinel;

    // src: reasoned name (insert key-value entry into scatter table without growing)
    bool InsertEntry(ScatterEntry_1403e64e0* entries, uint32_t hash, const uint32_t* key, const uint64_t* value);
};

bool ScatterTable_1403e64e0::InsertEntry(ScatterEntry_1403e64e0* entries, uint32_t hash, const uint32_t* key, const uint64_t* value) {
    bool result = false;
    if (entries) {
        ScatterEntry_1403e64e0* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry_1403e64e0(*key, *value, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterEntry_1403e64e0* cur = entry;
            do {
                if (cur->key == *key) {
                    cur->value = *value;
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);

            if (!result) {
                ScatterEntry_1403e64e0* freeEntry = BSTScatterTableKernel_GetNewEntry_4(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC_2(&existingHash, entry->key, 0);
                    ScatterEntry_1403e64e0* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        new (freeEntry) ScatterEntry_1403e64e0(*key, *value, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry_1403e64e0), entry, sizeof(ScatterEntry_1403e64e0));
                        home->next = freeEntry;
                        new (entry) ScatterEntry_1403e64e0(*key, *value, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_1403e64e0

// @f4 0x1403e6640
// BSTScatterTableKernel<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,TESForm *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSPointerHandle<TESO   bstscattertable.h:438
namespace f4m_1403e6650 {
struct ScatterEntry_1403e6650 {
    uint32_t key;
    uint64_t value;
    ScatterEntry_1403e6650* next;

    ScatterEntry_1403e6650(const uint32_t& newKey, const uint64_t& newValue, ScatterEntry_1403e6650* nextEntry)
        : key(newKey), value(newValue), next(nextEntry) {}
};

struct ScatterTable_1403e6650;
extern ScatterEntry_1403e6650* BSTScatterTableKernel_GetNewEntry_5(ScatterTable_1403e6650* table, ScatterEntry_1403e6650* entries);
extern void BSCRC32_GenerateCRC_2(uint32_t* outHash, uint32_t key, uint32_t seed);

struct ScatterTable_1403e6650 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_1403e6650* sentinel;

    // src: reasoned name (insert key-value entry into scatter table without growing)
    bool BSTScatterTableKernel_SetAt_4(ScatterEntry_1403e6650* entries, uint32_t hash, const uint32_t* key, const uint64_t* value);
};

bool ScatterTable_1403e6650::BSTScatterTableKernel_SetAt_4(ScatterEntry_1403e6650* entries, uint32_t hash, const uint32_t* key, const uint64_t* value) {
    bool result = false;
    if (entries) {
        ScatterEntry_1403e6650* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry_1403e6650(*key, *value, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterEntry_1403e6650* cur = entry;
            do {
                if (cur->key == *key) {
                    cur->value = *value;
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);

            if (!result) {
                ScatterEntry_1403e6650* freeEntry = BSTScatterTableKernel_GetNewEntry_5(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC_2(&existingHash, entry->key, 0);
                    ScatterEntry_1403e6650* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        new (freeEntry) ScatterEntry_1403e6650(*key, *value, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry_1403e6650), entry, sizeof(ScatterEntry_1403e6650));
                        home->next = freeEntry;
                        new (entry) ScatterEntry_1403e6650(*key, *value, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_1403e6650

// @f4 0x1403e67b0
// BSTScatterTableKernel<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,NiPointer<BSMultiBoundNode>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BS   bstscattertable.h:438
namespace f4m_1403e67c0 {
struct NiRefObj_1403e67c0 {
    virtual ~NiRefObj_1403e67c0();
    virtual void DeleteThis();
    volatile long refCount;
};

struct NiPtr_1403e67c0 {
    NiRefObj_1403e67c0* ptr;

    __forceinline NiPtr_1403e67c0& operator=(const NiPtr_1403e67c0& other) {
        NiRefObj_1403e67c0* old = ptr;
        NiRefObj_1403e67c0* p = other.ptr;
        if (old != p) {
            if (p) {
                _InterlockedIncrement(&p->refCount);
            }
            ptr = p;
            if (old && _InterlockedDecrement(&old->refCount) == 0) {
                old->DeleteThis();
            }
        }
        return *this;
    }

    NiPtr_1403e67c0(const NiPtr_1403e67c0& other) : ptr(other.ptr) {
        NiRefObj_1403e67c0* p = other.ptr;
        if (p) {
            _InterlockedIncrement(&p->refCount);
        }
        ptr = p;
    }
};

struct ScatterEntry_1403e67c0 {
    uint32_t key;
    NiPtr_1403e67c0 value;
    ScatterEntry_1403e67c0* next;

    ScatterEntry_1403e67c0(const uint32_t& newKey, const NiPtr_1403e67c0& newValue, ScatterEntry_1403e67c0* nextEntry)
        : key(newKey), value(newValue), next(nextEntry) {}
};

struct ScatterTable_1403e67c0;
extern ScatterEntry_1403e67c0* BSTScatterTableKernel_GetNewEntry_6(ScatterTable_1403e67c0* table, ScatterEntry_1403e67c0* entries);
extern void BSCRC32_GenerateCRC_2(uint32_t* outHash, uint32_t key, uint32_t seed);

struct ScatterTable_1403e67c0 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_1403e67c0* sentinel;

    bool SetAt(ScatterEntry_1403e67c0* entries, uint32_t hash, const uint32_t* key, const NiPtr_1403e67c0* value);
};

// src: PC_PDB_2019 0x1403e67c0
bool ScatterTable_1403e67c0::SetAt(ScatterEntry_1403e67c0* entries, uint32_t hash, const uint32_t* key, const NiPtr_1403e67c0* value) {
    bool result = false;
    if (entries) {
        ScatterEntry_1403e67c0* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry_1403e67c0(*key, *value, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterEntry_1403e67c0* cur = entry;
            do {
                if (cur->key == *key) {
                    cur->value = *value;
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);

            if (!result) {
                ScatterEntry_1403e67c0* freeEntry = BSTScatterTableKernel_GetNewEntry_6(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC_2(&existingHash, entry->key, 0);
                    ScatterEntry_1403e67c0* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        new (freeEntry) ScatterEntry_1403e67c0(*key, *value, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry_1403e67c0), entry, sizeof(ScatterEntry_1403e67c0));
                        home->next = freeEntry;
                        new (entry) ScatterEntry_1403e67c0(*key, *value, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_1403e67c0

// @f4 0x1403e6980
// BSTScatterTableBase<BSTScatterTableTraits<BSMultiBoundNode *,BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSMultiBoundN   bstscattertable.h:1058
namespace f4m_1403e6990 {
struct ScatterTable {
    uint64_t state;
    uint64_t count;
    uint64_t capacity;
    uint64_t flags;
    void* entries;
};

void BSTScatterTableBase_Rehash_3(ScatterTable* table);
void BSCRC32_GenerateCRC(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt_2(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_2(table, table->entries, keyHash, key, value, extra)) {
        BSTScatterTableBase_Rehash_3(table);
    }
}
}   // namespace f4m_1403e6990

// @f4 0x1403e6a10
// BSTScatterTableBase<BSTScatterTableTraits<TESObjectREFR *,TESObjectREFR *,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<TESObjectREFR *>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESOb   bstscattertable.h:1058
namespace f4m_1403e6a20 {
struct Entry
{
    const void* key;
    Entry* next;
};

struct PointerTable
{
    uint32_t state;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeHint;
    Entry* chainEnd;
    void* allocator;
    Entry* entries;
};

struct KeyPolicy;
struct InsertPolicy;

void BSCRC32_GenerateCRC(uint32_t* hash, const void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_5(PointerTable* table, Entry* entries, uint32_t hash,
                   const void* const* key, const KeyPolicy* keyPolicy,
                   const InsertPolicy* insertPolicy);
void BSTScatterTableBase_Rehash_4(PointerTable* table);

void BSTScatterTableBase_SetAtImpl_2(PointerTable* table, const void* const* key,
                   const KeyPolicy* keyPolicy, const InsertPolicy* insertPolicy)
{
    uint32_t computedHash;
    BSCRC32_GenerateCRC(&computedHash, *key, 0);
    const uint32_t hash = computedHash;
    while (!BSTScatterTableKernel_SetAt_5(table, table->entries, hash, key, keyPolicy, insertPolicy))
        BSTScatterTableBase_Rehash_4(table);
}
}   // namespace f4m_1403e6a20

// @f4 0x1403e6aa0
// BSTScatterTableBase<BSTScatterTableTraits<BSTTuple<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,unsigned int>,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPol   bstscattertable.h:1058
namespace f4m_1403e6ab0 {
struct ScatterTable {
    uint64_t state;
    uint64_t count;
    uint64_t capacity;
    uint64_t flags;
    void* entries;
};

void BSTScatterTableBase_Rehash(ScatterTable* table);
void BSCRC32_GenerateCRC(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt_3(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl_3(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_3(table, table->entries, keyHash, key, value, extra)) {
        BSTScatterTableBase_Rehash(table);
    }
}
}   // namespace f4m_1403e6ab0

// @f4 0x1403e6b30
// BSTScatterTableBase<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,NiNode *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSPointerHandle<TESObje   bstscattertable.h:1058
namespace f4m_1403e6b40 {
struct Key {
    uint32_t value;
};

struct Object {
    char field_00[0x20];
    void* field_20;
};

void BSCRC32_GenerateCRC_2(Key* key, uint32_t id, uint32_t flag);
bool BSTScatterTableKernel_SetAt_6(Object* object, void* first, uint32_t key, uint32_t* id, void* arg, void* extra);
void BSTScatterTableBase_Rehash_5(Object* object);

// Retries an operation until it succeeds.
void BSTScatterTableBase_SetAtImpl_4(Object* object, uint32_t* id, void* arg, void* extra)
{
    Key key;
    BSCRC32_GenerateCRC_2(&key, *id, 0);
    uint32_t value = key.value;
    while (!BSTScatterTableKernel_SetAt_6(object, object->field_20, value, id, arg, extra))
        BSTScatterTableBase_Rehash_5(object);
}
}   // namespace f4m_1403e6b40

// @f4 0x1403e6bc0
// BSTScatterTableBase<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,TESForm *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSPointerHandle<TESObj   bstscattertable.h:1058
namespace f4m_1403e6bd0 {
struct Key {
    uint32_t value;
};

struct Object {
    char field_00[0x20];
    void* field_20;
};

void BSCRC32_GenerateCRC_2(Key* key, uint32_t id, uint32_t flag);
bool BSTScatterTableKernel_SetAt_4(Object* object, void* first, uint32_t key, uint32_t* id, void* arg, void* extra);
void BSTScatterTableBase_Rehash_6(Object* object);

// Retries an operation until it succeeds.
void BSTScatterTableBase_SetAtImpl_5(Object* object, uint32_t* id, void* arg, void* extra)
{
    Key key;
    BSCRC32_GenerateCRC_2(&key, *id, 0);
    uint32_t value = key.value;
    while (!BSTScatterTableKernel_SetAt_4(object, object->field_20, value, id, arg, extra))
        BSTScatterTableBase_Rehash_6(object);
}
}   // namespace f4m_1403e6bd0

// @f4 0x1403e6c50
// BSTScatterTableBase<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,NiPointer<BSMultiBoundNode>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSPo   bstscattertable.h:1058
namespace f4m_1403e6c60 {
struct Key {
    uint32_t value;
};

struct Object {
    char field_00[0x20];
    void* field_20;
};

void BSCRC32_GenerateCRC_2(Key* key, uint32_t id, uint32_t flag);
bool BSTScatterTableKernel_SetAt_7(Object* object, void* first, uint32_t key, uint32_t* id, void* arg, void* extra);
void BSTScatterTableBase_Rehash_7(Object* object);

// Retries an operation until it succeeds.
void BSTScatterTableBase_SetAtImpl_6(Object* object, uint32_t* id, void* arg, void* extra)
{
    Key key;
    BSCRC32_GenerateCRC_2(&key, *id, 0);
    uint32_t value = key.value;
    while (!BSTScatterTableKernel_SetAt_7(object, object->field_20, value, id, arg, extra))
        BSTScatterTableBase_Rehash_7(object);
}
}   // namespace f4m_1403e6c60

// @f4 0x1403e7b40
// BSTScatterTableEntry<BSTTuple<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,unsigned int>,unsigned int,BSTScatterTableDefaultKVStorage>::`scalar deleting destructor'
namespace f4m_1403e7b50 {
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
}   // namespace f4m_1403e7b50

// @f4 0x1403e80a0
// BSSimpleList<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> > >::AddTail   bssimplelist.inl:237
namespace f4m_1403e80b0 {
extern unsigned char DAT_1438cc980[];
extern unsigned DAT_1438cce00;

extern "C" void MemoryManager_UpdateInitState(void* cbuffer, unsigned* fence);
extern "C" void* MemoryManager_Allocate(void* cbuffer, size_t size, unsigned alignment, bool aligned);

struct TESObjectREFR;

template <unsigned N, unsigned M>
struct BSUntypedPointerHandle
{
    unsigned value;
};

template <class T, class H>
struct BSPointerHandle
{
    H handle;
};

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > RefHandle;
typedef BSSimpleList<RefHandle> RefList;
typedef RefList* (*RefAllocFn)(const RefHandle*, void*);

static inline RefList* InitRefListNode(RefList* node, const RefHandle& item)
{
    RefList** nodeNext = &node->m_pkNext;
    node->m_item = item;
    *nodeNext = nullptr;
    return node;
}

// src: PC_PDB_2019 0x1403e80b0
void BSSimpleList_AddTail(RefList* self, const RefHandle& item, RefAllocFn apAllocateFn, void* apArg)
{
    if (item.handle.value != 0)
    {
        RefList* last = self;
        RefList** next = &self->m_pkNext;
        if (*next)
        {
            do
            {
                last = *next;
                next = &last->m_pkNext;
            } while (*next);
        }

        if (last->m_item.handle.value != 0)
        {
            if (apAllocateFn)
            {
                RefHandle copy = item;
                last->m_pkNext = apAllocateFn(&copy, apArg);
            }
            else
            {
                if (DAT_1438cce00 != 2)
                    MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
                RefList* node = (RefList*)MemoryManager_Allocate(DAT_1438cc980, 0x10, 0, false);
                last->m_pkNext = node ? InitRefListNode(node, item) : node;
            }
        }
        else
            last->m_item = item;
    }
}
}   // namespace f4m_1403e80b0

// @f4 0x1403e8ad0
// BSTScatterTableKernel<BSTScatterTableTraits<BSTTuple<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,unsigned int>,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashP   bstscattertable.h:301
namespace f4m_1403e8ae0 {
// One bucket-chain entry: key (handle bits + tag), value, and the next entry.
// src: PDB 1.10.155
struct ScatterEntry
{
    unsigned int first;      // key first (handle bits)
    unsigned int second;     // key second (tag)
    unsigned int value;      // stored value
    unsigned int reserved;   // aligns next to its natural boundary
    ScatterEntry* next;      // +0x10
};

struct ScatterKey
{
    unsigned int first;
    unsigned int second;
};

// Per-table kernel state: bucket count at +4, chain terminator at +0x10.
// src: PDB 1.10.155
struct ScatterTable
{
    unsigned char reserved0[4];
    unsigned int uiSize;      // +4
    unsigned int uiFree;      // +8
    unsigned int uiLastFree;  // +0xc
    ScatterEntry* terminator; // +0x10

    // Returns the entry matching aKey in the bucket chain, or null.
    const ScatterEntry* GetAt(const ScatterEntry* apTable, unsigned int hash, const ScatterKey* key) const
    {
        const ScatterEntry* found = nullptr;
        if (apTable)
        {
            const ScatterEntry* entry = &apTable[hash & (uiSize - 1)];
            if (entry && entry->next)
            {
                while (entry->first != key->first || entry->second != key->second)
                {
                    entry = entry->next;
                    if (!entry)
                        return found;
                    if (entry == terminator)
                        return nullptr;
                }
                found = entry;
            }
        }
        return found;
    }
};

// BSTScatterTableKernel<BSTTuple<BSPointerHandle<TESObjectREFR>,unsigned int>,...>::GetAt
// src: PC_PDB_2019 0x1403e8ae0
const ScatterEntry* BSTScatterTableKernel_GetAt_2(ScatterTable* table, const ScatterEntry* apTable, unsigned int hash, const ScatterKey* key)
{
    return table->GetAt(apTable, hash, key);
}
}   // namespace f4m_1403e8ae0

// @f4 0x1403e8b40
// BSTScatterTableBase<BSTScatterTableTraits<BSTTuple<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,unsigned int>,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPol   bstscattertable.h:1133
namespace f4m_1403e8b50 {
void BSCRC32_GenerateCRC(uint32_t *hash, uint64_t key, uint32_t unk);

struct HashEntry_1403e8b50 {
    uint32_t keyLow;    
    uint32_t keyHigh;   
    uint32_t value;     
    uint32_t unk0c;     
    HashEntry_1403e8b50 *next;    
};

struct HashTable_1403e8b50 {
    uint32_t unk000;      
    uint32_t mask;        
    uint32_t unk008;      
    uint32_t unk00c;      
    HashEntry_1403e8b50 *end;       
    uint64_t unk018;      
    HashEntry_1403e8b50 *buckets;   
};

struct HashKey_1403e8b50 {
    uint32_t low;       
    uint32_t high;      
};

bool BSTScatterTableBase_GetAtImpl(HashTable_1403e8b50 *table, const HashKey_1403e8b50 *key, uint32_t *out)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *(const uint64_t *)key, 0);

    HashEntry_1403e8b50 *found = 0;
    HashEntry_1403e8b50 *buckets = table->buckets;
    if (buckets) {
        uint64_t index = (table->mask - 1) & (uint64_t)hash;
        HashEntry_1403e8b50 *entry = &buckets[index];
        if (entry && entry->next) {
            do {
                if (entry->keyLow == key->low && entry->keyHigh == key->high) {
                    found = entry;
                    break;
                }
                entry = entry->next;
                if (!entry)
                    break;
            } while (entry != table->end);
        }
    }

    bool result = found != 0;
    if (result)
        *out = found->value;

    return result;
}
}   // namespace f4m_1403e8b50

// @f4 0x1403e91e0
// BSTScatterTableKernel<BSTScatterTableTraits<BSTTuple<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,unsigned int>,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashP   bstscattertable.h:148
namespace f4m_1403e91f0 {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_2()
{
}
}   // namespace f4m_1403e91f0

// @f4 0x1403e9d10
// BSTScatterTableKernel<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,NiNode *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSPointerHandle<TESOb   bstscattertable.h:691
namespace f4m_1403e9d20 {
uintptr_t BSTScatterTableKernel_ConditionalRemoveAt(void* self, void* a, void* b, void* c, void* scratch);

uintptr_t BSTScatterTableKernel_Remove(void* self, void* a, void* b, void* c)
{
    uintptr_t scratch[1];
    return BSTScatterTableKernel_ConditionalRemoveAt(self, a, b, c, scratch);
}
}   // namespace f4m_1403e9d20

// @f4 0x1403e9d30
// BSTScatterTableKernel<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,TESForm *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSPointerHandle<TESO   bstscattertable.h:691
namespace f4m_1403e9d40 {
uintptr_t BSTScatterTableKernel_ConditionalRemoveAt_2(void* self, void* a, void* b, void* c, void* scratch);

uintptr_t BSTScatterTableKernel_Remove_2(void* self, void* a, void* b, void* c)
{
    uintptr_t scratch[1];
    return BSTScatterTableKernel_ConditionalRemoveAt_2(self, a, b, c, scratch);
}
}   // namespace f4m_1403e9d40

// @f4 0x1403e9f60
// BSTScatterTableKernel<BSTScatterTableTraits<BSMultiBoundNode *,BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSMultiBoun   bstscattertable.h:370
namespace f4m_1403e9f70 {
struct HashEntry
{
    uint64_t key;
    uint64_t value;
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

extern HashEntry* BSTScatterTableKernel_GetNewEntry_2(HashTable* table, HashEntry* entries);
extern void BSCRC32_GenerateCRC(uint32_t* result, uint64_t key, uint32_t seed);

bool BSTScatterTableKernel_SetAt_8(HashTable* table, HashEntry* entries, uint32_t hash, const HashEntry* entry)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), entry, sizeof(*entry));
            bucket->next = table->chainEnd;
            --table->freeCount;
        } else {
            HashEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_2(table, entries);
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
}   // namespace f4m_1403e9f70

// @f4 0x1403ea0b0
// BSTScatterTableKernel<BSTScatterTableTraits<TESObjectREFR *,TESObjectREFR *,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<TESObjectREFR *>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<TES   bstscattertable.h:370
namespace f4m_1403ea0c0 {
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
bool BSTScatterTableKernel_SetAt_9(SetTable* table, SetEntry* entries, uint32_t hash, const SetEntry* value)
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
}   // namespace f4m_1403ea0c0

// @f4 0x1403ea250
// BSTScatterTableKernel<BSTScatterTableTraits<BSTTuple<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,unsigned int>,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashP   bstscattertable.h:370
namespace f4m_1403ea260 {
struct HashEntry
{
    uint64_t key;
    uint64_t value;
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
extern void BSCRC32_GenerateCRC(uint32_t* result, uint64_t key, uint32_t seed);

bool BSTScatterTableKernel_SetAt_10(HashTable* table, HashEntry* entries, uint32_t hash, const HashEntry* entry)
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
}   // namespace f4m_1403ea260

// @f4 0x1403ea3a0
// BSTScatterTableKernel<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,NiNode *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSPointerHandle<TESOb   bstscattertable.h:370
namespace f4m_1403ea3b0 {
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

extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_4(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool BSTScatterTableKernel_SetAt_11(ScatterTable* table, ScatterEntry* entries, uint32_t hash, const ScatterEntry* source)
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
            ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_4(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC_2(&residentHash, bucket->key, 0);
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
}   // namespace f4m_1403ea3b0

// @f4 0x1403ea4f0
// BSTScatterTableKernel<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,TESForm *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSPointerHandle<TESO   bstscattertable.h:370
namespace f4m_1403ea500 {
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

extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_5(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool BSTScatterTableKernel_SetAt_12(ScatterTable* table, ScatterEntry* entries, uint32_t hash, const ScatterEntry* source)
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
            ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_5(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC_2(&residentHash, bucket->key, 0);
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
}   // namespace f4m_1403ea500

// @f4 0x1403ea640
// BSTScatterTableKernel<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,NiPointer<BSMultiBoundNode>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BS   bstscattertable.h:370
namespace f4m_1403ea650 {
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

extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_6(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool BSTScatterTableKernel_SetAt_13(ScatterTable* table, ScatterEntry* entries, uint32_t hash, const ScatterEntry* source)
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
            ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_6(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC_2(&residentHash, bucket->key, 0);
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
}   // namespace f4m_1403ea650

// @f4 0x1403ea820
// BSTScatterTableBase<BSTScatterTableTraits<TESObjectREFR *,TESObjectREFR *,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<TESObjectREFR *>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESOb   bstscattertable.h:1077
namespace f4m_1403ea830 {
// Scatter hash table mapping a reference pointer to a reference pointer, as used by
// the cell's reference table.  // src: PDB 1.10.155

struct ScatterTableEntry;

bool BSCRC32_GenerateCRC(uint32_t* crc, uint64_t key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_5(void* table, ScatterTableEntry* entries, uint32_t hash,
                   void* const* key, void* const* value, bool* previousValue);
void BSTScatterTableBase_Rehash_4(void* table);

struct ScatterTable
{
    uint8_t capacity[0x20];     // table bookkeeping; only the entry array is touched here
    ScatterTableEntry* entries; // 0x20  // src: PDB 1.10.155 (pTable)
};

// Inserts the key/value pair, growing the table until an entry could be taken.
bool BSTScatterTableBase_SetAtImpl_8(ScatterTable* table, void* const* aKey, void* const* aValue)
{
    uint32_t crc;
    BSCRC32_GenerateCRC(&crc, (uint64_t)*aKey, 0);
    uint32_t hash = crc;

    bool previousValue;
    bool taken = BSTScatterTableKernel_SetAt_5(table, table->entries, hash, aKey, aValue, &previousValue);
    while (!taken)
    {
        BSTScatterTableBase_Rehash_4(table);
        taken = BSTScatterTableKernel_SetAt_5(table, table->entries, hash, aKey, aValue, &previousValue);
    }
    return taken;
}
}   // namespace f4m_1403ea830

// @f4 0x1403ea8b0
// BSTScatterTableBase<BSTScatterTableTraits<BSTTuple<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,unsigned int>,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPol   bstscattertable.h:1077
namespace f4m_1403ea8c0 {
struct HashMap_1403ea8c0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_3(HashMap_1403ea8c0* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash(HashMap_1403ea8c0* map);

void BSTScatterTableBase_SetAtImpl_9(HashMap_1403ea8c0* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_3(map, map->entries, keyHash, key, value, &result))
        BSTScatterTableBase_Rehash(map);
}
}   // namespace f4m_1403ea8c0

// @f4 0x1403ea940
// BSTScatterTableBase<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,NiNode *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSPointerHandle<TESObje   bstscattertable.h:1077
namespace f4m_1403ea950 {
// A hash map whose entry table sits at +0x20.
struct HashMap_1403ea950
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_6(HashMap_1403ea950* map, void* entries, uint32_t hash, const uint32_t* key, void* value, bool* existed);
void BSTScatterTableBase_Rehash_5(HashMap_1403ea950* map);

inline uint32_t CalcHash(const uint32_t& key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, key, 0);
    return hash;
}

void BSTScatterTableBase_SetAtImpl_10(HashMap_1403ea950* map, const uint32_t* key, void* value)
{
    uint32_t hash = CalcHash(*key);
    bool existed;
    while (!BSTScatterTableKernel_SetAt_6(map, map->entries, hash, key, value, &existed))
    {
        BSTScatterTableBase_Rehash_5(map);
    }
}
}   // namespace f4m_1403ea950

// @f4 0x1403ea9d0
// BSTScatterTableBase<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,TESForm *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSPointerHandle<TESObj   bstscattertable.h:1077
namespace f4m_1403ea9e0 {
// A hash map whose entry table sits at +0x20.
struct HashMap_1403ea9e0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_4(HashMap_1403ea9e0* map, void* entries, uint32_t hash, const uint32_t* key, void* value, bool* existed);
void BSTScatterTableBase_Rehash_6(HashMap_1403ea9e0* map);

inline uint32_t CalcHash(const uint32_t& key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, key, 0);
    return hash;
}

void BSTScatterTableBase_SetAtImpl_11(HashMap_1403ea9e0* map, const uint32_t* key, void* value)
{
    uint32_t hash = CalcHash(*key);
    bool existed;
    while (!BSTScatterTableKernel_SetAt_4(map, map->entries, hash, key, value, &existed))
    {
        BSTScatterTableBase_Rehash_6(map);
    }
}
}   // namespace f4m_1403ea9e0

// @f4 0x1429ccb60
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_1429ccb70 {
extern unsigned char DAT_1438cd038[];
void destroy_HandleEntries();
int atexit_f(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_HandleEntries() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_f(destroy_HandleEntries);
}
}   // namespace f4m_1429ccb70

// @f4 0x1429ccb90
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_1429ccba0 {
extern unsigned char BSPointerHandleManager_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_HandleManagerLock()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_1429ccba0

// @f4 0x142b697b0
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142b697c0 {
struct NiRefObj {
    virtual ~NiRefObj();
    virtual void DeleteThis();
    long refCount;
};

struct NiPtrElem {
    NiRefObj* ptr;
    uint64_t unk08;
};

extern "C" extern NiPtrElem DAT_1458cd038[];

// src: reasoned name (atexit NiPointer array destructor)
void DestroyNiPtrArray_142b697c0() {
    int i = 0x1fffff;
    NiPtrElem* p = DAT_1458cd038;
    for (; i >= 0; --i) {
        --p;
        NiRefObj* obj = p->ptr;
        if (obj && ((_InterlockedExchangeAdd(&obj->refCount, -1) - 1) & 0x3ff) == 0) {
            obj->DeleteThis();
        }
    }
}
}   // namespace f4m_142b697c0
