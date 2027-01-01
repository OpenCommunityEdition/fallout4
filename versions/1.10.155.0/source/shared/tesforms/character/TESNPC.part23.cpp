#include "f4_common.h"
#include "BSTArray.h"
#include <string.h>
#include "BSSimpleList.h"
#include "BSFixedString.h"
#include "NiObject.h"
#include "NiRefObject.h"
#include <float.h>
#include <stdint.h>
#include "NiPoint3.h"
#include <new>
#include <type_traits>
#include <stddef.h>
#include "MemoryManager.h"
#include "TESForm.h"
#include <emmintrin.h>
#include <intrin.h>
#include "BSScrapArray.h"
#include "NiExtraData.h"
#include "BSSpinLock.h"
#include <atomic>
#include <cstdint>
#include "Setting.h"
#include <stdlib.h>
#include "BSHandleRefObject.h"
#include "NiPointer.h"

// @f4 0x1405c43b0
// BSTObjectArena<NiAVObject *,BSTObjectArenaScrapAlloc,6>::Add<NiPointer<NiAVObject> >   bstobjectarena.h:195
namespace f4m_1405c43c0 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    Object4* m0; // +0x0
};

struct Object2
{
    void* m0; // +0x0
};

struct Object3
{
    uint8_t pad0[0x38];
    int m38; // +0x38
};

struct Object4
{
    virtual void vf0();
    virtual void vf1();
    int m8; // +0x8
};


Object2* BSTObjectArena_Reserve(void*, void*);

int BSTObjectArena_Add(Object3* aP0, Object* apArg1)
{
    Object2* result = (Object2*)(BSTObjectArena_Reserve(aP0, apArg1));
    if (0 != result)
    {
        result->m0 = apArg1->m0;
    }
    int value5 = aP0->m38 - 1;
    if (apArg1->m0 != 0)
    {
        int value2 = aP0->m38 - 1;
        Object4* value3 = apArg1->m0;
        long count0 = _InterlockedDecrement((long*)&apArg1->m0->m8);
        if (count0 == 0)
        {
            value3->vf1();
            value5 = value2;
        }
    }
    return value5;
}
}   // namespace f4m_1405c43c0

// @f4 0x1405c5820
// Find<NiAVObject *,ArrayEqualFunctor<NiAVObject *,BSGeometry *>,BSTObjectArenaScrapAlloc,BSGeometry *,6>   bstarrayalg.h:226
namespace f4m_1405c5830 {
// Segmented array: blocks of 6 elements, the next block's address stored right after the last slot.
// src: reasoned layout (block walk, cursors at +0x28/+0x30)
struct Block1405c5830 {
    void* items[6];
    Block1405c5830* next;
};

struct SegmentIterator1405c5830 {
    void** current;
    Block1405c5830* block;

    SegmentIterator1405c5830(void** position, Block1405c5830* owner) : current(position), block(owner) {}
    SegmentIterator1405c5830(const SegmentIterator1405c5830& other) : current(other.current), block(other.block) {}
};

struct SegmentedArray1405c5830 {
    void* unk00;
    Block1405c5830* readBlock;
    void* unk10;
    Block1405c5830* lastBlock;
    void* unk20;
    void** writeCursor;
    void** readCursor;

    inline void** Normalize(void** position) const
    {
        Block1405c5830* block = lastBlock;
        if (block && position >= block->items + 6) {
            if (block->next)
                position = (void**)block->next;
        }
        return position;
    }

    inline SegmentIterator1405c5830 Begin() const
    {
        return readCursor == writeCursor ? SegmentIterator1405c5830(Normalize(writeCursor), 0)
                                         : SegmentIterator1405c5830(readBlock ? readCursor : 0, readBlock);
    }
};

// src: reasoned name (index of the element matching *value in read order, -1 when absent)
int SegmentedPointerArray_IndexOf_1405c5830(SegmentedArray1405c5830* array, const void** value)
{
    int index = 0;
    SegmentIterator1405c5830 it = array->Begin();
    void** end = array->Normalize(array->writeCursor);
    void** current = it.current;
    Block1405c5830* block = it.block;
    while (current != end) {
        if (*current == *value)
            return index;
        ++current;
        ++index;
        if (current >= block->items + 6) {
            block = block->next;
            if (block)
                current = (void**)block;
        }
    }
    return -1;
}
}   // namespace f4m_1405c5830

// @f4 0x1405c58f0
// Find<NiAVObject *,ArrayEqualFunctor<NiAVObject *,NiNode *>,BSTObjectArenaScrapAlloc,NiNode *,6>   bstarrayalg.h:226
namespace f4m_1405c5900 {
// Segmented array: blocks of 6 elements, the next block's address stored right after the last slot.
// src: reasoned layout (block walk, cursors at +0x28/+0x30)
struct Block1405c5900 {
    void* items[6];
    Block1405c5900* next;
};

struct SegmentIterator1405c5900 {
    void** current;
    Block1405c5900* block;

    SegmentIterator1405c5900(void** position, Block1405c5900* owner) : current(position), block(owner) {}
    SegmentIterator1405c5900(const SegmentIterator1405c5900& other) : current(other.current), block(other.block) {}
};

struct SegmentedArray1405c5900 {
    void* unk00;
    Block1405c5900* readBlock;
    void* unk10;
    Block1405c5900* lastBlock;
    void* unk20;
    void** writeCursor;
    void** readCursor;

    inline void** Normalize(void** position) const
    {
        Block1405c5900* block = lastBlock;
        if (block && position >= block->items + 6) {
            if (block->next)
                position = (void**)block->next;
        }
        return position;
    }

    inline SegmentIterator1405c5900 Begin() const
    {
        return readCursor == writeCursor ? SegmentIterator1405c5900(Normalize(writeCursor), 0)
                                         : SegmentIterator1405c5900(readBlock ? readCursor : 0, readBlock);
    }
};

// src: reasoned name (index of the element matching *value in read order, -1 when absent)
int SegmentedPointerArray_IndexOf_1405c5900(SegmentedArray1405c5900* array, const void** value)
{
    int index = 0;
    SegmentIterator1405c5900 it = array->Begin();
    void** end = array->Normalize(array->writeCursor);
    void** current = it.current;
    Block1405c5900* block = it.block;
    while (current != end) {
        if (*current == *value)
            return index;
        ++current;
        ++index;
        if (current >= block->items + 6) {
            block = block->next;
            if (block)
                current = (void**)block;
        }
    }
    return -1;
}
}   // namespace f4m_1405c5900

// @f4 0x1405c9a40
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,float,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned   bstscattertable.h:438
namespace f4m_1405c9a50 {
struct HashEntry
{
    uint32_t key;
    uint32_t value;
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
extern void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t key, uint32_t seed);

inline void Fill(HashEntry* entry, HashEntry* next, const uint32_t* key, const uint32_t* value)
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
bool BSTScatterTableKernel_SetAt_2(HashTable* table, HashEntry* entries, uint32_t hash, const uint32_t* key, const uint32_t* value)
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
                HashEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_2(table, entries);
                if (freeEntry) {
                    uint32_t residentHash;
                    BSCRC32_GenerateCRC_2(&residentHash, bucket->key, 0);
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
}   // namespace f4m_1405c9a50

// @f4 0x1405ca040
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,enum BGSCharacterMorph::BODY_MORPH_REGION,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapA   bstscattertable.h:438
namespace f4m_1405ca050 {
struct FixedStr_1405ca050 {
    void* pData;
};

extern "C" {
void BSFixedString_ctor_2(FixedStr_1405ca050* dst, const FixedStr_1405ca050* src);
}

struct ScatterEntry_1405ca050;
extern "C" void BSTScatterTableKernel_ConstructEntry(ScatterEntry_1405ca050* dst, ScatterEntry_1405ca050* next, const FixedStr_1405ca050* key, const uint32_t* value);

struct ScatterEntry_1405ca050 {
    FixedStr_1405ca050 key;
    uint32_t value;
    ScatterEntry_1405ca050* next;

    ScatterEntry_1405ca050(ScatterEntry_1405ca050* nextEntry, const FixedStr_1405ca050& newKey, const uint32_t& newValue) {
        BSFixedString_ctor_2(&key, &newKey);
        value = newValue;
        next = nextEntry;
    }
};

struct ScatterTable_1405ca050;
extern ScatterEntry_1405ca050* BSTScatterTableKernel_GetNewEntry_5(ScatterTable_1405ca050* table, ScatterEntry_1405ca050* entries);
extern void BSCRC32_GenerateCRC(uint32_t* outHash, void* key, uint32_t seed);

struct ScatterTable_1405ca050 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_1405ca050* sentinel;
    bool SetAt(ScatterEntry_1405ca050* entries, uint32_t hash, const FixedStr_1405ca050* key, const uint32_t* value);
};

// src: PC_PDB_2019 0x1405ca050
bool ScatterTable_1405ca050::SetAt(ScatterEntry_1405ca050* entries, uint32_t hash, const FixedStr_1405ca050* key, const uint32_t* value) {
    bool result = false;
    if (entries) {
        ScatterEntry_1405ca050* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry_1405ca050(sentinel, *key, *value);
            --freeCount;
            result = true;
        } else {
            ScatterEntry_1405ca050* cur = entry;
            do {
                if (cur->key.pData == key->pData) {
                    cur->value = *value;
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);
            if (!result) {
                ScatterEntry_1405ca050* freeEntry = BSTScatterTableKernel_GetNewEntry_5(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC(&existingHash, entry->key.pData, 0);
                    ScatterEntry_1405ca050* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        BSTScatterTableKernel_ConstructEntry(freeEntry, entry->next, key, value);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry_1405ca050), entry, sizeof(ScatterEntry_1405ca050));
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
}   // namespace f4m_1405ca050

// @f4 0x1405ca260
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,float,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned i   bstscattertable.h:1058
namespace f4m_1405ca270 {
struct Key {
    uint32_t value;
};

struct Object {
    char field_00[0x20];
    void* field_20;
};

void BSCRC32_GenerateCRC_2(Key* key, uint32_t id, uint32_t flag);
bool BSTScatterTableKernel_SetAt_2(Object* object, void* first, uint32_t key, uint32_t* id, void* arg, void* extra);
void BSTScatterTableBase_Rehash_2(Object* object);

// Retries an operation until it succeeds.
void BSTScatterTableBase_SetAtImpl_3(Object* object, uint32_t* id, void* arg, void* extra)
{
    Key key;
    BSCRC32_GenerateCRC_2(&key, *id, 0);
    uint32_t value = key.value;
    while (!BSTScatterTableKernel_SetAt_2(object, object->field_20, value, id, arg, extra))
        BSTScatterTableBase_Rehash_2(object);
}
}   // namespace f4m_1405ca270

// @f4 0x1405ca4a0
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,enum BGSCharacterMorph::BODY_MORPH_REGION,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAll   bstscattertable.h:1058
namespace f4m_1405ca4b0 {
struct ScatterTable {
    uint64_t state;
    uint64_t count;
    uint64_t capacity;
    uint64_t flags;
    void* entries;
};

void BSTScatterTableBase_Rehash_3(ScatterTable* table);
void BSCRC32_GenerateCRC(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt_3(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl_7(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_3(table, table->entries, keyHash, key, value, extra)) {
        BSTScatterTableBase_Rehash_3(table);
    }
}
}   // namespace f4m_1405ca4b0

// @f4 0x1405caf10
// BSTObjectArena<NiAVObject *,BSTObjectArenaScrapAlloc,6>::BSTObjectArena<NiAVObject *,BSTObjectArenaScrapAlloc,6>   bstobjectarena.h:145
namespace f4m_1405caf20 {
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
}   // namespace f4m_1405caf20

// @f4 0x1405cbeb0
// BSTObjectArena<NiAVObject *,BSTObjectArenaScrapAlloc,6>::~BSTObjectArena<NiAVObject *,BSTObjectArenaScrapAlloc,6>   bstobjectarena.h:149
namespace f4m_1405cbec0 {
extern "C" void BSTObjectArenaScrapAlloc_Deallocate(void* q, void* page);
extern "C" void BSTObjectArenaScrapAllocBase_dtor(void* q);

struct Page_1405cbec0 {
    uint64_t items[6];
    Page_1405cbec0* next;
};

struct ChunkQueue_1405cbec0 {
    uint64_t unk00;
    Page_1405cbec0* head;
    Page_1405cbec0** tailNext;
    Page_1405cbec0* tail;
    Page_1405cbec0* freeList;
    uint64_t* headPtr;
    uint64_t* curItem;
    uint32_t count;

    void PopFrontPage(Page_1405cbec0* cur, Page_1405cbec0* next) {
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

    ~ChunkQueue_1405cbec0();
};

// Drains remaining uint64 items and releases active and free-list pages.
// src: reasoned name
ChunkQueue_1405cbec0::~ChunkQueue_1405cbec0() {
    while (count != 0) {
        Page_1405cbec0* cur = head;
        ++curItem;
        if (curItem >= &cur->items[6]) {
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
        Page_1405cbec0* next = freeList->next;
        BSTObjectArenaScrapAlloc_Deallocate(this, freeList);
        freeList = next;
    }
    BSTObjectArenaScrapAllocBase_dtor(this);
}
}   // namespace f4m_1405cbec0

// @f4 0x1405ceaa0
// BSTObjectArena<NiAVObject *,BSTObjectArenaScrapAlloc,6>::Begin   bstobjectarena.h:554
namespace f4m_1405ceab0 {
// src: REASONED constructs the iterator state, following a next chunk at the end of the current one.
uint64_t* BuildChunkIteratorAtBoundary30_1405ceab0(const uintptr_t* fields, uint64_t* result) {
    const uintptr_t end = fields[6];
    uintptr_t current = fields[5];
    uint64_t empty[2];
    uint64_t occupied[2];
    const uint64_t* selected;
    if (end == current) {
        const uintptr_t chunk = fields[3];
        if (chunk && current >= chunk + 0x30) {
            const uintptr_t next = *reinterpret_cast<const uintptr_t*>(chunk + 0x30);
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
}   // namespace f4m_1405ceab0

// @f4 0x1405ceca0
// BSTObjectArena<NiAVObject *,BSTObjectArenaScrapAlloc,6>::Clear   bstobjectarena.h:367
namespace f4m_1405cecb0 {
extern "C" void BSTObjectArenaScrapAlloc_Deallocate(void* q, void* page);

struct Page_1405cecb0 {
    uint64_t items[6];
    Page_1405cecb0* next;
};

struct ChunkQueue_1405cecb0 {
    uint64_t unk00;
    Page_1405cecb0* head;
    Page_1405cecb0** tailNext;
    Page_1405cecb0* tail;
    Page_1405cecb0* freeList;
    uint64_t* headPtr;
    uint64_t* curItem;
    uint32_t count;

    void PopFrontPage(Page_1405cecb0* cur, Page_1405cecb0* next, bool freePages) {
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

// Clears queued 64-bit entries and optionally frees active and free-list pages.
// src: reasoned name
void ChunkQueue_1405cecb0::Clear(bool freePages) {
    while (count != 0) {
        Page_1405cecb0* cur = head;
        ++curItem;
        if (curItem >= &cur->items[6]) {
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
            Page_1405cecb0* next = freeList->next;
            BSTObjectArenaScrapAlloc_Deallocate(this, freeList);
            freeList = next;
        }
    }
}
}   // namespace f4m_1405cecb0

// @f4 0x1405cfc20
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,NiPoint3,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFix   bstscattertable.h:1133
namespace f4m_1405cfc30 {
struct Key1405cfc30 { void* pData; };
struct Point1405cfc30
{
    float x;
    float y;
    float z;
    Point1405cfc30& operator=(Point1405cfc30 const& other)
    {
        x = other.x;
        y = other.y;
        z = other.z;
        return *this;
    }
};
struct Entry1405cfc30
{
    Key1405cfc30 key;
    Point1405cfc30 value;
    uint8_t pad14[4];
    Entry1405cfc30* pNext;
};
struct Table1405cfc30
{
    uint8_t pad00[4];
    uint32_t uiSize;
    uint8_t pad08[8];
    Entry1405cfc30* pTerminator;
    uint8_t pad18[8];
    Entry1405cfc30* pTable;
};

void BSCRC32_GenerateCRC(uint32_t* hash, uint64_t key, uint32_t seed);

// src: PC_PDB_2019 0x1405cfc30
bool BSTScatterTableBase_GetAtImpl_7(Table1405cfc30 const* table, Key1405cfc30 const& aKey, Point1405cfc30& aValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, (uint64_t)aKey.pData, 0);

    Entry1405cfc30* found = nullptr;
    Entry1405cfc30* entries = table->pTable;
    if (entries)
    {
        Entry1405cfc30* entry = &entries[hash & (table->uiSize - 1)];
        if (entry && entry->pNext)
        {
            void* const keyData = aKey.pData;
            do
            {
                if (entry->key.pData == keyData)
                {
                    found = entry;
                    break;
                }
                entry = entry->pNext;
            } while (entry && entry != table->pTerminator);
        }
    }

    bool result = found != nullptr;
    if (result)
    {
        aValue = found->value;
    }
    return result;
}
}   // namespace f4m_1405cfc30

// @f4 0x1405d0a70
// BSTObjectArena<NiAVObject *,BSTObjectArenaScrapAlloc,6>::PageEnd   bstobjectarena.h:66
namespace f4m_1405d0a80 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint8_t unk30;
};

void* BSTObjectArena_PageEnd(UnkObject* self) {
    return &self->unk30;
}
}   // namespace f4m_1405d0a80

// @f4 0x1405d0a80
// BSTObjectArena<NiAVObject *,BSTObjectArenaScrapAlloc,6>::PageEndT   bstobjectarena.h:68
namespace f4m_1405d0a90 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint8_t unk30;
};

void* BSTObjectArena_PageEndT(UnkObject* self) {
    return &self->unk30;
}
}   // namespace f4m_1405d0a90

// @f4 0x1405d23d0
// BSTObjectArena<NiAVObject *,BSTObjectArenaScrapAlloc,6>::RemoveHeadPage   bstobjectarena.h:105
namespace f4m_1405d23e0 {
extern "C" void BSTObjectArenaScrapAlloc_Deallocate(void* queue, void* page);

struct Page_1405d23e0 {
    uint8_t items[0x30];
    Page_1405d23e0* next;
};

struct ChunkQueue_1405d23e0 {
    uint64_t unk00;
    Page_1405d23e0* head;
    Page_1405d23e0** tailNext;
    Page_1405d23e0* tail;
    Page_1405d23e0* freeList;
    uint8_t* headPtr;
    uint8_t* curItem;
    uint32_t count;
};

// src: reasoned name
void PopFrontPage_1405d23e0(ChunkQueue_1405d23e0* queue, bool freePages) {
    Page_1405d23e0* cur = queue->head;
    Page_1405d23e0* next = cur->next;
    if (cur == queue->tail) {
        queue->tailNext = &queue->head;
        queue->headPtr = 0;
        queue->curItem = 0;
        queue->tail = 0;
    } else {
        queue->curItem = next->items;
    }
    if (freePages) {
        BSTObjectArenaScrapAlloc_Deallocate(queue, cur);
    } else {
        cur->next = queue->freeList;
        queue->freeList = queue->head;
    }
    queue->head = next;
}
}   // namespace f4m_1405d23e0

// @f4 0x1405d2640
// BSTObjectArena<NiAVObject *,BSTObjectArenaScrapAlloc,6>::Reserve   bstobjectarena.h:72
namespace f4m_1405d2650 {
// A block of six 8-byte slots followed by the next-block link.
struct Block_1405d2650
{
    uint64_t         slots[6]; // 0x00
    Block_1405d2650* next;     // 0x30
};

// A queue of 8-byte slots kept in linked blocks.
struct SlotQueue_1405d2650
{
    uint64_t* BSTObjectArena_Reserve();
    Block_1405d2650* BSTObjectArenaScrapAlloc_Allocate(uint64_t size); // allocates a block

    uint8_t           unk00[0x10];
    Block_1405d2650** tail;      // 0x10, link to fill with the next block
    Block_1405d2650*  current;   // 0x18
    Block_1405d2650*  freeList;  // 0x20
    uint64_t*         cursor;    // 0x28
    Block_1405d2650*  first;     // 0x30
    uint32_t          count;     // 0x38
};

// Reserves the next slot, starting a new block when the current one is full.
uint64_t* SlotQueue_1405d2650::BSTObjectArena_Reserve()
{
    if (!current || cursor == current->slots + 6)
    {
        Block_1405d2650* block = freeList;
        if (block)
        {
            freeList = block->next;
        }
        else
        {
            block = BSTObjectArenaScrapAlloc_Allocate(sizeof(Block_1405d2650));
        }
        if (block)
        {
            block->next = NULL;
            *tail = block;
            tail = &block->next;
        }
        current = block;
        cursor = block->slots;
        if (!first)
        {
            first = block;
        }
    }
    ++count;
    return cursor++;
}
}   // namespace f4m_1405d2650

// @f4 0x1405d3d20
// BSTObjectArena<NiAVObject *,BSTObjectArenaScrapAlloc,6>::begin   bstobjectarena.h:555
namespace f4m_1405d3d30 {
// src: REASONED constructs the iterator state, following a next chunk at the end of the current one.
uint64_t* BuildChunkIteratorAtBoundary30_1405d3d30(const uintptr_t* fields, uint64_t* result) {
    const uintptr_t end = fields[6];
    uintptr_t current = fields[5];
    uint64_t empty[2];
    uint64_t occupied[2];
    const uint64_t* selected;
    if (end == current) {
        const uintptr_t chunk = fields[3];
        if (chunk && current >= chunk + 0x30) {
            const uintptr_t next = *reinterpret_cast<const uintptr_t*>(chunk + 0x30);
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
}   // namespace f4m_1405d3d30
