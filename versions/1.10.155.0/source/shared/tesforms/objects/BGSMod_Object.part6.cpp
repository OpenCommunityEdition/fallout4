#include "f4_common.h"
#include <stdint.h>
#include "BaseFormComponent.h"
#include "TESForm.h"
#include "IKeywordFormBase.h"
#include "NiPoint3.h"
#include "NiRefObject.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "BSFixedString.h"
#include <string.h>
#include "BSScrapArray.h"
#include "Setting.h"
#include "NiExtraData.h"
#include <new>
#include <typeinfo>
#include <intrin.h>

// @f4 0x1402f43f0
// BSCRC32::CRC<BGSMod::Attachment::Mod const *>   bscrc32.h:107
namespace f4m_1402f4400 {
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
}   // namespace f4m_1402f4400

// @f4 0x1402f4410
// BSCRC32::CRC<BGSMod::Attachment::Mod const *>   bscrc32.h:96
namespace f4m_1402f4420 {
void BSCRC32_GenerateCRC(uint32_t*,const void*,uint32_t);

// Scales the value the source points at and returns the result.
uint32_t BSCRC32_CRC_2(uint64_t* source, uint32_t scale, uint32_t count)
{
    uint32_t value;
    BSCRC32_GenerateCRC(&value, (const void*)(*source), scale);
    return value;
}
}   // namespace f4m_1402f4420

// @f4 0x1402f4d90
// BSTScatterTableKernel<BSTScatterTableTraits<BGSMod::Attachment::Mod const *,BGSTypedKeywordValueArray<5> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSMod::Attachment::Mod cons   bstscattertable.h:342
namespace f4m_1402f4da0 {
struct BucketNode {
    unsigned long long key;                   // +0x00
    unsigned long long value;                 // +0x08
    BucketNode* next;                         // +0x10
};

struct HashMapCtl {
    unsigned int f0;                          // +0x00
    unsigned int bucketCount;                 // +0x04
    unsigned int pad0;                        // +0x08
    unsigned int pad1;                        // +0x0c
    BucketNode* end;                          // +0x10
};

bool BSTScatterTableKernel_GetAt(HashMapCtl* map, BucketNode** table, unsigned int want,
                   const unsigned long long* keyp, unsigned long long* outValue)
{
    BucketNode* hit = NULL;
    if (table != NULL) {
        unsigned int m = map->bucketCount - 1;
        unsigned long long idx = (unsigned long long)(m & want);
        BucketNode* nd = (BucketNode*)((unsigned char*)table + idx * 3ULL * 8ULL);
        if (nd != NULL && nd->next != NULL) {
            unsigned long long key = *keyp;
            do {
                if (nd->key == key) {
                    hit = nd;
                    break;
                }
                nd = nd->next;
            } while (nd != NULL && nd != map->end);
        }
    }
    bool found = (hit != NULL);
    if (found) {
        *outValue = hit->value;
    }
    return found;
}
}   // namespace f4m_1402f4da0

// @f4 0x1402f4e00
// BSTScatterTableKernel<BSTScatterTableTraits<BGSMod::Attachment::Mod const *,TESObjectMISC *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSMod::Attachment::Mod const *>,BSTScatter   bstscattertable.h:342
namespace f4m_1402f4e10 {
struct BucketNode {
    unsigned long long key;                   // +0x00
    unsigned long long value;                 // +0x08
    BucketNode* next;                         // +0x10
};

struct HashMapCtl {
    unsigned int f0;                          // +0x00
    unsigned int bucketCount;                 // +0x04
    unsigned int pad0;                        // +0x08
    unsigned int pad1;                        // +0x0c
    BucketNode* end;                          // +0x10
};

bool BSTScatterTableKernel_GetAt_2(HashMapCtl* map, BucketNode** table, unsigned int want,
                   const unsigned long long* keyp, unsigned long long* outValue)
{
    BucketNode* hit = NULL;
    if (table != NULL) {
        unsigned int m = map->bucketCount - 1;
        unsigned long long idx = (unsigned long long)(m & want);
        BucketNode* nd = (BucketNode*)((unsigned char*)table + idx * 3ULL * 8ULL);
        if (nd != NULL && nd->next != NULL) {
            unsigned long long key = *keyp;
            do {
                if (nd->key == key) {
                    hit = nd;
                    break;
                }
                nd = nd->next;
            } while (nd != NULL && nd != map->end);
        }
    }
    bool found = (hit != NULL);
    if (found) {
        *outValue = hit->value;
    }
    return found;
}
}   // namespace f4m_1402f4e10

// @f4 0x1402f4e70
// BSTScatterTableBase<BSTScatterTableTraits<BGSMod::Attachment::Mod const *,BGSTypedKeywordValueArray<5> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSMod::Attachment::Mod const    bstscattertable.h:962
#pragma push_macro("SCATTER_TABLE_COUNTS_DECLARED")
namespace f4m_1402f4e80 {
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
}   // namespace f4m_1402f4e80
#pragma pop_macro("SCATTER_TABLE_COUNTS_DECLARED")

// @f4 0x1402f4f30
// BSTScatterTableBase<BSTScatterTableTraits<BGSMod::Attachment::Mod const *,TESObjectMISC *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSMod::Attachment::Mod const *>,BSTScatterTa   bstscattertable.h:962
namespace f4m_1402f4f40 {
// Forward declarations for callees // src: PDB 1.10.155
struct MemoryManagerBuffer; // src: PDB 1.10.155
void __fastcall MemoryManager_UpdateInitState(char *buffer, unsigned int *uiinitFence); // MemoryManager::UpdateInitState // src: PDB 1.10.155
void __fastcall MemoryManager_Deallocate(MemoryManagerBuffer *buffer, void *ptr, bool param3); // MemoryManager::Deallocate // src: PDB 1.10.155

// Globals // src: PDB 1.10.155
extern unsigned int DAT_1438cce00; // MemoryManager::Instance::`2'::uiinitFence
extern char DAT_1438cc980; // MemoryManager::Instance::`2'::cbuffer (start)

// Scatter table entry type // src: PDB 1.10.155
struct BSTScatterTableEntry_Mod_MISC // src: PDB 1.10.155
{
    const void *Key;       // +0: BGSMod::Attachment::Mod const *
    void *Value;           // +8: TESObjectMISC *
    BSTScatterTableEntry_Mod_MISC *pNext; // +0x10
};

// The scatter table base // src: PDB 1.10.155
struct BSTScatterTableBase_Mod_MISC // src: PDB 1.10.155
{
    char pad_0;            // +0 (gap0 from PDB)
    unsigned int uiSize;    // +4
    unsigned int uiFree;    // +8
    unsigned int uiLastFree; // +0xC
    char pad_10[0x10];
    BSTScatterTableEntry_Mod_MISC *pTable; // +0x20
};

typedef void (__fastcall *FunctorType)(const void **key, void **value);

void __fastcall BSTScatterTableBase_KillTable_2(
    BSTScatterTableBase_Mod_MISC *table,
    FunctorType functor,
    bool abFreeMemory)
{
    BSTScatterTableEntry_Mod_MISC *pTable = table->pTable;
    if (pTable != nullptr)
    {
        unsigned int i = table->uiSize;
        for (; i != 0; ++pTable)
        {
            --i;
            if (pTable->pNext != nullptr)
            {
                functor(&pTable->Key, &pTable->Value);
                pTable->pNext = nullptr;
            }
        }
        if (abFreeMemory)
        {
            pTable = table->pTable;
            if (DAT_1438cce00 != 2)
            {
                MemoryManager_UpdateInitState(
                    (char *)&DAT_1438cc980,
                    &DAT_1438cce00);
            }
            MemoryManager_Deallocate((MemoryManagerBuffer *)&DAT_1438cc980, pTable, false);
            table->uiSize = 0;
            table->pTable = nullptr;
        }
    }
    else
    {
        table->uiSize = 0;
    }
    unsigned int uiSize = table->uiSize;
    table->uiFree = uiSize;
    table->uiLastFree = uiSize;
}
}   // namespace f4m_1402f4f40

// @f4 0x1402f5830
// ConcreteFormFactory<BGSMod::Attachment::Mod,144>::ConcreteFormFactory<BGSMod::Attachment::Mod,144>   tesform.h:206
namespace f4m_1402f5840 {
uint64_t IFormFactory_RegisterFormFactory(uint8_t, uint64_t);

extern unsigned char DAT_142c71ca8[];

uint64_t ConcreteFormFactory_ctor(uint64_t arg1, uint64_t arg2)
{
    *reinterpret_cast<uint64_t*>(arg1 + 0x8) = arg2;
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142c71ca8);
    IFormFactory_RegisterFormFactory(0x90, arg1);
    return arg1;
}
}   // namespace f4m_1402f5840

// @f4 0x1402f5860
// ConcreteObjectFormFactory<BGSMod::Attachment::Mod,144,110,1>::ConcreteObjectFormFactory<BGSMod::Attachment::Mod,144,110,1>   tesform.h:231
namespace f4m_1402f5870 {
uint64_t IFormFactory_RegisterFormFactory(uint8_t, uint64_t);

extern unsigned char DAT_142c71ca8[];
extern unsigned char DAT_142c71cf8[];

uint64_t ConcreteObjectFormFactory_ctor(uint64_t arg1, uint64_t arg2)
{
    *reinterpret_cast<uint64_t*>(arg1 + 0x8) = arg2;
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142c71ca8);
    IFormFactory_RegisterFormFactory(0x90, arg1);
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142c71cf8);
    return arg1;
}
}   // namespace f4m_1402f5870

// @f4 0x1402f5a00
// BSTScatterTableBase<BSTScatterTableTraits<BGSMod::Attachment::Mod const *,BGSTypedKeywordValueArray<5> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSMod::Attachment::Mod const    bstscattertable.h:1024
namespace f4m_1402f5a10 {
struct Entry
{
    void* key;
    void* value;
    Entry* next;
};

struct TableSize
{
    uint32_t capacity;
    uint32_t freeCount;
};

struct ScatterTable
{
    uint32_t allocatorFlags;
    TableSize size;
    uint32_t nextFree;
    Entry* chainEnd;
    void* allocator;
    Entry* entries;
};

struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void BSTScatterTableKernel_NoOpFunctor(void** key, void** value);
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* allocation, bool aligned);

inline void FreeEntries(Entry* entries)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    MemoryManager_Deallocate(&DAT_1438cc980, entries, false);
}

void BSTScatterTableBase_dtor(ScatterTable* table)
{
    Entry* entry = table->entries;
    const uint64_t emptySize = 0;
    if (entry)
    {
        uint32_t remaining = table->size.capacity;
        while (remaining)
        {
            --remaining;
            if (entry->next)
            {
                BSTScatterTableKernel_NoOpFunctor(&entry->key, &entry->value);
                entry->next = 0;
            }
            ++entry;
        }
        FreeEntries(table->entries);
        memcpy(&table->size, &emptySize, sizeof(table->size));
        table->entries = 0;
        table->nextFree = 0;
    }
    else
    {
        memcpy(&table->size, &emptySize, sizeof(table->size));
        table->nextFree = 0;
    }
}
}   // namespace f4m_1402f5a10

// @f4 0x1402f5ac0
// BSTScatterTableBase<BSTScatterTableTraits<BGSMod::Attachment::Mod const *,TESObjectMISC *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSMod::Attachment::Mod const *>,BSTScatterTa   bstscattertable.h:1024
namespace f4m_1402f5ad0 {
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
}   // namespace f4m_1402f5ad0

// @f4 0x1402f5bf0
// ConcreteFormFactory<BGSMod::Attachment::Mod,144>::~ConcreteFormFactory<BGSMod::Attachment::Mod,144>   tesform.h:207
namespace f4m_1402f5c00 {
// Vtable of ConcreteFormFactory<BGSMod::Attachment::Mod, 144>.
extern "C" const unsigned char DAT_142c71ca8[];

// IFormFactory::UnregisterFormFactory  // src: PDB 1.10.155
extern "C" void IFormFactory_UnregisterFormFactory(unsigned char formID);

// IFormFactory::~IFormFactory  // src: PDB 1.10.155
extern "C" void IFormFactory_dtor(void* factory);

// ConcreteFormFactory<BGSMod::Attachment::Mod, 144>::~ConcreteFormFactory
// src: PDB 1.10.155
extern "C" void ConcreteFormFactory_BGSMod_Attachment_Mod_144_dtor(void* factory)
{
	*(const unsigned char**)factory = DAT_142c71ca8;
	IFormFactory_UnregisterFormFactory(0x90);
	IFormFactory_dtor(factory);
}
}   // namespace f4m_1402f5c00

// @f4 0x1402f5c20
// ConcreteObjectFormFactory<BGSMod::Attachment::Mod,144,110,1>::~ConcreteObjectFormFactory<BGSMod::Attachment::Mod,144,110,1>
namespace f4m_1402f5c30 {
uint64_t IFormFactory_UnregisterFormFactory(uint8_t);
uint64_t IFormFactory_dtor(uint64_t);

extern unsigned char DAT_142c71ca8[];

uint64_t ConcreteObjectFormFactory_dtor(uint64_t arg1)
{
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142c71ca8);
    IFormFactory_UnregisterFormFactory(0x90);
    return IFormFactory_dtor(arg1);
}
}   // namespace f4m_1402f5c30

// @f4 0x1402f5d60
// BSTScatterTableEntry<BGSMod::Attachment::Mod const *,BGSTypedKeywordValueArray<5> *,BSTScatterTableDefaultKVStorage>::`scalar deleting destructor'
namespace f4m_1402f5d70 {
// MemoryManager: the game's heap.
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(char* object, uint32_t* state);
    // MemoryManager::Deallocate  // src: modding community (Buffout 4 PDB)
    void MemoryManager_Deallocate(void* block, bool aligned);
};

extern MemoryManager g_1438cc980;  // the MemoryManager singleton
extern uint32_t g_1438cce00;       // its init state (2 when ready)

inline MemoryManager& GetMemoryManager()
{
    if (g_1438cce00 != 2) {
        MemoryManager::MemoryManager_UpdateInitState(reinterpret_cast<char*>(&g_1438cc980), &g_1438cce00);
    }
    return g_1438cc980;
}

// BSTScatterTableEntry<BGSMod::Attachment::Mod*, BGSTypedKeywordValueArray<5>*>: one slot of the hash table.
struct BGSMod_Attachment_ModBGSTypedKeywordValueArray5Entry {
    void* key;
    void* value;
    BGSMod_Attachment_ModBGSTypedKeywordValueArray5Entry* next;

    // BSTScatterTableEntry::`scalar deleting destructor'  // src: modding community (Buffout 4 PDB)
    BGSMod_Attachment_ModBGSTypedKeywordValueArray5Entry* BSTScatterTableEntry_scalar_deleting_destructor(uint32_t flags);
};

// Destroys the entry (it only clears its link) and frees it when bit 0 of flags is set.
BGSMod_Attachment_ModBGSTypedKeywordValueArray5Entry* BGSMod_Attachment_ModBGSTypedKeywordValueArray5Entry::BSTScatterTableEntry_scalar_deleting_destructor(uint32_t flags)
{
    next = nullptr;
    if (flags & 1) {
        GetMemoryManager().MemoryManager_Deallocate(this, false);
    }
    return this;
}
}   // namespace f4m_1402f5d70

// @f4 0x1402f5db0
// BSTScatterTableEntry<BGSMod::Attachment::Mod const *,TESObjectMISC *,BSTScatterTableDefaultKVStorage>::`scalar deleting destructor'
namespace f4m_1402f5dc0 {
struct MemoryManager;
class AttachmentMod;
class TESObjectMISC;

struct AttachmentModEntry
{
    AttachmentMod* key;
    TESObjectMISC* value;
    AttachmentModEntry* next;

    AttachmentModEntry* BSTScatterTableEntry_scalar_deleting_destructor_2(uint32_t deletionFlags);
};

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

AttachmentModEntry* AttachmentModEntry::BSTScatterTableEntry_scalar_deleting_destructor_2(uint32_t deletionFlags)
{
    next = nullptr;
    const uint32_t freeStorage = 1;
    if (deletionFlags & freeStorage)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_1402f5dc0

// @f4 0x1402f5e00
// ConcreteFormFactory<BGSMod::Attachment::Mod,144>::`scalar deleting destructor'
namespace f4m_1402f5e10 {
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

// The form factory for BGSMod::Attachment::Mod (form type 0x90).
struct BGSModAttachmentModFormFactory {
    const void* vtable;
};

extern const void* const DAT_142c71ca8; // ConcreteFormFactory<BGSMod::Attachment::Mod, 144> vtable
void IFormFactory_UnregisterFormFactory(uint8_t formType);
void IFormFactory_dtor(BGSModAttachmentModFormFactory* factory);

// src: RTTI ConcreteFormFactory<BGSMod::Attachment::Mod,144> (scalar deleting destructor)
BGSModAttachmentModFormFactory* BGSModAttachmentModFormFactory_DeletingDestructor(BGSModAttachmentModFormFactory* factory, unsigned int flags)
{
    factory->vtable = &DAT_142c71ca8;
    IFormFactory_UnregisterFormFactory(0x90);
    IFormFactory_dtor(factory);
    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(DAT_1438cc980, factory, 0);
    }
    return factory;
}
}   // namespace f4m_1402f5e10

// @f4 0x1402f5e70
// ConcreteObjectFormFactory<BGSMod::Attachment::Mod,144,110,1>::`scalar deleting destructor'
namespace f4m_1402f5e80 {
// Forward declarations for callees
extern void IFormFactory_UnregisterFormFactory(unsigned char formType);  // IFormFactory::UnregisterFormFactory
extern void IFormFactory_dtor(void *thisPtr);  // IFormFactory::~IFormFactory

extern void MemoryManager_UpdateInitState(void *cbuffer, void *initFence);  // MemoryManager::UpdateInitState
extern void MemoryManager_Deallocate(void *cbuffer, void *ptr, int zero);  // MemoryManager::Deallocate

extern void *DAT_142c71ca8;  // ConcreteFormFactory vtable
extern void *DAT_1438cc980;  // MemoryManager cbuffer
extern unsigned int DAT_1438cce00;  // MemoryManager initFence

// Scalar deleting destructor for ConcreteObjectFormFactory<BGSMod::Attachment::Mod,144,110,1>
// src: PDB 1.10.155
void *ConcreteObjectFormFactory_scalar_deleting_destructor(void *thisPtr, int shouldDeallocate)
{
    *reinterpret_cast<void **>(thisPtr) = &DAT_142c71ca8;

    // Unregister the form factory
    IFormFactory_UnregisterFormFactory(0x90);

    // Call base destructor
    IFormFactory_dtor(thisPtr);

    if (shouldDeallocate & 1)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, thisPtr, 0);
    }

    return thisPtr;
}
}   // namespace f4m_1402f5e80

// @f4 0x1402f5f40
// BSTArray<BGSMod::Attachment::Mod *,BSScrapArrayAllocator>::Add   bstarray.inl:584
namespace f4m_1402f5f50 {
struct ScrapArray {
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
};

// Appends a pointer-sized element to a scrap-allocated array and returns its index.
uint32_t BSTArray_Add(ScrapArray* array, void** element)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xFFFFFFFF) {
        void** slot = &static_cast<void**>(array->allocator.data)[index];
        if (slot) {
            *slot = *element;
        }
    }
    return index;
}
}   // namespace f4m_1402f5f50

// @f4 0x1402f6000
// BSTArray<BGSMod::Attachment::Mod *,BSScrapArrayAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_1402f6010 {
// The allocator a scratch array takes its blocks from: block, count and capacity, then two more words.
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
}   // namespace f4m_1402f6010

// @f4 0x1402f6040
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSMod::Attachment::Mod const *,BGSTypedKeywordValueArray<5> *,BSTScatterTableDefaultKVStorage> >::Allocate   bstscattertable.h:1665
namespace f4m_1402f6050 {
// MemoryManager: the game's heap.
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(char* object, uint32_t* state);
    // MemoryManager::Allocate  // src: modding community (Buffout 4 PDB)
    void* MemoryManager_Allocate(size_t size, uint32_t alignment, bool aligned);
};

extern MemoryManager g_1438cc980;  // the MemoryManager singleton
extern uint32_t g_1438cce00;       // its init state (2 when ready)

inline MemoryManager& GetMemoryManager()
{
    if (g_1438cce00 != 2) {
        MemoryManager::MemoryManager_UpdateInitState(reinterpret_cast<char*>(&g_1438cc980), &g_1438cce00);
    }
    return g_1438cc980;
}

// BSTScatterTableEntry<BGSMod::Attachment::Mod*, BGSTypedKeywordValueArray<5>*>: one slot of the hash table.
struct BGSMod_Attachment_ModBGSTypedKeywordValueArray5Entry {
    void* key;
    void* value;
    BGSMod_Attachment_ModBGSTypedKeywordValueArray5Entry* next;
};

// BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSMod::Attachment::Mod*, BGSTypedKeywordValueArray<5>*>>
struct BGSMod_Attachment_ModBGSTypedKeywordValueArray5EntryAllocator {
    // BSTScatterTableHeapAllocator::Allocate  // src: modding community (Buffout 4 PDB)
    void* BSTScatterTableHeapAllocator_Allocate(uint32_t count);
};

// Allocates the entry block for count entries.
void* BGSMod_Attachment_ModBGSTypedKeywordValueArray5EntryAllocator::BSTScatterTableHeapAllocator_Allocate(uint32_t count)
{
    return GetMemoryManager().MemoryManager_Allocate(count * sizeof(BGSMod_Attachment_ModBGSTypedKeywordValueArray5Entry), 0, false);
}
}   // namespace f4m_1402f6050

// @f4 0x1402f6090
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSMod::Attachment::Mod const *,TESObjectMISC *,BSTScatterTableDefaultKVStorage> >::Allocate   bstscattertable.h:1665
namespace f4m_1402f60a0 {
// MemoryManager: the game's heap.
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(char* object, uint32_t* state);
    // MemoryManager::Allocate  // src: modding community (Buffout 4 PDB)
    void* MemoryManager_Allocate(size_t size, uint32_t alignment, bool aligned);
};

extern MemoryManager g_1438cc980;  // the MemoryManager singleton
extern uint32_t g_1438cce00;       // its init state (2 when ready)

inline MemoryManager& GetMemoryManager()
{
    if (g_1438cce00 != 2) {
        MemoryManager::MemoryManager_UpdateInitState(reinterpret_cast<char*>(&g_1438cc980), &g_1438cce00);
    }
    return g_1438cc980;
}

// BSTScatterTableEntry<BGSMod::Attachment::Mod*, TESObjectMISC*>: one slot of the hash table.
struct BGSMod_Attachment_ModTESObjectMISCEntry {
    void* key;
    void* value;
    BGSMod_Attachment_ModTESObjectMISCEntry* next;
};

// BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSMod::Attachment::Mod*, TESObjectMISC*>>
struct BGSMod_Attachment_ModTESObjectMISCEntryAllocator {
    // BSTScatterTableHeapAllocator::Allocate  // src: modding community (Buffout 4 PDB)
    void* BSTScatterTableHeapAllocator_Allocate_2(uint32_t count);
};

// Allocates the entry block for count entries.
void* BGSMod_Attachment_ModTESObjectMISCEntryAllocator::BSTScatterTableHeapAllocator_Allocate_2(uint32_t count)
{
    return GetMemoryManager().MemoryManager_Allocate(count * sizeof(BGSMod_Attachment_ModTESObjectMISCEntry), 0, false);
}
}   // namespace f4m_1402f60a0

// @f4 0x1402f6250
// ConcreteFormFactory<BGSMod::Attachment::Mod,144>::Create   tesform.h:210
namespace f4m_1402f6260 {
class MemoryManager;
namespace BGSMod {
namespace Attachment {
class Mod;
}
}
enum class ENUM_FORM_ID : int;

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t size, unsigned alignment, bool alignmentRequired);
extern BGSMod::Attachment::Mod* Attachment_Mod_ctor_2(void* storage);

template <class Form, ENUM_FORM_ID FormID>
class ConcreteFormFactory;

template <>
class ConcreteFormFactory<BGSMod::Attachment::Mod, static_cast<ENUM_FORM_ID>(144)> {
public:
    virtual ~ConcreteFormFactory();
    virtual BGSMod::Attachment::Mod* DoCreate();
};

// src: RTTI identifies the factory specialization. The modding community names slot 1 DoCreate.
BGSMod::Attachment::Mod* ConcreteFormFactory<BGSMod::Attachment::Mod, static_cast<ENUM_FORM_ID>(144)>::DoCreate()
{
    const int initialized = 2;
    if (DAT_1438cce00 != initialized) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }

    const size_t objectSize = 0xc8;
    void* storage = MemoryManager_Allocate(&DAT_1438cc980, objectSize, 0, false);
    if (storage) {
        return Attachment_Mod_ctor_2(storage);
    }
    return nullptr;
}
}   // namespace f4m_1402f6260

// @f4 0x1402f62a0
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSMod::Attachment::Mod const *,BGSTypedKeywordValueArray<5> *,BSTScatterTableDefaultKVStorage> >::Deallocate   bstscattertable.h:1666
namespace f4m_1402f62b0 {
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
}   // namespace f4m_1402f62b0

// @f4 0x1402f62e0
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSMod::Attachment::Mod const *,TESObjectMISC *,BSTScatterTableDefaultKVStorage> >::Deallocate   bstscattertable.h:1666
namespace f4m_1402f62f0 {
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
}   // namespace f4m_1402f62f0

// @f4 0x1402f6420
// BSTScatterTableKernel<BSTScatterTableTraits<BGSMod::Attachment::Mod const *,BGSTypedKeywordValueArray<5> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSMod::Attachment::Mod cons   bstscattertable.h:301
namespace f4m_1402f6430 {
struct HashNode
{
    void* key;
    uint8_t unknown008[8];
    HashNode* next;
};

struct HashTable
{
    uint8_t unknown000[4];
    uint32_t capacity;
    uint8_t unknown008[8];
    HashNode* sentinel;
};

struct KeyReference
{
    void* pointer;
};

HashNode* BSTScatterTableKernel_GetAt_3(HashTable* table, HashNode* buckets, uint32_t hash, KeyReference* key)
{
    HashNode* found = NULL;
    if (buckets != NULL)
    {
        uint32_t bucket = (table->capacity - 1) & hash;
        HashNode* node = &buckets[bucket];
        if (node != NULL && node->next != NULL)
        {
            void* target = key->pointer;
            do
            {
                if (node->key == target)
                {
                    found = node;
                    break;
                }
                node = node->next;
            } while (node != NULL && node != table->sentinel);
        }
    }
    return found;
}
}   // namespace f4m_1402f6430

// @f4 0x1402f6480
// BSTScatterTableKernel<BSTScatterTableTraits<BGSMod::Attachment::Mod const *,TESObjectMISC *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSMod::Attachment::Mod const *>,BSTScatter   bstscattertable.h:301
namespace f4m_1402f6490 {
struct HashNode
{
    void* key;
    uint8_t unknown008[8];
    HashNode* next;
};

struct HashTable
{
    uint8_t unknown000[4];
    uint32_t capacity;
    uint8_t unknown008[8];
    HashNode* sentinel;
};

struct KeyReference
{
    void* pointer;
};

HashNode* BSTScatterTableKernel_GetAt_4(HashTable* table, HashNode* buckets, uint32_t hash, KeyReference* key)
{
    HashNode* found = NULL;
    if (buckets != NULL)
    {
        uint32_t bucket = (table->capacity - 1) & hash;
        HashNode* node = &buckets[bucket];
        if (node != NULL && node->next != NULL)
        {
            void* target = key->pointer;
            do
            {
                if (node->key == target)
                {
                    found = node;
                    break;
                }
                node = node->next;
            } while (node != NULL && node != table->sentinel);
        }
    }
    return found;
}
}   // namespace f4m_1402f6490

// @f4 0x1402f64e0
// BSTScatterTableBase<BSTScatterTableTraits<BGSMod::Attachment::Mod const *,BGSTypedKeywordValueArray<5> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSMod::Attachment::Mod const    bstscattertable.h:1133
namespace f4m_1402f64f0 {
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
}   // namespace f4m_1402f64f0

// @f4 0x1402f6580
// BSTScatterTableBase<BSTScatterTableTraits<BGSMod::Attachment::Mod const *,TESObjectMISC *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSMod::Attachment::Mod const *>,BSTScatterTa   bstscattertable.h:1133
namespace f4m_1402f6590 {
void BSCRC32_GenerateCRC(uint32_t* result, uint64_t key, uint32_t seed);

struct HashEntry_1402f6590
{
    uint64_t key;
    uint64_t value;
    HashEntry_1402f6590* next;
};

struct HashMap_1402f6590
{
    uint32_t unk00;
    uint32_t capacity;
    uint32_t unk08;
    uint32_t unk0C;
    HashEntry_1402f6590* sentinel;
    uint64_t unk18;
    HashEntry_1402f6590* entries;
};

bool BSTScatterTableBase_GetAtImpl_2(HashMap_1402f6590* map, const uint64_t* key, uint64_t* value)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    HashEntry_1402f6590* found = nullptr;
    if (map->entries) {
        HashEntry_1402f6590* entry = &map->entries[hash & (map->capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == *key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != map->sentinel);
        }
    }
    bool result = found != nullptr;
    if (result) {
        *value = found->value;
    }
    return result;
}
}   // namespace f4m_1402f6590

// @f4 0x1402f6620
// ConcreteFormFactory<BGSMod::Attachment::Mod,144>::GetFormID   tesform.h:219
namespace f4m_1402f6630 {
enum class ENUM_FORM_ID : int32_t;
template <class Form, ENUM_FORM_ID ID>
class ConcreteFormFactory;
namespace BGSMod { namespace Attachment { class Mod; } }

const ENUM_FORM_ID kOMOD = static_cast<ENUM_FORM_ID>(0x90);

// src: RTTI and the modding community form factory interface
ENUM_FORM_ID GetFormID(const ConcreteFormFactory<BGSMod::Attachment::Mod, kOMOD>*)
{
    return kOMOD;
}
}   // namespace f4m_1402f6630

// @f4 0x1402f6630
// ConcreteFormFactory<BGSMod::Attachment::Mod,144>::GetFormName   tesform.h:215
namespace f4m_1402f6640 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* ConcreteFormFactory_GetFormName(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_1402f6640

// @f4 0x1402f6660
// BSTScatterTableKernel<BSTScatterTableTraits<BGSMod::Attachment::Mod const *,BGSTypedKeywordValueArray<5> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSMod::Attachment::Mod cons   bstscattertable.h:236
namespace f4m_1402f6670 {
// BSTScatterTableEntry<BGSMod::Attachment::Mod*, BGSTypedKeywordValueArray<5>*>: one slot of the hash table.
struct BGSMod_Attachment_ModBGSTypedKeywordValueArray5Entry {
    void* key;
    void* value;
    BGSMod_Attachment_ModBGSTypedKeywordValueArray5Entry* next;
};

// BSTScatterTableKernel for keys BGSMod::Attachment::Mod* and values BGSTypedKeywordValueArray<5>*: the counts of a hash table.
struct BGSMod_Attachment_ModBGSTypedKeywordValueArray5EntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BGSMod_Attachment_ModBGSTypedKeywordValueArray5Entry* BSTScatterTableKernel_GetNewEntry(BGSMod_Attachment_ModBGSTypedKeywordValueArray5Entry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BGSMod_Attachment_ModBGSTypedKeywordValueArray5Entry* BGSMod_Attachment_ModBGSTypedKeywordValueArray5EntryKernel::BSTScatterTableKernel_GetNewEntry(BGSMod_Attachment_ModBGSTypedKeywordValueArray5Entry* entries)
{
    BGSMod_Attachment_ModBGSTypedKeywordValueArray5Entry* entry = nullptr;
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
}   // namespace f4m_1402f6670

// @f4 0x1402f66c0
// BSTScatterTableKernel<BSTScatterTableTraits<BGSMod::Attachment::Mod const *,TESObjectMISC *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSMod::Attachment::Mod const *>,BSTScatter   bstscattertable.h:236
namespace f4m_1402f66d0 {
// BSTScatterTableEntry<BGSMod::Attachment::Mod*, TESObjectMISC*>: one slot of the hash table.
struct BGSMod_Attachment_ModTESObjectMISCEntry {
    void* key;
    void* value;
    BGSMod_Attachment_ModTESObjectMISCEntry* next;
};

// BSTScatterTableKernel for keys BGSMod::Attachment::Mod* and values TESObjectMISC*: the counts of a hash table.
struct BGSMod_Attachment_ModTESObjectMISCEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BGSMod_Attachment_ModTESObjectMISCEntry* BSTScatterTableKernel_GetNewEntry_2(BGSMod_Attachment_ModTESObjectMISCEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BGSMod_Attachment_ModTESObjectMISCEntry* BGSMod_Attachment_ModTESObjectMISCEntryKernel::BSTScatterTableKernel_GetNewEntry_2(BGSMod_Attachment_ModTESObjectMISCEntry* entries)
{
    BGSMod_Attachment_ModTESObjectMISCEntry* entry = nullptr;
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
}   // namespace f4m_1402f66d0

// @f4 0x1402f6740
// ConcreteObjectFormFactory<BGSMod::Attachment::Mod,144,110,1>::GetObjectCategory   tesform.h:235
namespace f4m_1402f6750 {
enum class ENUM_FORM_ID : int32_t;
enum class OBJECT_TYPE;
enum class OBJECT_CATEGORY_TYPE;
template <class Form, ENUM_FORM_ID ID, OBJECT_TYPE Type, OBJECT_CATEGORY_TYPE Category>
class ConcreteObjectFormFactory;
namespace BGSMod { namespace Attachment { class Mod; } }

const OBJECT_CATEGORY_TYPE kModObjectCategory = static_cast<OBJECT_CATEGORY_TYPE>(1);
typedef ConcreteObjectFormFactory<
    BGSMod::Attachment::Mod, static_cast<ENUM_FORM_ID>(0x90),
    static_cast<OBJECT_TYPE>(110), kModObjectCategory> ModObjectFactory;

// src: RTTI and the modding community form factory interface
OBJECT_CATEGORY_TYPE GetObjectCategory(const ModObjectFactory*)
{
    return kModObjectCategory;
}
}   // namespace f4m_1402f6750

// @f4 0x1402f6750
// ConcreteObjectFormFactory<BGSMod::Attachment::Mod,144,110,1>::GetObjectName   tesform.h:233
namespace f4m_1402f6760 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* ConcreteObjectFormFactory_GetObjectName(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_1402f6760

// @f4 0x1402f6760
// ConcreteObjectFormFactory<BGSMod::Attachment::Mod,144,110,1>::GetObjectType   tesform.h:234
namespace f4m_1402f6770 {
enum class ENUM_FORM_ID : int32_t;
enum class OBJECT_TYPE;
enum class OBJECT_CATEGORY_TYPE;
template <class Form, ENUM_FORM_ID ID, OBJECT_TYPE Type, OBJECT_CATEGORY_TYPE Category>
class ConcreteObjectFormFactory;
namespace BGSMod { namespace Attachment { class Mod; } }

const OBJECT_TYPE kModObjectType = static_cast<OBJECT_TYPE>(110);
typedef ConcreteObjectFormFactory<
    BGSMod::Attachment::Mod, static_cast<ENUM_FORM_ID>(0x90),
    kModObjectType, static_cast<OBJECT_CATEGORY_TYPE>(1)> ModObjectFactory;

// src: RTTI and the modding community form factory interface
OBJECT_TYPE GetObjectType(const ModObjectFactory*)
{
    return kModObjectType;
}
}   // namespace f4m_1402f6770

// @f4 0x1402f6770
// BGSMod::Attachment::Mod::HasFilterKeyword   bgsmod_object.h:294
namespace f4m_1402f6780 {
struct Object;

struct Object
{
    uint8_t pad0[0xb0];
    unsigned char mb0; // +0xb0
};

void BGSTypedKeywordValueArray_HasKeyword_2(void*);

void Attachment_Mod_HasFilterKeyword(Object* apArg1)
{
    BGSTypedKeywordValueArray_HasKeyword_2(&apArg1->mb0);
}
}   // namespace f4m_1402f6780

// @f4 0x1402f6880
// BSTScatterTableDefaultHashPolicy<BGSMod::Attachment::Mod const *>::Hash   bstscattertable.h:1634
namespace f4m_1402f6890 {
void BSCRC32_GenerateCRC(uint32_t& hash, void* key, uint32_t seed);

uint32_t BSTScatterTableDefaultHashPolicy_Hash(void* object, void* const& key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(hash, key, 0);
    return hash;
}
}   // namespace f4m_1402f6890

// @f4 0x1402f6ef0
// BSTScatterTableKernel<BSTScatterTableTraits<BGSMod::Attachment::Mod const *,BGSTypedKeywordValueArray<5> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSMod::Attachment::Mod cons   bstscattertable.h:148
namespace f4m_1402f6f00 {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor()
{
}
}   // namespace f4m_1402f6f00

// @f4 0x1402f6f00
// BSTScatterTableKernel<BSTScatterTableTraits<BGSMod::Attachment::Mod const *,TESObjectMISC *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSMod::Attachment::Mod const *>,BSTScatter   bstscattertable.h:148
namespace f4m_1402f6f10 {
void BSTScatterTableKernel_NoOpFunctor_2()
{
}
}   // namespace f4m_1402f6f10

// @f4 0x1402f6f10
// BSTScatterTableDefaultKVStorage<BGSMod::Attachment::Mod const *,BGSTypedKeywordValueArray<5> *>::QKey   bstscattertable.h:1615
namespace f4m_1402f6f20 {
void* BSTScatterTableDefaultKVStorage_QKey(void* value)
{
    return value;
}
}   // namespace f4m_1402f6f20

// @f4 0x1402f6f20
// BSTScatterTableDefaultKVStorage<BGSMod::Attachment::Mod const *,TESObjectMISC *>::QKey   bstscattertable.h:1615
namespace f4m_1402f6f30 {
void* BSTScatterTableDefaultKVStorage_QKey_2(void* value)
{
    return value;
}
}   // namespace f4m_1402f6f30

// @f4 0x1402f6f30
// BSTScatterTableEntry<BGSMod::Attachment::Mod const *,BGSTypedKeywordValueArray<5> *,BSTScatterTableDefaultKVStorage>::QKey   bstscattertable.h:77
namespace f4m_1402f6f40 {
void* BSTScatterTableEntry_QKey(void* value)
{
    return value;
}
}   // namespace f4m_1402f6f40

// @f4 0x1402f6f40
// BSTScatterTableEntry<BGSMod::Attachment::Mod const *,TESObjectMISC *,BSTScatterTableDefaultKVStorage>::QKey   bstscattertable.h:77
namespace f4m_1402f6f50 {
void* BSTScatterTableEntry_QKey_2(void* value)
{
    return value;
}
}   // namespace f4m_1402f6f50

// @f4 0x1402f6f50
// BGSMod::Attachment::Mod::QLvlsPerTierScaledOffset   bgsmod_object.h:274
namespace f4m_1402f6f60 {
struct Record_1402f6f60
{
    unsigned __int64 unk00;
    unsigned __int64 unk08;
    unsigned __int64 unk10;
    unsigned __int64 unk18;
    unsigned __int64 unk20;
    unsigned __int64 unk28;
    unsigned __int64 unk30;
    unsigned __int64 unk38;
    unsigned __int64 unk40;
    unsigned __int64 unk48;
    unsigned __int64 unk50;
    unsigned __int64 unk58;
    unsigned __int64 unk60;
    unsigned __int64 unk68;
    unsigned __int64 unk70;
    unsigned __int64 unk78;
    unsigned __int64 unk80;
    unsigned __int64 unk88;
    unsigned __int64 unk90;
    unsigned __int64 unk98;
    unsigned __int64 unka0;
    unsigned __int64 unka8;
    unsigned __int64 unkb0;
    unsigned __int64 unkb8;
    unsigned int unkc0;
    unsigned char value;
};

unsigned char Attachment_Mod_QLvlsPerTierScaledOffset(const Record_1402f6f60* record)
{
    return record->value;
}
}   // namespace f4m_1402f6f60

// @f4 0x1402f6f60
// BGSMod::Attachment::Mod::QMaxRank   bgsmod_object.h:272
namespace f4m_1402f6f70 {
// An object with a byte flag at offset 0xC3.
struct Object1402f6f70 {
    uint8_t unk000[0xC3];
    bool unkC3;

    bool Attachment_Mod_QMaxRank();
};

// Returns the byte flag at 0xC3.
bool Object1402f6f70::Attachment_Mod_QMaxRank()
{
    return unkC3;
}
}   // namespace f4m_1402f6f70

// @f4 0x1402f6fa0
// BSTHashMapBase<BSTHashMapTraits<BGSMod::Attachment::Mod const *,BGSTypedKeywordValueArray<5> *,BSTDefaultScatterTable<BGSMod::Attachment::Mod const *,BGSTypedKeywordValueArray<5> *> > >::QSize   bsthashmap.h:309
namespace f4m_1402f6fb0 {
// Answers the span between the two boundary fields (+0x0C raised, +0x10 lowered).
int BSTHashMapBase_QSize(const int* bounds)
{
    return bounds[3] - bounds[4];
}
}   // namespace f4m_1402f6fb0

// @f4 0x1402f6fb0
// BSTScatterTableBase<BSTScatterTableTraits<BGSMod::Attachment::Mod const *,BGSTypedKeywordValueArray<5> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSMod::Attachment::Mod const    bstscattertable.h:1243
namespace f4m_1402f6fc0 {
struct Record_1402f6fc0
{
    unsigned int unk00;
    unsigned int unk04;
    unsigned int unk08;
};
unsigned int BSTScatterTableBase_QSizeImpl(const Record_1402f6fc0* record)
{
    return record->unk04 - record->unk08;
}
}   // namespace f4m_1402f6fc0

// @f4 0x1402f6fc0
// BSTScatterTableKernel<BSTScatterTableTraits<BGSMod::Attachment::Mod const *,BGSTypedKeywordValueArray<5> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSMod::Attachment::Mod cons   bstscattertable.h:163
namespace f4m_1402f6fd0 {
// src: reasoned name

extern unsigned char DAT_1436e2198[];

void* BSTScatterTableKernel_QTerminatorAddr()
{
    return DAT_1436e2198;
}
}   // namespace f4m_1402f6fd0

// @f4 0x1402f6fd0
// BSTScatterTableKernel<BSTScatterTableTraits<BGSMod::Attachment::Mod const *,TESObjectMISC *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSMod::Attachment::Mod const *>,BSTScatter   bstscattertable.h:163
namespace f4m_1402f6fe0 {
// src: reasoned name

extern unsigned char DAT_1436e219c[];

void* BSTScatterTableKernel_QTerminatorAddr_2()
{
    return DAT_1436e219c;
}
}   // namespace f4m_1402f6fe0

// @f4 0x1402f6fe0
// BSTScatterTableDefaultKVStorage<BGSMod::Attachment::Mod const *,BGSTypedKeywordValueArray<5> *>::QValue   bstscattertable.h:1616
namespace f4m_1402f6ff0 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableDefaultKVStorage_QValue(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_1402f6ff0

// @f4 0x1402f6ff0
// BSTScatterTableDefaultKVStorage<BGSMod::Attachment::Mod const *,TESObjectMISC *>::QValue   bstscattertable.h:1616
namespace f4m_1402f7000 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableDefaultKVStorage_QValue_2(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_1402f7000

// @f4 0x1402f7000
// BSTScatterTableEntry<BGSMod::Attachment::Mod const *,BGSTypedKeywordValueArray<5> *,BSTScatterTableDefaultKVStorage>::QValue   bstscattertable.h:78
namespace f4m_1402f7010 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableEntry_QValue(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_1402f7010

// @f4 0x1402f7010
// BSTScatterTableEntry<BGSMod::Attachment::Mod const *,TESObjectMISC *,BSTScatterTableDefaultKVStorage>::QValue   bstscattertable.h:78
namespace f4m_1402f7020 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableEntry_QValue_2(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_1402f7020

// @f4 0x1402f7020
// BSTScatterTableBase<BSTScatterTableTraits<BGSMod::Attachment::Mod const *,BGSTypedKeywordValueArray<5> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSMod::Attachment::Mod const    bstscattertable.h:916
#pragma push_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma push_macro("SCATTER_TABLE_COUNTS_DECLARED")
namespace f4m_1402f7030 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void* MemoryManager_Allocate(void* manager, uint64_t size, uint32_t alignment, bool aligned);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void BSCRC32_GenerateCRC(uint32_t* hash, uint64_t key, uint32_t seed);
extern bool BSTScatterTableKernel_SetAt_3(unsigned char* table, void* entries, uint32_t hash, const void* item);

#ifndef SCATTER_TABLE_COUNTS_DECLARED
#define SCATTER_TABLE_COUNTS_DECLARED
struct ScatterTableCounts {
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeOffset;
};
#endif

#ifndef F4_SCATTER_GROW_SLOT_DEFINED
#define F4_SCATTER_GROW_SLOT_DEFINED
template <class Key, size_t PayloadSize>
struct ScatterGrowSlot {
    union {
        Key key;
        unsigned char item[PayloadSize];
    };
    ScatterGrowSlot* next;
};
#endif

void BSTScatterTableBase_Rehash(unsigned char* table)
{
    typedef ScatterGrowSlot<uint64_t, 16> Slot;
    ScatterTableCounts& counts = *reinterpret_cast<ScatterTableCounts*>(table + 4);
    Slot*& entries = *reinterpret_cast<Slot**>(table + 0x20);
    Slot* oldEntries = entries;
    uint32_t oldCapacity = counts.capacity;
    uint32_t capacity = oldCapacity ? oldCapacity * 2 : 8;
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    Slot* allocated = static_cast<Slot*>(MemoryManager_Allocate(DAT_1438cc980, sizeof(Slot) * capacity, 0, false));
    counts.capacity = capacity;
    counts.freeCount = capacity;
    entries = allocated;
    counts.freeOffset = capacity;
    if (allocated) {
        Slot* slot = allocated;
        for (uint32_t remaining = capacity; remaining--; ++slot) {
            slot->next = 0;
        }
    }
    if (oldEntries) {
        Slot* slot = oldEntries;
        for (uint32_t remaining = oldCapacity; remaining--; ++slot) {
            if (slot->next) {
                uint32_t hash;
                BSCRC32_GenerateCRC(&hash, slot->key, 0);
                BSTScatterTableKernel_SetAt_3(table, entries, hash, slot->item);
            }
        }
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, oldEntries, false);
    }
}
}   // namespace f4m_1402f7030
#pragma pop_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma pop_macro("SCATTER_TABLE_COUNTS_DECLARED")

// @f4 0x1402f7130
// BSTScatterTableBase<BSTScatterTableTraits<BGSMod::Attachment::Mod const *,TESObjectMISC *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSMod::Attachment::Mod const *>,BSTScatterTa   bstscattertable.h:916
#pragma push_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma push_macro("SCATTER_TABLE_COUNTS_DECLARED")
namespace f4m_1402f7140 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void* MemoryManager_Allocate(void* manager, uint64_t size, uint32_t alignment, bool aligned);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void BSCRC32_GenerateCRC(uint32_t* hash, uint64_t key, uint32_t seed);
extern bool BSTScatterTableKernel_SetAt_4(unsigned char* table, void* entries, uint32_t hash, const void* item);

#ifndef SCATTER_TABLE_COUNTS_DECLARED
#define SCATTER_TABLE_COUNTS_DECLARED
struct ScatterTableCounts {
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeOffset;
};
#endif

#ifndef F4_SCATTER_GROW_SLOT_DEFINED
#define F4_SCATTER_GROW_SLOT_DEFINED
template <class Key, size_t PayloadSize>
struct ScatterGrowSlot {
    union {
        Key key;
        unsigned char item[PayloadSize];
    };
    ScatterGrowSlot* next;
};
#endif

void BSTScatterTableBase_Rehash_2(unsigned char* table)
{
    typedef ScatterGrowSlot<uint64_t, 16> Slot;
    ScatterTableCounts& counts = *reinterpret_cast<ScatterTableCounts*>(table + 4);
    Slot*& entries = *reinterpret_cast<Slot**>(table + 0x20);
    Slot* oldEntries = entries;
    uint32_t oldCapacity = counts.capacity;
    uint32_t capacity = oldCapacity ? oldCapacity * 2 : 8;
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    Slot* allocated = static_cast<Slot*>(MemoryManager_Allocate(DAT_1438cc980, sizeof(Slot) * capacity, 0, false));
    counts.capacity = capacity;
    counts.freeCount = capacity;
    entries = allocated;
    counts.freeOffset = capacity;
    if (allocated) {
        Slot* slot = allocated;
        for (uint32_t remaining = capacity; remaining--; ++slot) {
            slot->next = 0;
        }
    }
    if (oldEntries) {
        Slot* slot = oldEntries;
        for (uint32_t remaining = oldCapacity; remaining--; ++slot) {
            if (slot->next) {
                uint32_t hash;
                BSCRC32_GenerateCRC(&hash, slot->key, 0);
                BSTScatterTableKernel_SetAt_4(table, entries, hash, slot->item);
            }
        }
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, oldEntries, false);
    }
}
}   // namespace f4m_1402f7140
#pragma pop_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma pop_macro("SCATTER_TABLE_COUNTS_DECLARED")

// @f4 0x1402f73e0
// BSTScatterTableKernel<BSTScatterTableTraits<BGSMod::Attachment::Mod const *,BGSTypedKeywordValueArray<5> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSMod::Attachment::Mod cons   bstscattertable.h:370
namespace f4m_1402f73f0 {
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

bool BSTScatterTableKernel_SetAt_3(HashTable* table, HashEntry* entries, uint32_t hash, const HashEntry* entry)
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
}   // namespace f4m_1402f73f0

// @f4 0x1402f7530
// BSTScatterTableKernel<BSTScatterTableTraits<BGSMod::Attachment::Mod const *,TESObjectMISC *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSMod::Attachment::Mod const *>,BSTScatter   bstscattertable.h:370
namespace f4m_1402f7540 {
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

bool BSTScatterTableKernel_SetAt_4(HashTable* table, HashEntry* entries, uint32_t hash, const HashEntry* entry)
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
}   // namespace f4m_1402f7540

// @f4 0x1402f7680
// BSTScatterTableBase<BSTScatterTableTraits<BGSMod::Attachment::Mod const *,BGSTypedKeywordValueArray<5> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSMod::Attachment::Mod const    bstscattertable.h:1077
namespace f4m_1402f7690 {
struct HashMap_1402f7690
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt(HashMap_1402f7690* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash(HashMap_1402f7690* map);

void BSTScatterTableBase_SetAtImpl_3(HashMap_1402f7690* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt(map, map->entries, keyHash, key, value, &result))
        BSTScatterTableBase_Rehash(map);
}
}   // namespace f4m_1402f7690

// @f4 0x1402f7710
// BSTScatterTableBase<BSTScatterTableTraits<BGSMod::Attachment::Mod const *,TESObjectMISC *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSMod::Attachment::Mod const *>,BSTScatterTa   bstscattertable.h:1077
namespace f4m_1402f7720 {
struct HashMap_1402f7720
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_2(HashMap_1402f7720* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash_2(HashMap_1402f7720* map);

void BSTScatterTableBase_SetAtImpl_4(HashMap_1402f7720* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_2(map, map->entries, keyHash, key, value, &result))
        BSTScatterTableBase_Rehash_2(map);
}
}   // namespace f4m_1402f7720
