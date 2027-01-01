#include "f4_common.h"
#include "MemoryManager.h"
#include "BSTEventSink.h"
#include "BSTEventSource.h"
#include <type_traits>
#include <stdint.h>

// @f4 0x140c46a70
// PipboyThrottleManager::PipboyThrottleManager   pipboythrottlemanager.cpp:17
namespace f4m_140c46a80 {
extern char DAT_143786158;

void* PipboyThrottleManager_ctor(void* rcx)
{
    *(uint64_t*)((uint8_t*)rcx + 0x0c) = 0;
    *(uint32_t*)((uint8_t*)rcx + 0x14) = 0;
    *(void**)((uint8_t*)rcx + 0x18) = (void*)&DAT_143786158;
    *(uint64_t*)((uint8_t*)rcx + 0x28) = 0;
    return rcx;
}
}   // namespace f4m_140c46a80

// @f4 0x140c46aa0
// PipboyThrottleManager::~PipboyThrottleManager   pipboythrottlemanager.cpp:22
namespace f4m_140c46ab0 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void BSTScatterTableBase_dtor(void*);

void PipboyThrottleManager_dtor(Object* apArg1)
{
    BSTScatterTableBase_dtor(&apArg1->m8);
}
}   // namespace f4m_140c46ab0

// @f4 0x140c46ab0
// PipboyThrottleManager::Register   pipboythrottlemanager.cpp:29
namespace f4m_140c46ac0 {
unsigned char BSTScatterTableKernel_SetAt(__int64, __int64, int, __int64, __int64, __int64);
void BSTScatterTableBase_Rehash(__int64);
void BSCRC32_GenerateCRC(__int64, int, int);

void PipboyThrottleManager_Register(__int64 a0, __int64 a1, int a2)
{
    __int64 v1003;
    unsigned int v1004;
    __int64 v1005;
    unsigned int v1006;
    unsigned int v1020;
    int v_lh3;
    __int64 v1021;
    __int64 v1022;
    __int64 v1023;
    unsigned int v1024;
    __int64 v1025;
    __int64 v1026;
    unsigned char v1031;
    __int64 v1040;
    __int64 v1054;
    __int64 v1055;
    __int64 v1056;
    __int64 v1057;
    unsigned int v1058;
    __int64 v1059;
    unsigned char v1064;
    char v_lh0;
    v1003 = (__int64)((__int64)(a0) + (__int64)8);
    v1004 = (unsigned int)((unsigned int)(a2));
    v1005 = (__int64)((__int64)&v_lh3);
    v1006 = (unsigned int)((unsigned int)0);
    BSCRC32_GenerateCRC((__int64)(v1005), (int)((int)(v1004)), (int)((int)(v1006)));
    v1020 = (unsigned int)(v_lh3);
    v1021 = (__int64)(*(__int64*)((char*)(v1003) + 32));
    v1022 = (__int64)((__int64)&v_lh0);
    v1023 = (__int64)((__int64)&a2);
    v1024 = (unsigned int)(v1020);
    v1025 = (__int64)((__int64)&a1);
    v1026 = (__int64)(v1003);
    v1031 = (unsigned char)BSTScatterTableKernel_SetAt((__int64)(v1026), (__int64)(v1021), (int)((int)(v1024)), (__int64)(v1023), (__int64)(v1025), (__int64)(v1022));
    if (v1031 == (unsigned char)0) {
        do {
            v1040 = (__int64)(v1003);
            BSTScatterTableBase_Rehash((__int64)(v1040));
            v1054 = (__int64)(*(__int64*)((char*)(v1003) + 32));
            v1055 = (__int64)((__int64)&v_lh0);
            v1056 = (__int64)((__int64)&a1);
            v1057 = (__int64)((__int64)&a2);
            v1058 = (unsigned int)(v1020);
            v1059 = (__int64)(v1003);
            v1064 = (unsigned char)BSTScatterTableKernel_SetAt((__int64)(v1059), (__int64)(v1054), (int)((int)(v1058)), (__int64)(v1057), (__int64)(v1056), (__int64)(v1055));
        } while (v1064 == (unsigned char)0);
    }
    return;
}
}   // namespace f4m_140c46ac0

// @f4 0x140c46b50
// PipboyThrottleManager::Unregister   pipboythrottlemanager.cpp:37
namespace f4m_140c46b60 {
// src: PC_PDB_2019 0x140c46b60 (declaration types; members are read and written at byte offsets)

extern uint8_t* imp_memcpy_s;
void BSCRC32_GenerateCRC(uint8_t*, uint32_t, uint32_t);

void PipboyThrottleManager_Unregister(uint8_t* self, uint8_t* a1, uint32_t a2)
{
    uint32_t h8;
    uint64_t v0;
    uint64_t v1;
    uint64_t v2;
    uint64_t t0;
    uint64_t t1;
    uint64_t t2;
    BSCRC32_GenerateCRC((uint8_t*)&h8, a2, 0);
    if ((*(uint64_t*)(self + 0x28) != (uint64_t)0)) {
        if ((*(uint64_t*)(((uint8_t*)(uint8_t*)*(uint64_t*)(self + 0x28) + (((uint64_t)(*(uint32_t*)(self + 0xc) - 1) & (uint64_t)h8) + (((uint64_t)(*(uint32_t*)(self + 0xc) - 1) & (uint64_t)h8) * (uint64_t)2)) * 8) + 0x10) != (uint64_t)0)) {
            v0 = 0;
            v1 = (*(uint64_t*)(self + 0x28) + ((((uint64_t)(*(uint32_t*)(self + 0xc) - 1) & (uint64_t)h8) + (((uint64_t)(*(uint32_t*)(self + 0xc) - 1) & (uint64_t)h8) * (uint64_t)2)) * (uint64_t)8));
            do {
                t0 = *(uint64_t*)((uint8_t*)(uint8_t*)v1 + 0x10);
                if ((*(uint32_t*)((uint8_t*)(uint8_t*)v1) == a2)) {
                    t1 = *(uint64_t*)((uint8_t*)(uint8_t*)v1 + 0x10);
                    if ((t1 == *(uint64_t*)(self + 0x18))) {
                        if ((v0 != (uint64_t)0)) {
                            *(uint64_t*)((uint8_t*)(uint8_t*)v0 + 0x10) = *(uint64_t*)(self + 0x18);
                            v2 = v0;
                        } else {
                            v2 = (uint64_t)0;
                        }
                        *(uint64_t*)((uint8_t*)(uint8_t*)v1 + 0x10) = (uint64_t)0;
                        *(uint32_t*)(self + 0x10) = (*(uint32_t*)(self + 0x10) + 1);
                        return;
                    } else {
                        *(uint64_t*)((uint8_t*)(uint8_t*)v1 + 0x10) = (uint64_t)0;
                        ((void (*)(uint64_t, uint32_t, uint64_t, uint32_t))imp_memcpy_s)(v1, 0x18, t1, 0x18);
                        *(uint64_t*)((uint8_t*)(uint8_t*)t1 + 0x10) = (uint64_t)0;
                        *(uint32_t*)(self + 0x10) = (*(uint32_t*)(self + 0x10) + 1);
                        return;
                    }
                }
                v0 = v1;
                v1 = t0;
            } while ((v1 != *(uint64_t*)(self + 0x18)));
            t2 = *(uint64_t*)(self + 0x18);
            return;
        } else {
            return;
        }
    } else {
        return;
    }
}
}   // namespace f4m_140c46b60

// @f4 0x140c46c20
// PipboyThrottleManager::Update   pipboythrottlemanager.cpp:43
namespace f4m_140c46c30 {
// addr: 0x140c46c30
// src: reasoned from PC_PDB_2019 0x140c46c30

struct IPipboyThrottledValue  // src: PDB 1.10.155
{
    virtual void Update() = 0;
};

struct BSTScatterTableEntry  // src: PDB 1.10.155
{
    unsigned int Key;                  // 0x00
    IPipboyThrottledValue* Value;      // 0x08
    BSTScatterTableEntry* pNext;       // 0x10
};  // size 0x18

struct BSTHashMap  // src: PDB 1.10.155
{
    char pad0[0x0c];                   // 0x00
    unsigned int uiSize;               // 0x0c
    char pad1[0x18];                   // 0x10
    BSTScatterTableEntry* pTable;      // 0x28
};  // size 0x30

struct PipboyThrottleManager  // src: PC_PDB_2019 0x140c46c30
{
    BSTHashMap ValueMap;               // 0x00
    void Update();
};

static inline bool IsSlotUnused(const BSTScatterTableEntry* cur, const BSTScatterTableEntry* end)
{
    return cur < end && cur->pNext == nullptr;
}

void PipboyThrottleManager::Update()  // src: PC_PDB_2019 0x140c46c30
{
    BSTScatterTableEntry* end = nullptr;
    BSTScatterTableEntry* current = nullptr;
    BSTScatterTableEntry* bound = nullptr;
    if (ValueMap.pTable != nullptr)
    {
        bound = &ValueMap.pTable[ValueMap.uiSize];
        current = ValueMap.pTable;
        while (IsSlotUnused(current, bound))
            ++current;
    }
    if (ValueMap.pTable != nullptr)
        end = &ValueMap.pTable[ValueMap.uiSize];
    while (current != end)
    {
        current->Value->Update();
        do
            ++current;
        while (current < bound && current->pNext == nullptr);
    }
}
}   // namespace f4m_140c46c30

// @f4 0x140c46cb0
// <lambda_e0892cdc2093f37ddd12af60430d9eaa>::operator()   pipboythrottlemanager.cpp:45
namespace f4m_140c46cc0 {
// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
uint32_t lambda_e0892cdc_op_call(void* arg0, void* arg1, char* arg2)
{
    char* value1 = *reinterpret_cast<char**>(arg2);
    (*reinterpret_cast<void (***)(char*)>(arg2))[0](arg2);
    return 1;
}
}   // namespace f4m_140c46cc0

// @f4 0x140c46cd0
// <lambda_e0892cdc2093f37ddd12af60430d9eaa>::<helper_func_cdecl>   pipboythrottlemanager.cpp:48
namespace f4m_140c46ce0 {
// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
uint32_t lambda_e0892cdc(void* arg0, char* arg1)
{
    char* value1 = *reinterpret_cast<char**>(arg1);
    (*reinterpret_cast<void (***)(char*)>(arg1))[0](arg1);
    return 1;
}
}   // namespace f4m_140c46ce0

// @f4 0x140c46d00
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,IPipboyThrottledValue *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterT   bstscattertable.h:606
namespace f4m_140c46d10 {
struct ScatterTableEntry140c46d10
{
    uint32_t key;
    uint64_t value;
    ScatterTableEntry140c46d10* next;
};

struct ScatterTable140c46d10
{
    uint32_t pad00;
    uint32_t capacity;
    uint32_t free;
    uint32_t good;
    ScatterTableEntry140c46d10* sentinel;
};

// src: reasoned name (BSTScatterTable remove: finds the key in its bucket chain, hands the value out, unlinks it)
bool ScatterTable_Remove_140c46d10(ScatterTable140c46d10* table, ScatterTableEntry140c46d10* entries, uint32_t hash, const uint32_t* key, uint64_t** value)
{
    bool removed = false;
    if (entries) {
        ScatterTableEntry140c46d10* entry = &entries[hash & (table->capacity - 1)];
        if (entry->next) {
            ScatterTableEntry140c46d10* previous = 0;
            do {
                if (entry->key == *key) {
                    removed = true;
                    **value = entry->value;
                    ScatterTableEntry140c46d10* next = entry->next;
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
}   // namespace f4m_140c46d10

// @f4 0x140c46de0
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,IPipboyThrottledValue *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTab   bstscattertable.h:1505
namespace f4m_140c46df0 {
struct _140c46df0_Obj {
    void (**vtbl)(...);
    void Call0() {
        reinterpret_cast<void (*)(_140c46df0_Obj*)>(vtbl[0])(this);
    }
};
struct _140c46df0_Entry {
    uint64_t key;
    _140c46df0_Obj* val;
    _140c46df0_Entry* next;
};

struct _140c46df0_Iter {
    _140c46df0_Entry* cur;
    _140c46df0_Entry* end;

    _140c46df0_Iter(_140c46df0_Entry* entries, uint32_t cap) : cur(0), end(0) {
        if (entries) {
            cur = entries;
            end = entries + cap;
            bool go = true;
            while (go) {
                if (cur >= end || cur->next) {
                    go = false;
                } else {
                    ++cur;
                }
            }
        }
    }

    void Advance() {
        do {
            ++cur;
        } while (cur < end && !cur->next);
    }
};

struct _140c46df0_Table {
    uint32_t pad0;
    uint32_t cap;
    uint8_t pad1[0x18];
    _140c46df0_Entry* entries;

    _140c46df0_Iter Begin() const {
        return _140c46df0_Iter(entries, cap);
    }

    _140c46df0_Entry* End() const {
        return entries ? entries + cap : 0;
    }
};

// Iterates occupied hash-table entries and invokes the entry visitor.
// src: PC_PDB_2019 0x140c46df0
void _140c46df0_TraverseEntries(_140c46df0_Table* table) {
    _140c46df0_Iter it = table->Begin();
    _140c46df0_Entry* end = table->End();
    while (it.cur != end) {
        it.cur->val->Call0();
        it.Advance();
    }
}
}   // namespace f4m_140c46df0

// @f4 0x140c46e70
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,IPipboyThrottledValue *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTab   bstscattertable.h:962
namespace f4m_140c46e80 {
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
}   // namespace f4m_140c46e80

// @f4 0x140c46f30
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,IPipboyThrottledValue *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterT   bstscattertable.h:438
namespace f4m_140c46f40 {
struct HashEntry
{
    uint32_t key;
    uintptr_t value;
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
extern void BSCRC32_GenerateCRC(uint32_t* result, uint32_t key, uint32_t seed);

inline void Fill(HashEntry* entry, HashEntry* next, const uint32_t* key, const uintptr_t* value)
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
bool BSTScatterTableKernel_SetAt(HashTable* table, HashEntry* entries, uint32_t hash, const uint32_t* key, const uintptr_t* value)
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
                HashEntry* freeEntry = BSTScatterTableKernel_GetNewEntry(table, entries);
                if (freeEntry) {
                    uint32_t residentHash;
                    BSCRC32_GenerateCRC(&residentHash, bucket->key, 0);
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
}   // namespace f4m_140c46f40

// @f4 0x140c470a0
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,IPipboyThrottledValue *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTab   bstscattertable.h:1058
namespace f4m_140c470b0 {
struct Key {
    uint32_t value;
};

struct Object {
    char field_00[0x20];
    void* field_20;
};

void BSCRC32_GenerateCRC(Key* key, uint32_t id, uint32_t flag);
bool BSTScatterTableKernel_SetAt(Object* object, void* first, uint32_t key, uint32_t* id, void* arg, void* extra);
void BSTScatterTableBase_Rehash(Object* object);

// Retries an operation until it succeeds.
void BSTScatterTableBase_SetAtImpl(Object* object, uint32_t* id, void* arg, void* extra)
{
    Key key;
    BSCRC32_GenerateCRC(&key, *id, 0);
    uint32_t value = key.value;
    while (!BSTScatterTableKernel_SetAt(object, object->field_20, value, id, arg, extra))
        BSTScatterTableBase_Rehash(object);
}
}   // namespace f4m_140c470b0

// @f4 0x140c47290
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,IPipboyThrottledValue *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTab   bstscattertable.h:1024
namespace f4m_140c472a0 {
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
}   // namespace f4m_140c472a0

// @f4 0x140c473e0
// BSTScatterTableEntry<unsigned int,IPipboyThrottledValue *,BSTScatterTableDefaultKVStorage>::`scalar deleting destructor'
namespace f4m_140c473f0 {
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
}   // namespace f4m_140c473f0

// @f4 0x140c47430
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int,IPipboyThrottledValue *,BSTScatterTableDefaultKVStorage> >::Allocate   bstscattertable.h:1665
namespace f4m_140c47440 {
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
}   // namespace f4m_140c47440

// @f4 0x140c474e0
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int,IPipboyThrottledValue *,BSTScatterTableDefaultKVStorage> >::Deallocate   bstscattertable.h:1666
namespace f4m_140c474f0 {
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
}   // namespace f4m_140c474f0

// @f4 0x140c47560
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,IPipboyThrottledValue *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterT   bstscattertable.h:236
namespace f4m_140c47570 {
// BSTScatterTableEntry<uint, IPipboyThrottledValue*>: one slot of the hash table.
struct UintIPipboyThrottledValueEntry {
    uint32_t key;
    void* value;
    UintIPipboyThrottledValueEntry* next;
};

// BSTScatterTableKernel for keys uint and values IPipboyThrottledValue*: the counts of a hash table.
struct UintIPipboyThrottledValueEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    UintIPipboyThrottledValueEntry* GetNewEntry(UintIPipboyThrottledValueEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
UintIPipboyThrottledValueEntry* UintIPipboyThrottledValueEntryKernel::GetNewEntry(UintIPipboyThrottledValueEntry* entries)
{
    UintIPipboyThrottledValueEntry* entry = nullptr;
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
}   // namespace f4m_140c47570

// @f4 0x140c47630
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,IPipboyThrottledValue *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterT   bstscattertable.h:148
namespace f4m_140c47640 {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor()
{
}
}   // namespace f4m_140c47640

// @f4 0x140c47640
// BSTScatterTableDefaultKVStorage<unsigned int,IPipboyThrottledValue *>::QKey   bstscattertable.h:1615
namespace f4m_140c47650 {
// Returns the object itself so callers can use the instance as the result.
void *BSTScatterTableDefaultKVStorage_QKey(void *object)
{
    return object;
}
}   // namespace f4m_140c47650

// @f4 0x140c47650
// BSTScatterTableEntry<unsigned int,IPipboyThrottledValue *,BSTScatterTableDefaultKVStorage>::QKey   bstscattertable.h:77
namespace f4m_140c47660 {
// Returns its argument unchanged.
void *BSTScatterTableEntry_QKey(void *value)
{
    return value;
}
}   // namespace f4m_140c47660

// @f4 0x140c47660
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,IPipboyThrottledValue *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterT   bstscattertable.h:163
namespace f4m_140c47670 {
extern char DAT_143786158;

class BGSProcedureRangeExecState
{
public:
    const void* BSTScatterTableKernel_QTerminatorAddr() const;
};

const void* BGSProcedureRangeExecState::BSTScatterTableKernel_QTerminatorAddr() const
{
    return &DAT_143786158;
}
}   // namespace f4m_140c47670

// @f4 0x140c47670
// BSTScatterTableDefaultKVStorage<unsigned int,IPipboyThrottledValue *>::QValue   bstscattertable.h:1616
namespace f4m_140c47680 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableDefaultKVStorage_QValue(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_140c47680

// @f4 0x140c47680
// BSTScatterTableEntry<unsigned int,IPipboyThrottledValue *,BSTScatterTableDefaultKVStorage>::QValue   bstscattertable.h:78
namespace f4m_140c47690 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableEntry_QValue(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_140c47690

// @f4 0x140c47690
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,IPipboyThrottledValue *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTab   bstscattertable.h:916
namespace f4m_140c476a0 {
// Hash table grow: doubles the slot count (8 when empty), makes a new slot
// array, marks every slot empty, then re-inserts each used old slot and frees
// the old array.

extern int DAT_1438cce00;
extern char DAT_1438cc980;

void MemoryManager_UpdateInitState(void* heap, void* initState);
void* MemoryManager_Allocate(void* heap, size_t size, unsigned int alignment, bool aligned);
void MemoryManager_Deallocate(void* heap, void* memory, bool aligned);
void BSCRC32_GenerateCRC(unsigned int* hash, unsigned int key, unsigned int seed);

struct Entry_FUN_140c476a0
{
    unsigned int key;
    unsigned int pad04;
    void* value;
    Entry_FUN_140c476a0* next;
};

struct Table_FUN_140c476a0
{
    unsigned int pad00;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int freeIndex;
    void* pad10;
    void* sentinel;
    Entry_FUN_140c476a0* entries;
};

void BSTScatterTableKernel_SetAt_2(Table_FUN_140c476a0* table, Entry_FUN_140c476a0* entries, unsigned int hash, Entry_FUN_140c476a0* source);

void BSTScatterTableBase_Rehash(Table_FUN_140c476a0* table)
{
    unsigned int oldCapacity = table->capacity;
    Entry_FUN_140c476a0* oldEntries = table->entries;
    unsigned int newCapacity = oldCapacity ? oldCapacity * 2 : 8;

    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    Entry_FUN_140c476a0* entries = (Entry_FUN_140c476a0*)MemoryManager_Allocate(&DAT_1438cc980, (size_t)newCapacity * sizeof(Entry_FUN_140c476a0), 0, false);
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
        Entry_FUN_140c476a0* e = oldEntries;
        while (oldCapacity)
        {
            --oldCapacity;
            if (e->next)
            {
                unsigned int hash;
                BSCRC32_GenerateCRC(&hash, e->key, 0);
                BSTScatterTableKernel_SetAt_2(table, table->entries, hash, e);
            }
            ++e;
        }
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, oldEntries, false);
    }
}
}   // namespace f4m_140c476a0

// @f4 0x140c477a0
// BSTHashMapBase<BSTHashMapTraits<unsigned int,IPipboyThrottledValue *,BSTDefaultScatterTable<unsigned int,IPipboyThrottledValue *> > >::RemoveAt   bsthashmap.h:228
namespace f4m_140c477b0 {
// BSTHashMapBase_RemoveAt: hashes a 32-bit key and inserts (key, value) into the hash table at +0x08.
// src: reasoned (shape of a BSTHashMap insert; name unknown)

void BSCRC32_GenerateCRC(uint32_t* a_out, uint32_t a_data, uint32_t a_seed);

struct Table_140c477b0
{
	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	void*    entries;  // 20

	void BSTScatterTableKernel_ConditionalRemoveAt(void* a_entries, uint32_t a_hash, const uint32_t& a_key, void* const& a_value);
};

struct Owner_140c477b0
{
	void*           vtbl;   // 00
	Table_140c477b0 table;  // 08

	void BSTHashMapBase_RemoveAt(const uint32_t& a_key, void* a_value);
};
void Owner_140c477b0::BSTHashMapBase_RemoveAt(const uint32_t& a_key, void* a_value)
{
	Table_140c477b0* t = &table;
	uint32_t hash;
	BSCRC32_GenerateCRC(&hash, a_key, 0);
	void* value = a_value;
	t->BSTScatterTableKernel_ConditionalRemoveAt(t->entries, hash, a_key, value);
}
}   // namespace f4m_140c477b0

// @f4 0x140c47800
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,IPipboyThrottledValue *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterT   bstscattertable.h:681
namespace f4m_140c47810 {
struct Registry;
struct RegistryEntry;
struct RegistryValue;

struct RemovedValue
{
    RegistryValue** output;
};

bool BSTScatterTableKernel_ConditionalRemoveAt(Registry* registry, RegistryEntry* entries, uint32_t hash,
                   const uint32_t& key, const RemovedValue& callback);

bool BSTScatterTableKernel_RemoveAt(Registry* registry, RegistryEntry* entries, uint32_t hash,
                   const uint32_t& key, RegistryValue** output)
{
    RemovedValue callback = {output};
    return BSTScatterTableKernel_ConditionalRemoveAt(registry, entries, hash, key, callback);
}
}   // namespace f4m_140c47810

// @f4 0x140c47830
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,IPipboyThrottledValue *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTab   bstscattertable.h:1150
namespace f4m_140c47840 {
// BSTScatterTableBase_RemoveAtImpl: hashes a 32-bit key and inserts (key, value) into this hash table.
// src: reasoned (shape of a BSTHashMap insert; name unknown)

void BSCRC32_GenerateCRC(uint32_t* a_out, uint32_t a_data, uint32_t a_seed);  // hashes a 32-bit key

struct Table_140c47840
{
	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	void*    entries;  // 20

	void BSTScatterTableKernel_ConditionalRemoveAt(void* a_entries, uint32_t a_hash, const uint32_t& a_key, void* const& a_value);
	void BSTScatterTableBase_RemoveAtImpl(const uint32_t& a_key, void* a_value);
};

void Table_140c47840::BSTScatterTableBase_RemoveAtImpl(const uint32_t& a_key, void* a_value)
{
	Table_140c47840* t = this;
	uint32_t hash;
	BSCRC32_GenerateCRC(&hash, a_key, 0);
	void* value = a_value;
	t->BSTScatterTableKernel_ConditionalRemoveAt(t->entries, hash, a_key, value);
}
}   // namespace f4m_140c47840

// @f4 0x140c478a0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,IPipboyThrottledValue *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterT   bstscattertable.h:370
namespace f4m_140c478b0 {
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
}   // namespace f4m_140c478b0

// @f4 0x140c479f0
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,IPipboyThrottledValue *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTab   bstscattertable.h:1077
namespace f4m_140c47a00 {
uint32_t BSCRC32_GenerateCRC(uint32_t* out, uint32_t value, uint32_t seed);
bool BSTScatterTableKernel_SetAt(void* table, void* nodes, uint32_t hash, uint32_t* key, void** value, void* slot);
void BSTScatterTableBase_Rehash(void* table);

// Open-addressed class map owned by the pathing factory manager.  src: RTTI
struct ClassMapTable
{
    uint32_t unk00;
    uint32_t bucketCount;
    uint32_t freeCount;
    uint32_t unk0C;
    void* unk10;
    void* unk18;
    void* nodes;
};

__forceinline void InsertWithGrow(ClassMapTable* table, uint32_t hash, uint32_t* key, void** value)
{
    bool slot;
    while (!BSTScatterTableKernel_SetAt(table, table->nodes, hash, key, value, &slot))
    {
        BSTScatterTableBase_Rehash(table);
    }
}

void BSTScatterTableBase_SetAtImpl_2(ClassMapTable* table, uint32_t* key, void** value)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    InsertWithGrow(table, hash, key, value);
}
}   // namespace f4m_140c47a00
