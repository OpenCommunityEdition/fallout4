#include "f4_common.h"
#include "BSFixedString.h"
#include <intrin.h>
#include <new>
#include <stdlib.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <stdint.h>
#include <stdarg.h>
#include <stdio.h>
#include "BSScrapArray.h"
#include "BaseFormComponent.h"
#include <string.h>
#include "TESForm.h"
#include <typeinfo>

// @f4 0x140047b10
// BSTArray<BSTTuple<BGSKeyword *,unsigned int>,BSTArrayHeapAllocator>::Add<BGSKeyword *,unsigned int>   bstarray.inl:641
namespace f4m_140047b10 {
struct Entry {
    void* field_00;
    uint32_t field_08;
};

struct ArrayWrapper {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

uint32_t BSTArray_Add(ArrayWrapper* array, void* a, uint32_t b)
{
    uint32_t capacity = array->allocator.capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, capacity, sizeof(Entry));
    if (index != -1) {
        Entry* entry = &static_cast<Entry*>(array->allocator.data)[index];
        if (entry != 0) {
            entry->field_00 = a;
            entry->field_08 = b;
        }
    }
    return index;
}
}   // namespace f4m_140047b10

// @f4 0x140047b80
// AddUnique<BGSKeyword *,BSScrapArrayAllocator>   bstarrayalg.h:351
namespace f4m_140047b80 {
// AddUnique_f: returns the index of a value in a scrap array, appending the value first when it is not there yet;
// -1 when the array cannot grow. The array is a private stand-in of BSScrapArray (field names after CommonLibF4
// BSTArray.h); BSTArrayBase and the allocator functor come from include/.

// src: RTTI (class name); fields after CommonLibF4 BSTArray.h
class BSScrapArrayAllocator
{
public:
    uint8_t unknown000[0x8];
    void* _data;
    uint32_t _capacity;
};

const uint32_t kInvalidIndex = 0xFFFFFFFF;

template <class T>
struct ScrapArray
{
    T* data() { return static_cast<T*>(allocator._data); }

    uint32_t Find(const T& value)
    {
        uint32_t index = kInvalidIndex;
        for (uint32_t i = 0; i < base.size && index == kInvalidIndex; ++i)
        {
            if (data()[i] == value)
                index = i;
        }
        return index;
    }

    uint32_t PushBack(const T& value)
    {
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
        uint32_t index = base.AddUninitialized(functor, allocator._capacity, sizeof(T));
        if (index != kInvalidIndex)
            new (&data()[index]) T(value);
        return index;
    }

    uint32_t AddUnique_f(const T& value);

    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
};

template <class T>
uint32_t ScrapArray<T>::AddUnique_f(const T& value)
{
    uint32_t index = Find(value);
    if (index == kInvalidIndex)
        index = PushBack(value);
    return index;
}

class Item;

template uint32_t ScrapArray<Item*>::AddUnique_f(Item* const& value);
}   // namespace f4m_140047b80

// @f4 0x140047da0
// Find<BGSKeyword *,ArrayEqualFunctor<BGSKeyword *,BGSKeyword *>,BSScrapArrayAllocator,BGSKeyword *>   bstarrayalg.h:197
namespace f4m_140047da0 {
struct Resource;
struct ArrayAllocator;
struct ResourceArray
{
    ArrayAllocator* allocator;
    Resource** entries;
    uint32_t capacity;
    uint32_t growth;
    uint32_t count;

    int32_t Find_f(Resource* const& resource, uint32_t start) const;
};

int32_t ResourceArray::Find_f(Resource* const& resource, uint32_t start) const
{
    int32_t found = -1;
    for (uint32_t index = start; index < count && found == -1; ++index)
    {
        if (entries[index] == resource)
            found = index;
    }
    return found;
}
}   // namespace f4m_140047da0

// @f4 0x140047df0
// Find<BGSKeyword *,BSScrapArrayAllocator,BGSKeyword *>   bstarrayalg.h:220
namespace f4m_140047df0 {
// Find_2: linear search over a qword array; stand-in fields at the disassembly offsets (L11).
struct Arr140047df0 {
    void* vptr;
    void* data;
    uint32_t capacity;
    uint32_t reserved14;
    uint32_t size;
};

int Find_2(const Arr140047df0* self, const uint64_t* key) {
    int index = -1;
    for (uint32_t i = 0; i < self->size && index == -1; ++i)
        if (((const uint64_t*)self->data)[i] == *key) index = i;
    return index;
}
}   // namespace f4m_140047df0

// @f4 0x140047f70
// BSTScatterTableKernel<BSTScatterTableTraits<BGSAttachParentArray const *,BSTArray<BSTTuple<BGSKeyword *,unsigned int>,BSTArrayHeapAllocator> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHas   bstscattertable.h:342
namespace f4m_140047f70 {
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
}   // namespace f4m_140047f70

// @f4 0x140048000
// TESForm::InitItemTT<BGSKeyword,TESForm::DefaultFormIDResolver<BGSKeyword> >   tesform.h:1165
#pragma push_macro("F4_FORM_REFERENCE_BASE_DEFINED")
#pragma push_macro("F4_FORM_REFERENCE_BGSKeyword_DEFINED")
namespace f4m_140048000 {
class TESFile;
#ifndef F4_FORM_REFERENCE_BASE_DEFINED
#define F4_FORM_REFERENCE_BASE_DEFINED
template <class T>
union FormReference {
    uint32_t id;
    T* form;
};
#endif

#ifndef F4_FORM_REFERENCE_BGSKeyword_DEFINED
#define F4_FORM_REFERENCE_BGSKeyword_DEFINED
class BGSKeyword : public TESForm {};
#endif

extern TESFile* TESForm_GetFile(TESForm* owner, int index);
extern void TESForm_AddCompileIndex(uint32_t& id, TESFile* file);
extern TESForm* TESForm_GetFormByNumericID(uint32_t id);

bool TESForm_InitItemTT(FormReference<BGSKeyword>& reference, uint32_t& id, TESForm* owner)
{
    bool resolved = true;
    id = reference.id;
    if (id && owner) {
        TESForm_AddCompileIndex(id, TESForm_GetFile(owner, -1));
        TESForm* form = TESForm_GetFormByNumericID(id);
        reference.form = dynamic_cast<BGSKeyword*>(form);
        resolved = reference.form != 0;
    }
    return resolved;
}
}   // namespace f4m_140048000
#pragma pop_macro("F4_FORM_REFERENCE_BASE_DEFINED")
#pragma pop_macro("F4_FORM_REFERENCE_BGSKeyword_DEFINED")

// @f4 0x140048080
// BSTScatterTableBase<BSTScatterTableTraits<BGSAttachParentArray const *,BSTArray<BSTTuple<BGSKeyword *,unsigned int>,BSTArrayHeapAllocator> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashP   bstscattertable.h:962
#pragma push_macro("SCATTER_TABLE_COUNTS_DECLARED")
namespace f4m_140048080 {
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
}   // namespace f4m_140048080
#pragma pop_macro("SCATTER_TABLE_COUNTS_DECLARED")

// @f4 0x140048360
// BSTArray<BSTTuple<BGSKeyword *,unsigned int>,BSTArrayHeapAllocator>::BSTArray<BSTTuple<BGSKeyword *,unsigned int>,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_140048360 {
struct Task
{
    uint8_t unknown000[0x10];
    uint64_t state;
};

void BSTArrayHeapAllocator_ctor(Task* task);
void BSTArrayBase_ctor(uint64_t* state);

Task* BSTArray_ctor(Task* task)
{
    BSTArrayHeapAllocator_ctor(task);
    BSTArrayBase_ctor(&task->state);
    return task;
}
}   // namespace f4m_140048360

// @f4 0x140048550
// BSTArray<BSTTuple<BGSKeyword *,unsigned int>,BSTArrayHeapAllocator>::~BSTArray<BSTTuple<BGSKeyword *,unsigned int>,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_140048550 {
struct BSTTupleBGSKeywordUint;  // BSTTuple<BGSKeyword*,uint>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTTuple<BGSKeyword*,uint>, BSTArrayHeapAllocator>
struct BSTTupleBGSKeywordUintArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTTupleBGSKeywordUintArray::BSTArray_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_140048550

// @f4 0x1400485f0
// BSTScatterTableBase<BSTScatterTableTraits<BGSAttachParentArray const *,BSTArray<BSTTuple<BGSKeyword *,unsigned int>,BSTArrayHeapAllocator> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashP   bstscattertable.h:1024
namespace f4m_1400485f0 {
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
}   // namespace f4m_1400485f0

// @f4 0x140048790
// TESForm::DefaultFormIDResolver<BGSKeyword>::operator()   tesform.h:1147
namespace f4m_140048790 {
// TESForm_DefaultFormIDResolver_op_call: looks up the form for *a_formID and returns it if it is a BGSKeyword.

class BGSKeyword : public TESForm
{
};

TESForm* TESForm_GetFormByNumericID(uint32_t a_formID);

struct KeywordLookup
{
    BGSKeyword* TESForm_DefaultFormIDResolver_op_call(const uint32_t* a_formID);
};

BGSKeyword* KeywordLookup::TESForm_DefaultFormIDResolver_op_call(const uint32_t* a_formID)
{
    return dynamic_cast<BGSKeyword*>(TESForm_GetFormByNumericID(*a_formID));
}
}   // namespace f4m_140048790

// @f4 0x140048860
// BSTScatterTableEntry<BGSAttachParentArray const *,BSTArray<BSTTuple<BGSKeyword *,unsigned int>,BSTArrayHeapAllocator> *,BSTScatterTableDefaultKVStorage>::`scalar deleting destructor'
namespace f4m_140048860 {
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

// BSTScatterTableEntry<BGSAttachParentArray*, BSTArray<BSTTuple<BGSKeyword*,uint>,BSTArrayHeapAllocator>*>: one slot of the hash table.
struct BGSAttachParentArrayBSTArrayBSTTupleBGSKeywordUintBSTArrayHeapAllocatorEntry {
    void* key;
    void* value;
    BGSAttachParentArrayBSTArrayBSTTupleBGSKeywordUintBSTArrayHeapAllocatorEntry* next;

    // BSTScatterTableEntry::`scalar deleting destructor'  // src: modding community (Buffout 4 PDB)
    BGSAttachParentArrayBSTArrayBSTTupleBGSKeywordUintBSTArrayHeapAllocatorEntry* BSTScatterTableEntry_scalar_deleting_destructor(uint32_t flags);
};

// Destroys the entry (it only clears its link) and frees it when bit 0 of flags is set.
BGSAttachParentArrayBSTArrayBSTTupleBGSKeywordUintBSTArrayHeapAllocatorEntry* BGSAttachParentArrayBSTArrayBSTTupleBGSKeywordUintBSTArrayHeapAllocatorEntry::BSTScatterTableEntry_scalar_deleting_destructor(uint32_t flags)
{
    next = nullptr;
    if (flags & 1) {
        GetMemoryManager().MemoryManager_Deallocate(this, false);
    }
    return this;
}
}   // namespace f4m_140048860

// @f4 0x1400488b0
// BGSAttachParentArray::`scalar deleting destructor'
namespace f4m_1400488b0 {
class BGSAttachParentArray {
public:
    void* BGSAttachParentArray_scalar_deleting_destructor(unsigned int flags);
};

extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void BGSAttachParentArray_dtor(void* object);

void* BGSAttachParentArray::BGSAttachParentArray_scalar_deleting_destructor(unsigned int flags)
{
    BGSAttachParentArray_dtor(this);
    if (flags & 1u) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_1400488b0

// @f4 0x140048960
// BSTArray<BGSKeyword *,BSScrapArrayAllocator>::Add   bstarray.inl:584
namespace f4m_140048960 {
struct ScrapArray {
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
};

// Appends a pointer-sized element to a scrap-allocated array and returns its index.
uint32_t BSTArray_Add_2(ScrapArray* array, void** element)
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
}   // namespace f4m_140048960

// @f4 0x1400489c0
// BSTArray<BGSKeyword *,BSScrapArrayAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_1400489c0 {
class BSScrapArrayAllocator;

struct Outer {
    uint64_t f0;
    uint64_t f8;
    uint32_t count;
    uint32_t pad;
    BSTArrayBase array;
};

uint32_t BSTArray_AddUninitialized(Outer* self)
{
    uint32_t count = self->count;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> f((BSScrapArrayAllocator*)self);
    return self->array.AddUninitialized(f, count, 8);
}
}   // namespace f4m_1400489c0

// @f4 0x140048a00
// BSTArray<BSTTuple<BGSKeyword *,unsigned int>,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_140048a00 {
struct BSTTupleBGSKeywordUint;  // BSTTuple<BGSKeyword*,uint>

// BSTArray<BSTTuple<BGSKeyword*,uint>, BSTArrayHeapAllocator>
struct BSTTupleBGSKeywordUintArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTTupleBGSKeywordUintArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 16  /* sizeof(BSTTuple<BGSKeyword*,uint>) */);
}
}   // namespace f4m_140048a00

// @f4 0x140048a40
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSAttachParentArray const *,BSTArray<BSTTuple<BGSKeyword *,unsigned int>,BSTArrayHeapAllocator> *,BSTScatterTableDefaultKVStorage> >::Allocate   bstscattertable.h:1665
namespace f4m_140048a40 {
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

// BSTScatterTableEntry<BGSAttachParentArray*, BSTArray<BSTTuple<BGSKeyword*,uint>,BSTArrayHeapAllocator>*>: one slot of the hash table.
struct BGSAttachParentArrayBSTArrayBSTTupleBGSKeywordUintBSTArrayHeapAllocatorEntry {
    void* key;
    void* value;
    BGSAttachParentArrayBSTArrayBSTTupleBGSKeywordUintBSTArrayHeapAllocatorEntry* next;
};

// BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSAttachParentArray*, BSTArray<BSTTuple<BGSKeyword*,uint>,BSTArrayHeapAllocator>*>>
struct BGSAttachParentArrayBSTArrayBSTTupleBGSKeywordUintBSTArrayHeapAllocatorEntryAllocator {
    // BSTScatterTableHeapAllocator::Allocate  // src: modding community (Buffout 4 PDB)
    void* BSTScatterTableHeapAllocator_Allocate(uint32_t count);
};

// Allocates the entry block for count entries.
void* BGSAttachParentArrayBSTArrayBSTTupleBGSKeywordUintBSTArrayHeapAllocatorEntryAllocator::BSTScatterTableHeapAllocator_Allocate(uint32_t count)
{
    return GetMemoryManager().MemoryManager_Allocate(count * sizeof(BGSAttachParentArrayBSTArrayBSTTupleBGSKeywordUintBSTArrayHeapAllocatorEntry), 0, false);
}
}   // namespace f4m_140048a40

// @f4 0x140048b00
// BSTArray<BSTTuple<BGSKeyword *,unsigned int>,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_140048b00 {
struct BSTTupleBGSKeywordUint;  // BSTTuple<BGSKeyword*,uint>

// BSTArray<BSTTuple<BGSKeyword*,uint>, BSTArrayHeapAllocator>
struct BSTTupleBGSKeywordUintArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTTupleBGSKeywordUintArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140048b00

// @f4 0x140048cb0
// BGSAttachParentArray::CopyComponent   bgsattachparentarray.h:50
namespace f4m_140048cb0 {
// Does nothing (an empty override or callback).
void BGSAttachParentArray_CopyComponent()
{
}
}   // namespace f4m_140048cb0

// @f4 0x140048cc0
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSAttachParentArray const *,BSTArray<BSTTuple<BGSKeyword *,unsigned int>,BSTArrayHeapAllocator> *,BSTScatterTableDefaultKVStorage> >::Deallocate   bstscattertable.h:1666
namespace f4m_140048cc0 {
struct MemoryManager;
struct ContainerAllocator;

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* allocation, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate(ContainerAllocator*, void* allocation)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    return MemoryManager_Deallocate(&DAT_1438cc980, allocation, false);
}
}   // namespace f4m_140048cc0

// @f4 0x140048d40
// BSTScatterTableKernel<BSTScatterTableTraits<BGSAttachParentArray const *,BSTArray<BSTTuple<BGSKeyword *,unsigned int>,BSTArrayHeapAllocator> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHas   bstscattertable.h:301
namespace f4m_140048d40 {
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

HashNode* BSTScatterTableKernel_GetAt_2(HashTable* table, HashNode* buckets, uint32_t hash, KeyReference* key)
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
}   // namespace f4m_140048d40

// @f4 0x140048da0
// BSTScatterTableBase<BSTScatterTableTraits<BGSAttachParentArray const *,BSTArray<BSTTuple<BGSKeyword *,unsigned int>,BSTArrayHeapAllocator> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashP   bstscattertable.h:1133
namespace f4m_140048da0 {
struct Entry
{
    const void* key;
    void* value;
    Entry* next;
};

struct ScatterTable
{
    uint32_t freeCount;
    uint32_t capacity;
    uint32_t nextFree;
    uint32_t allocatorFlags;
    Entry* chainEnd;
    void* allocator;
    Entry* entries;
};

void BSCRC32_GenerateCRC(uint32_t* hash, const void* key, uint32_t seed);

inline bool FindEntry(const ScatterTable* table, const uint32_t& hash,
                      const void* const& key, Entry*& found)
{
    Entry* entries = table->entries;
    found = 0;
    if (entries)
    {
        const size_t mask = table->capacity - 1;
        Entry* entry = entries + (mask & hash);
        if (entry && entry->next)
        {
            do
            {
                if (entry->key == key)
                {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != table->chainEnd);
        }
    }
    return found != 0;
}

bool BSTScatterTableBase_GetAtImpl(const ScatterTable* table, const void* const& key, void*& value)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, key, 0);

    Entry* found;
    const bool exists = FindEntry(table, hash, key, found);
    if (exists)
        value = found->value;
    return exists;
}
}   // namespace f4m_140048da0

// @f4 0x140048e50
// BGSAttachParentArray::GetFormComponentType   bgsattachparentarray.h:36
namespace f4m_140048e50 {
class BGSAttachParentArray;

unsigned int BGSAttachParentArray_GetFormComponentType(const BGSAttachParentArray*)
{
    return 0x41505041u;
}
}   // namespace f4m_140048e50

// @f4 0x140048e60
// BaseFormComponent::GetFormComponentType   baseformcomponent.h:43
namespace f4m_140048e60 {
// Base class of the form data components (RTTI). Only the virtuals this
// function needs are declared here.
class BaseFormComponent
{
public:
	virtual ~BaseFormComponent();
	virtual int BaseFormComponent_GetFormComponentType();
};

// Base implementation: returns zero.
int BaseFormComponent::BaseFormComponent_GetFormComponentType()
{
	return 0;
}
}   // namespace f4m_140048e60

// @f4 0x140048e70
// BSTScatterTableKernel<BSTScatterTableTraits<BGSAttachParentArray const *,BSTArray<BSTTuple<BGSKeyword *,unsigned int>,BSTArrayHeapAllocator> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHas   bstscattertable.h:236
namespace f4m_140048e70 {
// BSTScatterTableEntry<BGSAttachParentArray*, BSTArray<BSTTuple<BGSKeyword*,uint>,BSTArrayHeapAllocator>*>: one slot of the hash table.
struct BGSAttachParentArrayBSTArrayBSTTupleBGSKeywordUintBSTArrayHeapAllocatorEntry {
    void* key;
    void* value;
    BGSAttachParentArrayBSTArrayBSTTupleBGSKeywordUintBSTArrayHeapAllocatorEntry* next;
};

// BSTScatterTableKernel for keys BGSAttachParentArray* and values BSTArray<BSTTuple<BGSKeyword*,uint>,BSTArrayHeapAllocator>*: the counts of a hash table.
struct BGSAttachParentArrayBSTArrayBSTTupleBGSKeywordUintBSTArrayHeapAllocatorEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BGSAttachParentArrayBSTArrayBSTTupleBGSKeywordUintBSTArrayHeapAllocatorEntry* BSTScatterTableKernel_GetNewEntry(BGSAttachParentArrayBSTArrayBSTTupleBGSKeywordUintBSTArrayHeapAllocatorEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BGSAttachParentArrayBSTArrayBSTTupleBGSKeywordUintBSTArrayHeapAllocatorEntry* BGSAttachParentArrayBSTArrayBSTTupleBGSKeywordUintBSTArrayHeapAllocatorEntryKernel::BSTScatterTableKernel_GetNewEntry(BGSAttachParentArrayBSTArrayBSTTupleBGSKeywordUintBSTArrayHeapAllocatorEntry* entries)
{
    BGSAttachParentArrayBSTArrayBSTTupleBGSKeywordUintBSTArrayHeapAllocatorEntry* entry = nullptr;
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
}   // namespace f4m_140048e70

// @f4 0x140048f40
// BGSAttachParentArray::InitializeDataComponent   bgsattachparentarray.h:38
namespace f4m_140048f40 {
// Does nothing (an empty override or callback).
void BGSAttachParentArray_InitializeDataComponent()
{
}
}   // namespace f4m_140048f40

// @f4 0x140048f50
// BSTScatterTableKernel<BSTScatterTableTraits<BGSAttachParentArray const *,BSTArray<BSTTuple<BGSKeyword *,unsigned int>,BSTArrayHeapAllocator> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHas   bstscattertable.h:701
namespace f4m_140048f50 {
struct ArrayObject
{
    int32_t unk0;   
    int32_t count;  
};

void BSTScatterTableKernel_InitializeTable(ArrayObject* obj, void** data)
{
    if (!data)
        return;
    if (obj->count == 0)
        return;

    void** p = (void**)((uint8_t*)data + 0x10);
    int count = obj->count;
    while (count--)
    {
        *p = nullptr;
        p = (void**)((uint8_t*)p + 0x18);
    }
}
}   // namespace f4m_140048f50

// @f4 0x140049370
// BSTArray<BSTTuple<BGSKeyword *,unsigned int>,BSTArrayHeapAllocator>::MoveItems   bstarray.inl:1478
namespace f4m_140049370 {
struct BSTTupleBGSKeywordUint;  // BSTTuple<BGSKeyword*,uint>

// BSTArray<BSTTuple<BGSKeyword*,uint>, BSTArrayHeapAllocator>
struct BSTTupleBGSKeywordUintArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTTupleBGSKeywordUintArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, 16  /* sizeof(BSTTuple<BGSKeyword*,uint>) */);
}
}   // namespace f4m_140049370

// @f4 0x1400493a0
// BSTScatterTableKernel<BSTScatterTableTraits<BGSAttachParentArray const *,BSTArray<BSTTuple<BGSKeyword *,unsigned int>,BSTArrayHeapAllocator> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHas   bstscattertable.h:148
namespace f4m_1400493a0 {
void BSTScatterTableKernel_NoOpFunctor()
{
}
}   // namespace f4m_1400493a0

// @f4 0x1400493b0
// BSTScatterTableDefaultKVStorage<BGSAttachParentArray const *,BSTArray<BSTTuple<BGSKeyword *,unsigned int>,BSTArrayHeapAllocator> *>::QKey   bstscattertable.h:1615
namespace f4m_1400493b0 {
// src: reasoned; hands back the object it is given.
void* BSTScatterTableDefaultKVStorage_QKey(void* self)
{
    return self;
}
}   // namespace f4m_1400493b0

// @f4 0x1400493c0
// BSTScatterTableEntry<BGSAttachParentArray const *,BSTArray<BSTTuple<BGSKeyword *,unsigned int>,BSTArrayHeapAllocator> *,BSTScatterTableDefaultKVStorage>::QKey   bstscattertable.h:77
namespace f4m_1400493c0 {
// Returns the given object unchanged.
void* BSTScatterTableEntry_QKey(void* object)
{
    return object;
}
}   // namespace f4m_1400493c0

// @f4 0x1400493e0
// BSTHashMapBase<BSTHashMapTraits<BGSAttachParentArray const *,BSTArray<BSTTuple<BGSKeyword *,unsigned int>,BSTArrayHeapAllocator> *,BSTDefaultScatterTable<BGSAttachParentArray const *,BSTArray<BSTTuple   bsthashmap.h:309
namespace f4m_1400493e0 {
// Answers the span between the two boundary fields (+0x0C raised, +0x10 lowered).
int BSTHashMapBase_QSize(const int* bounds)
{
    return bounds[3] - bounds[4];
}
}   // namespace f4m_1400493e0

// @f4 0x1400493f0
// BSTScatterTableBase<BSTScatterTableTraits<BGSAttachParentArray const *,BSTArray<BSTTuple<BGSKeyword *,unsigned int>,BSTArrayHeapAllocator> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashP   bstscattertable.h:1243
namespace f4m_1400493f0 {
struct F4Struct
{
    uint8_t unknown000[4];
    uint32_t unknown004;
    uint32_t unknown008;
};

uint32_t BSTScatterTableBase_QSizeImpl(const F4Struct* object)
{
    return object->unknown004 - object->unknown008;
}
}   // namespace f4m_1400493f0

// @f4 0x140049400
// BSTScatterTableKernel<BSTScatterTableTraits<BGSAttachParentArray const *,BSTArray<BSTTuple<BGSKeyword *,unsigned int>,BSTArrayHeapAllocator> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHas   bstscattertable.h:163
namespace f4m_140049400 {
// src: reasoned name

extern unsigned char DAT_1436cdf40[];

void* BSTScatterTableKernel_QTerminatorAddr()
{
    return DAT_1436cdf40;
}
}   // namespace f4m_140049400

// @f4 0x140049410
// BSTScatterTableDefaultKVStorage<BGSAttachParentArray const *,BSTArray<BSTTuple<BGSKeyword *,unsigned int>,BSTArrayHeapAllocator> *>::QValue   bstscattertable.h:1616
namespace f4m_140049410 {
struct NodeLinks
{
    void* unk00;
    void* unk08;
};

void* BSTScatterTableDefaultKVStorage_QValue(NodeLinks* self)
{
    return &self->unk08;
}
}   // namespace f4m_140049410

// @f4 0x140049420
// BSTScatterTableEntry<BGSAttachParentArray const *,BSTArray<BSTTuple<BGSKeyword *,unsigned int>,BSTArrayHeapAllocator> *,BSTScatterTableDefaultKVStorage>::QValue   bstscattertable.h:78
namespace f4m_140049420 {
struct NodeLinksB
{
    void* unk00;
    void* unk08;
};

void* BSTScatterTableEntry_QValue(NodeLinksB* self)
{
    return &self->unk08;
}
}   // namespace f4m_140049420

// @f4 0x140049460
// BSTScatterTableBase<BSTScatterTableTraits<BGSAttachParentArray const *,BSTArray<BSTTuple<BGSKeyword *,unsigned int>,BSTArrayHeapAllocator> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashP   bstscattertable.h:916
#pragma push_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma push_macro("SCATTER_TABLE_COUNTS_DECLARED")
namespace f4m_140049460 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void* MemoryManager_Allocate(void* manager, uint64_t size, uint32_t alignment, bool aligned);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void BSCRC32_GenerateCRC(uint32_t* hash, uint64_t key, uint32_t seed);
extern bool BSTScatterTableKernel_SetAt_2(unsigned char* table, void* entries, uint32_t hash, const void* item);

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
                BSTScatterTableKernel_SetAt_2(table, entries, hash, slot->item);
            }
        }
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, oldEntries, false);
    }
}
}   // namespace f4m_140049460
#pragma pop_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma pop_macro("SCATTER_TABLE_COUNTS_DECLARED")

// @f4 0x140049570
// BSTArray<BSTTuple<BGSKeyword *,unsigned int>,BSTArrayHeapAllocator>::Remove   bstarray.inl:1040
namespace f4m_140049570 {
struct ArrayStorage {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase elements;
};

void BSTArray_Remove(ArrayStorage* array, uint32_t first, uint32_t count)
{
    if (count == array->elements.size) {
        if (array->allocator.data)
            array->elements.size = 0;
    } else {
        array->elements.MoveItems(array->allocator.data, first, first + count,
                                  array->elements.size - first - count, 16);
        array->elements.size -= count;
    }
}
}   // namespace f4m_140049570

// @f4 0x1400496d0
// BSTScatterTableKernel<BSTScatterTableTraits<BGSAttachParentArray const *,BSTArray<BSTTuple<BGSKeyword *,unsigned int>,BSTArrayHeapAllocator> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHas   bstscattertable.h:370
namespace f4m_1400496d0 {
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

bool BSTScatterTableKernel_SetAt_2(HashTable* table, HashEntry* entries, uint32_t hash, const HashEntry* entry)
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
}   // namespace f4m_1400496d0

// @f4 0x140049820
// BSTScatterTableBase<BSTScatterTableTraits<BGSAttachParentArray const *,BSTArray<BSTTuple<BGSKeyword *,unsigned int>,BSTArrayHeapAllocator> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashP   bstscattertable.h:1077
namespace f4m_140049820 {
// The key and value object types are opaque here: only their addresses are used.
struct BGSAttachParentArray;              // src: PDB 1.10.155
struct AttachParentValueArray;            // src: PDB 1.10.155 (BSTArray<BSTTuple<BGSKeyword*, unsigned int>, BSTArrayHeapAllocator>)

// src: PDB 1.10.155 (BSTScatterTableBase for BGSAttachParentArray keys)
struct AttachParentScatterTable
{
    char reserved[0x20];
    void* pTable;                         // +0x20
};

struct NoOpPreviousValueFunctor {};       // src: PDB 1.10.155

unsigned int* BSCRC32_GenerateCRC(unsigned int* out, unsigned __int64 data, unsigned int seed);  // src: PDB 1.10.155 (BSCRC32::GenerateCRC)
bool BSTScatterTableKernel_SetAt(AttachParentScatterTable* self, void* table, unsigned int crc,
                   const BGSAttachParentArray** key, AttachParentValueArray** value,
                   NoOpPreviousValueFunctor* functor);  // src: PDB 1.10.155 (SetAt)
void BSTScatterTableBase_Rehash(AttachParentScatterTable* self);     // src: PDB 1.10.155 (Rehash)

// BSTScatterTableBase<...>::SetAtImpl  // src: PDB 1.10.155
bool BSTScatterTableBase_SetAtImpl_2(AttachParentScatterTable* self, const BGSAttachParentArray** aKey,
                   AttachParentValueArray** aValue)
{
    unsigned int aiCRC;
    BSCRC32_GenerateCRC(&aiCRC, (unsigned __int64)*aKey, 0);
    unsigned int v6 = aiCRC;
    NoOpPreviousValueFunctor functor;
    bool result = BSTScatterTableKernel_SetAt(self, self->pTable, v6, aKey, aValue, &functor);
    while ( !result )
    {
        BSTScatterTableBase_Rehash(self);
        result = BSTScatterTableKernel_SetAt(self, self->pTable, v6, aKey, aValue, &functor);
    }
    return result;
}
}   // namespace f4m_140049820
