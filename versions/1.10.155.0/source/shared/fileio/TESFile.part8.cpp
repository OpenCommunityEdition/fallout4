#include "f4_common.h"
#include "MemoryManager.h"
#include <intrin.h>
#include <string.h>
#include <stdio.h>
#include <stdarg.h>
#include "BSTArray.h"
#include <windows.h>
#include "BSSimpleList.h"
#include <stdint.h>
#include <new>
#include <stdlib.h>
#include <errno.h>
#include "CHUNK_ID.h"
#include <algorithm>
#include <type_traits>
#include "Setting.h"
#include "BSSpinLock.h"
#include "BSHandleRefObject.h"
#include "NiPointer.h"

// @f4 0x140133a80
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,TESFile *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsi   bstscattertable.h:342
namespace f4m_140133a90 {
struct TableEntry
{
	uint32_t key;
	void* value;
	TableEntry* next;
};

struct TableHeader
{
	uint32_t unk00;
	uint32_t capacity;
	uint64_t unk08;
	TableEntry* sentinel;
};

// Finds the entry for key in the bucket chain and copies its value out.
bool BSTScatterTableKernel_GetAt(TableHeader* table, TableEntry* entries, uint32_t hash, const uint32_t* key, void** value)
{
	TableEntry* found = NULL;
	if (entries)
	{
		TableEntry* entry = &entries[hash & (table->capacity - 1)];
		if (entry && entry->next)
		{
			do
			{
				if (entry->key == *key)
				{
					found = entry;
					break;
				}
				entry = entry->next;
			} while (entry && entry != table->sentinel);
		}
	}
	bool ok = found != NULL;
	if (ok)
		*value = found->value;
	return ok;
}
}   // namespace f4m_140133a90

// @f4 0x140133b50
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,TESFile *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsign   bstscattertable.h:962
#pragma push_macro("SCATTER_TABLE_COUNTS_DECLARED")
namespace f4m_140133b60 {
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
}   // namespace f4m_140133b60
#pragma pop_macro("SCATTER_TABLE_COUNTS_DECLARED")

// @f4 0x140134260
// BSTArray<TESFile::InteriorCellOffsetDataStruct,BSTArrayHeapAllocator>::BSTArray<TESFile::InteriorCellOffsetDataStruct,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_140134270 {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace f4m_140134270

// @f4 0x140134500
// NiTMap<unsigned int,TESFile *>::NiTMap<unsigned int,TESFile *>   nitmap.h:66
namespace f4m_140134510 {
extern "C" void* NiMalloc(uint32_t size);
extern "C" void* memset_f(void* dest, int value, size_t count);

extern "C" void* DAT_142c57b18;
extern "C" void* DAT_142c57b58;

struct NiTMap_140134510 {
    void* vtable;
    uint32_t unk08;
    uint32_t pad0c;
    void* data;
    uint32_t unk18;
};

extern "C" NiTMap_140134510* NiTMap_ctor(NiTMap_140134510* self, uint32_t count)
{
    self->unk08 = count;
    self->vtable = &DAT_142c57b18;
    self->unk18 = 0;
    void* data = NiMalloc(count * 8);
    self->data = data;
    memset_f(data, 0, (size_t)self->unk08 * 8);
    self->vtable = &DAT_142c57b58;
    return self;
}
}   // namespace f4m_140134510

// @f4 0x140134560
// NiTMapBase<DFALL<NiTMapItem<unsigned int,TESFile *> >,unsigned int,TESFile *>::NiTMapBase<DFALL<NiTMapItem<unsigned int,TESFile *> >,unsigned int,TESFile *>   nitmapbase.inl:21
namespace f4m_140134570 {
extern "C" void *NiMalloc(unsigned int bytes);
extern "C" char DAT_142c57b18;

struct MapStub
{
    void *vtable;
    unsigned int bucketCount;
    unsigned int pad0c;
    void *buckets;
    unsigned int size;

    // src: RTTI vtable ??_7?$NiTMapBase@V?$NiTPointerAllocator@_K@@PEBVNiObject@@I@@6B@ - stores the table vtable,
    // allocates the bucket array and clears it.
    MapStub *NiTMapBase_ctor(unsigned int buckets_);
};

MapStub *MapStub::NiTMapBase_ctor(unsigned int buckets_)
{
    this->bucketCount = buckets_;
    this->vtable = &DAT_142c57b18;
    this->size = 0;

    void *table = NiMalloc(buckets_ * 8);
    this->buckets = table;
    memset(table, 0, (size_t)this->bucketCount * 8);

    return this;
}
}   // namespace f4m_140134570

// @f4 0x140134770
// BSSimpleList<FORM_GROUP *>::~BSSimpleList<FORM_GROUP *>   bssimplelist.inl:40
namespace f4m_140134780 {
struct ListNode {
    void* field_0;
    ListNode* next;
};

extern int DAT_1438cce00;
extern char DAT_1438cc980;
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, int flags);

// Releases every node of a singly linked list, recursively releasing each node's own list.
void BSSimpleList_dtor_4(ListNode* list)
{
    while (list->next) {
        ListNode* next = list->next->next;
        list->next->next = 0;
        ListNode* node = list->next;
        if (node) {
            BSSimpleList_dtor_4(node);
            if (DAT_1438cce00 != 2)
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            MemoryManager_Deallocate(&DAT_1438cc980, node, 0);
        }
        list->next = next;
    }
    list->field_0 = 0;
}
}   // namespace f4m_140134780

// @f4 0x140134810
// BSTArray<TESFile::InteriorCellOffsetDataStruct,BSTArrayHeapAllocator>::~BSTArray<TESFile::InteriorCellOffsetDataStruct,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_140134820 {
struct TESFile_InteriorCellOffsetDataStruct;  // TESFile::InteriorCellOffsetDataStruct
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<TESFile::InteriorCellOffsetDataStruct, BSTArrayHeapAllocator>
struct TESFile_InteriorCellOffsetDataStructArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void TESFile_InteriorCellOffsetDataStructArray::BSTArray_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_140134820

// @f4 0x1401348d0
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,TESFile *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsign   bstscattertable.h:1024
namespace f4m_1401348e0 {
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
}   // namespace f4m_1401348e0

// @f4 0x140134b40
// NiTMap<unsigned int,TESFile *>::~NiTMap<unsigned int,TESFile *>   nitmap.inl:17
namespace f4m_140134b50 {
// NiTMap<unsigned int, TESFile*> (Gamebryo hash map; hash table at +0x10).  src: RTTI
struct NiTMap_unsignedint_TESFile {
    const void* const* vtable;
    uint32_t m_uiHashSize;
    void** m_ppkHashTable;
};

// vtables of NiTMap and of its NiTMapBase (src: RTTI)
extern const void* const DAT_142c57b58[];
extern const void* const DAT_142c57b18[];
// RemoveAll of this map type
void NiTMapBase_RemoveAll(NiTMap_unsignedint_TESFile* map);
// NiFree
void NiFree_f(void* memory);

// src: RTTI: destructor of NiTMap<unsigned int, TESFile*> (NiTMapBase destructor inlined)
void DestroyNiTMap_unsignedint_TESFile(NiTMap_unsignedint_TESFile* map)
{
    map->vtable = DAT_142c57b58;
    NiTMapBase_RemoveAll(map);
    map->vtable = DAT_142c57b18;
    NiTMapBase_RemoveAll(map);
    NiFree_f(map->m_ppkHashTable);
}
}   // namespace f4m_140134b50

// @f4 0x140134b80
// NiTMapBase<DFALL<NiTMapItem<unsigned int,TESFile *> >,unsigned int,TESFile *>::~NiTMapBase<DFALL<NiTMapItem<unsigned int,TESFile *> >,unsigned int,TESFile *>   nitmapbase.inl:34
namespace f4m_140134b90 {
extern void* DAT_142c57b18[];
void ClearVirtualHashChains(void* apThis);
void NiFree(void* apMemory);

void NiTMapBase_dtor(void** apThis)
{
	*apThis = DAT_142c57b18;
	ClearVirtualHashChains(apThis);
	NiFree(apThis[2]);
}
}   // namespace f4m_140134b90

// @f4 0x140134cd0
// BSSimpleList<FORM_GROUP *>::`scalar deleting destructor'
namespace f4m_140134ce0 {
extern int DAT_1438cce00;
extern BSSpinLock DAT_1438cc980;
extern void MemoryManager_UpdateInitState(BSSpinLock*, int*);
extern void MemoryManager_Deallocate(BSSpinLock*, void*, int);
extern void BSSimpleList_RemoveAll(void*, int, int);

// Stand-in (Q5 flagged until include/ has the class).
class Cls140134ce0 {
public:
    void* vtbl;             // +0x00 (unused here; shape-compatible)

    Cls140134ce0* BSSimpleList_scalar_deleting_destructor_3(int flags);
};

Cls140134ce0* Cls140134ce0::BSSimpleList_scalar_deleting_destructor_3(int flags)
{
    BSSimpleList_RemoveAll(this, 0, 0);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, this, 0);
    }
    return this;
}
}   // namespace f4m_140134ce0

// @f4 0x140134db0
// BSTScatterTableEntry<unsigned int,TESFile *,BSTScatterTableDefaultKVStorage>::`scalar deleting destructor'
namespace f4m_140134dc0 {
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

// BSTScatterTableEntry<uint, TESFile*>: one slot of the hash table.
struct UintTESFileEntry {
    uint32_t key;
    void* value;
    UintTESFileEntry* next;

    // BSTScatterTableEntry::`scalar deleting destructor'  // src: modding community (Buffout 4 PDB)
    UintTESFileEntry* BSTScatterTableEntry_scalar_deleting_destructor(uint32_t flags);
};

// Destroys the entry (it only clears its link) and frees it when bit 0 of flags is set.
UintTESFileEntry* UintTESFileEntry::BSTScatterTableEntry_scalar_deleting_destructor(uint32_t flags)
{
    next = nullptr;
    if (flags & 1) {
        GetMemoryManager().MemoryManager_Deallocate(this, false);
    }
    return this;
}
}   // namespace f4m_140134dc0

// @f4 0x140134ec0
// NiTMap<unsigned int,TESFile *>::`scalar deleting destructor'
namespace f4m_140134ed0 {
void NiTMapBase_RemoveAll(void* map);
void NiFree_f(void* storage);
extern const void* const DAT_142c57b58[];
extern const void* const DAT_142c57b18[];
extern unsigned char DAT_1438cc980[];
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(void* allocator, int* initializationState);
void MemoryManager_Deallocate(void* allocator, void* storage, bool aligned);

// src: RTTI NiTMapUnsignedIntTESFile; REASONED destroys the object and conditionally releases its storage.
void* DeleteNiTMapUnsignedIntTESFile(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = DAT_142c57b58;
    NiTMapBase_RemoveAll(object);
    *static_cast<const void* const**>(object) = DAT_142c57b18;
    NiTMapBase_RemoveAll(object);
    NiFree_f(*reinterpret_cast<void**>(static_cast<unsigned char*>(object) + 0x10));
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_140134ed0

// @f4 0x140134f40
// NiTMapBase<DFALL<NiTMapItem<unsigned int,TESFile *> >,unsigned int,TESFile *>::`scalar deleting destructor'
namespace f4m_140134f50 {
void NiTMapBase_RemoveAll(void* map);
void NiFree_f(void* storage);
extern const void* const DAT_142c57b18[];
extern unsigned char DAT_1438cc980[];
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(void* allocator, int* initializationState);
void MemoryManager_Deallocate(void* allocator, void* storage, bool aligned);

// src: RTTI NiTMapBaseDFALLNiTMapItemUnsignedIntTESFileUnsignedIntTESFile; REASONED destroys the object and conditionally releases its storage.
void* DeleteNiTMapBaseDFALLNiTMapItemUnsignedIntTESFileUnsignedIntTESFile(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = DAT_142c57b18;
    NiTMapBase_RemoveAll(object);
    NiFree_f(*reinterpret_cast<void**>(static_cast<unsigned char*>(object) + 0x10));
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_140134f50

// @f4 0x140135090
// BSTArray<TESFile::InteriorCellOffsetDataStruct,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_1401350a0 {
// TESFile::InteriorCellOffsetDataStruct
struct TESFile_InteriorCellOffsetDataStruct {
    uint32_t value0;
    uint32_t value1;
    uint32_t value2;
};

// BSTArray<TESFile::InteriorCellOffsetDataStruct, BSTArrayHeapAllocator>
struct TESFile_InteriorCellOffsetDataStructArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(const TESFile_InteriorCellOffsetDataStruct& item);  // BSTArray::Add  // src: modding community (Buffout 4 PDB)
};

// Adds a copy of item at the end; returns its index, or -1 when the block could not grow.
uint32_t TESFile_InteriorCellOffsetDataStructArray::Add(const TESFile_InteriorCellOffsetDataStruct& item)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(TESFile_InteriorCellOffsetDataStruct));
    if (index != (uint32_t)-1) {
        new (&static_cast<TESFile_InteriorCellOffsetDataStruct*>(data)[index]) TESFile_InteriorCellOffsetDataStruct(item);
    }
    return index;
}
}   // namespace f4m_1401350a0

// @f4 0x140135110
// BSSimpleList<FORM_GROUP *>::AddHead   bssimplelist.inl:93
namespace f4m_140135120 {
// Chain link: a stored value and the next link.
struct ValueChainNode {
    ValueChainNode(void* initialValue) {
        next = 0;
        value = initialValue;
    }
    void* value;
    ValueChainNode* next;
};


extern char DAT_1438cc980;
extern int DAT_1438cce00;

void* MemoryManager_Allocate(void* heap, size_t size, int alignment, bool zeroed);
void MemoryManager_UpdateInitState(void* heap, int* guard);

// Pushes the current value of the head onto the chain when the head holds one, then stores the new value.
void BSSimpleList_AddHead(ValueChainNode* head, void** source, ValueChainNode* (*makeNode)(void* value, void* context),
                   void* context)
{
    void* value = *source;
    if (value == 0) {
        return;
    }
    if (head->value == 0) {
        head->value = value;
        return;
    }
    ValueChainNode* node;
    if (makeNode != 0) {
        node = makeNode(head->value, context);
    } else {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        void* memory = MemoryManager_Allocate(&DAT_1438cc980, sizeof(ValueChainNode), 0, false);
        node = memory ? new (memory) ValueChainNode(head->value) : 0;
    }
    node->next = head->next;
    head->next = node;
    head->value = *source;
}
}   // namespace f4m_140135120

// @f4 0x140135350
// BSTArray<TESFile::InteriorCellOffsetDataStruct,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_140135360 {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    uint32_t BSTArray_AddUninitialized();
};

// Makes room for one more item; returns its index.
uint32_t Array::BSTArray_AddUninitialized()
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    return AddUninitialized(functor, oldCapacity, 12);
}
}   // namespace f4m_140135360

// @f4 0x140135390
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int,TESFile *,BSTScatterTableDefaultKVStorage> >::Allocate   bstscattertable.h:1665
namespace f4m_1401353a0 {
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

// BSTScatterTableEntry<uint, TESFile*>: one slot of the hash table.
struct UintTESFileEntry {
    uint32_t key;
    void* value;
    UintTESFileEntry* next;
};

// BSTScatterTableHeapAllocator<BSTScatterTableEntry<uint, TESFile*>>
struct UintTESFileEntryAllocator {
    // BSTScatterTableHeapAllocator::Allocate  // src: modding community (Buffout 4 PDB)
    void* BSTScatterTableHeapAllocator_Allocate(uint32_t count);
};

// Allocates the entry block for count entries.
void* UintTESFileEntryAllocator::BSTScatterTableHeapAllocator_Allocate(uint32_t count)
{
    return GetMemoryManager().MemoryManager_Allocate(count * sizeof(UintTESFileEntry), 0, false);
}
}   // namespace f4m_1401353a0

// @f4 0x140135430
// DFALL<NiTMapItem<unsigned int,TESFile *> >::Allocate   nitdefaultallocator.h:30
namespace f4m_140135440 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* DFALL_Allocate()
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    return MemoryManager_Allocate(&DAT_1438cc980, 24, 0, false);
}
}   // namespace f4m_140135440

// @f4 0x1401354b0
// BSTArray<TESFile::InteriorCellOffsetDataStruct,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_1401354c0 {
struct TESFile_InteriorCellOffsetDataStruct;  // TESFile::InteriorCellOffsetDataStruct

// BSTArray<TESFile::InteriorCellOffsetDataStruct, BSTArrayHeapAllocator>
struct TESFile_InteriorCellOffsetDataStructArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void TESFile_InteriorCellOffsetDataStructArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_1401354c0

// @f4 0x140135520
// NiTMapBase<DFALL<NiTMapItem<unsigned int,TESFile *> >,unsigned int,TESFile *>::ClearValue   nitmapbase.inl:197
namespace f4m_140135530 {
class TESFile;
template <class Key, class Value> class NiTMapItem;
template <class Item> class DFALL;
template <class Allocator, class Key, class Value> class NiTMapBase;

typedef NiTMapItem<unsigned int, TESFile*> FileMapItem;
typedef NiTMapBase<DFALL<FileMapItem>, unsigned int, TESFile*> FileMapBase;

// src: RTTI and CommonLibF4, NiTMapBase::clear_value, slot 4.
extern "C" void NiTMapBase_ClearValue(FileMapBase*, FileMapItem*)
{
}
}   // namespace f4m_140135530

// @f4 0x140135530
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,TESFile *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsi   bstscattertable.h:209
namespace f4m_140135540 {
void BSTScatterTableKernel_ConstructEntry(void* apArg1, void* apArg2, void* apArg3, void* apArg4)
{
    if (apArg1 != nullptr)
    {
        int value = *(int*)apArg3;
        *(int*)apArg1 = value;

        void* ptr1 = *(void**)apArg4;
        *(void**)((uint8_t*)apArg1 + 8) = ptr1;
        *(void**)((uint8_t*)apArg1 + 0x10) = apArg2;
    }
}
}   // namespace f4m_140135540

// @f4 0x140135570
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int,TESFile *,BSTScatterTableDefaultKVStorage> >::Deallocate   bstscattertable.h:1666
namespace f4m_140135580 {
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
}   // namespace f4m_140135580

// @f4 0x1401355f0
// DFALL<NiTMapItem<unsigned int,TESFile *> >::Deallocate   nitdefaultallocator.h:34
namespace f4m_140135600 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);


void DFALL_Deallocate(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    MemoryManager_Deallocate(&DAT_1438cc980, block, false);
}
}   // namespace f4m_140135600

// @f4 0x140135640
// NiTMap<unsigned int,TESFile *>::DeleteItem   nitmap.inl:33
namespace f4m_140135650 {
// The global allocator instance and its one-time initialization state.
extern "C" {
extern char DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* block, int flags);
}

// Stand-in for an allocated map item; the field at 0x10 holds the stored value.
struct AllocNode {
    void* unk00;
    void* unk08;
    void* unk10;
};

// NiTMap<IPointer, TESFile*>::FreeItem, virtual slot 6: clear the item's value and release it.
// src: RTTI vtable ??_7?$NiTMap@IPEAVTESFile@@@@6B@ (slot 6 = this address); reasoned name from the
// NiTMapBase AllocItem/FreeItem interface, where the neighbouring slot allocates a 0x18-byte item.
void FreeMapItem(void*, AllocNode* node)
{
    node->unk10 = nullptr;
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(&DAT_1438cc980, node, 0);
}
}   // namespace f4m_140135650

// @f4 0x140135700
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,TESFile *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsi   bstscattertable.h:301
namespace f4m_140135710 {
struct TableEntry {
    uint32_t key;
    uint32_t pad04;
    uint64_t value;
    TableEntry* next;
};

struct HashTable {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    TableEntry* sentinel;

    TableEntry* BSTScatterTableKernel_GetAt_2(TableEntry* table, uint32_t hash, const uint32_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::BSTScatterTableKernel_GetAt_2(TableEntry* table, uint32_t hash, const uint32_t& key) const {
    TableEntry* res = 0;
    if (table) {
        TableEntry* entry = &table[hash & (capacity - 1)];
        if (entry && entry->next) {
            uint32_t k = key;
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
}   // namespace f4m_140135710

// @f4 0x1401357c0
// NiTMapBase<DFALL<NiTMapItem<unsigned int,TESFile *> >,unsigned int,TESFile *>::GetAt   nitmapbase.inl:148
namespace f4m_1401357d0 {
// src: New Vegas Hash-map lookup by key reference.

struct CombatThreatRecord
{
    void* m_pThreatActor;
    float fRadius;
    void* m_fStartTime;
};

struct NiTMapItem
{
    NiTMapItem* pkNext;
    unsigned int uiHash;
    CombatThreatRecord* pkData;
};

struct NiTMapBase
{
    int m_uiHashSize;
    NiTMapItem** m_ppkHashTable;
    virtual ~NiTMapBase();
    virtual unsigned int __thiscall GetHash(unsigned int key);
    virtual bool __thiscall Matches(unsigned int key, unsigned int uiHash);
    bool __thiscall Lookup(unsigned int key, CombatThreatRecord*& value);
};


bool __thiscall NiTMapBase::Lookup(unsigned int key, CombatThreatRecord*& value)
{
    NiTMapItem* item;
    unsigned int index = GetHash(key);
    item = m_ppkHashTable[index];
    while (item)
    {
        if (Matches(key, item->uiHash))
        {
            value = item->pkData;
            return true;
        }
        item = item->pkNext;
    }
    return false;
}
}   // namespace f4m_1401357d0

// @f4 0x140135840
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,TESFile *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsign   bstscattertable.h:1133
namespace f4m_140135850 {
void BSCRC32_GenerateCRC(uint32_t* a_result, uint32_t a_key, uint32_t a_seed);

struct HashMapEntry_140135850
{
    uint32_t key;
    uint32_t pad04;
    void* value;
    HashMapEntry_140135850* next;
};

struct HashMap_140135850
{
    uint32_t unk00;
    uint32_t capacity;
    uint32_t unk08;
    uint32_t unk0C;
    HashMapEntry_140135850* sentinel;
    uint64_t unk18;
    HashMapEntry_140135850* entries;
};

bool BSTScatterTableBase_GetAtImpl(const HashMap_140135850* a_map, const uint32_t& a_key, void*& a_value)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, a_key, 0);

    const HashMapEntry_140135850* found = 0;
    if (a_map->entries) {
        const HashMapEntry_140135850* entry = &a_map->entries[hash & (a_map->capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == a_key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != a_map->sentinel);
        }
    }

    bool result = found != 0;
    if (result) {
        a_value = found->value;
    }
    return result;
}
}   // namespace f4m_140135850

// @f4 0x140135a60
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,TESFile *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsi   bstscattertable.h:236
namespace f4m_140135a70 {
// BSTScatterTableEntry<uint, TESFile*>: one slot of the hash table.
struct UintTESFileEntry {
    uint32_t key;
    void* value;
    UintTESFileEntry* next;
};

// BSTScatterTableKernel for keys uint and values TESFile*: the counts of a hash table.
struct UintTESFileEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    UintTESFileEntry* BSTScatterTableKernel_GetNewEntry(UintTESFileEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
UintTESFileEntry* UintTESFileEntryKernel::BSTScatterTableKernel_GetNewEntry(UintTESFileEntry* entries)
{
    UintTESFileEntry* entry = nullptr;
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
}   // namespace f4m_140135a70

// @f4 0x140135b20
// BSSimpleList<FORM_GROUP *>::GetNext   bssimplelist.inl:86
namespace f4m_140135b30 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* BSSimpleList_GetNext_2(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_140135b30

// @f4 0x140135b30
// NiTMapBase<DFALL<NiTMapItem<unsigned int,TESFile *> >,unsigned int,TESFile *>::GetNext   nitmapbase.inl:214
namespace f4m_140135b40 {
// src: New Vegas Hash-map iterator advance and key/value output reference.
struct MapEntry
{
    MapEntry* next;
    unsigned int key;
    void* value;
};
struct PointerMap
{
    virtual void unknownVirtual();
    virtual unsigned int GetBucket(unsigned int key);
    unsigned int bucketCount;
    MapEntry** buckets;
    void __thiscall GetNext(MapEntry** position, unsigned int* outKey, void** outValue);
};
void PointerMap::GetNext(MapEntry** position, unsigned int* outKey, void** outValue)
{
    unsigned int bucket;
    {
        MapEntry* current = *position;
        *outKey = current->key;
        *outValue = current->value;
        if (current->next != 0)
        {
            *position = current->next;
        }
        else
        {
            bucket = GetBucket(current->key);
            ++bucket;
            for (; bucket < bucketCount; ++bucket)
            {
                current = buckets[bucket];
                if (current != 0)
                {
                    *position = current;
                    return;
                }
            }
            *position = 0;
        }
    }
}
}   // namespace f4m_140135b40

// @f4 0x140135cf0
// NiTMapBase<DFALL<NiTMapItem<unsigned int,TESFile *> >,unsigned int,TESFile *>::IsKeysEqual   nitmapbase.inl:181
namespace f4m_140135d00 {
bool NiTMapBase_IsKeysEqual(const void* context, unsigned int left, unsigned int right)
{
    return left == right;
}
}   // namespace f4m_140135d00

// @f4 0x140135d00
// NiTMapBase<DFALL<NiTMapItem<unsigned int,TESFile *> >,unsigned int,TESFile *>::KeyToHashIndex   nitmapbase.inl:171
namespace f4m_140135d10 {
struct HashTable {
    uint64_t unk00;
    uint32_t capacity;
};

// NiTMapBase_KeyToHashIndex: maps a key to a bucket index.  src: reasoned name (placeholder kept)
uint32_t NiTMapBase_KeyToHashIndex(HashTable* table, uint32_t key)
{
    return (uint32_t)((uint64_t)key % table->capacity);
}
}   // namespace f4m_140135d10

// @f4 0x140135d50
// NiTMap<unsigned int,TESFile *>::NewItem   nitmap.inl:26
namespace f4m_140135d60 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

class TESFile;
template <class Key, class Value>
class NiTMap;

template <class Key, class Value>
class NiTMapItem {
public:
    NiTMapItem* next;
    Key first;
    Value second;
};

// src: RTTI and modding community, map item allocation.
NiTMapItem<uint32_t, TESFile*>* NiTMap_NewItem(NiTMap<uint32_t, TESFile*>*)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    return static_cast<NiTMapItem<uint32_t, TESFile*>*>(MemoryManager_Allocate(&DAT_1438cc980, sizeof(NiTMapItem<uint32_t, TESFile*>), 0, false));
}
}   // namespace f4m_140135d60

// @f4 0x140135d90
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,TESFile *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsi   bstscattertable.h:148
namespace f4m_140135da0 {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor()
{
}
}   // namespace f4m_140135da0

// @f4 0x140135db0
// BSTSingletonExplicit<TESPageCache>::QInitialized   bstsingleton.h:341
namespace f4m_140135dc0 {
extern void* DAT_1458d3360;

bool BSTSingletonExplicit_QInitialized()
{
    return DAT_1458d3360 != 0;
}
}   // namespace f4m_140135dc0

// @f4 0x140135dc0
// BSTSingletonExplicit<TESPageCache>::QInstance   bstsingleton.h:336
namespace f4m_140135dd0 {
// A global singleton pointer.
extern void* DAT_1458d3360;

// Returns the singleton stored at DAT_1458d3360.
void* BSTSingletonExplicit_QInstance()
{
    return DAT_1458d3360;
}
}   // namespace f4m_140135dd0

// @f4 0x140135dd0
// BSTScatterTableDefaultKVStorage<unsigned int,TESFile *>::QKey   bstscattertable.h:1615
namespace f4m_140135de0 {
// Returns the object itself.
void* BSTScatterTableDefaultKVStorage_QKey(void* self) { return self; }
}   // namespace f4m_140135de0

// @f4 0x140135df0
// BSTScatterTableEntry<unsigned int,TESFile *,BSTScatterTableDefaultKVStorage>::QKey   bstscattertable.h:77
namespace f4m_140135e00 {
// Returns the object itself.
void* BSTScatterTableEntry_QKey(void* self) { return self; }
}   // namespace f4m_140135e00

// @f4 0x140135e10
// BSTHashMapBase<BSTHashMapTraits<unsigned int,TESFile *,BSTDefaultScatterTable<unsigned int,TESFile *> > >::QSize   bsthashmap.h:309
namespace f4m_140135e20 {
// Answers the span between the two boundary fields (+0x0C raised, +0x10 lowered).
int BSTHashMapBase_QSize(const int* bounds)
{
    return bounds[3] - bounds[4];
}
}   // namespace f4m_140135e20

// @f4 0x140135e20
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,TESFile *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsign   bstscattertable.h:1243
namespace f4m_140135e30 {
struct Record_140135e30
{
    unsigned int unk00;
    unsigned int unk04;
    unsigned int unk08;
};
unsigned int BSTScatterTableBase_QSizeImpl(const Record_140135e30* record)
{
    return record->unk04 - record->unk08;
}
}   // namespace f4m_140135e30

// @f4 0x140135e30
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,TESFile *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsi   bstscattertable.h:163
namespace f4m_140135e40 {
// src: reasoned name

extern unsigned char DAT_1436d59d0[];

void* BSTScatterTableKernel_QTerminatorAddr()
{
    return DAT_1436d59d0;
}
}   // namespace f4m_140135e40

// @f4 0x140135e60
// BSTScatterTableDefaultKVStorage<unsigned int,TESFile *>::QValue   bstscattertable.h:1616
namespace f4m_140135e70 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableDefaultKVStorage_QValue(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_140135e70

// @f4 0x140135e80
// BSTScatterTableEntry<unsigned int,TESFile *,BSTScatterTableDefaultKVStorage>::QValue   bstscattertable.h:78
namespace f4m_140135e90 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableEntry_QValue(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_140135e90

// @f4 0x140135ea0
// BSTSingletonExplicit<TESPageCache>::QinstancePtr   bstsingleton.h:306
namespace f4m_140135eb0 {
// src: reasoned name

extern unsigned char DAT_1458d3360[];

void* BSTSingletonExplicit_QinstancePtr()
{
    return DAT_1458d3360;
}
}   // namespace f4m_140135eb0

// @f4 0x140135ef0
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,TESFile *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsign   bstscattertable.h:916
#pragma push_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma push_macro("SCATTER_TABLE_COUNTS_DECLARED")
namespace f4m_140135f00 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void* MemoryManager_Allocate(void* manager, uint64_t size, uint32_t alignment, bool aligned);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void BSCRC32_GenerateCRC(uint32_t* hash, uint32_t key, uint32_t seed);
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
    typedef ScatterGrowSlot<uint32_t, 16> Slot;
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
}   // namespace f4m_140135f00
#pragma pop_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma pop_macro("SCATTER_TABLE_COUNTS_DECLARED")

// @f4 0x1401365d0
// BSSimpleList<FORM_GROUP *>::RemoveAll   bssimplelist.inl:19
namespace f4m_1401365e0 {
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

void BSSimpleList_RemoveAll(void** self, void (*fn)(void*, void*), void* ctx) {
    if (self[1] != nullptr) {
        void* next;
        do {
            void** node = static_cast<void**>(self[1]);
            next = node[1];
            node[1] = nullptr;
            if (fn != nullptr) {
                fn(self[1], ctx);
            } else {
                void* p = self[1];
                if (p != nullptr) {
                    BSSimpleList_RemoveAll(static_cast<void**>(p), nullptr, nullptr);
                    HeapFree(p);
                }
            }
            self[1] = next;
        } while (next != nullptr);
    }
    self[0] = nullptr;
}
}   // namespace f4m_1401365e0

// @f4 0x1401366a0
// NiTMapBase<DFALL<NiTMapItem<unsigned int,TESFile *> >,unsigned int,TESFile *>::RemoveAll   nitmapbase.inl:130
namespace f4m_1401366b0 {
struct HashChainNode { HashChainNode* next; };
// src: reasoned name; unlinks, destroys and frees every node in a bucket table.
void ClearVirtualHashChains(void* table)
{
    char* state = static_cast<char*>(table);
    for (unsigned int index = 0; index < *reinterpret_cast<unsigned int*>(state + 8); ++index) {
        while ((*reinterpret_cast<HashChainNode***>(state + 0x10))[index]) {
            HashChainNode** buckets = *reinterpret_cast<HashChainNode***>(state + 0x10);
            HashChainNode* node = buckets[index];
            buckets[index] = node->next;
            typedef void (*DisposeNode)(void*, HashChainNode*);
            void** vtable = *static_cast<void***>(table);
            ((DisposeNode)vtable[4])(table, node);
            vtable = *static_cast<void***>(table);
            ((DisposeNode)vtable[6])(table, node);
        }
    }
    *reinterpret_cast<unsigned int*>(state + 0x18) = 0;
}
}   // namespace f4m_1401366b0

// @f4 0x140136750
// NiTMapBase<DFALL<NiTMapItem<unsigned int,TESFile *> >,unsigned int,TESFile *>::RemoveAt   nitmapbase.inl:82
namespace f4m_140136760 {
// src: New Vegas Hash-map removal by key reference.
struct RMapItem
{
    RMapItem* m_pkNext;
    unsigned int m_key;
};

class RMapBase
{
  public:
    virtual void v00();
    virtual unsigned int KeyToHashIndex(unsigned int key);
    virtual bool IsKeysEqual(unsigned int key1, unsigned int key2);
    virtual void v0C();
    virtual void ClearValue(RMapItem* pkItem);
    virtual void v14();
    virtual void DeleteItem(RMapItem* pkItem);

    unsigned int m_uiHashSize;
    RMapItem** m_ppkHashTable;
    unsigned int m_uiCount;

    bool RemoveKey(unsigned int key);
};


bool RMapBase::RemoveKey(unsigned int key)
{
    unsigned int uiIndex = KeyToHashIndex(key);
    RMapItem* pkItem = m_ppkHashTable[uiIndex];
    if (pkItem)
    {
        if (IsKeysEqual(key, pkItem->m_key))
        {
            m_ppkHashTable[uiIndex] = pkItem->m_pkNext;
            ClearValue(pkItem);
            DeleteItem(pkItem);
            m_uiCount--;
            return true;
        }
        else
        {
            RMapItem* pkPrev = pkItem;
            RMapItem* pkCurr = pkPrev->m_pkNext;
            while (pkCurr && !IsKeysEqual(key, pkCurr->m_key))
            {
                pkPrev = pkCurr;
                pkCurr = pkCurr->m_pkNext;
            }
            if (pkCurr)
            {
                pkPrev->m_pkNext = pkCurr->m_pkNext;
                ClearValue(pkCurr);
                DeleteItem(pkCurr);
                m_uiCount--;
                return true;
            }
        }
    }
    return false;
}
}   // namespace f4m_140136760

// @f4 0x140136a30
// BSTArray<TESFile::InteriorCellOffsetDataStruct,BSTArrayHeapAllocator>::SetAllocSize   bstarray.inl:451
namespace f4m_140136a40 {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void BSTArray_SetAllocSize(uint32_t count);
};

void BSTArrayBase_SetAllocSize(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Resizes to the count, growing through the allocator.
void Array::BSTArray_SetAllocSize(uint32_t count)
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    BSTArrayBase_SetAllocSize(this, functor, oldCapacity, count, 12);
}
}   // namespace f4m_140136a40

// @f4 0x140136a90
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,TESFile *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsi   bstscattertable.h:370
namespace f4m_140136aa0 {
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
}   // namespace f4m_140136aa0

// @f4 0x140136de0
// NiTMapBase<DFALL<NiTMapItem<unsigned int,TESFile *> >,unsigned int,TESFile *>::SetAt   nitmapbase.inl:53
namespace f4m_140136df0 {
// src: New Vegas Hash-map insert or update reference.
struct AnimSequenceBase;
struct MapEntry
{
    MapEntry* m_pkNext;
    unsigned int m_uiKey;
    AnimSequenceBase* m_pkValue;
};

struct PointerMap
{
    virtual void Slot0();
    virtual unsigned int Hash(unsigned int key);
    virtual bool Equal(unsigned int key, unsigned int usKey);
    virtual void Slot3(MapEntry* node, unsigned int key, AnimSequenceBase* value);
    virtual void Slot4();
    virtual MapEntry* Slot5();
    unsigned int m_uiHashSize;
    MapEntry** m_ppkHashTable;
    unsigned int m_uiCount;
    void InsertOrUpdate(unsigned int key, AnimSequenceBase* value);
};


void PointerMap::InsertOrUpdate(unsigned int key, AnimSequenceBase* value)
{
    unsigned int index = Hash(key);
    MapEntry* item = m_ppkHashTable[index];
    unsigned int n = 0;
    while (item != 0)
    {
        n++;
        if (Equal(key, item->m_uiKey))
        {
            item->m_pkValue = value;
            return;
        }
        item = item->m_pkNext;
    }
    item = Slot5();
    Slot3(item, key, value);
    item->m_pkNext = m_ppkHashTable[index];
    m_ppkHashTable[index] = item;
    m_uiCount++;
}
}   // namespace f4m_140136df0

// @f4 0x140136f30
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,TESFile *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsign   bstscattertable.h:1077
namespace f4m_140136f40 {
// A hash map whose entry table sits at +0x20.
struct HashMap_140136f40
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC(uint32_t* hash, uint32_t key, uint32_t seed);
bool BSTScatterTableKernel_SetAt(HashMap_140136f40* map, void* entries, uint32_t hash, const uint32_t* key, void* value, bool* existed);
void BSTScatterTableBase_Rehash(HashMap_140136f40* map);

inline uint32_t CalcHash(const uint32_t& key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, key, 0);
    return hash;
}

void BSTScatterTableBase_SetAtImpl_3(HashMap_140136f40* map, const uint32_t* key, void* value)
{
    uint32_t hash = CalcHash(*key);
    bool existed;
    while (!BSTScatterTableKernel_SetAt(map, map->entries, hash, key, value, &existed))
    {
        BSTScatterTableBase_Rehash(map);
    }
}
}   // namespace f4m_140136f40

// @f4 0x1401371d0
// NiTMapBase<DFALL<NiTMapItem<unsigned int,TESFile *> >,unsigned int,TESFile *>::SetValue   nitmapbase.inl:189
namespace f4m_1401371e0 {
struct Self1401371e0 {
    long long unk00;
    int field08;
    int unk0C;
    long long field10;
};

// src: reasoned — set a dword at +8 and a qword at +0x10 on the second argument
void NiTMapBase_SetValue(void* owner, Self1401371e0* self, int a, long long b)
{
    self->field08 = a;
    self->field10 = b;
}
}   // namespace f4m_1401371e0
