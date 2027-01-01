#include "f4_common.h"
#include "BSTArray.h"
#include <atomic>
#include <cstdint>
#include <intrin.h>
#include <string.h>
#include <stdint.h>
#include "hkPlanarPrelude.h"
#include <Windows.h>
#include "BSScrapArray.h"
#include "BSSpinLock.h"
#include <new>
#include "MemoryManager.h"
#include <emmintrin.h>
#include <xmmintrin.h>

// @f4 0x141717c60
// BSTArray<LoadedBehavior,BSTSmallArrayHeapAllocator<8> >::Add<hkRefPtr<hkbBehaviorGraph> >   bstarray.inl:629
namespace f4m_141717c70 {
struct RefObj_141717c70 {
    void** m_o0;
    long m_o8;
};

struct SmallArray_141717c70 {
    uint32_t m_o0;
    uint32_t m_o4;
    uint64_t m_o8;
    uint32_t m_o10;
};

struct Functor_141717c70 {
    void* m_o0;
    SmallArray_141717c70* m_o8;
};

extern void* DAT_142c4b9d0;
extern uint32_t __fastcall BSTArrayBase_AddUninitialized(void* a1, void* a2, uint32_t a3, uint32_t a4);
extern void __fastcall BSTArray_ConstructItems(void* a1, uint32_t a2, uint32_t a3, RefObj_141717c70** a4);

uint32_t __fastcall BSTArray_Add(SmallArray_141717c70* a1, RefObj_141717c70** a2) {
    Functor_141717c70 functor;
    functor.m_o0 = &DAT_142c4b9d0;
    functor.m_o8 = a1;
    uint32_t idx = BSTArrayBase_AddUninitialized(&a1->m_o10, &functor, a1->m_o0 & 0x7FFFFFFFu, 8);
    if (idx != 0xFFFFFFFF) {
        RefObj_141717c70* p = *a2;
        if (p && *reinterpret_cast<uint16_t*>(reinterpret_cast<char*>(p) + 0xA) != 0) {
            long oldVal;
            long newVal;
            do {
                oldVal = p->m_o8;
                newVal = oldVal ^ ((oldVal + 1) ^ oldVal) & 0xFFFF;
            } while (_InterlockedCompareExchange(&p->m_o8, newVal, oldVal) != oldVal);
        }
        RefObj_141717c70* tmp = *a2;
        BSTArray_ConstructItems(a1, idx, 1, &tmp);
    }
    RefObj_141717c70* p = *a2;
    if (p && *reinterpret_cast<uint16_t*>(reinterpret_cast<char*>(p) + 0xA) != 0) {
        long oldVal;
        long newVal;
        do {
            oldVal = p->m_o8;
            newVal = oldVal ^ ((oldVal - 1) ^ oldVal) & 0xFFFF;
        } while (_InterlockedCompareExchange(&p->m_o8, newVal, oldVal) != oldVal);
        if (static_cast<uint16_t>(newVal) == 0) {
            reinterpret_cast<void(__fastcall*)(RefObj_141717c70*)>(p->m_o0[3])(p);
        }
    }
    *a2 = nullptr;
    return idx;
}
}   // namespace f4m_141717c70

// @f4 0x141717de0
// BSCRC32::CRC<hkbBehaviorGraph *>   bscrc32.h:107
namespace f4m_141717df0 {
extern "C" {
void BSCRC32_GenerateCRC(uint32_t* out, uint64_t value, uint32_t seed);
}

// BSCRC32_CRC: hash a 64-bit value with the supplied seed.
uint32_t BSCRC32_CRC(uint64_t* value, uint32_t seed)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *value, seed);
    return hash;
}
}   // namespace f4m_141717df0

// @f4 0x141717e00
// BSCRC32::CRC<hkbBehaviorGraph *>   bscrc32.h:96
namespace f4m_141717e10 {
struct Key;
struct Context;

// A 32-bit handle.  src: reasoned name
struct Handle {
    uint32_t value;
};

void BSCRC32_GenerateCRC(Handle* handle, Key* key, int flags);

// Returns the handle for the key.
uint32_t BSCRC32_CRC_2(Key** key, int flags, Context* context)
{
    Handle handle;
    BSCRC32_GenerateCRC(&handle, *key, flags);
    return handle.value;
}
}   // namespace f4m_141717e10

// @f4 0x141718010
// BSTArray<LoadedBehavior,BSTSmallArrayHeapAllocator<8> >::ConstructItems<hkRefPtr<hkbBehaviorGraph> >   bstarray.inl:1352
namespace f4m_141718020 {
// A Havok reference-counted object.  src: modding community (hkReferencedObject)
class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    virtual void Unk01();
    virtual void Unk02();
    virtual void deleteThisReferencedObject();

    void removeReference() {
        if (memSizeAndFlags != 0) {
            long old;
            long updated;
            do {
                old = referenceCount;
                updated = ((old - 1) ^ old) & 0xffff ^ old;
            } while (_InterlockedCompareExchange(&referenceCount, updated, old) != old);
            if (static_cast<uint16_t>(updated) == 0) {
                deleteThisReferencedObject();
            }
        }
    }

    union {
        volatile long referenceCount;
        struct {
            uint16_t count;
            uint16_t memSizeAndFlags;
        };
    };
};

struct RefSlot {
    hkReferencedObject* object;
};

void LoadedBehavior_ctor_2(RefSlot* slot, hkReferencedObject* object);

// A small array block: inline storage when the top capacity bit is set.
struct SmallRefArray {
    RefSlot* GetData() { return (capacity & 0x80000000) != 0 ? reinterpret_cast<RefSlot*>(&heap) : heap; }

    uint32_t capacity;
    uint32_t unk04;
    RefSlot* heap;
};

// Fills count slots from index with object, then drops the caller's reference.
void BSTArray_ConstructItems(SmallRefArray* array, uint32_t index, uint32_t count, hkReferencedObject** object) {
    RefSlot* slot = &array->GetData()[index];
    if (count) {
        size_t remaining = count;
        do {
            if (slot) {
                LoadedBehavior_ctor_2(slot, *object);
            }
            ++slot;
        } while (--remaining);
    }
    if (*object) {
        (*object)->removeReference();
    }
    *object = 0;
}
}   // namespace f4m_141718020

// @f4 0x1417180c0
// BSTScatterTableKernel<BSTScatterTableTraits<hkbBehaviorGraph *,hkbBehaviorGraph *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<hkbBehaviorGraph *>,BSTScatterTableHeapAllocator<BSTS   bstscattertable.h:342
namespace f4m_1417180d0 {
struct Node {
    uint64_t key;
    uint64_t val;
    Node* next;
};

struct Map {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    Node* end;

    bool BSTScatterTableKernel_GetAt(Node* buckets, uint32_t hash, const uint64_t* key, uint64_t* outVal);
};

bool Map::BSTScatterTableKernel_GetAt(Node* buckets, uint32_t hash, const uint64_t* key, uint64_t* outVal) {
    Node* found = 0;
    if (buckets) {
        Node* nd = &buckets[(capacity - 1) & hash];
        if (nd && nd->next) {
            do {
                if (nd->key == *key) {
                    found = nd;
                    break;
                }
                nd = nd->next;
            } while (nd && nd != end);
        }
    }
    bool ok = (found != 0);
    if (ok) {
        *outVal = found->val;
    }
    return ok;
}
}   // namespace f4m_1417180d0

// @f4 0x141718130
// BSTScatterTableKernel<BSTScatterTableTraits<hkbBehaviorGraph *,UniqueBehaviorServerHelper::BehaviorGraphData,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<hkbBehaviorGraph *>,BSTSca   bstscattertable.h:342
namespace f4m_141718140 {
struct TableEntry {
    void* key;
    uint32_t value;
    TableEntry* next;
};

struct Table {
    uint32_t field_00;
    uint32_t size;
    uint64_t field_08;
    TableEntry* end;
};

// Looks up a key in a chained table and copies the found value out.
bool BSTScatterTableKernel_GetAt_2(Table* table, TableEntry* entries, uint32_t hash, void** key, uint32_t* result)
{
    TableEntry* found = 0;
    if (entries) {
        TableEntry* node = &entries[(table->size - 1) & hash];
        if (node && node->next) {
            do {
                if (node->key == *key) {
                    found = node;
                    break;
                }
                node = node->next;
            } while (node && node != table->end);
        }
    }
    bool hit = found != 0;
    if (hit) {
        *result = found->value;
    }
    return hit;
}
}   // namespace f4m_141718140

// @f4 0x1417181a0
// BSTScatterTableBase<BSTScatterTableTraits<hkbBehaviorGraph *,hkbBehaviorGraph *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<hkbBehaviorGraph *>,BSTScatterTableHeapAllocator<BSTSca   bstscattertable.h:962
namespace f4m_1417181b0 {
struct PoolEntry {
    char field_00[8];
    char payload[8];
    void* handle;
};

struct PoolOwner {
    char field_00[4];
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0C;
    char field_10[0x10];
    PoolEntry* entries;
};

struct PoolAllocator;

extern int DAT_1438cce00;
extern PoolAllocator DAT_1438cc980;

void MemoryManager_UpdateInitState(PoolAllocator* allocator, int* state);
void MemoryManager_Deallocate(PoolAllocator* allocator, void* block, int flags);

void BSTScatterTableBase_KillTable(PoolOwner* owner, void (*release)(PoolEntry*, void*), bool freeEntries)
{
    PoolEntry* entry = owner->entries;
    if (entry != 0) {
        uint32_t remaining = owner->count;
        while (remaining != 0) {
            remaining--;
            if (entry->handle != 0) {
                release(entry, entry->payload);
                entry->handle = 0;
            }
            entry++;
        }
        if (freeEntries) {
            PoolEntry* block = owner->entries;
            if (DAT_1438cce00 != 2) {
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            }
            MemoryManager_Deallocate(&DAT_1438cc980, block, 0);
            owner->count = 0;
            owner->entries = 0;
        }
    } else {
        owner->count = 0;
    }
    owner->field_08 = owner->count;
    owner->field_0C = owner->count;
}
}   // namespace f4m_1417181b0

// @f4 0x141718260
// BSTScatterTableBase<BSTScatterTableTraits<hkbBehaviorGraph *,UniqueBehaviorServerHelper::BehaviorGraphData,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<hkbBehaviorGraph *>,BSTScatt   bstscattertable.h:962
namespace f4m_141718270 {
struct PoolEntry {
    char field_00[8];
    char payload[8];
    void* handle;
};

struct PoolOwner {
    char field_00[4];
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0C;
    char field_10[0x10];
    PoolEntry* entries;
};

struct PoolAllocator;

extern int DAT_1438cce00;
extern PoolAllocator DAT_1438cc980;

void MemoryManager_UpdateInitState(PoolAllocator* allocator, int* state);
void MemoryManager_Deallocate(PoolAllocator* allocator, void* block, int flags);

void BSTScatterTableBase_KillTable_2(PoolOwner* owner, void (*release)(PoolEntry*, void*), bool freeEntries)
{
    PoolEntry* entry = owner->entries;
    if (entry != 0) {
        uint32_t remaining = owner->count;
        while (remaining != 0) {
            remaining--;
            if (entry->handle != 0) {
                release(entry, entry->payload);
                entry->handle = 0;
            }
            entry++;
        }
        if (freeEntries) {
            PoolEntry* block = owner->entries;
            if (DAT_1438cce00 != 2) {
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            }
            MemoryManager_Deallocate(&DAT_1438cc980, block, 0);
            owner->count = 0;
            owner->entries = 0;
        }
    } else {
        owner->count = 0;
    }
    owner->field_08 = owner->count;
    owner->field_0C = owner->count;
}
}   // namespace f4m_141718270

// @f4 0x141718320
// BSTScatterTableKernel<BSTScatterTableTraits<hkbBehaviorGraph *,hkbBehaviorGraph *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<hkbBehaviorGraph *>,BSTScatterTableHeapAllocator<BSTS   bstscattertable.h:438
namespace f4m_141718330 {
// BSTScatterTable<uint64_t, uint64_t>  // src: modding community
struct ScatterTableEntry {
    uint64_t           key;
    uint64_t           value;
    ScatterTableEntry* next;

    void Set(const uint64_t& newKey, const uint64_t& newValue, ScatterTableEntry* nextEntry) {
        key   = newKey;
        value = newValue;
        next  = nextEntry;
    }
};

struct BSTScatterTable;

extern "C" ScatterTableEntry* BSTScatterTableKernel_GetNewEntry(BSTScatterTable* table, ScatterTableEntry* entries);
extern "C" void               BSCRC32_GenerateCRC(uint32_t* outHash, uint64_t key, uint32_t seed);

struct BSTScatterTable {
    uint32_t           flagsOrReserved;
    uint32_t           capacity;
    uint32_t           freeCount;
    uint32_t           lastFreeIndex;
    ScatterTableEntry* sentinel;

    // BSTScatterTable<uint64_t, uint64_t>::InsertEntry instantiation; exact owner unverified
    bool BSTScatterTableKernel_SetAt(
        ScatterTableEntry* entries,
        uint32_t           hash,
        const uint64_t*    key,
        const uint64_t*    value);
};

bool BSTScatterTable::BSTScatterTableKernel_SetAt(
    ScatterTableEntry* entries,
    uint32_t           hash,
    const uint64_t*    key,
    const uint64_t*    value) {
    bool result = false;
    if (entries) {
        ScatterTableEntry* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            entry->Set(*key, *value, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterTableEntry* cur = entry;
            do {
                if (cur->key == *key) {
                    cur->value = *value;
                    result     = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);

            if (!result) {
                ScatterTableEntry* freeEntry = BSTScatterTableKernel_GetNewEntry(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC(&existingHash, entry->key, 0);
                    ScatterTableEntry* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        freeEntry->Set(*key, *value, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(
                            freeEntry,
                            sizeof(ScatterTableEntry),
                            entry,
                            sizeof(ScatterTableEntry));
                        home->next = freeEntry;
                        entry->Set(*key, *value, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_141718330

// @f4 0x141718600
// BSTScatterTableBase<BSTScatterTableTraits<hkbBehaviorGraph *,hkbBehaviorGraph *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<hkbBehaviorGraph *>,BSTScatterTableHeapAllocator<BSTSca   bstscattertable.h:1058
namespace f4m_141718610 {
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
}   // namespace f4m_141718610

// @f4 0x141718d30
// BSTLocklessQueue::PtrMultiProdCons<BSTSmartPointer<hkbBehaviorGraph,BSTSmartPointerHavokRefCount>,128,0>::PtrMultiProdCons<BSTSmartPointer<hkbBehaviorGraph,BSTSmartPointerHavokRefCount>,128,0>   bstlocklessqueue.h:193
namespace f4m_141718d40 {
extern "C" __declspec(dllimport) void* __stdcall memset(void*, int, size_t);

void* BSTLocklessQueue_PtrMultiProdCons_ctor(void* apArg1)
{
    memset(apArg1, 0, 0x400);
    *(int*)((uint8_t*)apArg1 + 0x400) = 0;
    *(int*)((uint8_t*)apArg1 + 0x500) = 0;
    *(int*)((uint8_t*)apArg1 + 0x480) = 0;
    *(int*)((uint8_t*)apArg1 + 0x580) = 0;
    return apArg1;
}
}   // namespace f4m_141718d40

// @f4 0x141718ea0
// BSTArray<LoadedBehavior,BSScrapArrayAllocator>::~BSTArray<LoadedBehavior,BSScrapArrayAllocator>   bstarray.inl:155
namespace f4m_141718eb0 {
void BSTArray_Clear(void*, unsigned char);
void BSTArrayBase_dtor(void*);

void BSTArray_dtor(void* apArg1)
{
    BSTArray_Clear(apArg1, 1);
    BSTArrayBase_dtor(reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(apArg1) + 0x18));
}
}   // namespace f4m_141718eb0

// @f4 0x141718f20
// BSTObjectArena<BSTSmartPointer<hkbBehaviorGraph,BSTSmartPointerHavokRefCount>,BSTObjectArenaHeapAlloc,256>::~BSTObjectArena<BSTSmartPointer<hkbBehaviorGraph,BSTSmartPointerHavokRefCount>,BSTObjectAren   bstobjectarena.h:149
namespace f4m_141718f30 {
// src: PC_PDB_2019 0x141718f30

class hkbBehaviorGraph : public hkReferencedObject {};
struct BSTSmartPointerHavokRefCount {
    __forceinline static void Release(hkReferencedObject* p) {
        p->removeReference();
    }
};

template <class T, class RefCount>
class BSTSmartPointer {
public:
    T* ptr;
    __forceinline ~BSTSmartPointer() {
        if (ptr) {
            RefCount::Release(ptr);
        }
    }
};

class ScrapHeap {
public:
    void* Allocate(size_t size, size_t align);
    void Deallocate(void* p);
};

class BSTObjectArenaScrapAllocBase {
public:
    ScrapHeap* pScrapHeap;
    ~BSTObjectArenaScrapAllocBase();
};

struct BSTObjectArenaScrapAlloc : public BSTObjectArenaScrapAllocBase {
    void* Allocate(uint32_t auiSize) const;
    void Deallocate(void* apMemory) const;
};

template <uint32_t Align>
struct BSTObjectArenaScrapAlignAlloc : public BSTObjectArenaScrapAllocBase {
    __forceinline void Deallocate(void* apMemory) const {
        pScrapHeap->Deallocate(apMemory);
    }
};

struct BSTObjectArenaHeapAlloc {
    void* Allocate(uint32_t auiSize) const;
    void Deallocate(void* apMemory) const;
};

template <class T, class AllocT, uint32_t PageCount>
class BSTObjectArena : public AllocT {
public:
    static const size_t BufferSizeC = PageCount * sizeof(T);

    struct Page {
        char cBuffer[BufferSizeC];
        Page* pNext;
    };

    Page* pHead;
    Page** ppTail;
    Page* pCurr;
    Page* pAvail;
    char* pCurrAddPos;
    char* pCurrHeadPos;
    uint32_t Size;

    __forceinline void FreeHeadPage(bool abFreeMemory) {
        Page* next = pHead->pNext;
        if (pHead == pCurr) {
            pCurrAddPos = 0;
            pCurrHeadPos = 0;
            ppTail = &pHead;
            pCurr = 0;
        } else {
            pCurrHeadPos = next->cBuffer;
        }
        if (abFreeMemory) {
            this->Deallocate(pHead);
        } else {
            pHead->pNext = pAvail;
            pAvail = pHead;
        }
        pHead = next;
    }

    __forceinline void PopFront(bool abFreeMemory = false) {
        reinterpret_cast<T*>(pCurrHeadPos)->~T();
        pCurrHeadPos += sizeof(T);
        char* endBuf = pHead->cBuffer + BufferSizeC;
        if (pCurrHeadPos >= endBuf) {
            FreeHeadPage(abFreeMemory);
        }
        --Size;
    }

    __forceinline void ClearImpl(bool abFreeMemory) {
        while (Size != 0) {
            PopFront(abFreeMemory);
        }
        while (pHead != 0) {
            FreeHeadPage(abFreeMemory);
        }
        ppTail = &pHead;
        pCurr = 0;
        pCurrAddPos = 0;
        pCurrHeadPos = 0;
        if (abFreeMemory) {
            while (pAvail != 0) {
                Page* next = pAvail->pNext;
                this->Deallocate(pAvail);
                pAvail = next;
            }
        }
    }

    void Clear(bool abFreeMemory = false);

    __forceinline char* ObtainAddPosition() {
        if (!pCurr || pCurrAddPos == pCurr->cBuffer + BufferSizeC) {
            Page* page = pAvail;
            if (page) {
                pAvail = page->pNext;
            } else {
                page = static_cast<Page*>(this->Allocate(sizeof(Page)));
            }
            if (page) {
                page->pNext = 0;
                *ppTail = page;
                ppTail = &page->pNext;
            } else {
                page = 0;
            }
            pCurr = page;
            pCurrAddPos = reinterpret_cast<char*>(page);
            if (!pCurrHeadPos) {
                pCurrHeadPos = reinterpret_cast<char*>(page);
            }
        }
        char* pos = pCurrAddPos;
        ++Size;
        pCurrAddPos = pos + sizeof(T);
        return pos;
    }

    __forceinline void AddInline(const T& arItem) {
        char* pos = ObtainAddPosition();
        if (pos) {
            ::new (pos) T(arItem);
        }
    }

    ~BSTObjectArena();
};

template <>
BSTObjectArena<BSTSmartPointer<hkbBehaviorGraph, BSTSmartPointerHavokRefCount>, BSTObjectArenaHeapAlloc, 256>::~BSTObjectArena() {
    ClearImpl(true);
}
}   // namespace f4m_141718f30

// @f4 0x141719080
// BSTScatterTableBase<BSTScatterTableTraits<hkbBehaviorGraph *,hkbBehaviorGraph *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<hkbBehaviorGraph *>,BSTScatterTableHeapAllocator<BSTSca   bstscattertable.h:1024
namespace f4m_141719090 {
struct Entry {
    void* value;
    void* owner;
    void* data;
};

struct Collection {
    uint32_t type;
    uint32_t size;
    uint32_t capacity;
    uint32_t flags;
    void* first;
    void* second;
    Entry* entries;
};

void BSTScatterTableKernel_NoOpFunctor(Entry* entry, void** owner);
extern char DAT_1438cc980;
extern uint32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(void* heap, uint32_t* flags);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t flags);

// Releases every entry that still holds data, frees the entry storage and resets the collection.
void BSTScatterTableBase_dtor(Collection* object)
{
    Entry* entry = object->entries;
    if (entry) {
        uint32_t count = object->size;
        while (count-- != 0) {
            if (entry->data) {
                BSTScatterTableKernel_NoOpFunctor(entry, &entry->owner);
                entry->data = 0;
            }
            ++entry;
        }
        Entry* memory = object->entries;
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, memory, 0);
        object->size = 0;
        object->capacity = 0;
        object->entries = 0;
        object->flags = 0;
        return;
    }
    object->size = 0;
    object->capacity = 0;
    object->flags = 0;
}
}   // namespace f4m_141719090

// @f4 0x141719140
// BSTScatterTableBase<BSTScatterTableTraits<hkbBehaviorGraph *,UniqueBehaviorServerHelper::BehaviorGraphData,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<hkbBehaviorGraph *>,BSTScatt   bstscattertable.h:1024
namespace f4m_141719150 {
struct Entry {
    void* value;
    void* owner;
    void* data;
};

struct Collection {
    uint32_t type;
    uint32_t size;
    uint32_t capacity;
    uint32_t flags;
    void* first;
    void* second;
    Entry* entries;
};

void BSTScatterTableKernel_NoOpFunctor_2(Entry* entry, void** owner);
extern char DAT_1438cc980;
extern uint32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(void* heap, uint32_t* flags);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t flags);

// Releases every entry that still holds data, frees the entry storage and resets the collection.
void BSTScatterTableBase_dtor_2(Collection* object)
{
    Entry* entry = object->entries;
    if (entry) {
        uint32_t count = object->size;
        while (count-- != 0) {
            if (entry->data) {
                BSTScatterTableKernel_NoOpFunctor_2(entry, &entry->owner);
                entry->data = 0;
            }
            ++entry;
        }
        Entry* memory = object->entries;
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, memory, 0);
        object->size = 0;
        object->capacity = 0;
        object->entries = 0;
        object->flags = 0;
        return;
    }
    object->size = 0;
    object->capacity = 0;
    object->flags = 0;
}
}   // namespace f4m_141719150

// @f4 0x141719520
// BSTScatterTableEntry<hkbBehaviorGraph *,hkbBehaviorGraph *,BSTScatterTableDefaultKVStorage>::`scalar deleting destructor'
namespace f4m_141719530 {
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
}   // namespace f4m_141719530

// @f4 0x141719570
// BSTScatterTableEntry<hkbBehaviorGraph *,UniqueBehaviorServerHelper::BehaviorGraphData,BSTScatterTableDefaultKVStorage>::`scalar deleting destructor'
namespace f4m_141719580 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, ptr, 0);
}

void* BSTScatterTableEntry_scalar_deleting_destructor_2(void** self, uint32_t flags) {
    self[2] = nullptr;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_141719580

// @f4 0x1417195c0
// BSTSmartPointer<hkbBehaviorGraph,BSTSmartPointerHavokRefCount>::`scalar deleting destructor'
namespace f4m_1417195d0 {
// Reference-counted object: vtable at +0, the 32-bit reference word at +8. Its low half is the count, its high
// half is a flag word (non-zero when the object takes part in counting).
union RefWord {
    uint32_t word;
    struct {
        uint16_t count;
        uint16_t flags;
    } half;
};

struct RefCountedObject {
    void (**vtable)(RefCountedObject*);
    RefWord refs;
};

// Deferred-release manager and its one-time initialisation word.
extern char DAT_1438cc980;
extern uint32_t DAT_1438cce00;

void MemoryManager_UpdateInitState(void* manager, uint32_t* initState);
void MemoryManager_Deallocate(void* manager, void* slot, int deferred);

// Drops the reference held by the slot; the slot itself is returned. With bit 0 of flag set, the slot is also
// handed to the deferred-release manager.
RefCountedObject** BSTSmartPointer_scalar_deleting_destructor(RefCountedObject** slot, int flag) {
    RefCountedObject* obj = *slot;
    if (obj && obj->refs.half.flags) {
        uint32_t old;
        uint32_t desired;
        do {
            old = obj->refs.word;
            desired = old ^ (((old - 1) ^ old) & 0xffff);
        } while ((uint32_t)_InterlockedCompareExchange((long*)&obj->refs.word, desired, old) != old);
        if ((uint16_t)desired == 0) {
            obj->vtable[3](obj);
        }
    }
    if (flag & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, slot, 0);
    }
    return slot;
}
}   // namespace f4m_1417195d0

// @f4 0x1417197b0
// BSTObjectArena<BSTSmartPointer<hkbBehaviorGraph,BSTSmartPointerHavokRefCount>,BSTObjectArenaHeapAlloc,256>::Add   bstobjectarena.h:176
namespace f4m_1417197c0 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0; // +0x0
};

struct Object2
{
    void* m0; // +0x0
};

struct Object3
{
    uint8_t pad0[0x30];
    int m30; // +0x30
};


Object2* BSTObjectArena_Reserve(void*, void*);

struct HkReferencedObject
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    unsigned int m8; // +0x8
};

static inline void HkAddReference(void* p)
{
    HkReferencedObject* o = (HkReferencedObject*)p;
    if (((o->m8 >> 16) & 0xffff) != 0)
    {
        long* word = (long*)&o->m8;
        long oldVal, newVal;
        do
        {
            oldVal = *word;
            newVal = (oldVal & 0xffff0000) | ((oldVal + 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
    }
}

int BSTObjectArena_Add(Object3* apArg1, Object* apArg2)
{
    Object2* result = (Object2*)(BSTObjectArena_Reserve(apArg1, apArg2));
    if (result != 0)
    {
        result->m0 = apArg2->m0;
        if (apArg2->m0 != 0)
        {
            HkAddReference(apArg2->m0);
        }
    }
    return apArg1->m30 - 1;
}
}   // namespace f4m_1417197c0

// @f4 0x141719870
// BSTLocklessQueue::PtrMultiProdCons<BSTSmartPointer<hkbBehaviorGraph,BSTSmartPointerHavokRefCount>,128,0>::Add   bstlocklessqueue.h:218
namespace f4m_141719880 {
struct LockFreeQueue_141719880 {
    void* items[0x80];
    volatile long readHead;
    uint32_t pad00;
    uint64_t gap1_00;
    uint64_t gap1_01;
    uint64_t gap1_02;
    uint64_t gap1_03;
    uint64_t gap1_04;
    uint64_t gap1_05;
    uint64_t gap1_06;
    uint64_t gap1_07;
    uint64_t gap1_08;
    uint64_t gap1_09;
    uint64_t gap1_10;
    uint64_t gap1_11;
    uint64_t gap1_12;
    uint64_t gap1_13;
    uint64_t gap1_14;
    volatile long readTail;
    uint32_t pad01;
    uint64_t gap2_00;
    uint64_t gap2_01;
    uint64_t gap2_02;
    uint64_t gap2_03;
    uint64_t gap2_04;
    uint64_t gap2_05;
    uint64_t gap2_06;
    uint64_t gap2_07;
    uint64_t gap2_08;
    uint64_t gap2_09;
    uint64_t gap2_10;
    uint64_t gap2_11;
    uint64_t gap2_12;
    uint64_t gap2_13;
    uint64_t gap2_14;
    volatile long writeTail;
    uint32_t pad02;
    uint64_t gap3_00;
    uint64_t gap3_01;
    uint64_t gap3_02;
    uint64_t gap3_03;
    uint64_t gap3_04;
    uint64_t gap3_05;
    uint64_t gap3_06;
    uint64_t gap3_07;
    uint64_t gap3_08;
    uint64_t gap3_09;
    uint64_t gap3_10;
    uint64_t gap3_11;
    uint64_t gap3_12;
    uint64_t gap3_13;
    uint64_t gap3_14;
    volatile long writeHead;

    void BSTLocklessQueue_PtrMultiProdCons_Add(void* item);
};

// Pushes an item into a lock-free ring buffer and advances the write tail.
// src: reasoned name
void LockFreeQueue_141719880::BSTLocklessQueue_PtrMultiProdCons_Add(void* item) {
    long head;
    for (head = writeHead; ; head = writeHead) {
        if (((readTail ^ (head + 1)) & 0x7f) == 0) {
            Sleep(0);
        } else if (_InterlockedCompareExchange(&writeHead, head + 1, head) == head) {
            break;
        }
    }
    items[head & 0x7f] = item;
    long tail = writeTail;
    if (items[tail & 0x7f]) {
        do {
            if (writeTail == writeHead) {
                break;
            }
            if (_InterlockedCompareExchange(&writeTail, tail + 1, tail) != tail) {
                break;
            }
            tail = writeTail;
        } while (items[tail & 0x7f]);
    }
}
}   // namespace f4m_141719880

// @f4 0x141719930
// BSTArray<LoadedBehavior,BSScrapArrayAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_141719940 {
// The allocator a scratch array takes its blocks from: block, count and capacity, then two more words.
// src: RTTI (the symbol map names the vtable of BSTArrayAllocatorFunctor<BSScrapArrayAllocator>)
class BSScrapArrayAllocator
{
public:
    void* data;         // 0x00
    uint32_t count;     // 0x08
    uint32_t unk0C;     // 0x0C
    uint32_t capacity;  // 0x10
    uint32_t unk14;     // 0x14
};

// An array of 8-byte items grown on demand; the element count lives in its base.
class ItemArray : public BSScrapArrayAllocator
{
public:
    BSTArrayBase base;  // 0x18
};

// Adds one uninitialised element and returns its index.
uint32_t BSTArray_AddUninitialized(ItemArray* array)
{
    uint32_t capacity = array->capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(array);
    return array->base.AddUninitialized(functor, capacity, sizeof(void*));
}
}   // namespace f4m_141719940

// @f4 0x141719970
// BSTLocklessQueue::ObjQueueBase<BSTLocklessQueue::PtrMultiProdCons<BSTSmartPointer<hkbBehaviorGraph,BSTSmartPointerHavokRefCount>,128,0>,BSTSmartPointer<hkbBehaviorGraph,BSTSmartPointerHavokRefCount>,6   bstlocklessqueue.h:358
namespace f4m_141719980 {
struct Context {
    void* field000;
    void* field008;
    void* field010;
    void* field018;
    void* field020;
    void* field028;
    void* field030;
    void* field038;
    void* field040;
    void* field048;
    void* field050;
    void* field058;
    void* field060;
    void* field068;
    void* field070;
    void* field078;
    void* field080;
    void* field088;
    void* field090;
    void* field098;
    void* field0A0;
    void* field0A8;
    void* field0B0;
    void* field0B8;
    void* field0C0;
    void* field0C8;
    void* field0D0;
    void* field0D8;
    void* field0E0;
    void* field0E8;
    void* field0F0;
    void* field0F8;
    void* field100;
    void* field108;
    void* field110;
    void* field118;
    void* field120;
    void* field128;
    void* field130;
    void* field138;
    void* field140;
    void* field148;
    void* field150;
    void* field158;
    void* field160;
    void* field168;
    void* field170;
    void* field178;
    void* field180;
    void* field188;
    void* field190;
    void* field198;
    void* field1A0;
    void* field1A8;
    void* field1B0;
    void* field1B8;
    void* field1C0;
    void* field1C8;
    void* field1D0;
    void* field1D8;
    void* field1E0;
    void* field1E8;
    void* field1F0;
    void* field1F8;
    void* collection;
    void* field208;
    void* field210;
    void* field218;
    void* field220;
    void* field228;
    void* field230;
    void* field238;
    void* field240;
    void* field248;
    void* field250;
    void* field258;
    void* field260;
    void* field268;
    void* field270;
    void* field278;
    void* field280;
    void* field288;
    void* field290;
    void* field298;
    void* field2A0;
    void* field2A8;
    void* field2B0;
    void* field2B8;
    void* field2C0;
    void* field2C8;
    void* field2D0;
    void* field2D8;
    void* field2E0;
    void* field2E8;
    void* field2F0;
    void* field2F8;
    void* field300;
    void* field308;
    void* field310;
    void* field318;
    void* field320;
    void* field328;
    void* field330;
    void* field338;
    void* field340;
    void* field348;
    void* field350;
    void* field358;
    void* field360;
    void* field368;
    void* field370;
    void* field378;
    void* field380;
    void* field388;
    void* field390;
    void* field398;
    void* field3A0;
    void* field3A8;
    void* field3B0;
    void* field3B8;
    void* field3C0;
    void* field3C8;
    void* field3D0;
    void* field3D8;
    void* field3E0;
    void* field3E8;
    void* field3F0;
    void* field3F8;
    void* field400;
    void* field408;
    void* field410;
    void* field418;
    void* field420;
    void* field428;
    void* field430;
    void* field438;
    void* field440;
    void* field448;
    void* field450;
    void* field458;
    void* field460;
    void* field468;
    void* field470;
    void* field478;
    void* field480;
    void* field488;
    void* field490;
    void* field498;
    void* field4A0;
    void* field4A8;
    void* field4B0;
    void* field4B8;
    void* field4C0;
    void* field4C8;
    void* field4D0;
    void* field4D8;
    void* field4E0;
    void* field4E8;
    void* field4F0;
    void* field4F8;
    void* field500;
    void* field508;
    void* field510;
    void* field518;
    void* field520;
    void* field528;
    void* field530;
    void* field538;
    void* field540;
    void* field548;
    void* field550;
    void* field558;
    void* field560;
    void* field568;
    void* field570;
    void* field578;
    void* field580;
    void* field588;
    void* field590;
    void* field598;
    void* field5A0;
    void* field5A8;
    void* field5B0;
    void* field5B8;
    void* field5C0;
    void* field5C8;
    void* field5D0;
    void* field5D8;
    void* field5E0;
    void* field5E8;
    void* field5F0;
    void* field5F8;
    void* field600;
    void* field608;
    void* field610;
    void* field618;
    void* field620;
    void* field628;
    void* field630;
    void* field638;
    void* field640;
    void* field648;
    void* field650;
    void* field658;
    void* field660;
    void* field668;
    void* field670;
    void* field678;
    void* field680;
    void* field688;
    void* field690;
    void* field698;
    void* field6A0;
    void* field6A8;
    void* field6B0;
    void* field6B8;
    void* field6C0;
    void* field6C8;
    void* field6D0;
    void* field6D8;
    void* field6E0;
    void* field6E8;
    void* field6F0;
    void* field6F8;
    void* field700;
    void* field708;
    void* field710;
    void* field718;
    void* field720;
    void* field728;
    void* field730;
    void* field738;
    void* field740;
    void* field748;
    void* field750;
    void* field758;
    void* field760;
    void* field768;
    void* field770;
    void* field778;
    void* field780;
    void* field788;
    void* field790;
    void* field798;
    void* field7A0;
    void* field7A8;
    void* field7B0;
    void* field7B8;
    void* field7C0;
    void* field7C8;
    void* field7D0;
    void* field7D8;
    void* field7E0;
    void* field7E8;
    void* field7F0;
    void* field7F8;
    void* pool;
};
void* BSTLocklessQueue_PtrMultiProdCons_Next(void*);
void BSTSmartPointer_op_assign(void*, void*);
void BSTLocklessQueue_PtrMultiProdCons_Add(void*, void*);
bool BSTLocklessQueue_ObjQueueBase_AllocAndProduce(Context* context, void* value)
{
    void* item = BSTLocklessQueue_PtrMultiProdCons_Next(&context->pool);
    if (!item)
        return false;
    BSTSmartPointer_op_assign(item, value);
    BSTLocklessQueue_PtrMultiProdCons_Add(&context->collection, item);
    return true;
}
}   // namespace f4m_141719980

// @f4 0x1417199f0
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<hkbBehaviorGraph *,hkbBehaviorGraph *,BSTScatterTableDefaultKVStorage> >::Allocate   bstscattertable.h:1665
namespace f4m_141719a00 {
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
}   // namespace f4m_141719a00

// @f4 0x141719a40
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<hkbBehaviorGraph *,UniqueBehaviorServerHelper::BehaviorGraphData,BSTScatterTableDefaultKVStorage> >::Allocate   bstscattertable.h:1665
namespace f4m_141719a50 {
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

    const size_t elementSize = 24;
    return MemoryManager_Allocate(&DAT_1438cc980, count * elementSize, 0, false);
}
}   // namespace f4m_141719a50

// @f4 0x141719bc0
// BSTArray<LoadedBehavior,BSScrapArrayAllocator>::Clear   bstarray.inl:1188
namespace f4m_141719bd0 {
struct LoadedBehavior
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    uint16_t refCountLo;
    uint16_t refCountHi;
};

class BSScrapArrayAllocator
{
public:
    void* scrapHeap;
    void* data;
    uint32_t capacity;
};

extern "C" void BSScrapArrayAllocator_Deallocate(BSScrapArrayAllocator* allocator);

static inline void ReleaseLoadedBehavior(LoadedBehavior* behavior)
{
    if (behavior->refCountHi != 0)
    {
        long* count = (long*)&behavior->refCountLo;
        long oldValue;
        long newValue;
        do
        {
            oldValue = *count;
            newValue = (oldValue & 0xffff0000) | ((oldValue - 1) & 0xffff);
        } while (_InterlockedCompareExchange(count, newValue, oldValue) != oldValue);
        if ((newValue & 0xffff) == 0)
        {
            behavior->vf3();
        }
    }
}

struct LoadedBehaviorScrapArray
{
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
};

// src: PC_PDB_2019 0x141719bd0
void Clear(LoadedBehaviorScrapArray* array, bool abFreeMemory)
{
    LoadedBehavior** entry = static_cast<LoadedBehavior**>(array->allocator.data);
    if (entry)
    {
        if (array->base.size)
        {
            uint64_t remaining = array->base.size;
            do
            {
                LoadedBehavior* behavior = *entry;
                if (behavior)
                    ReleaseLoadedBehavior(behavior);
                ++entry;
            } while (--remaining);
        }
        if (abFreeMemory)
            BSScrapArrayAllocator_Deallocate(&array->allocator);
        array->base.size = 0;
    }
}
}   // namespace f4m_141719bd0

// @f4 0x141719c70
// BSTObjectArena<BSTSmartPointer<hkbBehaviorGraph,BSTSmartPointerHavokRefCount>,BSTObjectArenaHeapAlloc,256>::Clear   bstobjectarena.h:367
namespace f4m_141719c80 {
// src: PC_PDB_2019 0x141719c80

class hkbBehaviorGraph : public hkReferencedObject {};
struct BSTSmartPointerHavokRefCount {
    __forceinline static void Release(hkReferencedObject* p) {
        p->removeReference();
    }
};

template <class T, class RefCount>
class BSTSmartPointer {
public:
    T* ptr;
    __forceinline ~BSTSmartPointer() {
        if (ptr) {
            RefCount::Release(ptr);
        }
    }
};

class ScrapHeap {
public:
    void* Allocate(size_t size, size_t align);
    void Deallocate(void* p);
};

class BSTObjectArenaScrapAllocBase {
public:
    ScrapHeap* pScrapHeap;
    ~BSTObjectArenaScrapAllocBase();
};

struct BSTObjectArenaScrapAlloc : public BSTObjectArenaScrapAllocBase {
    void* Allocate(uint32_t auiSize) const;
    void Deallocate(void* apMemory) const;
};

template <uint32_t Align>
struct BSTObjectArenaScrapAlignAlloc : public BSTObjectArenaScrapAllocBase {
    __forceinline void Deallocate(void* apMemory) const {
        pScrapHeap->Deallocate(apMemory);
    }
};

struct BSTObjectArenaHeapAlloc {
    void* Allocate(uint32_t auiSize) const;
    void Deallocate(void* apMemory) const;
};

template <class T, class AllocT, uint32_t PageCount>
class BSTObjectArena : public AllocT {
public:
    static const size_t BufferSizeC = PageCount * sizeof(T);

    struct Page {
        char cBuffer[BufferSizeC];
        Page* pNext;
    };

    Page* pHead;
    Page** ppTail;
    Page* pCurr;
    Page* pAvail;
    char* pCurrAddPos;
    char* pCurrHeadPos;
    uint32_t Size;

    __forceinline void FreeHeadPage(bool abFreeMemory) {
        Page* next = pHead->pNext;
        if (pHead == pCurr) {
            pCurrAddPos = 0;
            pCurrHeadPos = 0;
            ppTail = &pHead;
            pCurr = 0;
        } else {
            pCurrHeadPos = next->cBuffer;
        }
        if (abFreeMemory) {
            this->Deallocate(pHead);
        } else {
            pHead->pNext = pAvail;
            pAvail = pHead;
        }
        pHead = next;
    }

    __forceinline void PopFront(bool abFreeMemory = false) {
        reinterpret_cast<T*>(pCurrHeadPos)->~T();
        pCurrHeadPos += sizeof(T);
        char* endBuf = pHead->cBuffer + BufferSizeC;
        if (pCurrHeadPos >= endBuf) {
            FreeHeadPage(abFreeMemory);
        }
        --Size;
    }

    __forceinline void ClearImpl(bool abFreeMemory) {
        while (Size != 0) {
            PopFront(abFreeMemory);
        }
        while (pHead != 0) {
            FreeHeadPage(abFreeMemory);
        }
        ppTail = &pHead;
        pCurr = 0;
        pCurrAddPos = 0;
        pCurrHeadPos = 0;
        if (abFreeMemory) {
            while (pAvail != 0) {
                Page* next = pAvail->pNext;
                this->Deallocate(pAvail);
                pAvail = next;
            }
        }
    }

    void Clear(bool abFreeMemory = false);

    __forceinline char* ObtainAddPosition() {
        if (!pCurr || pCurrAddPos == pCurr->cBuffer + BufferSizeC) {
            Page* page = pAvail;
            if (page) {
                pAvail = page->pNext;
            } else {
                page = static_cast<Page*>(this->Allocate(sizeof(Page)));
            }
            if (page) {
                page->pNext = 0;
                *ppTail = page;
                ppTail = &page->pNext;
            } else {
                page = 0;
            }
            pCurr = page;
            pCurrAddPos = reinterpret_cast<char*>(page);
            if (!pCurrHeadPos) {
                pCurrHeadPos = reinterpret_cast<char*>(page);
            }
        }
        char* pos = pCurrAddPos;
        ++Size;
        pCurrAddPos = pos + sizeof(T);
        return pos;
    }

    __forceinline void AddInline(const T& arItem) {
        char* pos = ObtainAddPosition();
        if (pos) {
            ::new (pos) T(arItem);
        }
    }

    ~BSTObjectArena();
};

template <>
void BSTObjectArena<BSTSmartPointer<hkbBehaviorGraph, BSTSmartPointerHavokRefCount>, BSTObjectArenaHeapAlloc, 256>::Clear(bool abFreeMemory) {
    ClearImpl(abFreeMemory);
}
}   // namespace f4m_141719c80

// @f4 0x141719e00
// BSTLocklessQueue::PtrMultiProdCons<BSTSmartPointer<hkbBehaviorGraph,BSTSmartPointerHavokRefCount>,128,0>::Clear   bstlocklessqueue.h:202
namespace f4m_141719e10 {
extern "C" __declspec(dllimport) void* __stdcall memset(void*, int, size_t);

void BSTLocklessQueue_PtrMultiProdCons_Clear(void* apArg1)
{
    memset(apArg1, 0, 0x400);
    *(int*)((uint8_t*)apArg1 + 0x400) = 0;
    *(int*)((uint8_t*)apArg1 + 0x500) = 0;
    *(int*)((uint8_t*)apArg1 + 0x480) = 0;
    *(int*)((uint8_t*)apArg1 + 0x580) = 0;
}
}   // namespace f4m_141719e10

// @f4 0x141719e40
// BSTObjectArena<BSTSmartPointer<hkbBehaviorGraph,BSTSmartPointerHavokRefCount>,BSTObjectArenaHeapAlloc,256>::ClearFront   bstobjectarena.h:346
namespace f4m_141719e50 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    Object3* m0; // +0x0
    uint8_t pad8[0x20];
    Object2* m28; // +0x28
    int m30; // +0x30
};

struct Object2
{
    void* m0; // +0x0
};

struct Object3
{
    uint8_t pad0[0x800];
    unsigned char m800; // +0x800
};


void* BSTObjectArena_RemoveHeadPage(Object*, int);

struct HkReferencedObject
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    unsigned int m8; // +0x8
};

static inline void HkRemoveReference(void* p)
{
    HkReferencedObject* o = (HkReferencedObject*)p;
    if (((o->m8 >> 16) & 0xffff) != 0)
    {
        long* word = (long*)&o->m8;
        long oldVal, newVal;
        do
        {
            oldVal = *word;
            newVal = (oldVal & 0xffff0000) | ((oldVal - 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
        if ((newVal & 0xffff) == 0)
        {
            o->vf3();
        }
    }
}

void BSTObjectArena_ClearFront(Object* apArg1, unsigned char apArg2)
{
    if (apArg1->m28->m0 != 0)
    {
        HkRemoveReference(apArg1->m28->m0);
    }
    Object3* value = apArg1->m0;
    (*(__int64*)&apArg1->m28) += 8;
    if ((void*)apArg1->m28 >= (void*)&value->m800)
    {
        BSTObjectArena_RemoveHeadPage(apArg1, apArg2);
    }
    --apArg1->m30;
}
}   // namespace f4m_141719e50

// @f4 0x141719fa0
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<hkbBehaviorGraph *,hkbBehaviorGraph *,BSTScatterTableDefaultKVStorage> >::Deallocate   bstscattertable.h:1666
namespace f4m_141719fb0 {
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
}   // namespace f4m_141719fb0

// @f4 0x141719fe0
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<hkbBehaviorGraph *,UniqueBehaviorServerHelper::BehaviorGraphData,BSTScatterTableDefaultKVStorage> >::Deallocate   bstscattertable.h:1666
namespace f4m_141719ff0 {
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
}   // namespace f4m_141719ff0

// @f4 0x14171a080
// BSTArray<LoadedBehavior,BSScrapArrayAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_14171a090 {
// src: reasoned (Havok hkReferencedObject: the low 16 bits of the word count references, the high 16 bits hold the
// memory size, 0 for objects that are not reference counted)
class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    virtual void unk08();
    virtual void unk10();
    virtual void deleteThisReferencedObject();

    void addReference()
    {
        if (memSize != 0) {
            long oldValue, newValue;
            do {
                oldValue = memSizeAndRefCount;
                newValue = oldValue ^ ((oldValue ^ (oldValue + 1)) & 0xffff);
            } while (_InterlockedCompareExchange(&memSizeAndRefCount, newValue, oldValue) != oldValue);
        }
    }

    void removeReference()
    {
        if (memSize != 0) {
            long oldValue, newValue;
            do {
                oldValue = memSizeAndRefCount;
                newValue = oldValue ^ ((oldValue ^ (oldValue - 1)) & 0xffff);
            } while (_InterlockedCompareExchange(&memSizeAndRefCount, newValue, oldValue) != oldValue);
            if ((uint16_t)newValue == 0)
                deleteThisReferencedObject();
        }
    }

    union {
        volatile long memSizeAndRefCount;
        struct {
            uint16_t refCount;
            uint16_t memSize;
        };
    };
};

// An hkArray of hkRefPtr<T> (data pointer at +8).  src: reasoned
struct hkRefPtrArray_14171a090 {
    void* unk00;
    hkReferencedObject** data;
};

// src: reasoned name (drops the references of count pointers from start, as their destructors do)
void DestructReferences_14171a090(hkRefPtrArray_14171a090* array, unsigned int start, unsigned int count)
{
    hkReferencedObject** pointers = array->data + start;
    for (unsigned int i = 0; i < count; i++) {
        if (pointers[i])
            pointers[i]->removeReference();
    }
}
}   // namespace f4m_14171a090

// @f4 0x14171a130
// BSTScatterTableKernel<BSTScatterTableTraits<hkbBehaviorGraph *,hkbBehaviorGraph *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<hkbBehaviorGraph *>,BSTScatterTableHeapAllocator<BSTS   bstscattertable.h:301
namespace f4m_14171a140 {
struct TableEntry {
    uint64_t key;
    uint64_t value;
    TableEntry* next;
};

struct HashTable {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    TableEntry* sentinel;

    TableEntry* BSTScatterTableKernel_GetAt_3(TableEntry* table, uint32_t hash, const uint64_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::BSTScatterTableKernel_GetAt_3(TableEntry* table, uint32_t hash, const uint64_t& key) const {
    TableEntry* res = 0;
    if (table) {
        TableEntry* entry = &table[hash & (capacity - 1)];
        if (entry && entry->next) {
            uint64_t k = key;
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
}   // namespace f4m_14171a140

// @f4 0x14171a190
// BSTScatterTableKernel<BSTScatterTableTraits<hkbBehaviorGraph *,UniqueBehaviorServerHelper::BehaviorGraphData,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<hkbBehaviorGraph *>,BSTSca   bstscattertable.h:301
namespace f4m_14171a1a0 {
struct TableEntry {
    uint64_t key;
    uint64_t value;
    TableEntry* next;
};

struct HashTable {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    TableEntry* sentinel;

    TableEntry* BSTScatterTableKernel_GetAt_4(TableEntry* table, uint32_t hash, const uint64_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::BSTScatterTableKernel_GetAt_4(TableEntry* table, uint32_t hash, const uint64_t& key) const {
    TableEntry* res = 0;
    if (table) {
        TableEntry* entry = &table[hash & (capacity - 1)];
        if (entry && entry->next) {
            uint64_t k = key;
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
}   // namespace f4m_14171a1a0

// @f4 0x14171a1f0
// BSTScatterTableBase<BSTScatterTableTraits<hkbBehaviorGraph *,hkbBehaviorGraph *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<hkbBehaviorGraph *>,BSTScatterTableHeapAllocator<BSTSca   bstscattertable.h:1133
namespace f4m_14171a200 {
void BSCRC32_GenerateCRC(uint32_t *hash, const void *key, uint32_t unk);

// One chained entry of the map: the key, the value and the next entry.
struct HashEntry {
    const void *key;    // +0x00
    uint64_t value;     // +0x08
    HashEntry *next;    // +0x10
};

// The map: a bucket array of chained entries plus the end marker it stops at.
struct HashTable {
    uint32_t unk000;      // +0x00
    uint32_t mask;        // +0x04
    uint32_t unk008;      // +0x08
    uint32_t unk00c;      // +0x0c
    HashEntry *end;       // +0x10
    uint64_t unk018;      // +0x18
    HashEntry *buckets;   // +0x20
};

bool BSTScatterTableBase_GetAtImpl(HashTable *table, const void **key, uint64_t *out)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);

    HashEntry *found = 0;
    HashEntry *buckets = table->buckets;
    if (buckets) {
        uint64_t index = (table->mask - 1) & (uint64_t)hash;
        HashEntry *entry = &buckets[index];
        if (entry && entry->next) {
            do {
                if (entry->key == *key) {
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
}   // namespace f4m_14171a200

// @f4 0x14171a290
// BSTScatterTableBase<BSTScatterTableTraits<hkbBehaviorGraph *,UniqueBehaviorServerHelper::BehaviorGraphData,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<hkbBehaviorGraph *>,BSTScatt   bstscattertable.h:1133
namespace f4m_14171a2a0 {
extern "C" {
void BSCRC32_GenerateCRC(uint32_t* outHash, uint64_t key, uint32_t seed);
}

bool BSTScatterTableBase_GetAtImpl_2(uint8_t* self, const uint64_t* keyPtr, uint32_t* outVal) {
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *keyPtr, 0);
    uint8_t* table = *reinterpret_cast<uint8_t**>(self + 0x20);
    uint8_t* found = nullptr;
    if (table != nullptr) {
        uint32_t cap = *reinterpret_cast<const uint32_t*>(self + 4);
        uint8_t* cur = table + static_cast<uint64_t>(hash & (cap - 1)) * 0x18;
        if (cur != nullptr && *reinterpret_cast<void* const*>(cur + 0x10) != nullptr) {
            uint64_t key = *keyPtr;
            do {
                if (*reinterpret_cast<const uint64_t*>(cur) == key) {
                    found = cur;
                    break;
                }
                cur = *reinterpret_cast<uint8_t* const*>(cur + 0x10);
            } while (cur != nullptr && cur != *reinterpret_cast<uint8_t* const*>(self + 0x10));
        }
    }
    bool ok = (found != nullptr);
    if (ok) {
        *outVal = *reinterpret_cast<const uint32_t*>(found + 8);
    }
    return ok;
}
}   // namespace f4m_14171a2a0

// @f4 0x14171a340
// BSTScatterTableKernel<BSTScatterTableTraits<hkbBehaviorGraph *,hkbBehaviorGraph *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<hkbBehaviorGraph *>,BSTScatterTableHeapAllocator<BSTS   bstscattertable.h:236
namespace f4m_14171a350 {
// BSTScatterTableEntry<hkbBehaviorGraph*, hkbBehaviorGraph*>: one slot of the hash table.
struct HkbBehaviorGraphHkbBehaviorGraphEntry {
    void* key;
    void* value;
    HkbBehaviorGraphHkbBehaviorGraphEntry* next;
};

// BSTScatterTableKernel for keys hkbBehaviorGraph* and values hkbBehaviorGraph*: the counts of a hash table.
struct HkbBehaviorGraphHkbBehaviorGraphEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    HkbBehaviorGraphHkbBehaviorGraphEntry* GetNewEntry(HkbBehaviorGraphHkbBehaviorGraphEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
HkbBehaviorGraphHkbBehaviorGraphEntry* HkbBehaviorGraphHkbBehaviorGraphEntryKernel::GetNewEntry(HkbBehaviorGraphHkbBehaviorGraphEntry* entries)
{
    HkbBehaviorGraphHkbBehaviorGraphEntry* entry = nullptr;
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
}   // namespace f4m_14171a350

// @f4 0x14171a3a0
// BSTScatterTableKernel<BSTScatterTableTraits<hkbBehaviorGraph *,UniqueBehaviorServerHelper::BehaviorGraphData,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<hkbBehaviorGraph *>,BSTSca   bstscattertable.h:236
namespace f4m_14171a3b0 {
// The same machine code as BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,IBSTCreator<IProcedure>*,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTStaticHashMapBase<BSFixedString,IBSTCreator<IProcedure>*,256,BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<BSFixedString,IBSTCreator<IProcedure>*,BSTScatterTableDefaultKVStorage>>,256>>::GetNewEntry(BSTScatterTableEntry<BSFixedString,IBSTCreator<IProcedure>*,BSTScatterTableDefaultKVStorage>*) (0x140011ca0); the declarations below are named after that copy's types.

// BSTScatterTableEntry<BSFixedString, IBSTCreator<IProcedure>*>: one slot of the hash table.
struct BSFixedStringIBSTCreatorIProcedureEntry {
    void* key;
    void* value;
    BSFixedStringIBSTCreatorIProcedureEntry* next;
};

// BSTScatterTableKernel for keys BSFixedString and values IBSTCreator<IProcedure>*: the counts of a hash table.
struct BSFixedStringIBSTCreatorIProcedureEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BSFixedStringIBSTCreatorIProcedureEntry* BSTScatterTableKernel_GetNewEntry_2(BSFixedStringIBSTCreatorIProcedureEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BSFixedStringIBSTCreatorIProcedureEntry* BSFixedStringIBSTCreatorIProcedureEntryKernel::BSTScatterTableKernel_GetNewEntry_2(BSFixedStringIBSTCreatorIProcedureEntry* entries)
{
    BSFixedStringIBSTCreatorIProcedureEntry* entry = nullptr;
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
}   // namespace f4m_14171a3b0

// @f4 0x14171a9c0
// BSTScatterTableDefaultHashPolicy<hkbBehaviorGraph *>::Hash   bstscattertable.h:1634
namespace f4m_14171a9d0 {
struct Key;
struct Context;

// A 32-bit handle.  src: reasoned name
struct Handle {
    uint32_t value;
};

void BSCRC32_GenerateCRC(Handle* handle, Key* key, int flags);

// Returns the handle for the key.
uint32_t BSTScatterTableDefaultHashPolicy_Hash(Context* context, Key** key)
{
    Handle handle;
    BSCRC32_GenerateCRC(&handle, *key, 0);
    return handle.value;
}
}   // namespace f4m_14171a9d0

// @f4 0x14171ab70
// BSTArray<LoadedBehavior,BSScrapArrayAllocator>::InitialReserve   bstarray.inl:1486
namespace f4m_14171ab80 {
// Reserve the first block through the allocator functor.
bool BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t itemSize);

// A BSScrapArray of pointers: the allocator, then the element count.
struct ScrapPointerArray14171ab80 {
    BSScrapArrayAllocator allocator;  // 00
    BSTArrayBase base;                // 18

    bool BSTArray_InitialReserve(uint32_t capacity);
};

// Reserve room for `capacity` pointers.
bool ScrapPointerArray14171ab80::BSTArray_InitialReserve(uint32_t capacity)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    return BSTArrayBase_InitialReserve(&base, functor, capacity, sizeof(void*));
}
}   // namespace f4m_14171ab80

// @f4 0x14171ad40
// BSTLocklessQueue::PtrMultiProdCons<BSTSmartPointer<hkbBehaviorGraph,BSTSmartPointerHavokRefCount>,128,0>::Next   bstlocklessqueue.h:289
namespace f4m_14171ad50 {
// Lock-free bounded ring queue: claim a slot at the head index with a CAS,
// detach the entry, then advance the reclaim index while released slots are empty.
// src: reasoned name
struct RingQueue_14171ad50 {
    void* slots[128];
    volatile long head;
    char pad1[124];
    volatile long reclaim;
    char pad2[124];
    volatile long tail;
};

void* RingQueuePop_14171ad50(RingQueue_14171ad50* q)
{
    long head = q->head;
    long tail = q->tail;
    for (;;) {
        if (head == tail)
            return nullptr;
        if (_InterlockedCompareExchange(&q->head, head + 1, head) == head)
            break;
        head = q->head;
        tail = q->tail;
    }

    void** slot = q->slots + ((unsigned long)head & 0x7f);
    void* item = *slot;
    *slot = nullptr;

    long n = q->reclaim;
    for (;;) {
        if (q->slots[q->reclaim & 0x7f] != nullptr)
            break;
        if (q->reclaim == q->head)
            break;
        if (_InterlockedCompareExchange(&q->reclaim, n + 1, n) != n)
            break;
        n = q->reclaim;
    }
    return item;
}
}   // namespace f4m_14171ad50

// @f4 0x14171adf0
// BSTScatterTableKernel<BSTScatterTableTraits<hkbBehaviorGraph *,hkbBehaviorGraph *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<hkbBehaviorGraph *>,BSTScatterTableHeapAllocator<BSTS   bstscattertable.h:148
namespace f4m_14171ae00 {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor()
{
}
}   // namespace f4m_14171ae00

// @f4 0x14171ae00
// BSTScatterTableKernel<BSTScatterTableTraits<hkbBehaviorGraph *,UniqueBehaviorServerHelper::BehaviorGraphData,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<hkbBehaviorGraph *>,BSTSca   bstscattertable.h:148
namespace f4m_14171ae10 {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_2()
{
}
}   // namespace f4m_14171ae10

// @f4 0x14171ae10
// BSTObjectArena<BSTSmartPointer<hkbBehaviorGraph,BSTSmartPointerHavokRefCount>,BSTObjectArenaHeapAlloc,256>::PageEnd   bstobjectarena.h:66
namespace f4m_14171ae20 {
struct Obj { char m_pad[1]; };
Obj* BSTObjectArena_PageEnd(Obj* self) { return (Obj*)((char*)self + 0x800); }
}   // namespace f4m_14171ae20

// @f4 0x14171b2f0
// BSTScatterTableBase<BSTScatterTableTraits<hkbBehaviorGraph *,hkbBehaviorGraph *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<hkbBehaviorGraph *>,BSTScatterTableHeapAllocator<BSTSca   bstscattertable.h:916
namespace f4m_14171b300 {
struct ScatterEntry
{
	void* key;
	void* value;
	ScatterEntry* next;
};

struct ScatterTable
{
	uint32_t unk00;
	uint32_t capacity;
	uint32_t freeCount;
	uint32_t freeOffset;
	ScatterEntry* sentinel;
	void* unk18;
	ScatterEntry* entries;
};

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);
void BSCRC32_GenerateCRC(uint32_t* hash, void* key, uint32_t seed);
void BSTScatterTableKernel_SetAt_3(ScatterTable* table, ScatterEntry* entries, uint32_t hash, ScatterEntry* entry);

// Doubles the table (8 entries when empty) and re-inserts every used entry.
void BSTScatterTableBase_Rehash(ScatterTable* table)
{
	uint32_t oldCapacity = table->capacity;
	ScatterEntry* oldEntries = table->entries;
	uint32_t newCapacity = oldCapacity ? oldCapacity * 2 : 8;
	if (DAT_1438cce00 != 2)
		MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
	ScatterEntry* entries = static_cast<ScatterEntry*>(
		MemoryManager_Allocate(&DAT_1438cc980, newCapacity * sizeof(ScatterEntry), 0, false));
	table->capacity = newCapacity;
	table->freeCount = newCapacity;
	table->entries = entries;
	table->freeOffset = newCapacity;
	if (entries)
	{
		ScatterEntry* slot = entries;
		for (uint32_t n = newCapacity; n != 0; --n)
		{
			slot->next = NULL;
			++slot;
		}
	}
	if (!oldEntries)
		return;
	ScatterEntry* entry = oldEntries;
	uint32_t remaining = oldCapacity;
	while (remaining)
	{
		--remaining;
		if (entry->next)
		{
			uint32_t hash;
			BSCRC32_GenerateCRC(&hash, entry->key, 0);
			BSTScatterTableKernel_SetAt_3(table, table->entries, hash, entry);
		}
		++entry;
	}
	if (DAT_1438cce00 != 2)
		MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
	MemoryManager_Deallocate(&DAT_1438cc980, oldEntries, false);
}
}   // namespace f4m_14171b300

// @f4 0x14171b400
// BSTScatterTableBase<BSTScatterTableTraits<hkbBehaviorGraph *,UniqueBehaviorServerHelper::BehaviorGraphData,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<hkbBehaviorGraph *>,BSTScatt   bstscattertable.h:916
namespace f4m_14171b410 {
struct ScatterEntry
{
	void* key;
	void* value;
	ScatterEntry* next;
};

struct ScatterTable
{
	uint32_t unk00;
	uint32_t capacity;
	uint32_t freeCount;
	uint32_t freeOffset;
	ScatterEntry* sentinel;
	void* unk18;
	ScatterEntry* entries;
};

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);
void BSCRC32_GenerateCRC(uint32_t* hash, void* key, uint32_t seed);
void BSTScatterTableKernel_SetAt_4(ScatterTable* table, ScatterEntry* entries, uint32_t hash, ScatterEntry* entry);

// Doubles the table (8 entries when empty) and re-inserts every used entry.
void BSTScatterTableBase_Rehash_2(ScatterTable* table)
{
	uint32_t oldCapacity = table->capacity;
	ScatterEntry* oldEntries = table->entries;
	uint32_t newCapacity = oldCapacity ? oldCapacity * 2 : 8;
	if (DAT_1438cce00 != 2)
		MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
	ScatterEntry* entries = static_cast<ScatterEntry*>(
		MemoryManager_Allocate(&DAT_1438cc980, newCapacity * sizeof(ScatterEntry), 0, false));
	table->capacity = newCapacity;
	table->freeCount = newCapacity;
	table->entries = entries;
	table->freeOffset = newCapacity;
	if (entries)
	{
		ScatterEntry* slot = entries;
		for (uint32_t n = newCapacity; n != 0; --n)
		{
			slot->next = NULL;
			++slot;
		}
	}
	if (!oldEntries)
		return;
	ScatterEntry* entry = oldEntries;
	uint32_t remaining = oldCapacity;
	while (remaining)
	{
		--remaining;
		if (entry->next)
		{
			uint32_t hash;
			BSCRC32_GenerateCRC(&hash, entry->key, 0);
			BSTScatterTableKernel_SetAt_4(table, table->entries, hash, entry);
		}
		++entry;
	}
	if (DAT_1438cce00 != 2)
		MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
	MemoryManager_Deallocate(&DAT_1438cc980, oldEntries, false);
}
}   // namespace f4m_14171b410

// @f4 0x14171b5f0
// BSTObjectArena<BSTSmartPointer<hkbBehaviorGraph,BSTSmartPointerHavokRefCount>,BSTObjectArenaHeapAlloc,256>::RemoveHeadPage   bstobjectarena.h:105
namespace f4m_14171b600 {
struct QueuePage204814171b600 {
    void* entries[256];
    QueuePage204814171b600* next;
};

struct PagedPointerQueue204814171b600 {
    QueuePage204814171b600* first;
    QueuePage204814171b600** tailLink;
    QueuePage204814171b600* last;
    QueuePage204814171b600* recycled;
    void** writeCursor;
    QueuePage204814171b600* readPage;
};

void BSTObjectArenaHeapAlloc_Deallocate(PagedPointerQueue204814171b600* queue, QueuePage204814171b600* page);

// src: reasoned name from unlinking the first page and freeing or recycling it.
void DiscardFrontQueuePage2048_14171b600(PagedPointerQueue204814171b600* queue, bool releaseMemory)
{
    QueuePage204814171b600* page = queue->first;
    QueuePage204814171b600* next = page->next;
    if (page == queue->last) {
        queue->tailLink = &queue->first;
        queue->writeCursor = nullptr;
        queue->readPage = nullptr;
        queue->last = nullptr;
    } else {
        queue->readPage = next;
    }

    if (releaseMemory) {
        BSTObjectArenaHeapAlloc_Deallocate(queue, page);
        queue->first = next;
    } else {
        page->next = queue->recycled;
        QueuePage204814171b600* recycledPage = queue->first;
        queue->first = next;
        queue->recycled = recycledPage;
    }
}
}   // namespace f4m_14171b600

// @f4 0x14171b710
// BSTObjectArena<BSTSmartPointer<hkbBehaviorGraph,BSTSmartPointerHavokRefCount>,BSTObjectArenaHeapAlloc,256>::Reserve   bstobjectarena.h:72
namespace f4m_14171b720 {
extern "C" void* BSTObjectArenaHeapAlloc_Allocate(void*, uint32_t sz);
struct Block {
    char data[0x800];
    Block* next;
};
struct Queue {
    Block* head;
    Block** tailLink;
    Block* tail;
    Block* freeList;
    char* cur;
    char* first;
    uint32_t count;
};
void* BSTObjectArena_Reserve(Queue* q) {
    Block* t = q->tail;
    if (!t || q->cur == (char*)t + 0x800) {
        Block* blk = q->freeList;
        if (blk) {
            q->freeList = blk->next;
        } else {
            blk = (Block*)BSTObjectArenaHeapAlloc_Allocate(q, 0x808);
        }
        if (blk) {
            blk->next = 0;
            *q->tailLink = blk;
            q->tailLink = &blk->next;
        }
        q->tail = blk;
        q->cur = (char*)blk;
        if (!q->first) {
            q->first = (char*)blk;
        }
    }
    void* slot = q->cur;
    q->count++;
    q->cur += 0x8;
    return slot;
}
}   // namespace f4m_14171b720

// @f4 0x14171bcb0
// BSTScatterTableKernel<BSTScatterTableTraits<hkbBehaviorGraph *,hkbBehaviorGraph *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<hkbBehaviorGraph *>,BSTScatterTableHeapAllocator<BSTS   bstscattertable.h:370
namespace f4m_14171bcc0 {
struct ScatterEntry
{
    uint64_t key;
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
extern void BSCRC32_GenerateCRC(uint32_t* result, uint64_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool BSTScatterTableKernel_SetAt_3(ScatterTable* table, ScatterEntry* entries, uint32_t hash, const ScatterEntry* source)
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
}   // namespace f4m_14171bcc0

// @f4 0x14171be00
// BSTScatterTableKernel<BSTScatterTableTraits<hkbBehaviorGraph *,UniqueBehaviorServerHelper::BehaviorGraphData,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<hkbBehaviorGraph *>,BSTSca   bstscattertable.h:370
namespace f4m_14171be10 {
struct ScatterEntry
{
    uint64_t key;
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

extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_2(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC(uint32_t* result, uint64_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool BSTScatterTableKernel_SetAt_4(ScatterTable* table, ScatterEntry* entries, uint32_t hash, const ScatterEntry* source)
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
            ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_2(table, entries);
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
}   // namespace f4m_14171be10

// @f4 0x14171bf50
// BSTScatterTableBase<BSTScatterTableTraits<hkbBehaviorGraph *,hkbBehaviorGraph *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<hkbBehaviorGraph *>,BSTScatterTableHeapAllocator<BSTSca   bstscattertable.h:1077
namespace f4m_14171bf60 {
struct HashMap_14171bf60
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt(HashMap_14171bf60* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash(HashMap_14171bf60* map);

void BSTScatterTableBase_SetAtImpl_3(HashMap_14171bf60* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt(map, map->entries, keyHash, key, value, &result))
        BSTScatterTableBase_Rehash(map);
}
}   // namespace f4m_14171bf60

// @f4 0x14171bfe0
// BSTScatterTableBase<BSTScatterTableTraits<hkbBehaviorGraph *,UniqueBehaviorServerHelper::BehaviorGraphData,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<hkbBehaviorGraph *>,BSTScatt   bstscattertable.h:1077
namespace f4m_14171bff0 {
struct HashMap_14171bff0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_2(HashMap_14171bff0* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash_2(HashMap_14171bff0* map);

void BSTScatterTableBase_SetAtImpl_4(HashMap_14171bff0* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_2(map, map->entries, keyHash, key, value, &result))
        BSTScatterTableBase_Rehash_2(map);
}
}   // namespace f4m_14171bff0
