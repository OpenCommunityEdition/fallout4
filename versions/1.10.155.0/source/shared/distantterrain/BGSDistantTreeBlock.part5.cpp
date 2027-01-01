#include "f4_common.h"
#include <intrin.h>
#include "MemoryManager.h"
#include "BSTArray.h"
#include "TESForm.h"
#include <stdint.h>
#include "BSSpinLock.h"
#include <string.h>
#include <new>
#include "BSFixedString.h"
#include <Windows.h>

// @f4 0x1407b57a0
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BGSDistantTreeBlock::TreeGroup *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTS   bstscattertable.h:1133
namespace f4m_1407b57b0 {
// One 24-byte slot of the table's bucket array, also used as the node of a
// collision chain.
struct TableBucket
{
    uint32_t key;       // 0x00
    uint32_t unk04;     // 0x04
    uint64_t value;     // 0x08
    TableBucket* next;  // 0x10
};

struct HashTable
{
    uint32_t unk00;        // 0x00
    uint32_t mask;         // 0x04
    uint64_t unk08;        // 0x08
    TableBucket* end;      // 0x10
    uint64_t unk18;        // 0x18
    TableBucket* buckets;  // 0x20
};

// Hashes a key into the table's bucket index space.
void BSCRC32_GenerateCRC(uint32_t* hash, uint32_t key, uint32_t seed);

// Looks a key up in the hash table and reports its stored value.
bool BSTScatterTableBase_GetAtImpl(HashTable* table, const uint32_t* key, uint64_t* out)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);

    TableBucket* found = nullptr;
    if (table->buckets != nullptr)
    {
        TableBucket* bucket = &table->buckets[hash & (table->mask - 1)];
        if (bucket != nullptr && bucket->next != nullptr)
        {
            do
            {
                if (bucket->key == *key)
                {
                    found = bucket;
                    break;
                }
                bucket = bucket->next;
            } while (bucket != nullptr && bucket != table->end);
        }
    }

    bool any = found != nullptr;
    if (any)
        *out = found->value;
    return any;
}
}   // namespace f4m_1407b57b0

// @f4 0x1407b5830
// BSResource::EntryDBBase<BSResource::EntryDBTraits<BGSBttDB::DBTraits,BSResource::EntryDB<BGSBttDB::DBTraits> > >::GetEntry   bsresourceentrydb.h:795
namespace f4m_1407b5840 {
struct Handle {
    void* value;
};

struct Owner {
    char pad_a[0x80];
    char table;
};

extern void* BSResource_REntryCache_Acquire_2(char* table, void* key, void (*callback)());
extern void BSResource_REntryCache_NoOpFunctor();
extern void* BSResource_REntryCache_AcquireIfExist(char* table, void* key);
extern void BSResource_SDirectory2_GetReader(Handle* handle);
extern bool BSResource_SDirectory2_Exists(void* value, void* key);
extern void* BSResource_REntryCache_Acquire(char* table, void* key, Handle** handle);
extern void SDirectory2_HandlePolicy_ReleaseReader(void* value);

// Finds or creates an entry and stores it through the output pointer.
bool BSResource_EntryDBBase_GetEntry(Owner* owner, void* key, void** output, bool create)
{
    void* entry;
    if (create) {
        entry = BSResource_REntryCache_Acquire_2(&owner->table, key, BSResource_REntryCache_NoOpFunctor);
    } else {
        entry = BSResource_REntryCache_AcquireIfExist(&owner->table, key);
        if (!entry) {
            Handle handle;
            BSResource_SDirectory2_GetReader(&handle);
            if (BSResource_SDirectory2_Exists(handle.value, key)) {
                Handle* pointer = &handle;
                entry = BSResource_REntryCache_Acquire(&owner->table, key, &pointer);
            }
            SDirectory2_HandlePolicy_ReleaseReader(handle.value);
        }
    }
    *output = entry;
    return entry != 0;
}
}   // namespace f4m_1407b5840

// @f4 0x1407b73e0
// BSResource::EntryDB<BGSBttDB::DBTraits>::Request   bsresourceentrydb.h:1457
namespace f4m_1407b73f0 {
struct Token_1407b73f0 {
    uint64_t unk00;
    uint64_t unk08;
};

struct Owner_1407b73f0 {
    uint8_t unk00[0x100];
    uint8_t inner[8];
};

extern void (*DAT_1436d8c38)();

Token_1407b73f0* BSResource_ID_ctor(Token_1407b73f0* output);
int BSResource_EntryDBBase_Request(void* inner, void* first, Token_1407b73f0* token, void* second, uint8_t flag, uint32_t count, uint64_t value);

int BSResource_EntryDB_Request(Owner_1407b73f0* owner, void* first, void* second, uint8_t flag, uint32_t count, uint64_t value)
{
    Token_1407b73f0 token;
    int result = BSResource_EntryDBBase_Request(owner->inner, first, BSResource_ID_ctor(&token), second, flag, count, value);
    if (result == 6)
        DAT_1436d8c38();
    return result;
}
}   // namespace f4m_1407b73f0

// @f4 0x1407b7470
// BSResource::EntryDBBase<BSResource::EntryDBTraits<BGSBttDB::DBTraits,BSResource::EntryDB<BGSBttDB::DBTraits> > >::Request   bsresourceentrydb.h:877
namespace f4m_1407b7480 {
struct Container {
    char field_00[0x80];
    char sub_80[1];
};

void* BSResource_REntryCache_Acquire_2(void* table, void* key, void* callback);
void* BSResource_REntryCache_Acquire(void* table, void* key, void*** ref);
void BSResource_RHandleType_op_assign(void* slot, int value);
void* BSResource_REntryCache_AcquireIfExist(void* table, void* key);
int BSResource_EntryDBBase_RequestEntry(Container* container, void* arg, void* item, void** slot, int number, void* extra);
void BSResource_SDirectory2_GetReader(void** handle);
void SDirectory2_HandlePolicy_ReleaseReader(void* handle);
bool BSResource_SDirectory2_Exists(void* handle, void* key);
void BSResource_REntryCache_NoOpFunctor();

// Finds or creates an entry for a key, then hands it on.
int BSResource_EntryDBBase_Request(Container* container, void* arg, void* key, void** slot, bool flag, int number, void* extra)
{
    void* item;
    if (flag) {
        item = BSResource_REntryCache_Acquire_2(container->sub_80, key, &BSResource_REntryCache_NoOpFunctor);
    } else {
        item = BSResource_REntryCache_AcquireIfExist(container->sub_80, key);
        if (!item) {
            void* handle;
            BSResource_SDirectory2_GetReader(&handle);
            if (BSResource_SDirectory2_Exists(handle, key)) {
                void** handleRef = &handle;
                item = BSResource_REntryCache_Acquire(container->sub_80, key, &handleRef);
            }
            SDirectory2_HandlePolicy_ReleaseReader(handle);
        }
    }
    if (!item)
        return 1;
    if (*slot == item)
        BSResource_RHandleType_op_assign(slot, 0);
    return BSResource_EntryDBBase_RequestEntry(container, arg, item, slot, number, extra);
}
}   // namespace f4m_1407b7480

// @f4 0x1407b7570
// BSResource::EntryDBBase<BSResource::EntryDBTraits<BGSBttDB::DBTraits,BSResource::EntryDB<BGSBttDB::DBTraits> > >::Request   bsresourceentrydb.h:1020
namespace f4m_1407b7580 {
struct Tmp_1407b7580
{
    char data[0x10];
};

void* BSResource_ID_ctor(Tmp_1407b7580* tmp);

struct Owner_1407b7580
{
    void BSResource_EntryDBBase_Request(void* a, void* tmp, void* b, bool flag, uint32_t n, void* p);
    void BSResource_EntryDBBase_Request_2(void* a, void* b, bool flag, uint32_t n, void* p);
};

void Owner_1407b7580::BSResource_EntryDBBase_Request_2(void* a, void* b, bool flag, uint32_t n, void* p)
{
    Tmp_1407b7580 tmp;
    BSResource_EntryDBBase_Request(a, BSResource_ID_ctor(&tmp), b, flag, n, p);
}
}   // namespace f4m_1407b7580

// @f4 0x1407b76e0
// BSResource::EntryDBBase<BSResource::EntryDBTraits<BGSBttDB::DBTraits,BSResource::EntryDB<BGSBttDB::DBTraits> > >::RequestEntry   bsresourceentrydb.h:696
namespace f4m_1407b76f0 {
// BSResource_EntryDBBase_RequestEntry: looks up an entry and, when a new slot was claimed, fills it in.
// src: reasoned name (callees 0x141b6d750/0x1407b4020/0x1407b69a0).

int32_t BSResource_EntryDBBaseUtil_RequestEntryAction(void* a1, void* a2, int32_t* claimed, uint32_t a4);
void BSResource_RHandleType_op_assign(void* a1, void* a2);
int32_t BSResource_EntryDBBase_QueueToStreamer(void* a1, void* a2, void* a3, uint32_t a4, void* a5);

int32_t BSResource_EntryDBBase_RequestEntry(void* a1, void* a2, void* a3, void* a4, uint32_t a5, void* a6)
{
    int32_t claimed = 0;
    int32_t result = BSResource_EntryDBBaseUtil_RequestEntryAction(a1, a3, &claimed, a5);
    BSResource_RHandleType_op_assign(a4, a3);
    if (claimed == 1)
        return BSResource_EntryDBBase_QueueToStreamer(a1, a2, a3, a5, a6);
    return result;
}
}   // namespace f4m_1407b76f0
