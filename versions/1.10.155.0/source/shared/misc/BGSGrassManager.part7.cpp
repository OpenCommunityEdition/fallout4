#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include <new>
#include <stdint.h>
#include <string.h>
#include <type_traits>
#include <emmintrin.h>
#include "NiPoint3.h"

// @f4 0x140194db0
// BSQueuedResourceCollection<BSResource::EntryDB<BSModelDB::DBTraits>,2>::HandleEntry::HandleEntry   bsqueuedresourcecollection.h:104
namespace f4m_140194dc0 {
void BSFixedString_ctor_2(void* object, void* context);

struct Object
{
    void* unknown000;
    uint8_t unknown008[0x8];
    int unknown010;
};

Object* BSQueuedResourceCollection_HandleEntry_ctor_2(Object* object, void** source, void* context)
{
    object->unknown000 = *source;
    *source = nullptr;
    BSFixedString_ctor_2(&object->unknown008, context);
    object->unknown010 = -1;
    return object;
}
}   // namespace f4m_140194dc0

// @f4 0x140196690
// BSResource::EntryDBBase<BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits> > >::CallWaitForEntry   bsresourceentrydb.h:635
namespace f4m_1401966a0 {
struct Target_1401966a0;

// A pointer-sized value passed by value.
struct Extra_1401966a0
{
    void* pointer;
};
void BSResource_EntryDBBaseUtil_WaitForEntry(Target_1401966a0* target, bool flag, uint32_t value, Extra_1401966a0 extra);

struct Forwarder_1401966a0
{
    void BSResource_EntryDBBase_CallWaitForEntry(Target_1401966a0* target, bool flag, uint32_t value, Extra_1401966a0 extra);
};

// Passes the call on to BSResource_EntryDBBaseUtil_WaitForEntry; the object itself is not used.
void Forwarder_1401966a0::BSResource_EntryDBBase_CallWaitForEntry(Target_1401966a0* target, bool flag, uint32_t value, Extra_1401966a0 extra)
{
    BSResource_EntryDBBaseUtil_WaitForEntry(target, flag, value, extra);
}
}   // namespace f4m_1401966a0

// @f4 0x140196aa0
// BSResource::EntryDB<BSModelDB::DBTraits>::Demand   bsresourceentrydb.h:1604
namespace f4m_140196ab0 {
void BSResource_EntryDBBase_Demand(unsigned __int64, unsigned int, unsigned __int64, unsigned __int64, unsigned char, unsigned __int64);

void BSResource_EntryDB_Demand(unsigned __int64 auiArg0, unsigned __int64 auiArg1, unsigned __int64 auiArg2, unsigned char auiArg3, unsigned __int64 auiArg4)
{
	BSResource_EntryDBBase_Demand(auiArg0 + 0x100, 0, auiArg1, auiArg2, (unsigned char)auiArg3, auiArg4);
}
}   // namespace f4m_140196ab0

// @f4 0x140196ad0
// BSResource::EntryDBBase<BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits> > >::Demand   bsresourceentrydb.h:914
namespace f4m_140196ae0 {
struct FUN_140196ae0_Owner
{
    char  pad00[0x80];
    void* table;
};

void* BSResource_REntryCache_Acquire(void* table, void* key, void* create);
void* BSResource_REntryCache_AcquireIfExist(void* table, void* key);
void* BSResource_REntryCache_Acquire_2(void* table, void* key, void* args);
void  BSResource_REntryCache_NoOpFunctor();
void  BSResource_SDirectory2_GetReader(void** name);
bool  BSResource_SDirectory2_Exists(void* name, void* key);
void  SDirectory2_HandlePolicy_ReleaseReader(void* name);
void  BSResource_RHandleType_op_assign(void** slot, void* value);
int   BSResource_EntryDBBase_DemandEntry(FUN_140196ae0_Owner* owner, void* context, void* entry, void** slot, void* extra, bool create);

// Finds (or creates) the entry for key, clears the slot if it already holds it,
// then hands the entry on to the next step.
int BSResource_EntryDBBase_Demand(FUN_140196ae0_Owner* owner, void* context, void* key, void** slot, bool create, void* extra)
{
    void* entry;
    if (create)
    {
        entry = BSResource_REntryCache_Acquire(&owner->table, key, (void*)&BSResource_REntryCache_NoOpFunctor);
    }
    else
    {
        entry = BSResource_REntryCache_AcquireIfExist(&owner->table, key);
        if (entry)
            goto found;
        void* name;
        BSResource_SDirectory2_GetReader(&name);
        if (BSResource_SDirectory2_Exists(name, key))
        {
            void* args = &name;
            entry = BSResource_REntryCache_Acquire_2(&owner->table, key, &args);
        }
        SDirectory2_HandlePolicy_ReleaseReader(name);
    }
    if (!entry)
        return 1;
found:
    if (*slot == entry)
        BSResource_RHandleType_op_assign(slot, 0);
    return BSResource_EntryDBBase_DemandEntry(owner, context, entry, slot, extra, create);
}
}   // namespace f4m_140196ae0

// @f4 0x140196be0
// BSResource::EntryDBBase<BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits> > >::Demand   bsresourceentrydb.h:1078
namespace f4m_140196bf0 {
uint64_t BSResource_EntryDBBase_Demand(uint64_t, uint32_t, uint64_t, uint64_t, uint8_t, uint64_t);

uint64_t BSResource_EntryDBBase_Demand_2(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4, uint64_t arg5)
{
    const uint64_t callResult1 = BSResource_EntryDBBase_Demand(arg1, 0, arg2, arg3, static_cast<uint8_t>(arg4), arg5);
    return callResult1;
}
}   // namespace f4m_140196bf0

// @f4 0x140196fa0
// BSTScatterTableBase<BSTScatterTableTraits<unsigned __int64,GrassType *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned __int64>,BSTScatterTableHeapAllocator<BSTScatterTableEn   bstscattertable.h:1133
namespace f4m_140196fb0 {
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
}   // namespace f4m_140196fb0

// @f4 0x140197060
// BSResource::EntryDBBase<BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits> > >::GetEntry   bsresourceentrydb.h:795
namespace f4m_140197070 {
struct Handle {
    void* value;
};

struct Owner {
    char pad_a[0x80];
    char table;
};

extern void* BSResource_REntryCache_Acquire(char* table, void* key, void (*callback)());
extern void BSResource_REntryCache_NoOpFunctor();
extern void* BSResource_REntryCache_AcquireIfExist(char* table, void* key);
extern void BSResource_SDirectory2_GetReader(Handle* handle);
extern bool BSResource_SDirectory2_Exists(void* value, void* key);
extern void* BSResource_REntryCache_Acquire_2(char* table, void* key, Handle** handle);
extern void SDirectory2_HandlePolicy_ReleaseReader(void* value);

// Finds or creates an entry and stores it through the output pointer.
bool BSResource_EntryDBBase_GetEntry(Owner* owner, void* key, void** output, bool create)
{
    void* entry;
    if (create) {
        entry = BSResource_REntryCache_Acquire(&owner->table, key, BSResource_REntryCache_NoOpFunctor);
    } else {
        entry = BSResource_REntryCache_AcquireIfExist(&owner->table, key);
        if (!entry) {
            Handle handle;
            BSResource_SDirectory2_GetReader(&handle);
            if (BSResource_SDirectory2_Exists(handle.value, key)) {
                Handle* pointer = &handle;
                entry = BSResource_REntryCache_Acquire_2(&owner->table, key, &pointer);
            }
            SDirectory2_HandlePolicy_ReleaseReader(handle.value);
        }
    }
    *output = entry;
    return entry != 0;
}
}   // namespace f4m_140197070

// @f4 0x1401973a0
// BSResource::EntryDBBase<BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits> > >::OnWaitForEntry   bsresourceentrydb.h:845
namespace f4m_1401973b0 {
extern "C" bool BSResource_EntryDBBaseUtil_WaitForEntry(void* self, uint8_t arg2, uint32_t arg3, void* arg4);
extern "C" void BSResource_EntryDBBase_ForceLoadEntry_3(void* self, void* arg2, void* arg3);

extern "C" void BSResource_EntryDBBase_OnWaitForEntry(void* self, void* arg2, uint8_t arg3, uint32_t arg4, void* arg5)
{
    if (!BSResource_EntryDBBaseUtil_WaitForEntry(arg2, arg3, arg4, arg5)) {
        BSResource_EntryDBBase_ForceLoadEntry_3(self, arg2, arg5);
    }
}
}   // namespace f4m_1401973b0

// @f4 0x140197e00
// BSTHashMapBase<BSTHashMapTraits<unsigned __int64,GrassType *,BSTDefaultScatterTable<unsigned __int64,GrassType *> > >::RemoveAt   bsthashmap.h:228
namespace f4m_140197e10 {
// BSTHashMapBase_RemoveAt: hashes a pointer key and inserts (key, value) into the hash table at +0x08.
// src: reasoned (shape of a BSTHashMap insert; name unknown)

void BSCRC32_GenerateCRC(uint32_t* a_out, void* a_data, uint32_t a_seed);  // hashes a pointer-sized key

struct Table_140197e10
{
	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	void*    entries;  // 20

	void BSTScatterTableKernel_ConditionalRemoveAt(void* a_entries, uint32_t a_hash, void* const& a_key, void* const& a_value);
};

struct Owner_140197e10
{
	void*           vtbl;   // 00
	Table_140197e10 table;  // 08

	void BSTHashMapBase_RemoveAt(void* const& a_key, void* a_value);
};
void Owner_140197e10::BSTHashMapBase_RemoveAt(void* const& a_key, void* a_value)
{
	Table_140197e10* t = &table;
	uint32_t hash;
	BSCRC32_GenerateCRC(&hash, a_key, 0);
	void* value = a_value;
	t->BSTScatterTableKernel_ConditionalRemoveAt(t->entries, hash, a_key, value);
}
}   // namespace f4m_140197e10

// @f4 0x140197e60
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned __int64,GrassType *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned __int64>,BSTScatterTableHeapAllocator<BSTScatterTable   bstscattertable.h:681
namespace f4m_140197e70 {
struct Arg;

// An 8-byte value passed by copy.  src: reasoned name
struct Value {
    void* data;
};

void BSTScatterTableKernel_ConditionalRemoveAt(Arg* a, Arg* b, Arg* c, Arg* d, Value* value);

// Forwards the call, passing the fifth argument wrapped in a value by address.
void BSTScatterTableKernel_RemoveAt(Arg* a, Arg* b, Arg* c, Arg* d, void* data)
{
    Value value;
    value.data = data;
    BSTScatterTableKernel_ConditionalRemoveAt(a, b, c, d, &value);
}
}   // namespace f4m_140197e70

// @f4 0x140197e90
// BSTScatterTableBase<BSTScatterTableTraits<unsigned __int64,GrassType *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned __int64>,BSTScatterTableHeapAllocator<BSTScatterTableEn   bstscattertable.h:1150
namespace f4m_140197ea0 {
// BSTScatterTableBase_RemoveAtImpl: hashes a pointer key and inserts (key, value) into this hash table.
// src: reasoned (shape of a BSTHashMap insert; name unknown)

void BSCRC32_GenerateCRC(uint32_t* a_out, void* a_data, uint32_t a_seed);  // hashes a pointer-sized key

struct Table_140197ea0
{
	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	void*    entries;  // 20

	void BSTScatterTableKernel_ConditionalRemoveAt(void* a_entries, uint32_t a_hash, void* const& a_key, void* const& a_value);
	void BSTScatterTableBase_RemoveAtImpl(void* const& a_key, void* a_value);
};

void Table_140197ea0::BSTScatterTableBase_RemoveAtImpl(void* const& a_key, void* a_value)
{
	Table_140197ea0* t = this;
	uint32_t hash;
	BSCRC32_GenerateCRC(&hash, a_key, 0);
	void* value = a_value;
	t->BSTScatterTableKernel_ConditionalRemoveAt(t->entries, hash, a_key, value);
}
}   // namespace f4m_140197ea0

// @f4 0x140198290
// BSResource::EntryDB<BSModelDB::DBTraits>::Request   bsresourceentrydb.h:1429
namespace f4m_1401982a0 {
struct ResourceTable;
struct ResourceKey;
struct ResourceHandle;
struct RequestOptions;

struct ResourceManager
{
    std::aligned_storage<0x100, 8>::type managerState;
    ResourceTable& GetTable()
    {
        return *reinterpret_cast<ResourceTable*>(&tableStorage);
    }

    uintptr_t tableStorage;
};

enum ResourceResult
{
    kReportFailure = 6
};

extern void (*DAT_1436d8c38)();

ResourceResult BSResource_EntryDBBase_Request(ResourceTable* table, void* requestContext, const ResourceKey* key,
                             ResourceHandle* handle, bool create, uint32_t flags,
                             const RequestOptions* options);

ResourceResult BSResource_EntryDB_Request(ResourceManager* manager, const ResourceKey* key,
                             ResourceHandle* handle, bool create, uint32_t flags,
                             const RequestOptions* options)
{
    const ResourceResult result = BSResource_EntryDBBase_Request(&manager->GetTable(), 0, key, handle, create,
                                               flags, options);
    if (result == kReportFailure)
    {
        DAT_1436d8c38();
    }
    return result;
}
}   // namespace f4m_1401982a0

// @f4 0x1401982e0
// BSResource::EntryDBBase<BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits> > >::Request   bsresourceentrydb.h:877
namespace f4m_1401982f0 {
struct Container {
    char field_00[0x80];
    char sub_80[1];
};

void* BSResource_REntryCache_Acquire(void* table, void* key, void* callback);
void* BSResource_REntryCache_Acquire_2(void* table, void* key, void*** ref);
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
        item = BSResource_REntryCache_Acquire(container->sub_80, key, &BSResource_REntryCache_NoOpFunctor);
    } else {
        item = BSResource_REntryCache_AcquireIfExist(container->sub_80, key);
        if (!item) {
            void* handle;
            BSResource_SDirectory2_GetReader(&handle);
            if (BSResource_SDirectory2_Exists(handle, key)) {
                void** handleRef = &handle;
                item = BSResource_REntryCache_Acquire_2(container->sub_80, key, &handleRef);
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
}   // namespace f4m_1401982f0

// @f4 0x1401983e0
// BSResource::EntryDBBase<BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits> > >::Request   bsresourceentrydb.h:1001
namespace f4m_1401983f0 {
void BSResource_EntryDBBase_Request(void* object, int index, void* source, void* context, uint8_t flag, uint32_t count, void* data);

void BSResource_EntryDBBase_Request_2(void* object, void* source, void* context, uint8_t flag, uint32_t count, void* data)
{
    BSResource_EntryDBBase_Request(object, 0, source, context, flag, count, data);
}
}   // namespace f4m_1401983f0

// @f4 0x140198500
// BSResource::EntryDBBase<BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits> > >::RequestEntry   bsresourceentrydb.h:696
namespace f4m_140198510 {
int BSResource_EntryDBBaseUtil_RequestEntryAction(void* object, uint64_t key, int* status, int value);
void BSResource_RHandleType_op_assign(void* other, uint64_t key);
int BSResource_EntryDBBase_QueueToStreamer(void* object, void* first, uint64_t key, int value, void* extra);

// Generic: forwards to a helper, then takes the second helper's result when the status is 1.
int BSResource_EntryDBBase_RequestEntry(void* object, void* first, uint64_t key, void* other, int value, void* extra) {
    int status = 0;
    int result = BSResource_EntryDBBaseUtil_RequestEntryAction(object, key, &status, value);
    BSResource_RHandleType_op_assign(other, key);
    if (status == 1) {
        return BSResource_EntryDBBase_QueueToStreamer(object, first, key, value, extra);
    }
    return result;
}
}   // namespace f4m_140198510

// @f4 0x1401988e0
// BSTScatterTableBase<BSTScatterTableTraits<unsigned __int64,GrassType *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned __int64>,BSTScatterTableHeapAllocator<BSTScatterTableEn   bstscattertable.h:1077
namespace f4m_1401988f0 {
struct HashMap_1401988f0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt(HashMap_1401988f0* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash(HashMap_1401988f0* map);

void BSTScatterTableBase_SetAtImpl_2(HashMap_1401988f0* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt(map, map->entries, keyHash, key, value, &result))
        BSTScatterTableBase_Rehash(map);
}
}   // namespace f4m_1401988f0

// @f4 0x1401989e0
// BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits> >::CArgs>,BSResource::Entr   bsresourcestreamer.h:50
namespace f4m_1401989f0 {
void StreamerTraits_StreamRequest_SetKey(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4)
{
    *reinterpret_cast<uint64_t*>(arg1) = ((static_cast<uint64_t>(static_cast<uint32_t>(arg3)) << 0x20) | (arg2 >> 0x20));
    *reinterpret_cast<uint64_t*>(arg1 + 0x8) = ((arg2 << 0x20) | static_cast<uint64_t>(static_cast<uint32_t>(arg4)));
}
}   // namespace f4m_1401989f0

// @f4 0x140198b80
// BSResource::EntryDB<BSModelDB::DBTraits>::WaitFor   bsresourceentrydb.h:1551
namespace f4m_140198b90 {
struct RefOwner;

bool BSResource_EntryDBBaseUtil_WaitForEntry(void* ref, bool flag, uint32_t type, void* owner);
void BSResource_EntryDBBase_ForceLoadEntry_3(void* list, void* ref, void* owner);

struct RefHolder
{
    void* ref;
};

struct Owner
{
    char pad[0x100];
    void* list;
};

int BSResource_EntryDB_WaitFor(Owner* owner, RefHolder* holder, bool flag, uint32_t type)
{
    int result = 1;
    void* ref = holder->ref;
    if (ref)
    {
        if (!BSResource_EntryDBBaseUtil_WaitForEntry(ref, flag, type, owner))
        {
            BSResource_EntryDBBase_ForceLoadEntry_3(&owner->list, ref, owner);
        }
        uint32_t v = *(uint32_t*)((uint8_t*)ref + 0xc) & 0x70000000;
        if (v == 0x30000000 || v == 0x40000000)
            result = 0;
    }
    return result;
}
}   // namespace f4m_140198b90
