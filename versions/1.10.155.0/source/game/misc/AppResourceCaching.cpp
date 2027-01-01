#include "f4_common.h"
#include <intrin.h>
#include "MemoryManager.h"
#include <stdint.h>
#include <stddef.h>
#include <string.h>
#include <new>
#include "BSTArray.h"
#include <cstdint>
#include "BSTEventSink.h"
#include <ctype.h>
#include <windows.h>
#include "BSSpinLock.h"

// @f4 0x140d0cba0
// AppResourceCaching::`anonymous namespace'::CacheESMOp::NotifyCached   appresourcecaching.cpp:478
namespace f4m_140d0cbb0 {
// Does nothing (an empty override or callback).
void AppResourceCaching_CacheESMOp_NotifyCached()
{
}
}   // namespace f4m_140d0cbb0

// @f4 0x140d0cbb0
// AppResourceCaching::InitSDM   appresourcecaching.cpp:575
namespace f4m_140d0cbc0 {
extern unsigned char DAT_145a738e0[];
extern void* DAT_145a738d0;
void* AppResourceCaching_Manager_ctor(void*);
void BSResource_Update();

void AppResourceCaching_InitSDM()
{
    BSResource_Update();
    if (DAT_145a738d0 == 0)
    {
        DAT_145a738d0 = AppResourceCaching_Manager_ctor(DAT_145a738e0);
    }
}
}   // namespace f4m_140d0cbc0

// @f4 0x140d0cbf0
// AppResourceCaching::Enable   appresourcecaching.cpp:591
namespace f4m_140d0cc00 {
struct Type_145a738d0;

struct Member8_Type_145a738d0
{
	char data[0x8];
};

struct Member10_Type_145a738d0
{
	char data[0x11d];
};

struct Type_145a738d0
{
	char pad00[0x8];
	Member8_Type_145a738d0 k8;
	Member10_Type_145a738d0 k10;
	unsigned char u12d;
};

extern Type_145a738d0* DAT_145a738d0;
extern unsigned __int64 DAT_1458d32e8;
void BSResource_RegisterNameFoundEventSink(Type_145a738d0*);
void BSResource_RegisterArchiveRegisteredEventSink(void*);
void BSTEventSource_RegisterSink(unsigned __int64, void*);
void BSResource_UnregisterNameFoundEventSink(Type_145a738d0*);
void BSResource_UnregisterArchiveRegisteredEventSink(void*);
void BSTEventSource_UnregisterSink(unsigned __int64, void*);

void AppResourceCaching_Enable(unsigned char auiArg0)
{
	Type_145a738d0* v0 = DAT_145a738d0;
	if ((unsigned char)auiArg0 != v0->u12d)
	{
	v0->u12d = (unsigned char)auiArg0;
	if ((unsigned char)auiArg0)
	{
	BSResource_RegisterNameFoundEventSink(v0);
	BSResource_RegisterArchiveRegisteredEventSink(&v0->k8);
	BSTEventSource_RegisterSink(DAT_1458d32e8, &v0->k10);
	return;
	}
	BSResource_UnregisterNameFoundEventSink(v0);
	BSResource_UnregisterArchiveRegisteredEventSink(&v0->k8);
	BSTEventSource_UnregisterSink(DAT_1458d32e8, &v0->k10);
	return;
	}
}
}   // namespace f4m_140d0cc00

// @f4 0x140d0cc70
// AppResourceCaching::RegisterFileList   appresourcecaching.cpp:605
namespace f4m_140d0cc80 {
// src: reasoned name - comma-separated token splitter feeding a registry callback
extern void* DAT_145a738d0;
extern "C" void AppResourceCaching_Manager_RegisterName(void* registry, const char* token);

void AppResourceCaching_RegisterFileList(const char* input)
{
    char token[272];
    char* out = nullptr;
    int c = 0;
    const char* p = input;
    int state = 0;

    for (;;)
    {
        switch (state)
        {
        case 0:
            c = *p++;
            if (c == 0) return;
            if (c == '\t' || c == ' ') break;
            state = 1;
            out = token;
            break;
        case 1:
            if (c == 0) { *out = 0; AppResourceCaching_Manager_RegisterName(DAT_145a738d0, token); return; }
            if (c != ',')
            {
                *out++ = c;
                c = *p++;
                break;
            }
            *out = 0;
            AppResourceCaching_Manager_RegisterName(DAT_145a738d0, token);
            state = 0;
            break;
        }
        if (state == 2) return;
    }
}
}   // namespace f4m_140d0cc80

// @f4 0x140d0cdb0
// AppResourceCaching::Pause   appresourcecaching.cpp:625
namespace f4m_140d0cdc0 {
struct Handle;
void BSResource_GetCacheDrive(Handle** out);
void BSResource_CacheDrive_Pause(Handle* handle, uint32_t value);

// Fetches the current handle and resets it.
void AppResourceCaching_Pause()
{
    Handle* handle;
    BSResource_GetCacheDrive(&handle);
    BSResource_CacheDrive_Pause(handle, 0);
}
}   // namespace f4m_140d0cdc0

// @f4 0x140d0cde0
// AppResourceCaching::Resume   appresourcecaching.cpp:632
namespace f4m_140d0cdf0 {
void BSResource_GetCacheDrive(uint64_t*);
void BSResource_CacheDrive_Resume(uint64_t);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
void AppResourceCaching_Resume()
{
    uint64_t out1;
    BSResource_GetCacheDrive(&out1);
    uint64_t value2 = out1;
    BSResource_CacheDrive_Resume(value2);
}
}   // namespace f4m_140d0cdf0

// @f4 0x140d0ce10
// AppResourceCaching::Exit   appresourcecaching.cpp:639
namespace f4m_140d0ce20 {
void BSResource_GetCacheDrive(uint64_t*);
void BSResource_CacheDrive_Exit(uint64_t);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
void AppResourceCaching_Exit()
{
    uint64_t out1;
    BSResource_GetCacheDrive(&out1);
    uint64_t value2 = out1;
    BSResource_CacheDrive_Exit(value2);
}
}   // namespace f4m_140d0ce20

// @f4 0x140d0ce40
// AppResourceCaching::KillSDM   appresourcecaching.cpp:646
namespace f4m_140d0ce50 {
class SharedObjectForShutdown {
public:
    virtual void Destroy(bool releaseStorage);
};
extern SharedObjectForShutdown* DAT_145a738d0;

// src: REASONED; Runs the virtual destructor and clears the static pointer.
void AppResourceCaching_KillSDM() {
    if (DAT_145a738d0) {
        DAT_145a738d0->Destroy(false);
        DAT_145a738d0 = nullptr;
    }
}
}   // namespace f4m_140d0ce50

// @f4 0x140d0ce80
// <lambda_489a3598295f1da511cad1c3e6799b40>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140d0ce90 {
extern unsigned char* DAT_1438ccfd8;
void BSResource_Streamer_RescheduleEntry(void* apList, void* apObject, unsigned int auiValue);

bool lambda_489a3598_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140d0ce90

// @f4 0x140d0cf10
// <lambda_73578b3f9a3ea9fa52b848ecde6fc4b4>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140d0cf20 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_73578b3f_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140d0cf20

// @f4 0x140d0cf30
// <lambda_73578b3f9a3ea9fa52b848ecde6fc4b4>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140d0cf40 {
extern void* DAT_1438ccfd8;
void BSResource_EntryDB_Force(void* apManager, void* apArg);

bool lambda_73578b3f(void* apArg)
{
	BSResource_EntryDB_Force(DAT_1438ccfd8, apArg);
	return true;
}
}   // namespace f4m_140d0cf40

// @f4 0x140d0cf80
// BSCRC32::CRC<BSResource::ID>   bscrc32.h:107
namespace f4m_140d0cf90 {
// A 32-bit handle.  src: reasoned name
struct Handle {
    uint32_t value;
};

struct Object;
void BSCRC32_GenerateCRC(Handle* handle, Object* object, int kind, uint32_t value);

// The kind-12 handle for the object and value.
uint32_t BSCRC32_CRC(Object* object, uint32_t value)
{
    Handle handle;
    BSCRC32_GenerateCRC(&handle, object, 12, value);
    return handle.value;
}
}   // namespace f4m_140d0cf90

// @f4 0x140d0cfb0
// BSCRC32::CRC<BSResource::ID,BSIntToType<12> >   bscrc32.h:71
namespace f4m_140d0cfc0 {
// src: modding community (Buffout 4 PDB)
template <uint32_t N>
struct BSIntToType {
};

namespace BSResource {
// class key unknown (no RTTI)
class ID;
}

// CRC-32 checksums of objects.  src: modding community (Buffout 4 PDB)
struct BSCRC32 {
    // BSCRC32::GenerateCRC(uint&, void*, uint, uint)  // src: modding community (Buffout 4 PDB)
    static void BSCRC32_GenerateCRC(uint32_t& result, void* data, uint32_t size, uint32_t seed);

    template <class T, uint32_t N>
    static uint32_t CRC(T& data, uint32_t seed, BSIntToType<N>);
};

// The checksum of the 12 bytes of data, continuing from seed.  src: modding community (Buffout 4 PDB)
template <>
uint32_t BSCRC32::CRC<BSResource::ID, 12>(BSResource::ID& data, uint32_t seed, BSIntToType<12>)
{
    uint32_t result;
    BSCRC32_GenerateCRC(result, &data, 12, seed);
    return result;
}
}   // namespace f4m_140d0cfc0

// @f4 0x140d0d040
// BSTScatterTableKernel<BSTScatterTableTraits<BSResource::ID,unsigned int,BSTScatterTableDefaultKVStorage,AppResourceCaching::Internal::HPol<BSResource::ID>,BSTScatterTableHeapAllocator<BSTScatterTableE   bstscattertable.h:342
namespace f4m_140d0d050 {
struct FUN_140d0d050_Data
{
    uint8_t  unk00[0xc];
    uint32_t value; // 0x0c
};

FUN_140d0d050_Data* BSTScatterTableKernel_GetAt(void* a, void* b, void* c, void* d);

// Reasoned: looks the data up; writes its value and returns whether it was found.
bool BSTScatterTableKernel_GetAt_2(void* a, void* b, void* c, void* d, uint32_t* value)
{
    FUN_140d0d050_Data* data = BSTScatterTableKernel_GetAt(a, b, c, d);
    bool found = data != NULL;
    if (found)
        *value = data->value;
    return found;
}
}   // namespace f4m_140d0d050

// @f4 0x140d0d070
// BSTScatterTableKernel<BSTScatterTableTraits<BSResource::ID,BSResource::ID,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<BSResource::ID>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSReso   bstscattertable.h:342
namespace f4m_140d0d080 {
namespace BSResource {
struct ID {
    unsigned file;
    unsigned extension;
    unsigned directory;
};
}

struct BSTSetKeyValuePolicy;
template <class Key> struct BSTScatterTableDefaultHashPolicy;
template <class Key, class Value, class Policy> struct BSTScatterTableEntry;
template <class Entry> struct BSTScatterTableHeapAllocator;

template <class Key, class Value, class Policy, class Hash, class Allocator, int BucketSize>
struct BSTScatterTableTraits;

template <class Traits>
class BSTScatterTableKernel;

template <class Key, class Value, class Policy, class Hash, class Allocator, int BucketSize>
class BSTScatterTableKernel<BSTScatterTableTraits<Key, Value, Policy, Hash, Allocator, BucketSize> > {
    typedef BSTScatterTableEntry<Key, Value, Policy> Entry;

public:
    const Entry* GetAt(const Entry* entries, unsigned capacity, const Key& key) const;

    template <class Out>
    bool GetAt(const Entry* entries, unsigned capacity, const Key& key, Out& value) const;
};

template <>
struct BSTScatterTableEntry<BSResource::ID, BSResource::ID, BSTSetKeyValuePolicy> {
    BSResource::ID value;
};

typedef BSTScatterTableEntry<BSResource::ID, BSResource::ID, BSTSetKeyValuePolicy> ResourceEntry;
typedef BSTScatterTableTraits<BSResource::ID, BSResource::ID, BSTSetKeyValuePolicy,
    BSTScatterTableDefaultHashPolicy<BSResource::ID>, BSTScatterTableHeapAllocator<ResourceEntry>, 8> ResourceTraits;

// src: PC_PDB_2019 0x140d0d080
template <>
template <>
bool BSTScatterTableKernel<ResourceTraits>::GetAt<BSResource::ID>(
    const ResourceEntry* entries, unsigned capacity, const BSResource::ID& key, BSResource::ID& value) const
{
    const ResourceEntry* entry = GetAt(entries, capacity, key);
    const bool found = entry != nullptr;
    if (found) {
        value.directory = entry->value.directory;
        const uint64_t file = (static_cast<uint64_t>(entry->value.extension) << 32) | entry->value.file;
        value.file = static_cast<unsigned>(file);
        value.extension = static_cast<unsigned>(file >> 32);
    }
    return found;
}
}   // namespace f4m_140d0d080

// @f4 0x140d0d0c0
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,unsigned int,BSTScatterTableDefaultKVStorage,AppResourceCaching::Internal::HPol<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<u   bstscattertable.h:962
namespace f4m_140d0d0d0 {
extern "C" void MemoryManager_UpdateInitState(void *pool, int *state);
extern "C" void MemoryManager_Deallocate(void *pool, void *block, unsigned int mode);
extern "C" int DAT_1438cce00;
extern "C" unsigned char DAT_1438cc980[8];

struct NodeStub
{
    unsigned int unk00;
    unsigned int field4;
    void *field8;
};

struct OwnerStub
{
    unsigned int unk00;
    unsigned int count;
    unsigned int field8;
    unsigned int fieldC;
    void *unk10;
    void *unk18;
    NodeStub *list;

    void BSTScatterTableBase_KillTable(void (*callback)(NodeStub *, unsigned int *), unsigned char freeFlag);
};

// src: reasoned name - runs a callback over each list node, optionally frees the block, and resets the counts.
void OwnerStub::BSTScatterTableBase_KillTable(void (*callback)(NodeStub *, unsigned int *), unsigned char freeFlag)
{
    NodeStub *node = this->list;

    if (node != 0) {
        unsigned int count = this->count;
        while (count != 0) {
            --count;
            if (node->field8 != 0) {
                callback(node, &node->field4);
                node->field8 = 0;
            }
            ++node;
        }

        if (freeFlag) {
            void *block = this->list;
            if (DAT_1438cce00 != 2)
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            MemoryManager_Deallocate(&DAT_1438cc980, block, 0);
            this->count = 0;
            this->list = 0;
        }
    } else {
        this->count = 0;
    }

    unsigned int c = this->count;
    this->field8 = c;
    this->fieldC = c;
}
}   // namespace f4m_140d0d0d0

// @f4 0x140d0d180
// BSTScatterTableBase<BSTScatterTableTraits<BSResource::ID,BSResource::ID,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<BSResource::ID>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSResour   bstscattertable.h:962
namespace f4m_140d0d190 {
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);

// A 0x18-byte entry holding a pointer cleared during reset.  src: reasoned name
struct Entry {
    uint64_t unk00;  // +0x00
    uint64_t unk08;  // +0x08
    void* ptr10;     // +0x10
};

// A container of Entry items with a heap-backed buffer.  src: reasoned name
struct EntryContainer {
    uint32_t unk00;   // +0x00
    uint32_t count;   // +0x04
    uint32_t unk08;   // +0x08
    uint32_t unk0c;   // +0x0c
    uint64_t unk10;   // +0x10
    uint64_t unk18;   // +0x18
    Entry* entries;   // +0x20
};

// Clears entries, optionally freeing the backing buffer.  src: reasoned name
void BSTScatterTableBase_KillTable_2(EntryContainer* container, void (*callback)(Entry*, Entry*), bool deallocate)
{
    Entry* entry = container->entries;
    if (entry != 0) {
        uint32_t count = container->count;
        if (count != 0) {
            do {
                --count;
                if (entry->ptr10 != 0) {
                    callback(entry, entry);
                    entry->ptr10 = 0;
                }
                ++entry;
            } while (count != 0);
        }

        if (deallocate) {
            Entry* buffer = container->entries;
            if (DAT_1438cce00 != 2) {
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            }
            DAT_1438cc980.Deallocate(buffer, false);
            container->count = 0;
            container->entries = 0;
        }
    } else {
        container->count = 0;
    }

    uint32_t count = container->count;
    container->unk08 = count;
    container->unk0c = count;
}
}   // namespace f4m_140d0d190

// @f4 0x140d0d240
// BSTScatterTableBase<BSTScatterTableTraits<BSResource::ID,unsigned int,BSTScatterTableDefaultKVStorage,AppResourceCaching::Internal::HPol<BSResource::ID>,BSTScatterTableHeapAllocator<BSTScatterTableEnt   bstscattertable.h:962
namespace f4m_140d0d250 {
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

void BSTScatterTableBase_KillTable_3(uint8_t* self, void (*fn)(void*, void*), bool freeTable) {
    uint8_t* table = *reinterpret_cast<uint8_t**>(self + 0x20);
    if (table != nullptr) {
        uint32_t i = *reinterpret_cast<const uint32_t*>(self + 4);
        while (i != 0) {
            --i;
            if (*reinterpret_cast<void* const*>(table + 16) != nullptr) {
                fn(table, table + 12);
                *reinterpret_cast<void**>(table + 16) = nullptr;
            }
            table += 24;
        }
        if (freeTable) {
            HeapFree(*reinterpret_cast<void**>(self + 0x20));
            *reinterpret_cast<uint32_t*>(self + 4) = 0;
            *reinterpret_cast<void**>(self + 0x20) = nullptr;
        }
    } else {
        *reinterpret_cast<uint32_t*>(self + 4) = 0;
    }
    uint32_t cap = *reinterpret_cast<const uint32_t*>(self + 4);
    *reinterpret_cast<uint32_t*>(self + 8) = cap;
    *reinterpret_cast<uint32_t*>(self + 0xc) = cap;
}
}   // namespace f4m_140d0d250

// @f4 0x140d0d620
// BSTScatterTableKernel<BSTScatterTableTraits<BSResource::ID,BSResource::ID,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<BSResource::ID>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSReso   bstscattertable.h:438
namespace f4m_140d0d630 {
struct ScatterKey {
    uint32_t file;
    uint32_t ext;
    uint32_t dir;
    __forceinline ScatterKey(const ScatterKey& o) : file(o.file), ext(o.ext), dir(o.dir) {}
};
typedef ScatterKey ScatterVal;
struct ScatterEntry {
    ScatterKey key;
    uint32_t pad0c;
    ScatterEntry* next;
    __forceinline ScatterEntry(const ScatterKey& k, ScatterEntry* n) : key(k), next(n) {}
};

extern "C" {
ScatterEntry* __fastcall BSTScatterTableKernel_GetNewEntry(void* table, ScatterEntry* entries);
void __fastcall BSCRC32_GenerateCRC(uint32_t* outHash, const void* buf, uint32_t len, uint32_t seed);
}

struct ScatterTable {
    uint32_t pad00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t pad0c;
    ScatterEntry* sentinel;

    // src: PC_PDB_2019 0x140d0d630
    bool SetAt(ScatterEntry* entries, uint32_t hash, const ScatterKey& key, const ScatterVal& val, void* functor);
};

bool ScatterTable::SetAt(ScatterEntry* entries, uint32_t hash, const ScatterKey& key, const ScatterVal& val, void* functor) {
    (void)functor;
    (void)val;
    bool result = false;
    if (entries) {
        ScatterEntry* slot = &entries[(capacity - 1) & hash];
        if (!slot->next) {
            new (slot) ScatterEntry(key, sentinel);
            --freeCount;
            result = true;
        } else {
            uint64_t k01 = (static_cast<uint64_t>(key.ext) << 32) | key.file;
            uint32_t k2 = key.dir;
            ScatterEntry* cur = slot;
            bool found = false;
            do {
                if ((static_cast<uint8_t>(((static_cast<uint64_t>(cur->key.ext) << 32) | cur->key.file) == k01) & static_cast<uint8_t>(cur->key.dir == k2))) {
                    found = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);
            if (found) {
                result = true;
            } else {
                ScatterEntry* spare = BSTScatterTableKernel_GetNewEntry(this, entries);
                if (spare) {
                    uint32_t homeHash;
                    BSCRC32_GenerateCRC(&homeHash, &slot->key, 12, 0);
                    ScatterEntry* home = &entries[(capacity - 1) & homeHash];
                    if (slot == home) {
                        new (spare) ScatterEntry(key, slot->next);
                        slot->next = spare;
                    } else {
                        ScatterEntry* prev = home;
                        while (prev->next != slot) {
                            prev = prev->next;
                        }
                        memcpy_s(spare, sizeof(ScatterEntry), slot, sizeof(ScatterEntry));
                        prev->next = spare;
                        new (slot) ScatterEntry(key, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_140d0d630

// @f4 0x140d0d7a0
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,unsigned int,BSTScatterTableDefaultKVStorage,AppResourceCaching::Internal::HPol<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<u   bstscattertable.h:1058
namespace f4m_140d0d7b0 {
struct Object_140d0d7b0
{
    char pad[0x20];
    void* table;    // 0x20
};

bool BSTScatterTableKernel_SetAt(Object_140d0d7b0* self, void* table, uint32_t key, const uint32_t* keyPtr, void* a, void* b) throw();
void BSTScatterTableBase_Rehash(Object_140d0d7b0* self) throw();

void BSTScatterTableBase_SetAtImpl(Object_140d0d7b0* self, const uint32_t* keyPtr, void* a, void* b)
{
    uint32_t key = *keyPtr;
    while (!BSTScatterTableKernel_SetAt(self, self->table, key, keyPtr, a, b)) {
        BSTScatterTableBase_Rehash(self);
    }
}
}   // namespace f4m_140d0d7b0

// @f4 0x140d0d830
// BSTScatterTableBase<BSTScatterTableTraits<BSResource::ID,unsigned int,BSTScatterTableDefaultKVStorage,AppResourceCaching::Internal::HPol<BSResource::ID>,BSTScatterTableHeapAllocator<BSTScatterTableEnt   bstscattertable.h:1058
namespace f4m_140d0d840 {
struct Table_140d0d840
{
    uint8_t pad[0x20];
    void* data;
};

bool BSTScatterTableKernel_SetAt_2(Table_140d0d840* table, void* data, uint32_t hash, uint32_t* key, void* a, void* b);
void BSTScatterTableBase_Rehash_2(Table_140d0d840* table);

bool BSTScatterTableBase_SetAtImpl_2(Table_140d0d840* table, uint32_t* key, void* a, void* b)
{
    uint32_t hash = *key;
    bool inserted = BSTScatterTableKernel_SetAt_2(table, table->data, hash, key, a, b);
    while (!inserted)
    {
        BSTScatterTableBase_Rehash_2(table);
        inserted = BSTScatterTableKernel_SetAt_2(table, table->data, hash, key, a, b);
    }
    return inserted;
}
}   // namespace f4m_140d0d840

// @f4 0x140d0d8c0
// BSTScatterTableBase<BSTScatterTableTraits<BSResource::ID,BSResource::ID,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<BSResource::ID>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSResour   bstscattertable.h:1058
namespace f4m_140d0d8d0 {
struct Object;

struct Object
{
    uint8_t pad0[0x20];
    void* m20; // +0x20
};

unsigned char BSTScatterTableKernel_SetAt_3(void*, void*, int, void*, void*, void*);
void BSTScatterTableBase_Rehash_3(void*);
void BSCRC32_GenerateCRC(void*, void*, int, int);

void BSTScatterTableBase_SetAtImpl_3(Object* apArg1, void* apArg2, void* apArg3, void* apArg4)
{
    int tmp;
    BSCRC32_GenerateCRC(&tmp, apArg2, 0 + 0xc, 0);
    int value = tmp;
    if ((BSTScatterTableKernel_SetAt_3(apArg1, apArg1->m20, tmp, apArg2, apArg3, apArg4)) == 0)
    {
        do
        {
            BSTScatterTableBase_Rehash_3(apArg1);
        } while ((BSTScatterTableKernel_SetAt_3(apArg1, apArg1->m20, value, apArg2, apArg3, apArg4)) == 0);
    }
}
}   // namespace f4m_140d0d8d0

// @f4 0x140d0d950
// BSResource::TraverseNameTextList<<lambda_37352df0f98be9cb9043e02096d6aa9b> >   bsresourceutil.h:156
namespace f4m_140d0d960 {
// The function's original name is not established, so the placeholder is retained.
// Splits a comma-delimited string into tokens: spaces and tabs before a token are
// skipped, and each completed token is handed to the token consumer.

extern void* DAT_145a738d0;
void AppResourceCaching_Manager_RegisterName(void* context, const char* token);

void BSResource_TraverseNameTextList(const char* text)
{
    char token[0x110];
    char* out = 0;
    const char* in = text;
    int ch = 0;
    int state = 0;

    for (;;) {
        switch (state) {
        case 0:
            ch = *in++;
            if (ch == 0)
                return;
            if (ch == '\t' || ch == ' ')
                continue;
            state = 1;
            out = token;
            break;
        case 1:
            if (ch == 0) {
                *out = 0;
                AppResourceCaching_Manager_RegisterName(DAT_145a738d0, token);
                return;
            }
            if (ch != ',') {
                *out++ = ch;
                ch = *in++;
                break;
            }
            *out = 0;
            AppResourceCaching_Manager_RegisterName(DAT_145a738d0, token);
            state = 0;
            continue;
        case 2:
            break;
        }
        if (state == 2)
            return;
    }
}
}   // namespace f4m_140d0d960

// @f4 0x140d0da00
// BSTArray<BSTTuple<BSFixedString,BSResource::LooseFileLocation *>,BSTSmallArrayHeapAllocator<64> >::BSTArray<BSTTuple<BSFixedString,BSResource::LooseFileLocation *>,BSTSmallArrayHeapAllocator<64> >   bstarray.inl:43
namespace f4m_140d0da10 {
void BSTArrayBase_ctor(void*);

void* BSTArray_ctor(void* apArg1)
{
    *reinterpret_cast<int32_t*>(apArg1) = 0x80000000;
    BSTArrayBase_ctor(reinterpret_cast<uint8_t*>(apArg1) + 0x48);
    return apArg1;
}
}   // namespace f4m_140d0da10

// @f4 0x140d0dd60
// BSTSmallArray<BSTTuple<BSFixedString,BSResource::LooseFileLocation *>,4>::BSTSmallArray<BSTTuple<BSFixedString,BSResource::LooseFileLocation *>,4>   bstsmallarray.inl:129
namespace f4m_140d0dd70 {
void BSTArrayBase_ctor(void*);

void* BSTSmallArray_ctor(void* apArg1)
{
    *reinterpret_cast<int32_t*>(apArg1) = 0x80000000;
    BSTArrayBase_ctor(reinterpret_cast<uint8_t*>(apArg1) + 0x48);
    return apArg1;
}
}   // namespace f4m_140d0dd70

// @f4 0x140d0de30
// AppResourceCaching::`anonymous namespace'::CacheESMOp::CacheESMOp   appresourcecaching.cpp:104
namespace f4m_140d0de40 {
// The object under construction: its vtable pointer comes first.
struct ConstructedObject
{
    const void* vtable;  // 0x00
};

// Base constructor of the object.
void CacheDrive_Op_ctor(ConstructedObject* object);

extern const char DAT_142d39fd8;

// Constructor: builds the base part, then installs this class's vtable.
ConstructedObject* AppResourceCaching_CacheESMOp_ctor(ConstructedObject* object)
{
    CacheDrive_Op_ctor(object);
    object->vtable = &DAT_142d39fd8;
    return object;
}
}   // namespace f4m_140d0de40

// @f4 0x140d0de60
// AppResourceCaching::`anonymous namespace'::Manager::Manager   appresourcecaching.cpp:259
namespace f4m_140d0de70 {
extern const void *DAT_142d064b0[], *DAT_142d3a010[], *DAT_142d3a028[];
extern const void *DAT_142d3a040[], *DAT_142d3a058[], *DAT_142d3a070[];
extern const unsigned DAT_14378a30c, DAT_14378a310, DAT_14378a314;
extern void *DAT_145a738d0;
extern void BSTArrayBase_ctor(BSTArrayBase *self);
namespace BSResource {
    class CacheDrive { public: class Task; };
    struct FileID {
        unsigned uiFile, uiExt;
        void Clear() { uiFile = 0; uiExt = 0; }
    };
    struct ID : FileID {
        unsigned uiDir;
        void Clear() { FileID::Clear(); uiDir = 0; }
    };
    struct NameFoundEvent;
    struct ArchiveRegisteredEvent;
}
struct TESDataHandlerPostBuildFileListEvent;

template<class Event> struct BSTEventSink {
    const void **vtable;
    explicit BSTEventSink(const void **table) : vtable(table) {}
};
template<class T> class BSTSingletonSDM {
protected:
    BSTSingletonSDM() { DAT_145a738d0 = static_cast<T *>(this); }
};
template<class T> struct BSTSmartPointer {
    T *pPtr;
    void Initialize() { pPtr = 0; }
};
struct CacheScatterTable {
    unsigned char policies[12];
    unsigned uiSize, uiFree, uiLastFree;
    const unsigned *pTerminator;
    void *allocatorState;
    void *pEntries;
    void Initialize(const unsigned &terminator) {
        uiSize = 0;
        uiFree = 0;
        uiLastFree = 0;
        pEntries = 0;
        pTerminator = &terminator;
    }
};

namespace AppResourceCaching {
namespace {
class Manager : public BSTEventSink<BSResource::NameFoundEvent>,
                public BSTEventSink<BSResource::ArchiveRegisteredEvent>,
                public BSTEventSink<TESDataHandlerPostBuildFileListEvent>,
                public BSTSingletonSDM<Manager> {
    char cacheState[7];
    CacheScatterTable names, operations, archives;
    unsigned smallArrayCapacity;
    char inlineStorage[68];
    BSTArrayBase count;
    char arrayAlignment[4];
    BSResource::ID resourceID;
    BSTSmartPointer<BSResource::CacheDrive::Task> activeTask;
    BSResource::FileID lastFile;
    unsigned priority;
    unsigned queued, completed;
    bool hasName, enabled, flushing;
public:
    Manager();
};

// src: PC_PDB_2019 0x140d0de70
Manager::Manager()
    : BSTEventSink<BSResource::NameFoundEvent>(DAT_142d064b0),
      BSTEventSink<BSResource::ArchiveRegisteredEvent>(DAT_142d3a010),
      BSTEventSink<TESDataHandlerPostBuildFileListEvent>(DAT_142d3a028) {
    BSTEventSink<BSResource::NameFoundEvent>::vtable = DAT_142d3a040;
    BSTEventSink<BSResource::ArchiveRegisteredEvent>::vtable = DAT_142d3a058;
    BSTEventSink<TESDataHandlerPostBuildFileListEvent>::vtable = DAT_142d3a070;
    names.Initialize(DAT_14378a30c);
    operations.Initialize(DAT_14378a310);
    archives.Initialize(DAT_14378a314);
    smallArrayCapacity = 0x80000000;
    BSTArrayBase_ctor(&count);
    resourceID.Clear();
    activeTask.Initialize();
    lastFile.Clear();
    priority = ~0u;
    queued = 0;
    completed = 0;
    hasName = false;
    enabled = false;
    flushing = false;
}
}
}
}   // namespace f4m_140d0de70

// @f4 0x140d0df90
// BSTArray<BSTTuple<BSFixedString,BSResource::LooseFileLocation *>,BSTSmallArrayHeapAllocator<64> >::~BSTArray<BSTTuple<BSFixedString,BSResource::LooseFileLocation *>,BSTSmallArrayHeapAllocator<64> >   bstarray.inl:155
namespace f4m_140d0dfa0 {
struct FixedString
{
    const char* entry;
};

struct NamedRecord
{
    FixedString name;
    uint64_t state;
};

struct NamedRecordArray;
void BSFixedString_dtor(FixedString* name);
void BSTSmallArrayHeapAllocatorCore_Deallocate(NamedRecordArray* storage);
void BSTArrayBase_dtor(uint32_t* count);

struct NamedRecordArray
{
    uint32_t capacityAndFlags;
    union
    {
        NamedRecord entries[4];
        NamedRecord* allocation;
    };
    uint32_t count;

    NamedRecord* Data()
    {
        return (capacityAndFlags >> 31) ? entries : allocation;
    }

    void BSTArray_dtor();
};

void NamedRecordArray::BSTArray_dtor()
{
    if (Data())
    {
        uint32_t size = count;
        NamedRecord* record = Data();
        if (size)
        {
            size_t remaining = size;
            do
            {
                BSFixedString_dtor(&record->name);
                ++record;
            } while (--remaining);
        }
        BSTSmallArrayHeapAllocatorCore_Deallocate(this);
        count = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace f4m_140d0dfa0

// @f4 0x140d0e0a0
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,unsigned int,BSTScatterTableDefaultKVStorage,AppResourceCaching::Internal::HPol<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<u   bstscattertable.h:1024
namespace f4m_140d0e0b0 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
void BSTScatterTableKernel_NoOpFunctor(void* key, void* val);
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, ptr, 0);
}

void BSTScatterTableBase_dtor(uint8_t* self) {
    uint8_t* table = *reinterpret_cast<uint8_t**>(self + 0x20);
    if (table != nullptr) {
        uint32_t i = *reinterpret_cast<const uint32_t*>(self + 4);
        while (i != 0) {
            --i;
            if (*reinterpret_cast<void* const*>(table + 8) != nullptr) {
                BSTScatterTableKernel_NoOpFunctor(table, table + 4);
                *reinterpret_cast<void**>(table + 8) = nullptr;
            }
            table += 0x10;
        }
        HeapFree(*reinterpret_cast<void**>(self + 0x20));
        *reinterpret_cast<uint64_t*>(self + 4) = 0;
        *reinterpret_cast<void**>(self + 0x20) = nullptr;
        *reinterpret_cast<uint32_t*>(self + 0xc) = 0;
        return;
    }
    *reinterpret_cast<uint64_t*>(self + 4) = 0;
    *reinterpret_cast<uint32_t*>(self + 0xc) = 0;
}
}   // namespace f4m_140d0e0b0

// @f4 0x140d0e160
// BSTScatterTableBase<BSTScatterTableTraits<BSResource::ID,unsigned int,BSTScatterTableDefaultKVStorage,AppResourceCaching::Internal::HPol<BSResource::ID>,BSTScatterTableHeapAllocator<BSTScatterTableEnt   bstscattertable.h:1024
namespace f4m_140d0e170 {
extern "C" {
void BSTScatterTableKernel_NoOpFunctor_2(void* entry, void* val);
void MemoryManager_UpdateInitState(void* a, void* b);
void MemoryManager_Deallocate(void* a, void* b, uint64_t c);
extern uint32_t DAT_1438cce00;
extern uint32_t DAT_1438cc980;
}

void BSTScatterTableBase_dtor_2(uint8_t* self)
{
    uint8_t* entries = *reinterpret_cast<uint8_t**>(self + 0x20);
    if (entries) {
        uint32_t count = *reinterpret_cast<uint32_t*>(self + 4);
        while (count) {
            --count;
            if (*reinterpret_cast<void**>(entries + 16)) {
                BSTScatterTableKernel_NoOpFunctor_2(entries, entries + 12);
                *reinterpret_cast<void**>(entries + 16) = nullptr;
            }
            entries += 24;
        }
        void* buf = *reinterpret_cast<void**>(self + 0x20);
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, buf, 0);
        *reinterpret_cast<uint64_t*>(self + 4) = 0;
        *reinterpret_cast<void**>(self + 0x20) = nullptr;
        *reinterpret_cast<uint32_t*>(self + 0xc) = 0;
    } else {
        *reinterpret_cast<uint64_t*>(self + 4) = 0;
        *reinterpret_cast<uint32_t*>(self + 0xc) = 0;
    }
}
}   // namespace f4m_140d0e170

// @f4 0x140d0e220
// BSTScatterTableBase<BSTScatterTableTraits<BSResource::ID,BSResource::ID,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<BSResource::ID>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSResour   bstscattertable.h:1024
namespace f4m_140d0e230 {
// One chained hash-table slot.
struct HashEntry_140d0e230
{
    void* key;        // 00
    uint64_t unk08;   // 08
    HashEntry_140d0e230* next;  // 10
};

// The table: bucket array at 0x20.
struct HashTable_140d0e230
{
    int unk00;
    uint32_t count;    // 04
    uint32_t limit;    // 08
    uint32_t unk0C;    // 0C
    void* end;         // 10
    int unk18;
    int unk1C;
    HashEntry_140d0e230* buckets;  // 20
};

extern uint8_t DAT_1438cc980;
extern int DAT_1438cce00;

void BSTScatterTableKernel_NoOpFunctor_3(HashEntry_140d0e230* entry, HashEntry_140d0e230* value);
void MemoryManager_UpdateInitState(void* heap, int* state);
void MemoryManager_Deallocate(void* heap, void* block, bool aligned);

// Releases every node of the table and frees its bucket array.
void BSTScatterTableBase_dtor_3(HashTable_140d0e230* table)
{
    HashEntry_140d0e230* entry = table->buckets;
    if (entry != 0)
    {
        uint32_t remaining = table->count;
        while (remaining != 0)
        {
            --remaining;
            if (entry->next != 0)
            {
                BSTScatterTableKernel_NoOpFunctor_3(entry, entry);
                entry->next = 0;
            }
            ++entry;
        }
        void* block = table->buckets;
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, block, false);
        table->count = 0;
        table->limit = 0;
        table->buckets = 0;
        table->unk0C = 0;
    }
    else
    {
        table->count = 0;
        table->limit = 0;
        table->unk0C = 0;
    }
}
}   // namespace f4m_140d0e230

// @f4 0x140d0e4d0
// AppResourceCaching::`anonymous namespace'::Manager::~Manager   appresourcecaching.cpp:263
namespace f4m_140d0e4e0 {
extern "C" void BSResource_UnregisterNameFoundEventSink(void* self);
extern "C" void BSResource_UnregisterArchiveRegisteredEventSink(void* self);
extern "C" void BSTEventSource_UnregisterSink(void* a, void* b);
extern "C" void BSTArray_dtor(void* self);
extern "C" void BSTScatterTableBase_dtor_3(void* self);
extern "C" void BSTScatterTableBase_dtor_2(void* self);
extern "C" void BSTScatterTableBase_dtor(void* self);
extern "C" void* DAT_1458d32e8;
extern "C" void* DAT_145a738d0;
extern "C" uint8_t DAT_142d3a040[];
extern "C" uint8_t DAT_142d3a058[];
extern "C" uint8_t DAT_142d3a070[];
extern "C" uint8_t DAT_142d3a028[];
extern "C" uint8_t DAT_142d3a010[];
extern "C" uint8_t DAT_142d064b0[];

struct Cls_140d0e4e0 {
    void* vtbl00;
    void* vtbl08;
    void* vtbl10;
    uint8_t unk18[0x10];
    uint8_t unk28[0x30];
    uint8_t unk58[0x30];
    uint8_t unk88[0x28];
    uint8_t unk_b0[0x60];
    void* unk_110;
    uint8_t unk_118[0x15];
    uint8_t unk_12d;
};

struct RefCounted_140d0e4e0 {
    uint8_t unk00[8];
    volatile long refCount;
};

extern "C" void AppResourceCaching_Manager_dtor(Cls_140d0e4e0* self)
{
    self->vtbl00 = DAT_142d3a040;
    self->vtbl08 = DAT_142d3a058;
    self->vtbl10 = DAT_142d3a070;
    if (self->unk_12d != 0) {
        BSResource_UnregisterNameFoundEventSink(self);
        BSResource_UnregisterArchiveRegisteredEventSink(&self->vtbl08);
        BSTEventSource_UnregisterSink(DAT_1458d32e8, &self->vtbl10);
    }
    void* rc = self->unk_110;
    if (rc != nullptr) {
        RefCounted_140d0e4e0* r = reinterpret_cast<RefCounted_140d0e4e0*>(rc);
        if (_InterlockedDecrement(&r->refCount) == 0) {
            void** vtbl = *reinterpret_cast<void***>(rc);
            reinterpret_cast<void(*)(void*, int)>(vtbl[0])(rc, 1);
        }
    }
    BSTArray_dtor(&self->unk_b0);
    BSTScatterTableBase_dtor_3(&self->unk88);
    BSTScatterTableBase_dtor_2(&self->unk58);
    BSTScatterTableBase_dtor(&self->unk28);
    DAT_145a738d0 = nullptr;
    self->vtbl10 = DAT_142d3a028;
    self->vtbl08 = DAT_142d3a010;
    self->vtbl00 = DAT_142d064b0;
}
}   // namespace f4m_140d0e4e0

// @f4 0x140d0e5b0
// BSResource::CacheDrive::Op::~Op   bsresourcecachedrive.h:132
namespace f4m_140d0e5c0 {
class BSFixedString
{
public:
    ~BSFixedString() throw();
    const char* data;
};

struct RefObject_140d0e5c0
{
    virtual void Destroy(uint32_t flags) throw();
    char pad08[4];
    volatile long refs;     // 0x0c
};

struct SmartPtr_140d0e5c0
{
    ~SmartPtr_140d0e5c0() throw()
    {
        RefObject_140d0e5c0* s = ptr;
        if (s)
        {
            long old = s->refs;
            long expected, desired;
            do
            {
                expected = old;
                desired = expected - 0x1000;
                old = _InterlockedCompareExchange(&s->refs, desired, expected);
            } while (old != expected);
            if ((desired & 0xfffff000) == 0)
                s->Destroy(1);
        }
    }
    RefObject_140d0e5c0* ptr;
};

namespace BSResource
{

class ICacheDriveOp
{
public:
    virtual ~ICacheDriveOp() throw();
    uint64_t pad08;
};

namespace CacheDrive
{

class Op : public ICacheDriveOp
{
public:
    virtual ~Op() throw();

    uint64_t uiFileSize;                // 0x10
    BSFixedString Path;                 // 0x18
    SmartPtr_140d0e5c0 spAsyncSource;   // 0x20
    SmartPtr_140d0e5c0 spSource;        // 0x28
    void* pSourceLocation;              // 0x30
    void* pDestLocation;                // 0x38
    uint32_t uiPriority;                // 0x40
};

// src: PC_PDB_2019 0x140d0e5c0
Op::~Op() throw()
{
}

}
}
}   // namespace f4m_140d0e5c0

// @f4 0x140d0e650
// BSTSmartPointer<BSResource::CacheDrive::Task,BSTSmartPointerIntrusiveRefCount>::operator=   bstsmartpointer.h:175
namespace f4m_140d0e660 {
// A reference-counted object with a virtual destructor; the count lives at +0x8.  src: modding community (BSIntrusiveRefCounted)
struct RefObject {
    virtual ~RefObject();
    volatile long refCount;
};

// A counted pointer.  src: modding community (BSTSmartPointer)
struct RefPtr {
    RefObject* object;

    RefPtr* BSTSmartPointer_op_assign(RefObject* other);
};

// Takes a reference to the new object and releases the old one.
RefPtr* RefPtr::BSTSmartPointer_op_assign(RefObject* other)
{
    RefObject* old = object;
    if (other != old) {
        if (other)
            _InterlockedIncrement(&other->refCount);
        object = other;
        if (old && _InterlockedDecrement(&old->refCount) == 0)
            delete old;
    }
    return this;
}
}   // namespace f4m_140d0e660

// @f4 0x140d0e710
// BSTEventSink<BSResource::ArchiveRegisteredEvent>::`scalar deleting destructor'
namespace f4m_140d0e720 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

namespace BSResource {
    struct ArchiveRegisteredEvent;
}

template <class TEvent> class BSTEventSink;

// src: RTTI (.?AV?$BSTEventSink@UArchiveRegisteredEvent@BSResource@@@@)
template <>
class BSTEventSink<BSResource::ArchiveRegisteredEvent> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (slot 0 of BSTEventSink<BSResource::ArchiveRegisteredEvent>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTEventSink<BSResource::ArchiveRegisteredEvent>* object, unsigned int flags)
{
    object->BSTEventSink<BSResource::ArchiveRegisteredEvent>::~BSTEventSink();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140d0e720

// @f4 0x140d0e760
// BSTEventSink<TESDataHandlerPostBuildFileListEvent>::`scalar deleting destructor'
namespace f4m_140d0e770 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

struct TESDataHandlerPostBuildFileListEvent;

// src: RTTI (BSTEventSink<TESDataHandlerPostBuildFileListEvent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* BSTEventSink_scalar_deleting_destructor(unsigned int flags);
};

template <>
void* BSTEventSink<TESDataHandlerPostBuildFileListEvent>::BSTEventSink_scalar_deleting_destructor(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_140d0e770

// @f4 0x140d0e7b0
// BSTScatterTableEntry<BSResource::ID,unsigned int,BSTScatterTableDefaultKVStorage>::`scalar deleting destructor'
namespace f4m_140d0e7c0 {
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

void* BSTScatterTableEntry_scalar_deleting_destructor(void** self, uint32_t flags) {
    self[2] = nullptr;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_140d0e7c0

// @f4 0x140d0e800
// BSTScatterTableEntry<BSResource::ID,BSResource::ID,BSTSetKeyValuePolicy>::`scalar deleting destructor'
namespace f4m_140d0e810 {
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
}   // namespace f4m_140d0e810

// @f4 0x140d0e850
// BSTTuple<BSFixedString,BSResource::LooseFileLocation *>::`scalar deleting destructor'
namespace f4m_140d0e860 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSFixedString_dtor(void*, int);

void* BSTTuple_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    BSFixedString_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_140d0e860

// @f4 0x140d0e8b0
// AppResourceCaching::`anonymous namespace'::CacheESMOp::`scalar deleting destructor'
namespace f4m_140d0e8c0 {
extern const void* const DAT_142d39fd8[];
void CacheDrive_Op_dtor(void* object);
extern unsigned char DAT_1438cc980[];
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(void* allocator, int* initializationState);
void MemoryManager_Deallocate(void* allocator, void* storage, bool aligned);

// src: RTTI AppResourceCachingCacheESMOp; REASONED destroys the object and conditionally releases its storage.
void* DeleteAppResourceCachingCacheESMOp(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = DAT_142d39fd8;
    CacheDrive_Op_dtor(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_140d0e8c0

// @f4 0x140d0e910
// AppResourceCaching::`anonymous namespace'::Manager::`scalar deleting destructor'
namespace f4m_140d0e920 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void AppResourceCaching_Manager_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* AppResourceCaching_Manager_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    AppResourceCaching_Manager_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_140d0e920

// @f4 0x140d0e970
// BSResource::CacheDrive::Op::`scalar deleting destructor'
namespace f4m_140d0e980 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void CacheDrive_Op_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CacheDrive_Op_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    CacheDrive_Op_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_140d0e980

// @f4 0x140d0ee70
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSResource::ID,unsigned int,BSTScatterTableDefaultKVStorage> >::Allocate   bstscattertable.h:1665
namespace f4m_140d0ee80 {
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
}   // namespace f4m_140d0ee80

// @f4 0x140d0eec0
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSResource::ID,BSResource::ID,BSTSetKeyValuePolicy> >::Allocate   bstscattertable.h:1665
namespace f4m_140d0eed0 {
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
}   // namespace f4m_140d0eed0

// @f4 0x140d0ef10
// BSTArray<BSTTuple<BSFixedString,BSResource::LooseFileLocation *>,BSTSmallArrayHeapAllocator<64> >::Clear   bstarray.inl:1188
namespace f4m_140d0ef20 {
extern "C" {
void BSFixedString_dtor(void* elem);
void BSTSmallArrayHeapAllocatorCore_Deallocate(void* arr);
}

struct _Elem_140d0ef20 {
    uint8_t raw[0x10];
    ~_Elem_140d0ef20() { BSFixedString_dtor(this); }
};

struct _SmallArr_140d0ef20 {
    uint32_t cap : 31;
    uint32_t local : 1;
    uint32_t pad04;
    union {
        void* heapPtr;
        uint8_t inlineBuf[0x40];
    };
    uint32_t size;

    _Elem_140d0ef20* Data() {
        return local ? (_Elem_140d0ef20*)inlineBuf : (_Elem_140d0ef20*)heapPtr;
    }

    static __forceinline void DestroyItems(_Elem_140d0ef20* p, uint32_t count) {
        for (size_t i = count; i > 0; --i) {
            p->~_Elem_140d0ef20();
            ++p;
        }
    }

    void ClearElements_140d0ef20(bool freeMem);
};

// Destroys elements in inline-or-heap small array storage and optionally frees buffer.
// src: reasoned name
void _SmallArr_140d0ef20::ClearElements_140d0ef20(bool freeMem) {
    if (Data()) {
        uint32_t n = size;
        _Elem_140d0ef20* p = Data();
        if (n) {
            DestroyItems(p, n);
        }
        if (freeMem) {
            BSTSmallArrayHeapAllocatorCore_Deallocate(this);
        }
        size = 0;
    }
}
}   // namespace f4m_140d0ef20

// @f4 0x140d0f080
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSResource::ID,unsigned int,BSTScatterTableDefaultKVStorage> >::Deallocate   bstscattertable.h:1666
namespace f4m_140d0f090 {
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
}   // namespace f4m_140d0f090

// @f4 0x140d0f0c0
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSResource::ID,BSResource::ID,BSTSetKeyValuePolicy> >::Deallocate   bstscattertable.h:1666
namespace f4m_140d0f0d0 {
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
}   // namespace f4m_140d0f0d0

// @f4 0x140d0f140
// BSTArray<BSTTuple<BSFixedString,BSResource::LooseFileLocation *>,BSTSmallArrayHeapAllocator<64> >::DestructItems   bstarray.inl:1452
namespace f4m_140d0f150 {
struct BSFixedString
{
    ~BSFixedString();
    uint8_t unknown000[0x10];
};

struct StringArray
{
    uint32_t flags;
    uint8_t unknown004[4];
    BSFixedString* strings;
};

void BSTArray_DestructItems(StringArray* object, uint32_t index, uint32_t count)
{
    BSFixedString* base;
    if (object->flags & 0x80000000)
        base = (BSFixedString*)&object->strings;
    else
        base = object->strings;
    BSFixedString* current = base + index;
    if (count != 0)
    {
        uint64_t remaining = count;
        do
        {
            current->BSFixedString::~BSFixedString();
            ++current;
            --remaining;
        } while (remaining != 0);
    }
}
}   // namespace f4m_140d0f150

// @f4 0x140d0f190
// AppResourceCaching::`anonymous namespace'::Manager::Enable   appresourcecaching.cpp:277
namespace f4m_140d0f1a0 {
struct Object;

struct Member8_Object
{
	char data[0x8];
};

struct Member10_Object
{
	char data[0x11d];
};

struct Object
{
	char pad00[0x8];
	Member8_Object k8;
	Member10_Object k10;
	unsigned char u12d;
};

extern unsigned __int64 DAT_1458d32e8;
void BSResource_RegisterNameFoundEventSink();
void BSResource_RegisterArchiveRegisteredEventSink(void*);
void BSTEventSource_RegisterSink(unsigned __int64, void*);
void BSResource_UnregisterNameFoundEventSink();
unsigned __int64 BSResource_UnregisterArchiveRegisteredEventSink(void*);
void BSTEventSource_UnregisterSink(unsigned __int64, void*);

void AppResourceCaching_Manager_Enable(Object* apThis, unsigned char auiArg1)
{
	if ((unsigned char)auiArg1 != apThis->u12d)
	{
	apThis->u12d = (unsigned char)auiArg1;
	if ((unsigned char)auiArg1)
	{
	BSResource_RegisterNameFoundEventSink();
	BSResource_RegisterArchiveRegisteredEventSink(&apThis->k8);
	unsigned __int64 v0 = DAT_1458d32e8;
	BSTEventSource_RegisterSink(v0, &apThis->k10);
	return;
	}
	BSResource_UnregisterNameFoundEventSink();
	unsigned __int64 r4 = BSResource_UnregisterArchiveRegisteredEventSink(&apThis->k8);
	unsigned __int64 v1 = r4;
	BSTEventSource_UnregisterSink(DAT_1458d32e8, &apThis->k10);
	return;
	}
}
}   // namespace f4m_140d0f1a0

// @f4 0x140d0f200
// AppResourceCaching::`anonymous namespace'::Manager::FlushTask   appresourcecaching.cpp:330
namespace f4m_140d0f210 {
extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(void* manager, void* state);

struct SmallEntry {
    uint32_t key;
    uint32_t value;
    SmallEntry* next;

    void Destroy();
};

struct LargeEntry {
    uint8_t key[0xc];
    uint32_t value;
    LargeEntry* next;

    void Destroy();
};

void BSTScatterTableKernel_NoOpFunctor(SmallEntry* entry, uint32_t* value);
void BSTScatterTableKernel_NoOpFunctor_2(LargeEntry* entry, uint32_t* value);

inline void SmallEntry::Destroy()
{
    BSTScatterTableKernel_NoOpFunctor(this, &value);
}

inline void LargeEntry::Destroy()
{
    BSTScatterTableKernel_NoOpFunctor_2(this, &value);
}

template <class Entry> struct HashTable {
    uint64_t unk00;
    uint32_t unk08;
    uint32_t capacity;
    uint64_t freeCount;
    Entry* sentinel;
    uint64_t unk20;
    Entry* entries;

    __forceinline void Clear()
    {
        Entry* entry = entries;
        if (entry) {
            for (uint32_t count = capacity; count != 0;) {
                --count;
                if (entry->next) {
                    entry->Destroy();
                    entry->next = 0;
                }
                ++entry;
            }
            void* memory = entries;
            if (DAT_1438cce00 != 2) {
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            }
            DAT_1438cc980.Deallocate(memory, false);
            entries = 0;
        }
        capacity = 0;
        freeCount = 0;
    }
};

class RefCountedObject {
public:
    virtual ~RefCountedObject();

    long refCount;
};

class Manager {
public:
    void BSResource_CacheDrive_RegisterTask(RefCountedObject** object, uint32_t reason);
};

void BSResource_GetCacheDrive(Manager** manager);

struct Owner {
    uint8_t unk00[0x20];
    HashTable<SmallEntry> smallTable;
    HashTable<LargeEntry> largeTable;
    uint8_t unk80[0x110 - 0x80];
    RefCountedObject* object;
    uint8_t unk118[0x12d - 0x118];
    bool registered;
};

void AppResourceCaching_Manager_FlushTask(Owner* owner, uint32_t reason)
{
    if (owner->registered && owner->object) {
        Manager* manager = 0;
        BSResource_GetCacheDrive(&manager);
        manager->BSResource_CacheDrive_RegisterTask(&owner->object, reason);

        RefCountedObject* object = owner->object;
        if (object) {
            owner->object = 0;
            if (_InterlockedDecrement(&object->refCount) == 0) {
                delete object;
            }
        }

        owner->smallTable.Clear();
        owner->largeTable.Clear();
    }
}
}   // namespace f4m_140d0f210

// @f4 0x140d0f3d0
// BSTHashMapBase<BSTHashMapTraits<BSResource::ID,unsigned int,AppResourceCaching::`anonymous namespace'::NameSet::MPol<BSResource::ID,unsigned int> > >::GetAt   bsthashmap.h:211
namespace f4m_140d0f3e0 {
// BSTHashMapBase_GetAt: scatter table lookup, copies the found value out.
struct Entry_140d0f3e0 {
    char pad[0xc];
    uint32_t value;
};

struct Table_140d0f3e0 {
    char pad[0x20];
    void* entries;
};

struct Owner_140d0f3e0 {
    char pad[8];
    Table_140d0f3e0 table;
};

Entry_140d0f3e0* BSTScatterTableKernel_GetAt(Table_140d0f3e0* table, void* entries, uint32_t hash, const uint32_t* key);

static inline bool Contains_140d0f3e0(Entry_140d0f3e0* e)
{
    return e ? true : false;
}

bool BSTHashMapBase_GetAt(Owner_140d0f3e0* self, const uint32_t* key, uint32_t* out)
{
    Table_140d0f3e0* table = &self->table;
    Entry_140d0f3e0* e = BSTScatterTableKernel_GetAt(table, table->entries, *key, key);
    bool found = Contains_140d0f3e0(e);
    if (found) {
        *out = e->value;
    }
    return found;
}
}   // namespace f4m_140d0f3e0

// @f4 0x140d0f460
// BSTScatterTableKernel<BSTScatterTableTraits<BSResource::ID,unsigned int,BSTScatterTableDefaultKVStorage,AppResourceCaching::Internal::HPol<BSResource::ID>,BSTScatterTableHeapAllocator<BSTScatterTableE   bstscattertable.h:301
namespace f4m_140d0f470 {
struct Key {
    uint32_t a;
    uint32_t b;
    uint32_t c;
};

struct Entry {
    Key key;
    uint32_t pad;
    Entry* next;
};

class Table {
public:
    Entry* Find(Entry* entries, uint32_t hash, const Key* key);

    uint32_t unused;
    uint32_t mask;
    uint64_t unused2;
    Entry* sentinel;
};

Entry* Table::Find(Entry* entries, uint32_t hash, const Key* key)
{
    Entry* result = 0;
    if (entries) {
        Entry* e = entries + (uint64_t)((mask - 1) & hash);
        if (e && e->next) {
            uint64_t rhs = ((uint64_t)key->b << 32) | key->a;
            uint32_t rc = key->c;
            do {
                uint64_t lhs = ((uint64_t)e->key.b << 32) | e->key.a;
                bool x = lhs == rhs;
                bool y = e->key.c == rc;
                if (x & y) {
                    result = e;
                    break;
                }
                e = e->next;
            } while (e && e != sentinel);
        }
    }
    return result;
}
}   // namespace f4m_140d0f470

// @f4 0x140d0f500
// BSTScatterTableKernel<BSTScatterTableTraits<BSResource::ID,BSResource::ID,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<BSResource::ID>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSReso   bstscattertable.h:301
namespace f4m_140d0f510 {
struct Key {
    uint32_t a;
    uint32_t b;
    uint32_t c;
};

struct Node {
    Key key;
    Node* next;
};

static inline bool KeyEq(const Key& x, const Key& y)
{
    uint64_t xl = ((uint64_t)x.b << 32) | x.a;
    uint64_t yl = ((uint64_t)y.b << 32) | y.a;
    bool lo = xl == yl;
    bool hi = x.c == y.c;
    return (lo & hi) != 0;
}

class NodeTable {
public:
    Node* Find(Node* table, uint32_t hash, const Key* key);

    uint32_t pad0;
    uint32_t mask;
    uint8_t pad8[0x8];
    Node* sentinel;
};

Node* NodeTable::Find(Node* table, uint32_t hash, const Key* key)
{
    Node* result = 0;
    if (table) {
        Node* n = table + (uint64_t)((mask - 1) & hash);
        if (n && n->next != result) {
            do {
                if (KeyEq(n->key, *key)) {
                    result = n;
                    break;
                }
                n = n->next;
            } while (n && n != sentinel);
        }
    }
    return result;
}
}   // namespace f4m_140d0f510

// @f4 0x140d0f5f0
// BSTScatterTableBase<BSTScatterTableTraits<BSResource::ID,unsigned int,BSTScatterTableDefaultKVStorage,AppResourceCaching::Internal::HPol<BSResource::ID>,BSTScatterTableHeapAllocator<BSTScatterTableEnt   bstscattertable.h:1133
namespace f4m_140d0f600 {
char* BSTScatterTableKernel_GetAt(char*, char*, uint32_t, char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
bool BSTScatterTableBase_GetAtImpl(char* arg0, char* arg1, char* arg2)
{
    uint32_t value1 = *reinterpret_cast<uint32_t*>(arg1);
    char* value2 = *reinterpret_cast<char**>((arg0 + 0x20));
    char* result3 = BSTScatterTableKernel_GetAt(arg0, value2, value1, arg1);
    bool value4 = result3 != 0;
    if (value4 != 0) {
        uint32_t value5 = *reinterpret_cast<uint32_t*>((result3 + 0xC));
        *reinterpret_cast<uint32_t*>(arg2) = value5;
    }
    return value4;
}
}   // namespace f4m_140d0f600

// @f4 0x140d0f620
// BSTScatterTableBase<BSTScatterTableTraits<BSResource::ID,BSResource::ID,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<BSResource::ID>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSResour   bstscattertable.h:1133
namespace f4m_140d0f630 {
struct Vec3_140d0f630
{
    float x, y, z;
    Vec3_140d0f630& operator=(const Vec3_140d0f630& o) { z = o.z; uint64_t xy = ((uint64_t)*(const uint32_t*)&o.y << 32) | *(const uint32_t*)&o.x; *(uint32_t*)&x = (uint32_t)xy; *(uint32_t*)&y = (uint32_t)(xy >> 32); return *this; }
};

struct Table_140d0f630
{
    char pad[0x20];
    void* entries;          // 0x20
};

void BSCRC32_GenerateCRC(uint32_t* outHash, const void* key, uint32_t seed, uint32_t size);
Vec3_140d0f630* BSTScatterTableKernel_GetAt_3(Table_140d0f630* self, void* entries, uint32_t hash, const void* key);

bool BSTScatterTableBase_GetAtImpl_2(Table_140d0f630* self, const void* key, Vec3_140d0f630* out)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, key, 12, 0);
    Vec3_140d0f630* found = BSTScatterTableKernel_GetAt_3(self, self->entries, hash, key);
    bool ok = found != 0;
    if (ok)
        *out = *found;
    return ok;
}
}   // namespace f4m_140d0f630

// @f4 0x140d0f6a0
// BSTSetBase<BSTSetTraits<BSResource::ID,BSTScatterTableDefaultHashPolicy,BSTScatterTableHeapAllocator> >::GetIsElement   bstset.h:68
namespace f4m_140d0f6b0 {
// The hash function.  src: traced callee
extern "C" void BSCRC32_GenerateCRC(void* dst, void* src, uint32_t a3, uint32_t a4);

// The table lookup.  src: traced callee
extern "C" void* BSTScatterTableKernel_GetAt_3(void* table, void* p, uint32_t hash, void* key);

// The hash table.  src: reasoned name
struct HashTable {
    uint32_t m_uField0;      // +0x00
    uint32_t m_uField4;      // +0x04
    uint8_t m_pad008[0x18];
    void* m_pField20;        // +0x20
};

// The owner.  src: reasoned name
struct Owner {
    uint8_t m_pad000[8];
    HashTable m_table;       // +0x08
};

// Looks the key up in the owner's table.  src: reasoned name
bool BSTSetBase_GetIsElement(Owner* self, void* a2)
{
    HashTable* table = (HashTable*)((char*)self + 8);

    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, a2, 0xc, 0);

    void* r = BSTScatterTableKernel_GetAt_3(table, table->m_pField20, hash, a2);
    return r != 0;
}
}   // namespace f4m_140d0f6b0

// @f4 0x140d0f6f0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,unsigned int,BSTScatterTableDefaultKVStorage,AppResourceCaching::Internal::HPol<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry   bstscattertable.h:236
namespace f4m_140d0f700 {
struct HashEntry_140d0f700
{
    uint64_t value;     // 00
    HashEntry_140d0f700* next;    // 08
};

struct HashTable_140d0f700
{
    uint32_t unk00;       // 00
    uint32_t capacity;    // 04
    uint32_t freeCount;   // 08
    uint32_t freeOffset;  // 0C
};

// Finds an unused entry in the table's storage, scanning down from the last free slot.
HashEntry_140d0f700* BSTScatterTableKernel_GetNewEntry_2(HashTable_140d0f700* table, HashEntry_140d0f700* entries)
{
    HashEntry_140d0f700* result = 0;
    if (table->freeCount != 0) {
        uint32_t mask = table->capacity - 1;
        do {
            table->freeOffset = (table->freeOffset - 1) & mask;
            HashEntry_140d0f700* entry = &entries[table->freeOffset];
            if (entry->next == 0) {
                result = entry;
            }
        } while (result == 0);
        --table->freeCount;
    }
    return result;
}
}   // namespace f4m_140d0f700

// @f4 0x140d0f740
// BSTScatterTableKernel<BSTScatterTableTraits<BSResource::ID,unsigned int,BSTScatterTableDefaultKVStorage,AppResourceCaching::Internal::HPol<BSResource::ID>,BSTScatterTableHeapAllocator<BSTScatterTableE   bstscattertable.h:236
namespace f4m_140d0f750 {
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
    BSFixedStringIBSTCreatorIProcedureEntry* BSTScatterTableKernel_GetNewEntry_3(BSFixedStringIBSTCreatorIProcedureEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BSFixedStringIBSTCreatorIProcedureEntry* BSFixedStringIBSTCreatorIProcedureEntryKernel::BSTScatterTableKernel_GetNewEntry_3(BSFixedStringIBSTCreatorIProcedureEntry* entries)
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
}   // namespace f4m_140d0f750

// @f4 0x140d0f7a0
// BSTScatterTableKernel<BSTScatterTableTraits<BSResource::ID,BSResource::ID,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<BSResource::ID>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSReso   bstscattertable.h:236
namespace f4m_140d0f7b0 {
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
    BSFixedStringIBSTCreatorIProcedureEntry* BSTScatterTableKernel_GetNewEntry(BSFixedStringIBSTCreatorIProcedureEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BSFixedStringIBSTCreatorIProcedureEntry* BSFixedStringIBSTCreatorIProcedureEntryKernel::BSTScatterTableKernel_GetNewEntry(BSFixedStringIBSTCreatorIProcedureEntry* entries)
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
}   // namespace f4m_140d0f7b0

// @f4 0x140d0f810
// BSTScatterTableDefaultHashPolicy<BSResource::ID>::Hash   bstscattertable.h:1634
namespace f4m_140d0f820 {
void BSCRC32_GenerateCRC(void* buffer, void* context, uint32_t count, uint32_t flags);

uint32_t BSTScatterTableDefaultHashPolicy_Hash(void* object, void* context)
{
    uint32_t result;
    BSCRC32_GenerateCRC(&result, context, 12, 0);
    return result;
}
}   // namespace f4m_140d0f820

// @f4 0x140d0f940
// BSTSingletonSDM<AppResourceCaching::`anonymous namespace'::Manager,BSTSingletonSDMOpStaticBuffer>::InitSDM   bstsingleton.h:184
namespace f4m_140d0f950 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_145a738d0;
extern SingletonSource DAT_145a738e0;
Singleton* AppResourceCaching_Manager_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDM_InitSDM()
{
    if (!DAT_145a738d0)
        DAT_145a738d0 = AppResourceCaching_Manager_ctor(&DAT_145a738e0);
}
}   // namespace f4m_140d0f950

// @f4 0x140d0f970
// BSTSingletonSDMBase<BSTSDMTraits<AppResourceCaching::`anonymous namespace'::Manager,BSTSingletonSDMOpStaticBuffer<AppResourceCaching::`anonymous namespace'::Manager> > >::InitSDM   bstsingleton.h:101
namespace f4m_140d0f980 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_145a738d0;
extern SingletonSource DAT_145a738e0;
Singleton* AppResourceCaching_Manager_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDMBase_InitSDM()
{
    if (!DAT_145a738d0)
        DAT_145a738d0 = AppResourceCaching_Manager_ctor(&DAT_145a738e0);
}
}   // namespace f4m_140d0f980

// @f4 0x140d0fa00
// BSTSingletonSDM<AppResourceCaching::`anonymous namespace'::Manager,BSTSingletonSDMOpStaticBuffer>::KillSDM   bstsingleton.h:197
namespace f4m_140d0fa10 {
class SharedObjectForShutdown {
public:
    virtual void Destroy(bool releaseStorage);
};
extern SharedObjectForShutdown* DAT_145a738d0;

// src: REASONED; Runs the virtual destructor and clears the static pointer.
void BSTSingletonSDM_KillSDM() {
    if (DAT_145a738d0) {
        DAT_145a738d0->Destroy(false);
        DAT_145a738d0 = nullptr;
    }
}
}   // namespace f4m_140d0fa10

// @f4 0x140d0fa30
// BSTSingletonSDMBase<BSTSDMTraits<AppResourceCaching::`anonymous namespace'::Manager,BSTSingletonSDMOpStaticBuffer<AppResourceCaching::`anonymous namespace'::Manager> > >::KillSDM   bstsingleton.h:128
namespace f4m_140d0fa40 {
// AppResourceCaching::`anonymous_namespace'::Manager: the singleton object (destroyed through its virtual destructor).
class AppResourceCaching_Anonymous_namespace_Manager {
public:
    virtual ~AppResourceCaching_Anonymous_namespace_Manager();
};

extern AppResourceCaching_Anonymous_namespace_Manager* g_145a738d0;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<AppResourceCaching::`anonymous_namespace'::Manager,BSTSingletonSDMOpStaticBuffer<AppResourceCaching::`anonymous_namespace'::Manager>>>
struct AppResourceCaching_Anonymous_namespace_ManagerSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void AppResourceCaching_Anonymous_namespace_ManagerSDMBase::KillSDM()
{
    if (g_145a738d0) {
        g_145a738d0->~AppResourceCaching_Anonymous_namespace_Manager();
        g_145a738d0 = nullptr;
    }
}
}   // namespace f4m_140d0fa40

// @f4 0x140d0fa60
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,unsigned int,BSTScatterTableDefaultKVStorage,AppResourceCaching::Internal::HPol<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry   bstscattertable.h:148
namespace f4m_140d0fa70 {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor()
{
}
}   // namespace f4m_140d0fa70

// @f4 0x140d0fa70
// BSTScatterTableKernel<BSTScatterTableTraits<BSResource::ID,unsigned int,BSTScatterTableDefaultKVStorage,AppResourceCaching::Internal::HPol<BSResource::ID>,BSTScatterTableHeapAllocator<BSTScatterTableE   bstscattertable.h:148
namespace f4m_140d0fa80 {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_2()
{
}
}   // namespace f4m_140d0fa80

// @f4 0x140d0fa80
// BSTScatterTableKernel<BSTScatterTableTraits<BSResource::ID,BSResource::ID,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<BSResource::ID>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSReso   bstscattertable.h:148
namespace f4m_140d0fa90 {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_3()
{
}
}   // namespace f4m_140d0fa90

// @f4 0x140d0fa90
// AppResourceCaching::`anonymous namespace'::CacheESMOp::OnComplete   appresourcecaching.cpp:115
namespace f4m_140d0faa0 {
// Does nothing (an empty override or callback).
void AppResourceCaching_CacheESMOp_OnComplete()
{
}
}   // namespace f4m_140d0faa0

// @f4 0x140d0faa0
// BSResource::CacheDrive::Op::OnComplete   bsresourcecachedrive.h:144
namespace f4m_140d0fab0 {
// Does nothing (an empty override or callback).
void CacheDrive_Op_OnComplete()
{
}
}   // namespace f4m_140d0fab0

// @f4 0x140d0fab0
// BSResource::CacheDrive::Op::OnError   bsresourcecachedrive.h:145
namespace f4m_140d0fac0 {
// Does nothing (an empty override or callback).
void CacheDrive_Op_OnError()
{
}
}   // namespace f4m_140d0fac0

// @f4 0x140d0fac0
// BSResource::CacheDrive::Op::OnInit   bsresourcecachedrive.h:142
namespace f4m_140d0fad0 {
// Does nothing (an empty override or callback).
void CacheDrive_Op_OnInit()
{
}
}   // namespace f4m_140d0fad0

// @f4 0x140d0fad0
// BSResource::CacheDrive::Op::OnPacketWrite   bsresourcecachedrive.h:143
namespace f4m_140d0fae0 {
// Does nothing (an empty override or callback).
void CacheDrive_Op_OnPacketWrite()
{
}
}   // namespace f4m_140d0fae0

// @f4 0x140d0fae0
// AppResourceCaching::`anonymous namespace'::CacheESMOp::OnValid   appresourcecaching.cpp:112
namespace f4m_140d0faf0 {
// Does nothing (an empty override or callback).
void AppResourceCaching_CacheESMOp_OnValid()
{
}
}   // namespace f4m_140d0faf0

// @f4 0x140d0faf0
// BSResource::CacheDrive::Op::OnValid   bsresourcecachedrive.h:141
namespace f4m_140d0fb00 {
// Does nothing (an empty override or callback).
void CacheDrive_Op_OnValid()
{
}
}   // namespace f4m_140d0fb00

// @f4 0x140d0fe60
// AppResourceCaching::`anonymous namespace'::Manager::ProcessEvent   appresourcecaching.cpp:359
namespace f4m_140d0fe70 {
enum BSEventNotifyControl
{
    BSEVENT_CONTINUE = 0,
    BSEVENT_STOP = 1
};

template <class T> class BSTEventSource;

template <class T>
class BSTEventSink
{
public:
    virtual ~BSTEventSink();
    virtual BSEventNotifyControl ProcessEvent(const T& arEvent, BSTEventSource<T>* apSource) = 0;
};

namespace BSResource
{
    struct FileID
    {
        unsigned int uiFile;
        unsigned int uiExt;
    };

    struct ID : FileID
    {
        unsigned int uiDir;
    };

    class Location;

    struct NameFoundEvent
    {
        const char* pNameText;
        const ID& rID;
        Location& rLocation;
    };

    struct ArchiveRegisteredEvent;

    unsigned int QPathSeparator();
}

struct TESDataHandlerPostBuildFileListEvent;

// Empty singleton base (static-buffer policy), declared only for the layout.
template <class T>
struct BSTSingletonSDM
{
};

// Scatter table entry and table field names are guesses; offsets are the real ones.
template <class Key, class Value>
struct BSTScatterTableEntry
{
    Key key;
    Value value;
    BSTScatterTableEntry* pNext;
};

template <class Key, class Value>
class BSTHashMap
{
public:
    typedef BSTScatterTableEntry<Key, Value> Entry;

    const Entry* Find(const Key& arKey) const
    {
        const Entry* pFound = 0;
        if (pTable)
        {
            const Entry* pEntry = &pTable[arKey & (uiSize - 1)];
            if (pEntry && pEntry->pNext)
            {
                do
                {
                    if (pEntry->key == arKey)
                    {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                } while (pEntry && pEntry != pSentinel);
            }
        }
        return pFound;
    }

    bool GetAt(const Key& arKey, Value& arValue) const
    {
        const Entry* pEntry = Find(arKey);
        bool bFound = pEntry != 0;
        if (bFound)
            arValue = pEntry->value;
        return bFound;
    }

    uint64_t uiUnknown00;   // meaning unknown
    unsigned int uiUnknown08; // meaning unknown
    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    Entry* pSentinel;
    uint64_t uiAllocator;   // meaning unknown (allocator state)
    Entry* pTable;
};

namespace AppResourceCaching
{
    namespace
    {
        class Manager;
    }
}

// Manager::AddOp (not bound in the symbol map).
void AppResourceCaching_Manager_AddOp(AppResourceCaching::Manager* apManager, const char* apPath,
                   BSResource::Location& arLocation, unsigned int auiValue);

namespace AppResourceCaching
{
    namespace
    {
        // Bases from the Manager vtable symbols (one vtable per event sink) and its RTTI.
        class Manager : public BSTSingletonSDM<Manager>,
                        public BSTEventSink<BSResource::NameFoundEvent>,
                        public BSTEventSink<BSResource::ArchiveRegisteredEvent>,
                        public BSTEventSink<TESDataHandlerPostBuildFileListEvent>
        {
        public:
            virtual BSEventNotifyControl ProcessEvent(const BSResource::NameFoundEvent& arEvent,
                                                      BSTEventSource<BSResource::NameFoundEvent>*);

            uint64_t uiUnknown18;   // meaning unknown (the constructor treats this+0x18 as the singleton base)
            BSTHashMap<unsigned int, unsigned int> kDirMap;   // name is a guess
            BSTHashMap<BSResource::ID, unsigned int> kFileMap;   // name is a guess; type from the SetAt symbols
            BSTHashMap<BSResource::ID, BSResource::ID> kFileSet;  // a BSTSet<ID> in the destructor; name is a guess
            uint64_t uiUnknownB0;   // meaning unknown
            uint64_t uiUnknownB8;   // meaning unknown
            uint64_t uiUnknownC0;   // meaning unknown
            uint64_t uiUnknownC8;   // meaning unknown
            uint64_t uiUnknownD0;   // meaning unknown
            uint64_t uiUnknownD8;   // meaning unknown
            uint64_t uiUnknownE0;   // meaning unknown
            uint64_t uiUnknownE8;   // meaning unknown
            uint64_t uiUnknownF0;   // meaning unknown
            uint64_t uiUnknownF8;   // meaning unknown
            uint64_t uiUnknown100;   // meaning unknown
            uint64_t uiUnknown108;   // meaning unknown
            void* pTask;            // BSTSmartPointer<BSResource::CacheDrive::Task> in AddOp
            unsigned int uiUnknown118;     // meaning unknown
            unsigned int uiLastDir;        // name is a guess
            unsigned int uiLastValue;      // name is a guess
            unsigned int uiUnknown124;     // meaning unknown
            unsigned int uiUnknown128;     // meaning unknown
            bool bLastDirFound;            // name is a guess
        };

        // src: PC_PDB_2019 0x140d0fe70
        BSEventNotifyControl Manager::ProcessEvent(const BSResource::NameFoundEvent& arEvent,
                                                   BSTEventSource<BSResource::NameFoundEvent>*)
        {
            unsigned int uiDir = arEvent.rID.uiDir;
            if (uiDir != uiLastDir)
            {
                uiLastDir = uiDir;
                bLastDirFound = kDirMap.GetAt(uiDir, uiLastValue);
            }
            if (bLastDirFound)
            {
                char path[MAX_PATH];
                const char* pSrc = arEvent.pNameText;
                char* pDst = path;
                bool bMore = true;
                do
                {
                    int c = *pSrc++;
                    if (c != 0 && (c == '/' || c == '\\'))
                        *pDst = (char)BSResource::QPathSeparator();
                    else if (c != 0 && c >= 'a' && c <= 'z')
                        *pDst = (char)toupper(c);
                    else
                    {
                        if (c == 0)
                            bMore = false;
                        *pDst = (char)c;
                    }
                    ++pDst;
                } while (bMore);
                AppResourceCaching_Manager_AddOp(this, path, arEvent.rLocation, uiLastValue);
            }
            return BSEVENT_CONTINUE;
        }
    }
}
}   // namespace f4m_140d0fe70

// @f4 0x140d0ffa0
// AppResourceCaching::`anonymous namespace'::Manager::ProcessEvent   appresourcecaching.cpp:422
namespace f4m_140d0ffb0 {
namespace AppResourceCaching {
namespace {
class Manager {
public:
    virtual int AppResourceCaching_Manager_ProcessEvent() const;
};

int Manager::AppResourceCaching_Manager_ProcessEvent() const
{
    return 0;
}
}
}
}   // namespace f4m_140d0ffb0

// @f4 0x140d0ffb0
// BSTSingletonSDMOpStaticBuffer<AppResourceCaching::`anonymous namespace'::Manager>::QBuffer   bstsingleton.h:212
namespace f4m_140d0ffc0 {
extern char DAT_145a738e0;

class BGSProcedureRangeExecState
{
public:
    const void* BSTSingletonSDMOpStaticBuffer_QBuffer() const;
};

const void* BGSProcedureRangeExecState::BSTSingletonSDMOpStaticBuffer_QBuffer() const
{
    return &DAT_145a738e0;
}
}   // namespace f4m_140d0ffc0

// @f4 0x140d0ffc0
// BSTSingletonSDM<AppResourceCaching::`anonymous namespace'::Manager,BSTSingletonSDMOpStaticBuffer>::QInstance   bstsingleton.h:200
namespace f4m_140d0ffd0 {
extern void* DAT_145a738d0;

void* BSTSingletonSDM_QInstance()
{
    return DAT_145a738d0;
}
}   // namespace f4m_140d0ffd0

// @f4 0x140d0ffd0
// BSTSingletonSDMBase<BSTSDMTraits<AppResourceCaching::`anonymous namespace'::Manager,BSTSingletonSDMOpStaticBuffer<AppResourceCaching::`anonymous namespace'::Manager> > >::QInstance   bstsingleton.h:138
namespace f4m_140d0ffe0 {
extern void* DAT_145a738d0;

void* BSTSingletonSDMBase_QInstance()
{
    return DAT_145a738d0;
}
}   // namespace f4m_140d0ffe0

// @f4 0x140d0ffe0
// BSTSingletonSDMBase<BSTSDMTraits<AppResourceCaching::`anonymous namespace'::Manager,BSTSingletonSDMOpStaticBuffer<AppResourceCaching::`anonymous namespace'::Manager> > >::QInstancePtr   bstsingleton.h:81
namespace f4m_140d0fff0 {
extern char DAT_145a738d0;

class BGSProcedureRangeExecState
{
public:
    const void* BSTSingletonSDMBase_QInstancePtr() const;
};

const void* BGSProcedureRangeExecState::BSTSingletonSDMBase_QInstancePtr() const
{
    return &DAT_145a738d0;
}
}   // namespace f4m_140d0fff0

// @f4 0x140d0fff0
// BSTScatterTableDefaultKVStorage<BSResource::ID,unsigned int>::QKey   bstscattertable.h:1615
namespace f4m_140d10000 {
struct UnkObject_140d10000;

// Returns the object it was given (identity accessor).
UnkObject_140d10000* BSTScatterTableDefaultKVStorage_QKey(UnkObject_140d10000* self)
{
    return self;
}
}   // namespace f4m_140d10000

// @f4 0x140d10000
// BSTScatterTableEntry<BSResource::ID,unsigned int,BSTScatterTableDefaultKVStorage>::QKey   bstscattertable.h:77
namespace f4m_140d10010 {
struct UnkObject_140d10000;

// Returns the object it was given (identity accessor).
UnkObject_140d10000* BSTScatterTableEntry_QKey(UnkObject_140d10000* self)
{
    return self;
}
}   // namespace f4m_140d10010

// @f4 0x140d10010
// BSTScatterTableEntry<BSResource::ID,BSResource::ID,BSTSetKeyValuePolicy>::QKey   bstscattertable.h:77
namespace f4m_140d10020 {
struct UnkObject_140d10000;

// Returns the object it was given (identity accessor).
UnkObject_140d10000* BSTScatterTableEntry_QKey_2(UnkObject_140d10000* self)
{
    return self;
}
}   // namespace f4m_140d10020

// @f4 0x140d10020
// BSTSetKeyValuePolicy<BSResource::ID,BSResource::ID>::QKey   bstset.h:32
namespace f4m_140d10030 {
struct UnkObject_140d10000;

// Returns the object it was given (identity accessor).
UnkObject_140d10000* BSTSetKeyValuePolicy_QKey(UnkObject_140d10000* self)
{
    return self;
}
}   // namespace f4m_140d10030

// @f4 0x140d10030
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,unsigned int,BSTScatterTableDefaultKVStorage,AppResourceCaching::Internal::HPol<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry   bstscattertable.h:163
namespace f4m_140d10040 {
extern char DAT_14378a30c;

class BGSProcedureRangeExecState
{
public:
    const void* BSTScatterTableKernel_QTerminatorAddr() const;
};

const void* BGSProcedureRangeExecState::BSTScatterTableKernel_QTerminatorAddr() const
{
    return &DAT_14378a30c;
}
}   // namespace f4m_140d10040

// @f4 0x140d10040
// BSTScatterTableKernel<BSTScatterTableTraits<BSResource::ID,unsigned int,BSTScatterTableDefaultKVStorage,AppResourceCaching::Internal::HPol<BSResource::ID>,BSTScatterTableHeapAllocator<BSTScatterTableE   bstscattertable.h:163
namespace f4m_140d10050 {
extern char DAT_14378a310;

class BGSProcedureRangeExecState
{
public:
    const void* BSTScatterTableKernel_QTerminatorAddr_2() const;
};

const void* BGSProcedureRangeExecState::BSTScatterTableKernel_QTerminatorAddr_2() const
{
    return &DAT_14378a310;
}
}   // namespace f4m_140d10050

// @f4 0x140d10050
// BSTScatterTableKernel<BSTScatterTableTraits<BSResource::ID,BSResource::ID,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<BSResource::ID>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSReso   bstscattertable.h:163
namespace f4m_140d10060 {
extern char DAT_14378a314;

class BGSProcedureRangeExecState
{
public:
    const void* BSTScatterTableKernel_QTerminatorAddr_3() const;
};

const void* BGSProcedureRangeExecState::BSTScatterTableKernel_QTerminatorAddr_3() const
{
    return &DAT_14378a314;
}
}   // namespace f4m_140d10060

// @f4 0x140d10060
// BSTScatterTableDefaultKVStorage<BSResource::ID,unsigned int>::QValue   bstscattertable.h:1616
namespace f4m_140d10070 {
struct UnkObject {
    uint64_t unk00;
    uint32_t unk08;
    uint8_t unk0C;
};

void* BSTScatterTableDefaultKVStorage_QValue(UnkObject* self) {
    return &self->unk0C;
}
}   // namespace f4m_140d10070

// @f4 0x140d10070
// BSTScatterTableEntry<BSResource::ID,unsigned int,BSTScatterTableDefaultKVStorage>::QValue   bstscattertable.h:78
namespace f4m_140d10080 {
struct UnkObject {
    uint64_t unk00;
    uint32_t unk08;
    uint8_t unk0C;
};

void* BSTScatterTableEntry_QValue(UnkObject* self) {
    return &self->unk0C;
}
}   // namespace f4m_140d10080

// @f4 0x140d10080
// BSTScatterTableEntry<BSResource::ID,BSResource::ID,BSTSetKeyValuePolicy>::QValue   bstscattertable.h:78
namespace f4m_140d10090 {
struct UnkObject_140d10000;

// Returns the object it was given (identity accessor).
UnkObject_140d10000* BSTScatterTableEntry_QValue_2(UnkObject_140d10000* self)
{
    return self;
}
}   // namespace f4m_140d10090

// @f4 0x140d10090
// BSTSetKeyValuePolicy<BSResource::ID,BSResource::ID>::QValue   bstset.h:33
namespace f4m_140d100a0 {
struct UnkObject_140d10000;

// Returns the object it was given (identity accessor).
UnkObject_140d10000* BSTSetKeyValuePolicy_QValue(UnkObject_140d10000* self)
{
    return self;
}
}   // namespace f4m_140d100a0

// @f4 0x140d100a0
// AppResourceCaching::`anonymous namespace'::Manager::RegisterForEvents   appresourcecaching.cpp:233
namespace f4m_140d100b0 {
extern "C" void BSResource_RegisterNameFoundEventSink(void* self);
extern "C" void BSResource_RegisterArchiveRegisteredEventSink(void* self);
extern "C" void BSTEventSource_RegisterSink(void* self, void* arg);
extern "C" void* DAT_1458d32e8;

extern "C" void AppResourceCaching_Manager_RegisterForEvents(void* self)
{
    void* obj = self;
    BSResource_RegisterNameFoundEventSink(obj);
    void* arg = nullptr;
    void* p = (obj != nullptr) ? reinterpret_cast<void*>(reinterpret_cast<uint8_t*>(obj) + 8) : nullptr;
    BSResource_RegisterArchiveRegisteredEventSink(p);
    if (obj != nullptr) {
        arg = reinterpret_cast<uint8_t*>(obj) + 0x10;
    }
    BSTEventSource_RegisterSink(DAT_1458d32e8, arg);
}
}   // namespace f4m_140d100b0

// @f4 0x140d100f0
// AppResourceCaching::`anonymous namespace'::Manager::RegisterName   appresourcecaching.cpp:294
namespace f4m_140d10100 {
enum BSEventNotifyControl
{
    BSEVENT_CONTINUE = 0,
    BSEVENT_STOP = 1
};

template <class T> class BSTEventSource;

template <class T>
class BSTEventSink
{
public:
    virtual ~BSTEventSink();
    virtual BSEventNotifyControl ProcessEvent(const T& arEvent, BSTEventSource<T>* apSource) = 0;
};

namespace BSResource
{
    struct FileID
    {
        unsigned int uiFile;
        unsigned int uiExt;
    };

    struct ID : FileID
    {
        ID(const char* apPath);
        bool operator==(const ID& aOther) const
        {
            return uiFile == aOther.uiFile && uiExt == aOther.uiExt && uiDir == aOther.uiDir;
        }

        unsigned int uiDir;
    };

    class Location;
    struct NameFoundEvent;
    struct ArchiveRegisteredEvent;

    const char* SkipPrefix(const char* apPath, const char* apPrefix);
    void GetLocationRoot(Location*& arpLocation, bool abCreate);
}

struct TESDataHandlerPostBuildFileListEvent;

// Empty singleton base (static-buffer policy), declared only for the layout.
template <class T>
struct BSTSingletonSDM
{
};

template <class Key, class Value>
struct BSTScatterTableDefaultKVStorage
{
    Key   key;
    Value value;
};

template <class Key, class Value, template <class, class> class Storage>
struct BSTScatterTableEntry : public Storage<Key, Value>
{
    BSTScatterTableEntry* pNext;
};

template <class Entry>
struct BSTScatterTableHeapAllocator
{
};

template <class Key, class Value, template <class, class> class Storage, class HashPolicy, class Allocator,
          unsigned int N>
struct BSTScatterTableTraits
{
    typedef Key                                       key_type;
    typedef Value                                     value_type;
    typedef BSTScatterTableEntry<Key, Value, Storage> entry_type;
    typedef HashPolicy                                hash_policy_type;
    typedef Allocator                                 allocator_type;
};

template <class Traits>
class BSTScatterTableKernel : public Traits, public Traits::hash_policy_type
{
public:
    typedef typename Traits::key_type   key_type;
    typedef typename Traits::value_type value_type;
    typedef typename Traits::entry_type entry_type;

    struct NoOpPreviousValueFunctor
    {
        void operator()(const value_type&) {}
    };

    static void ConstructEntry(entry_type* apEntry, entry_type* apNext, const key_type& aKey,
                               const value_type& aValue)
    {
        apEntry->key = aKey;
        apEntry->value = aValue;
        apEntry->pNext = apNext;
    }

    entry_type* GetNewEntry(entry_type* apTable)
    {
        entry_type* pNewEntry = 0;
        if (uiFree)
        {
            do
            {
                uiLastFree = (uiLastFree - 1) & (uiSize - 1);
                entry_type* pEntry = &apTable[uiLastFree];
                if (!pEntry->pNext)
                    pNewEntry = pEntry;
            } while (!pNewEntry);
            --uiFree;
        }
        return pNewEntry;
    }

    template <class PreviousValueFunctor>
    bool SetAt(entry_type* apTable, unsigned int auiHashValue, const key_type& aKey, const value_type& aValue,
               PreviousValueFunctor& arPreviousValueHandler)
    {
        if (apTable)
        {
            entry_type* pEntry = &apTable[auiHashValue & (uiSize - 1)];
            if (!pEntry->pNext)
            {
                ConstructEntry(pEntry, pTerminator, aKey, aValue);
                --uiFree;
                return true;
            }

            entry_type* pIter = pEntry;
            do
            {
                if (pIter->key == aKey)
                {
                    arPreviousValueHandler(pIter->value);
                    pIter->value = aValue;
                    return true;
                }
                pIter = pIter->pNext;
            } while (pIter != pTerminator);

            entry_type* pNewEntry = GetNewEntry(apTable);
            if (pNewEntry)
            {
                entry_type* pHome = &apTable[(*this)(pEntry->key) & (uiSize - 1)];
                if (pEntry == pHome)
                {
                    ConstructEntry(pNewEntry, pEntry->pNext, aKey, aValue);
                    pEntry->pNext = pNewEntry;
                }
                else
                {
                    entry_type* pPrev = pHome;
                    while (pPrev->pNext != pEntry)
                        pPrev = pPrev->pNext;
                    memcpy_s(pNewEntry, sizeof(entry_type), pEntry, sizeof(entry_type));
                    pPrev->pNext = pNewEntry;
                    ConstructEntry(pEntry, pTerminator, aKey, aValue);
                }
                return true;
            }
        }
        return false;
    }

    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    entry_type*  pTerminator;
};

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>, public Traits::allocator_type
{
protected:
    __forceinline bool SetAtImpl(const typename Traits::key_type& aKey, const typename Traits::value_type& aValue)
    {
        const unsigned int uiHash = (*this)(aKey);
        typename BSTScatterTableKernel<Traits>::NoOpPreviousValueFunctor kPrevious;
        while (!this->SetAt(pTable, uiHash, aKey, aValue, kPrevious))
            Rehash();
        return true;
    }

    typename Traits::entry_type* pTable;

private:
    void Rehash();
};

template <class Key, class Value, class Table>
struct BSTHashMapTraits
{
    typedef Key   key_type;
    typedef Value value_type;
    typedef Table table_type;
};

template <class Traits>
class BSTHashMapBase : public Traits, public Traits::table_type
{
public:
    __forceinline bool SetAt(const typename Traits::key_type& aKey, const typename Traits::value_type& aValue)
    {
        return this->SetAtImpl(aKey, aValue);
    }
};

namespace AppResourceCaching
{
    namespace Internal
    {
        template <class Key>
        struct HPol
        {
            unsigned int operator()(const Key& aKey) const { return aKey; }
        };

        template <>
        struct HPol<BSResource::ID>
        {
            unsigned int operator()(const BSResource::ID& aKey) const { return aKey.uiFile; }
        };
    }

    // Scatter table of a key type with the AppResourceCaching hash policy (type name is a guess).
    template <class Key, class Value>
    struct ScatterTable
        : public BSTScatterTableBase<BSTScatterTableTraits<Key, Value, BSTScatterTableDefaultKVStorage,
              Internal::HPol<Key>,
              BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >, 8> >
    {
    };

    template <class Key, class Value>
    class HashMap : public BSTHashMapBase<BSTHashMapTraits<Key, Value, ScatterTable<Key, Value> > >
    {
    };

    namespace
    {
        // Bases from the Manager vtable symbols (one vtable per event sink) and its RTTI.
        class Manager : public BSTSingletonSDM<Manager>,
                        public BSTEventSink<BSResource::NameFoundEvent>,
                        public BSTEventSink<BSResource::ArchiveRegisteredEvent>,
                        public BSTEventSink<TESDataHandlerPostBuildFileListEvent>
        {
        public:
            void RegisterName(const char* apNameText);

        private:
            void AddESMOp(const char* apName, BSResource::Location& arLocation, unsigned int auiIndex);
            void AddOp(const char* apName, BSResource::Location& arLocation, unsigned int auiIndex);

        public:
            uint64_t uiUnknown18;   // meaning unknown
            HashMap<unsigned int, unsigned int> kDirMap;      // name is a guess
            HashMap<BSResource::ID, unsigned int> kFileMap;   // name is a guess
            HashMap<BSResource::ID, BSResource::ID> kFileSet; // name is a guess
            uint64_t uiUnknownB0;   // meaning unknown
            uint64_t uiUnknownB8;   // meaning unknown
            uint64_t uiUnknownC0;   // meaning unknown
            uint64_t uiUnknownC8;   // meaning unknown
            uint64_t uiUnknownD0;   // meaning unknown
            uint64_t uiUnknownD8;   // meaning unknown
            uint64_t uiUnknownE0;   // meaning unknown
            uint64_t uiUnknownE8;   // meaning unknown
            uint64_t uiUnknownF0;   // meaning unknown
            uint64_t uiUnknownF8;   // meaning unknown
            uint64_t uiUnknown100;  // meaning unknown
            uint64_t uiUnknown108;  // meaning unknown
            void* pTask;            // BSTSmartPointer<BSResource::CacheDrive::Task>
            unsigned int uiUnknown118;  // meaning unknown
            unsigned int uiLastDir;     // name is a guess
            unsigned int uiLastValue;   // name is a guess
            unsigned int uiNextIndex;   // name is a guess
            unsigned int uiUnknown128;  // meaning unknown
            bool bLastDirFound;         // name is a guess
            bool bEnabled;              // name is a guess
        };
    }
}

extern BSResource::ID FullDir_f;   // FullDir
extern BSResource::ID ArchiveExt_f;
extern BSResource::ID ESMExt_f;

namespace AppResourceCaching
{
    namespace
    {
        // src: PC_PDB_2019 0x140d10100
        void Manager::RegisterName(const char* apNameText)
        {
            if (bEnabled && apNameText && *apNameText)
            {
                BSResource::ID id(BSResource::SkipPrefix(apNameText, "data\\"));
                if (id.uiFile == FullDir_f.uiFile)
                {
                    // the key goes in as a value copy of the directory hash
                    kDirMap.SetAt(+id.uiDir, uiNextIndex);
                }
                else if (id.uiExt == ArchiveExt_f.uiExt)
                {
                    kFileMap.SetAt(id, uiNextIndex);
                }
                else
                {
                    BSResource::Location* ploc = 0;
                    BSResource::GetLocationRoot(ploc, false);
                    if (id.uiExt == ESMExt_f.uiExt)
                        AddESMOp(apNameText, *ploc, uiNextIndex);
                    else
                        AddOp(apNameText, *ploc, uiNextIndex);
                }
                ++uiNextIndex;
            }
        }
    }
}
}   // namespace f4m_140d10100

// @f4 0x140d10380
// BSTEventSource<TESDataHandlerPostBuildFileListEvent>::RegisterSink   bstevent.h:131
namespace f4m_140d10390 {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);

// A BSTArray of pointers: heap block, then the count.
struct SinkArray : BSTArrayHeapAllocator, BSTArrayBase
{
    uint32_t Find(void* item) const
    {
        uint32_t index = 0xFFFFFFFF;
        for (uint32_t i = 0; i < size && index == 0xFFFFFFFF; ++i)
        {
            if (static_cast<void**>(data)[i] == item)
                index = i;
        }
        return index;
    }

    void RemoveAt(uint32_t index)
    {
        uint32_t after = size - index - 1;
        uint32_t count = after < 1 ? after : 1;
        MoveItems(data, index, size - count, count, sizeof(void*));
        --size;
    }
};

// Event source: lock, the sinks, sinks added and removed while an event is being sent, and the "sending" flag.
struct EventSinkLists
{
    BSSpinLock lock;
    SinkArray sinks;
    SinkArray pendingRegisters;
    SinkArray pendingUnregisters;
    uint8_t notifying;
};

// Adds a sink once (to the pending list while an event is being sent) and drops it from the pending removals.
void BSTEventSource_RegisterSink(EventSinkLists* source, void* sink)
{
    if (!sink)
        return;
    BSSpinLock_Lock(&source->lock, 0);
    if (source->notifying > 0)
    {
        SinkArray* list = &source->pendingRegisters;
        if (list->Find(sink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = sink;
            }
        }
    }
    else
    {
        SinkArray* list = &source->sinks;
        if (list->Find(sink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = sink;
            }
        }
    }
    uint32_t index = source->pendingUnregisters.Find(sink);
    if (index != 0xFFFFFFFF)
        source->pendingUnregisters.RemoveAt(index);
    source->lock.Unlock();
}
}   // namespace f4m_140d10390

// @f4 0x140d10530
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,unsigned int,BSTScatterTableDefaultKVStorage,AppResourceCaching::Internal::HPol<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<u   bstscattertable.h:916
namespace f4m_140d10540 {
// Hash table grow: doubles the slot count (8 when empty), makes a new slot
// array, marks every slot empty, then re-inserts each used old slot and frees
// the old array.

extern int DAT_1438cce00;
extern char DAT_1438cc980;

void MemoryManager_UpdateInitState(void* heap, void* initState);
void* MemoryManager_Allocate(void* heap, size_t size, unsigned int alignment, bool aligned);
void MemoryManager_Deallocate(void* heap, void* memory, bool aligned);

struct Entry_FUN_140d10540
{
    unsigned int key;
    unsigned int pad04;
    Entry_FUN_140d10540* next;
};

struct Table_FUN_140d10540
{
    unsigned int pad00;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int freeIndex;
    void* pad10;
    void* sentinel;
    Entry_FUN_140d10540* entries;
};

void BSTScatterTableKernel_SetAt_4(Table_FUN_140d10540* table, Entry_FUN_140d10540* entries, unsigned int hash, Entry_FUN_140d10540* source);

void BSTScatterTableBase_Rehash(Table_FUN_140d10540* table)
{
    unsigned int oldCapacity = table->capacity;
    Entry_FUN_140d10540* oldEntries = table->entries;
    unsigned int newCapacity = oldCapacity ? oldCapacity * 2 : 8;

    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    Entry_FUN_140d10540* entries = (Entry_FUN_140d10540*)MemoryManager_Allocate(&DAT_1438cc980, (size_t)newCapacity * sizeof(Entry_FUN_140d10540), 0, false);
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
        Entry_FUN_140d10540* e = oldEntries;
        while (oldCapacity)
        {
            --oldCapacity;
            if (e->next)
            {
                BSTScatterTableKernel_SetAt_4(table, table->entries, e->key, e);
            }
            ++e;
        }
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, oldEntries, false);
    }
}
}   // namespace f4m_140d10540

// @f4 0x140d10630
// BSTScatterTableBase<BSTScatterTableTraits<BSResource::ID,unsigned int,BSTScatterTableDefaultKVStorage,AppResourceCaching::Internal::HPol<BSResource::ID>,BSTScatterTableHeapAllocator<BSTScatterTableEnt   bstscattertable.h:916
namespace f4m_140d10640 {
// Hash table grow: doubles the slot count (8 when empty), makes a new slot
// array, marks every slot empty, then re-inserts each used old slot and frees
// the old array.

extern int DAT_1438cce00;
extern char DAT_1438cc980;

void MemoryManager_UpdateInitState(void* heap, void* initState);
void* MemoryManager_Allocate(void* heap, size_t size, unsigned int alignment, bool aligned);
void MemoryManager_Deallocate(void* heap, void* memory, bool aligned);

struct Entry_FUN_140d10640
{
    unsigned int key;
    unsigned int pad04;
    void* value[1];
    Entry_FUN_140d10640* next;
};

struct Table_FUN_140d10640
{
    unsigned int pad00;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int freeIndex;
    void* pad10;
    void* sentinel;
    Entry_FUN_140d10640* entries;
};

void BSTScatterTableKernel_SetAt_5(Table_FUN_140d10640* table, Entry_FUN_140d10640* entries, unsigned int hash, Entry_FUN_140d10640* source);

void BSTScatterTableBase_Rehash_2(Table_FUN_140d10640* table)
{
    unsigned int oldCapacity = table->capacity;
    Entry_FUN_140d10640* oldEntries = table->entries;
    unsigned int newCapacity = oldCapacity ? oldCapacity * 2 : 8;

    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    Entry_FUN_140d10640* entries = (Entry_FUN_140d10640*)MemoryManager_Allocate(&DAT_1438cc980, (size_t)newCapacity * sizeof(Entry_FUN_140d10640), 0, false);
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
        Entry_FUN_140d10640* e = oldEntries;
        while (oldCapacity)
        {
            --oldCapacity;
            if (e->next)
            {
                BSTScatterTableKernel_SetAt_5(table, table->entries, e->key, e);
            }
            ++e;
        }
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, oldEntries, false);
    }
}
}   // namespace f4m_140d10640

// @f4 0x140d10730
// BSTScatterTableBase<BSTScatterTableTraits<BSResource::ID,BSResource::ID,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<BSResource::ID>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSResour   bstscattertable.h:916
namespace f4m_140d10740 {
// Hash table grow: doubles the slot count (8 when empty), makes a new slot
// array, marks every slot empty, then re-inserts each used old slot and frees
// the old array.

extern int DAT_1438cce00;
extern char DAT_1438cc980;

void MemoryManager_UpdateInitState(void* heap, void* initState);
void* MemoryManager_Allocate(void* heap, size_t size, unsigned int alignment, bool aligned);
void MemoryManager_Deallocate(void* heap, void* memory, bool aligned);
void BSCRC32_GenerateCRC(unsigned int* hash, const void* data, unsigned int size, unsigned int seed);

struct Entry_FUN_140d10740
{
    unsigned int key[3];
    unsigned int padkey[1];
    Entry_FUN_140d10740* next;
};

struct Table_FUN_140d10740
{
    unsigned int pad00;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int freeIndex;
    void* pad10;
    void* sentinel;
    Entry_FUN_140d10740* entries;
};

void BSTScatterTableKernel_SetAt_6(Table_FUN_140d10740* table, Entry_FUN_140d10740* entries, unsigned int hash, Entry_FUN_140d10740* source);

void BSTScatterTableBase_Rehash_3(Table_FUN_140d10740* table)
{
    unsigned int oldCapacity = table->capacity;
    Entry_FUN_140d10740* oldEntries = table->entries;
    unsigned int newCapacity = oldCapacity ? oldCapacity * 2 : 8;

    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    Entry_FUN_140d10740* entries = (Entry_FUN_140d10740*)MemoryManager_Allocate(&DAT_1438cc980, (size_t)newCapacity * sizeof(Entry_FUN_140d10740), 0, false);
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
        Entry_FUN_140d10740* e = oldEntries;
        while (oldCapacity)
        {
            --oldCapacity;
            if (e->next)
            {
                unsigned int hash;
                BSCRC32_GenerateCRC(&hash, e->key, sizeof(e->key), 0);
                BSTScatterTableKernel_SetAt_6(table, table->entries, hash, e);
            }
            ++e;
        }
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, oldEntries, false);
    }
}
}   // namespace f4m_140d10740

// @f4 0x140d10910
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,unsigned int,BSTScatterTableDefaultKVStorage,AppResourceCaching::Internal::HPol<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry   bstscattertable.h:370
namespace f4m_140d10920 {
struct ScatterEntry_140d10920 {
    uint32_t key;
    uint8_t val[4];
    ScatterEntry_140d10920* next;
};

struct ScatterTable_140d10920;



struct ScatterTable_140d10920 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_140d10920* sentinel;

    __forceinline ScatterEntry_140d10920* GetNewEntry(ScatterEntry_140d10920* entries) {
        ScatterEntry_140d10920* freeEntry = 0;
        if (freeCount) {
            uint32_t mask = capacity - 1;
            do {
                lastFreeIndex = (lastFreeIndex - 1) & mask;
                ScatterEntry_140d10920* cand = &entries[lastFreeIndex];
                if (!cand->next) {
                    freeEntry = cand;
                }
            } while (!freeEntry);
            --freeCount;
        }
        return freeEntry;
    }
    bool SetAt(ScatterEntry_140d10920* entries, uint32_t hash, ScatterEntry_140d10920* srcEntry);
};

// src: PC_PDB_2019 0x140d10920
bool ScatterTable_140d10920::SetAt(ScatterEntry_140d10920* entries, uint32_t hash, ScatterEntry_140d10920* srcEntry) {
    bool result = false;
    if (entries) {
        ScatterEntry_140d10920* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            memcpy_s(entry, sizeof(ScatterEntry_140d10920), srcEntry, sizeof(ScatterEntry_140d10920));
            entry->next = sentinel;
            --freeCount;
            result = true;
        } else {
            ScatterEntry_140d10920* freeEntry = GetNewEntry(entries);
            uint32_t existingHash = entry->key;
            ScatterEntry_140d10920* home = &entries[existingHash & (capacity - 1)];
            if (entry == home) {
                memcpy_s(freeEntry, sizeof(ScatterEntry_140d10920), srcEntry, sizeof(ScatterEntry_140d10920));
                freeEntry->next = entry->next;
                entry->next = freeEntry;
            } else {
                while (home->next != entry) {
                    home = home->next;
                }
                memcpy_s(freeEntry, sizeof(ScatterEntry_140d10920), entry, sizeof(ScatterEntry_140d10920));
                home->next = freeEntry;
                memcpy_s(entry, sizeof(ScatterEntry_140d10920), srcEntry, sizeof(ScatterEntry_140d10920));
                entry->next = sentinel;
            }
            result = true;
        }
    }
    return result;
}
}   // namespace f4m_140d10920

// @f4 0x140d10a90
// BSTScatterTableKernel<BSTScatterTableTraits<BSResource::ID,unsigned int,BSTScatterTableDefaultKVStorage,AppResourceCaching::Internal::HPol<BSResource::ID>,BSTScatterTableHeapAllocator<BSTScatterTableE   bstscattertable.h:370
namespace f4m_140d10aa0 {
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

extern HashEntry* BSTScatterTableKernel_GetNewEntry_3(HashTable* table);

// Inserts an entry into a chained scatter table using the supplied hash.
bool BSTScatterTableKernel_SetAt_5(HashTable* table, HashEntry* entries, uint32_t hash, const HashEntry* entry)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), entry, sizeof(*entry));
            bucket->next = table->chainEnd;
            --table->freeCount;
            inserted = true;
        } else {
            HashEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_3(table);
            HashEntry* home = &entries[size_t(bucket->key) & (table->capacity - 1)];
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
            inserted = true;
        }
    }
    return inserted;
}
}   // namespace f4m_140d10aa0

// @f4 0x140d10be0
// BSTScatterTableKernel<BSTScatterTableTraits<BSResource::ID,BSResource::ID,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<BSResource::ID>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSReso   bstscattertable.h:370
namespace f4m_140d10bf0 {
struct ScatterEntry_140d10bf0 {
    uint8_t payload[0x10];
    ScatterEntry_140d10bf0* next;
};

struct ScatterTable_140d10bf0;
extern ScatterEntry_140d10bf0* BSTScatterTableKernel_GetNewEntry(ScatterTable_140d10bf0* table, ScatterEntry_140d10bf0* entries);
extern void BSCRC32_GenerateCRC(uint32_t* outHash, const void* key, uint32_t keySize, uint32_t seed);

struct ScatterTable_140d10bf0 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_140d10bf0* sentinel;

    // src: reasoned name (insert pre-packed scatter table entry without growing)
    bool InsertEntry(ScatterEntry_140d10bf0* entries, uint32_t hash, const ScatterEntry_140d10bf0* entry);
};

bool ScatterTable_140d10bf0::InsertEntry(ScatterEntry_140d10bf0* entries, uint32_t hash, const ScatterEntry_140d10bf0* entry) {
    bool result = false;
    if (entries) {
        ScatterEntry_140d10bf0* bucket = &entries[hash & (capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(ScatterEntry_140d10bf0), entry, sizeof(ScatterEntry_140d10bf0));
            bucket->next = sentinel;
            --freeCount;
        } else {
            ScatterEntry_140d10bf0* freeSlot = BSTScatterTableKernel_GetNewEntry(this, entries);
            uint32_t existingHash;
            BSCRC32_GenerateCRC(&existingHash, bucket, 0xc, 0);
            ScatterEntry_140d10bf0* home = &entries[existingHash & (capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeSlot, sizeof(ScatterEntry_140d10bf0), entry, sizeof(ScatterEntry_140d10bf0));
                freeSlot->next = bucket->next;
                bucket->next = freeSlot;
            } else {
                while (home->next != bucket) {
                    home = home->next;
                }
                memcpy_s(freeSlot, sizeof(ScatterEntry_140d10bf0), bucket, sizeof(ScatterEntry_140d10bf0));
                home->next = freeSlot;
                memcpy_s(bucket, sizeof(ScatterEntry_140d10bf0), entry, sizeof(ScatterEntry_140d10bf0));
                bucket->next = sentinel;
            }
        }
        result = true;
    }
    return result;
}
}   // namespace f4m_140d10bf0

// @f4 0x140d10d40
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,unsigned int,BSTScatterTableDefaultKVStorage,AppResourceCaching::Internal::HPol<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<u   bstscattertable.h:1077
namespace f4m_140d10d50 {
uint64_t BSTScatterTableKernel_SetAt(uint64_t, uint64_t, uint32_t, uint64_t, uint64_t, uint64_t);
void BSTScatterTableBase_Rehash(uint64_t);

void BSTScatterTableBase_SetAtImpl_4(int64_t argument1,uint32_t *argument2,uint64_t argument3)

{
  uint32_t value1;
  char value2;
  uint8_t auStackX_8 [8];
  
  value1 = *argument2;
  value2 = (char)(BSTScatterTableKernel_SetAt((uint64_t)(argument1),(uint64_t)(*(uint64_t *)(argument1 + 0x20)),(uint32_t)(value1),(uint64_t)(argument2),(uint64_t)(argument3),(uint64_t)(auStackX_8)));
  while (value2 == '\0') {
    BSTScatterTableBase_Rehash((uint64_t)(argument1));
    value2 = (char)(BSTScatterTableKernel_SetAt((uint64_t)(argument1),(uint64_t)(*(uint64_t *)(argument1 + 0x20)),(uint32_t)(value1),(uint64_t)(argument2),(uint64_t)(argument3),(uint64_t)(auStackX_8)));
  }
  return;
}
}   // namespace f4m_140d10d50

// @f4 0x140d10dd0
// BSTScatterTableBase<BSTScatterTableTraits<BSResource::ID,unsigned int,BSTScatterTableDefaultKVStorage,AppResourceCaching::Internal::HPol<BSResource::ID>,BSTScatterTableHeapAllocator<BSTScatterTableEnt   bstscattertable.h:1077
namespace f4m_140d10de0 {
uint64_t BSTScatterTableKernel_SetAt_2(uint64_t, uint64_t, uint32_t, uint64_t, uint64_t, uint64_t);
void BSTScatterTableBase_Rehash_2(uint64_t);

void BSTScatterTableBase_SetAtImpl_5(int64_t argument1,uint32_t *argument2,uint64_t argument3)

{
  uint32_t value1;
  char value2;
  uint8_t auStackX_8 [8];
  
  value1 = *argument2;
  value2 = (char)(BSTScatterTableKernel_SetAt_2((uint64_t)(argument1),(uint64_t)(*(uint64_t *)(argument1 + 0x20)),(uint32_t)(value1),(uint64_t)(argument2),(uint64_t)(argument3),(uint64_t)(auStackX_8)));
  while (value2 == '\0') {
    BSTScatterTableBase_Rehash_2((uint64_t)(argument1));
    value2 = (char)(BSTScatterTableKernel_SetAt_2((uint64_t)(argument1),(uint64_t)(*(uint64_t *)(argument1 + 0x20)),(uint32_t)(value1),(uint64_t)(argument2),(uint64_t)(argument3),(uint64_t)(auStackX_8)));
  }
  return;
}
}   // namespace f4m_140d10de0

// @f4 0x140d10e60
// BSTScatterTableBase<BSTScatterTableTraits<BSResource::ID,BSResource::ID,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<BSResource::ID>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSResour   bstscattertable.h:1077
namespace f4m_140d10e70 {
// Object layout as used here: a pointer at +0x20 is passed on to the helper.
struct Owner {
    uint64_t field_00;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
    void* field_20;
};

extern void BSCRC32_GenerateCRC(uint32_t* result, void* key, uint32_t size, void* extra);
extern void BSTScatterTableBase_Rehash_3(Owner* owner);
extern bool BSTScatterTableKernel_SetAt_3(Owner* owner, void* link, uint32_t checksum, void* key, void* buffer, void* out);

// Retries the keyed lookup until it succeeds, resetting the owner between attempts.
bool BSTScatterTableBase_SetAtImpl_6(Owner* owner, void* key, void* buffer) {
    uint32_t checksum;
    BSCRC32_GenerateCRC(&checksum, key, 12, 0);
    uint32_t value = checksum;
    uint8_t result;
    bool done = BSTScatterTableKernel_SetAt_3(owner, owner->field_20, value, key, buffer, &result);
    while (!done) {
        BSTScatterTableBase_Rehash_3(owner);
        done = BSTScatterTableKernel_SetAt_3(owner, owner->field_20, value, key, buffer, &result);
    }
    return done;
}
}   // namespace f4m_140d10e70

// @f4 0x140d10f60
// AppResourceCaching::`anonymous namespace'::Manager::UnregisterForEvents   appresourcecaching.cpp:240
namespace f4m_140d10f70 {
extern "C" void BSResource_UnregisterNameFoundEventSink(void* self);
extern "C" void BSResource_UnregisterArchiveRegisteredEventSink(void* self);
extern "C" void BSTEventSource_UnregisterSink(void* self, void* arg);
extern "C" void* DAT_1458d32e8;

extern "C" void AppResourceCaching_Manager_UnregisterForEvents(void* self)
{
    void* obj = self;
    BSResource_UnregisterNameFoundEventSink(obj);
    void* arg = nullptr;
    void* p = (obj != nullptr) ? reinterpret_cast<void*>(reinterpret_cast<uint8_t*>(obj) + 8) : nullptr;
    BSResource_UnregisterArchiveRegisteredEventSink(p);
    if (obj != nullptr) {
        arg = reinterpret_cast<uint8_t*>(obj) + 0x10;
    }
    BSTEventSource_UnregisterSink(DAT_1458d32e8, arg);
}
}   // namespace f4m_140d10f70

// @f4 0x140d10fb0
// BSTEventSource<TESDataHandlerPostBuildFileListEvent>::UnregisterSink   bstevent.h:166
namespace f4m_140d10fc0 {
extern "C" {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void BSTArray_RemoveFast(void* array, uint32_t index, uint32_t count);
}

static inline void LockSpinLock(BSSpinLock& lock, const char* name = nullptr) {
    BSSpinLock_Lock(&lock, name);
}

static inline void UnlockSpinLock(BSSpinLock& lock) {
    lock.Unlock();
}

template <class T>
class BSTArray : public BSTArrayHeapAllocator {
public:
    BSTArrayBase base;

    static const uint32_t kInvalidIndex = 0xFFFFFFFFu;

    T* Data() const {
        return static_cast<T*>(data);
    }

    uint32_t Find(const T& value) const {
        uint32_t found = kInvalidIndex;
        uint32_t count = base.size;
        for (uint32_t i = 0; i < count && found == kInvalidIndex; ++i) {
            if (Data()[i] == value) {
                found = i;
            }
        }
        return found;
    }

    void Push(const T& value) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        uint32_t idx = base.AddUninitialized(functor, capacity, sizeof(T));
        if (idx != kInvalidIndex) {
            T* slot = Data() + idx;
            if (slot != nullptr) {
                ::new (slot) T(value);
            }
        }
    }

    void RemoveFast(uint32_t index, uint32_t removeCount = 1) {
        uint32_t count = base.size;
        uint32_t tailCount = count - index - removeCount;
        uint32_t moveCount = removeCount;
        if (tailCount < moveCount) {
            moveCount = tailCount;
        }
        base.MoveItems(data, index, count - moveCount, moveCount, sizeof(T));
        base.size -= removeCount;
    }
};

struct BSTEventSink;

// BSTEventSource<T>  // src: modding community
class BSTEventSource {
public:
    BSSpinLock              lock;
    BSTArray<BSTEventSink*> sinks;
    BSTArray<BSTEventSink*> pendingRegisters;
    BSTArray<BSTEventSink*> pendingUnregisters;
    uint8_t                 notifying;

    // BSTEventSource<T>::UnregisterSink instantiation; exact owner unverified
    void BSTEventSource_UnregisterSink(BSTEventSink* sink);
};

void BSTEventSource::BSTEventSource_UnregisterSink(BSTEventSink* sink) {
    if (!sink) {
        return;
    }

    LockSpinLock(lock);

    if (notifying > 0) {
        if (pendingUnregisters.Find(sink) == BSTArray<BSTEventSink*>::kInvalidIndex) {
            pendingUnregisters.Push(sink);
        }
    } else {
        uint32_t sinkIdx = sinks.Find(sink);
        if (sinkIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
            BSTArray_RemoveFast(&sinks, sinkIdx, 1);
        }
    }

    uint32_t regIdx = pendingRegisters.Find(sink);
    if (regIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pendingRegisters.RemoveFast(regIdx);
    }

    UnlockSpinLock(lock);
}
}   // namespace f4m_140d10fc0

// @f4 0x140d11150
// AppResourceCaching::`anonymous namespace'::Manager::UpcasePath   appresourcecaching.cpp:169
namespace f4m_140d11160 {
extern unsigned char imp_toupper[];
unsigned char BSResource_QPathSeparator(int);

inline void Help_1(__int64 v1007, unsigned int v1009)
{
    ;
    *(unsigned char*)((char*)(v1007)) = (unsigned char)((unsigned char)(v1009));
}

static inline void Help_2(unsigned char& v1015, unsigned int v1009)
{
    v1015 = (unsigned char)((unsigned char (*)(int))((__int64)((*(__int64*)imp_toupper))))((int)((int)(v1009)));
}

static __forceinline void Help_3(unsigned int& v1009, __int64& v1005)
{
    v1009 = (unsigned int)(*(signed char*)((char*)(v1005)));
}

__int64 AppResourceCaching_Manager_UpcasePath(__int64 a0, __int64 a1, __int64 a2)
{
    __int64 v1005;
    __int64 v1006;
    __int64 v1007;
    unsigned char v1008;
    
    
    unsigned char v1015;
    unsigned char v1028;
    __int64 v1039;
    unsigned int v1010;
    v1006 = (__int64)((__int64)(a1));
    v1005 = (__int64)((__int64)(a2));
    v1007 = (__int64)((__int64)(a1));
    
    v1008 = (unsigned char)((unsigned char)1);
    unsigned int v1009;
    do {
        {
            unsigned int& v1009_in1 = v1009;
            __int64& v1005_in1 = v1005;
            v1009_in1 = (unsigned int)(*(signed char*)((char*)(v1005_in1)));
        }
        v1005 = (__int64)(v1005 + (__int64)1);
        if (v1009 != (unsigned int)0) {
            if (v1009 != (unsigned int)47) {
                if (v1009 != (unsigned int)92) {
                    v1010 = (unsigned int)(v1009 + (int)(-97));
                    if (v1010 > (unsigned int)25) goto L140d111b3;
                    Help_2(v1015, v1009);
                    *(unsigned char*)((char*)(v1007)) = (unsigned char)(v1015);
                    goto L140d111b5;
                }
            }
            v1028 = (unsigned char)BSResource_QPathSeparator((int)((int)(v1009)));
            *(unsigned char*)((char*)(v1007)) = (unsigned char)(v1028);
            goto L140d111b5;
        }
        v1008 = (unsigned char)((unsigned char)0);
        L140d111b3:Help_1(v1007, v1009);
        L140d111b5:;
        v1007 = (__int64)(v1007 + (__int64)1);
    } while (v1008 != (unsigned char)0);
    v1039 = (__int64)(v1006);
    return (__int64)(v1039);
}
}   // namespace f4m_140d11160

// @f4 0x142a9e0a0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_142a9e0b0 {
void destroy_MaxKeyValue();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue()
{
    atexit_f(destroy_MaxKeyValue);
}
}   // namespace f4m_142a9e0b0

// @f4 0x142a9e0b0
// AppResourceCaching::`anonymous namespace'::`dynamic initializer for 'ArchiveExt''   appresourcecaching.cpp:79
namespace f4m_142a9e0c0 {
extern unsigned char ArchiveExt_f[];
void BSResource_ID_ctor(void*, const char*);

void AppResourceCaching_init_ArchiveExt()
{
    BSResource_ID_ctor(ArchiveExt_f, ".bsa");
}
}   // namespace f4m_142a9e0c0

// @f4 0x142a9e0d0
// AppResourceCaching::`anonymous namespace'::`dynamic initializer for 'ESMExt''   appresourcecaching.cpp:80
namespace f4m_142a9e0e0 {
extern unsigned char ESMExt_f[];
void BSResource_ID_ctor(void*, const char*);

void AppResourceCaching_init_ESMExt()
{
    BSResource_ID_ctor(ESMExt_f, ".esm");
}
}   // namespace f4m_142a9e0e0

// @f4 0x142a9e0f0
// AppResourceCaching::`anonymous namespace'::`dynamic initializer for 'FullDir''   appresourcecaching.cpp:78
namespace f4m_142a9e100 {
extern unsigned char FullDir_f[];
void BSResource_ID_ctor(void*, const char*);

void AppResourceCaching_init_FullDir()
{
    BSResource_ID_ctor(FullDir_f, "*");
}
}   // namespace f4m_142a9e100

// @f4 0x142bd8c30
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142bd8c40 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue()
{
}
}   // namespace f4m_142bd8c40
