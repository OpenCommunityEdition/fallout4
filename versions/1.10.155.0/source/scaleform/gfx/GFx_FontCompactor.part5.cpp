#include "f4_common.h"
#include <f4_common.h>
#include <stdint.h>
#include <intrin.h>
#include <windows.h>
#include <new>
#include <stddef.h>
#include <string.h>

// @f4 0x142424d80
// Scaleform::ArrayPagedBase<Scaleform::GFx::FontCompactor::ContourType,6,64,Scaleform::AllocatorPagedGH_POD<Scaleform::GFx::FontCompactor::ContourType,261> >::~ArrayPagedBase<Scaleform::GFx::FontCompact   sf_arraypaged.h:143
namespace f4m_142424d90 {
void Scaleform_ArrayPagedBase_ClearAndRelease();

void Scaleform_ArrayPagedBase_dtor(void)
{
    Scaleform_ArrayPagedBase_ClearAndRelease();
    return;
}
}   // namespace f4m_142424d90

// @f4 0x142424d90
// Scaleform::ArrayPagedBase<Scaleform::GFx::FontCompactor::GlyphInfoType,6,64,Scaleform::AllocatorPagedGH_POD<Scaleform::GFx::FontCompactor::GlyphInfoType,261> >::~ArrayPagedBase<Scaleform::GFx::FontCom   sf_arraypaged.h:143
namespace f4m_142424da0 {
void Scaleform_ArrayPagedBase_ClearAndRelease_2();

void Scaleform_ArrayPagedBase_dtor_2(void)
{
    Scaleform_ArrayPagedBase_ClearAndRelease_2();
    return;
}
}   // namespace f4m_142424da0

// @f4 0x142424da0
// Scaleform::ArrayPagedBase<Scaleform::GFx::FontCompactor::KerningPairType,6,64,Scaleform::AllocatorPagedGH_POD<Scaleform::GFx::FontCompactor::KerningPairType,261> >::~ArrayPagedBase<Scaleform::GFx::Fon   sf_arraypaged.h:143
namespace f4m_142424db0 {
void Scaleform_ArrayPagedBase_ClearAndRelease_3();

void Scaleform_ArrayPagedBase_dtor_3(void)
{
    Scaleform_ArrayPagedBase_ClearAndRelease_3();
    return;
}
}   // namespace f4m_142424db0

// @f4 0x142424db0
// Scaleform::ArrayPagedBase<Scaleform::GFx::FontCompactor::VertexType,6,64,Scaleform::AllocatorPagedGH_POD<Scaleform::GFx::FontCompactor::VertexType,261> >::~ArrayPagedBase<Scaleform::GFx::FontCompactor   sf_arraypaged.h:143
namespace f4m_142424dc0 {
void Scaleform_ArrayPagedBase_ClearAndRelease_4();

void Scaleform_ArrayPagedBase_dtor_4(void)
{
    Scaleform_ArrayPagedBase_ClearAndRelease_4();
    return;
}
}   // namespace f4m_142424dc0

// @f4 0x142424e60
// Scaleform::HashSet<Scaleform::GFx::FontCompactor::ContourKeyType,Scaleform::GFx::FontCompactor::ContourKeyType,Scaleform::GFx::FontCompactor::ContourKeyType,Scaleform::AllocatorGH<Scaleform::GFx::Font   sf_hash.h:919
namespace f4m_142424e70 {
extern "C" {
extern void* Scaleform_Memory_pGlobalHeap;
}

struct AllocVtbl {
    void* reserved[12];
    void (*deallocate)(void*, void*);
};

struct Allocator {
    AllocVtbl* vtbl;
};

struct Element {
    int64_t index;
    int64_t unk08;
    int64_t unk10;
    int64_t unk18;
};

struct Block {
    void* unk00;
    uint64_t count;
    Element elements[1];
};

struct Target {
    Block* data;
};

void Scaleform_HashSet_dtor_2(Target* self)
{
    if (self->data) {
        uint64_t n = self->data->count;
        for (uint64_t i = 0; i <= n; ++i) {
            if (self->data->elements[i].index != -2) {
                self->data->elements[i].index = -2;
            }
        }
        if (self->data) {
            Allocator* alloc = (Allocator*)Scaleform_Memory_pGlobalHeap;
            alloc->vtbl->deallocate(alloc, self->data);
        }
        self->data = nullptr;
    }
}
}   // namespace f4m_142424e70

// @f4 0x142424ec0
// Scaleform::HashSet<Scaleform::GFx::FontCompactor::GlyphKeyType,Scaleform::GFx::FontCompactor::GlyphKeyType,Scaleform::GFx::FontCompactor::GlyphKeyType,Scaleform::AllocatorGH<Scaleform::GFx::FontCompac   sf_hash.h:919
namespace f4m_142424ed0 {
// Clears every slot of an open-addressed table (marks it empty) and frees the table block.

class HeapAllocator
{
public:
    virtual void Func00();
    virtual void Func01();
    virtual void Func02();
    virtual void Func03();
    virtual void Func04();
    virtual void Func05();
    virtual void Func06();
    virtual void Func07();
    virtual void Func08();
    virtual void Func09();
    virtual void Func10();
    virtual void Func11();
    virtual void Deallocate(void* block);
};

extern HeapAllocator* Scaleform_Memory_pGlobalHeap;

struct WideTableEntry_142424ed0
{
    unsigned long long key;
    void* value;
    void* extra;
    void* next;
};

struct TableData_1420691b0_142424ed0
{
    void* reserved;
    unsigned long long lastIndex;
    WideTableEntry_142424ed0 entries[1];
};

struct WideTableOwner_142424ed0
{
    TableData_1420691b0_142424ed0* data;
};

void Scaleform_HashSet_dtor_3(WideTableOwner_142424ed0* owner)
{
    if (owner->data != 0)
    {
        unsigned long long lastIndex = owner->data->lastIndex;
        for (unsigned long long i = 0; i <= lastIndex; ++i)
        {
            if (owner->data->entries[i].key != 0xfffffffffffffffeULL)
            {
                owner->data->entries[i].key = 0xfffffffffffffffeULL;
            }
        }
        if (owner->data != 0)
        {
            Scaleform_Memory_pGlobalHeap->Deallocate(owner->data);
        }
        owner->data = 0;
    }
}
}   // namespace f4m_142424ed0

// @f4 0x142424f80
// Scaleform::HashSetBase<Scaleform::GFx::FontCompactor::ContourKeyType,Scaleform::GFx::FontCompactor::ContourKeyType,Scaleform::GFx::FontCompactor::ContourKeyType,Scaleform::AllocatorGH<Scaleform::GFx::   sf_hash.h:202
namespace f4m_142424f90 {
// Clears every slot of an open-addressed table (marks it empty) and frees the table block.

class HeapAllocator
{
public:
    virtual void Func00();
    virtual void Func01();
    virtual void Func02();
    virtual void Func03();
    virtual void Func04();
    virtual void Func05();
    virtual void Func06();
    virtual void Func07();
    virtual void Func08();
    virtual void Func09();
    virtual void Func10();
    virtual void Func11();
    virtual void Deallocate(void* block);
};

extern HeapAllocator* Scaleform_Memory_pGlobalHeap;

struct WideTableEntry_142424f90
{
    unsigned long long key;
    void* value;
    void* extra;
    void* next;
};

struct TableData_1420691b0_142424f90
{
    void* reserved;
    unsigned long long lastIndex;
    WideTableEntry_142424f90 entries[1];
};

struct WideTableOwner_142424f90
{
    TableData_1420691b0_142424f90* data;
};

void Scaleform_HashSetBase_dtor_2(WideTableOwner_142424f90* owner)
{
    if (owner->data != 0)
    {
        unsigned long long lastIndex = owner->data->lastIndex;
        for (unsigned long long i = 0; i <= lastIndex; ++i)
        {
            if (owner->data->entries[i].key != 0xfffffffffffffffeULL)
            {
                owner->data->entries[i].key = 0xfffffffffffffffeULL;
            }
        }
        if (owner->data != 0)
        {
            Scaleform_Memory_pGlobalHeap->Deallocate(owner->data);
        }
        owner->data = 0;
    }
}
}   // namespace f4m_142424f90

// @f4 0x142424fe0
// Scaleform::HashSetBase<Scaleform::GFx::FontCompactor::GlyphKeyType,Scaleform::GFx::FontCompactor::GlyphKeyType,Scaleform::GFx::FontCompactor::GlyphKeyType,Scaleform::AllocatorGH<Scaleform::GFx::FontCo   sf_hash.h:202
namespace f4m_142424ff0 {
struct ResourceHeap;
struct ResourceHeapDispatch
{
    void* allocationMethods[12];
    void (*free)(ResourceHeap* heap, void* memory);
};

struct ResourceHeap
{
    const ResourceHeapDispatch* dispatch;
    void Free(void* memory) { dispatch->free(this, memory); }
};

extern ResourceHeap* Scaleform_Memory_pGlobalHeap;

struct ResourceHashEntry
{
    static const intptr_t Empty = -2;
    intptr_t next;
    size_t hash;
    const void* key;
    void* value;

    void Clear()
    {
        if (next != Empty)
            next = Empty;
    }
};

struct ResourceHashStorage
{
    size_t count;
    size_t bucketMask;
    ResourceHashEntry entries[1];
};

struct ResourceHash
{
    ResourceHashStorage* storage;

    void Scaleform_HashSetBase_dtor_3();
};

void ResourceHash::Scaleform_HashSetBase_dtor_3()
{
    if (storage)
    {
        const size_t mask = storage->bucketMask;
        for (size_t index = 0; index <= mask; ++index)
            storage->entries[index].Clear();

        ResourceHashStorage* allocation = storage;
        if (allocation)
            Scaleform_Memory_pGlobalHeap->Free(allocation);
        storage = 0;
    }
}
}   // namespace f4m_142424ff0

// @f4 0x142425310
// Scaleform::RefCountBaseNTS<Scaleform::GFx::FontCompactor,261>::`scalar deleting destructor'
namespace f4m_142425320 {
class MemoryHeap
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Unknown04();
	virtual void Unknown05();
	virtual void Unknown06();
	virtual void Unknown07();
	virtual void Unknown08();
	virtual void Unknown09();
	virtual void Unknown10();
	virtual void Unknown11();
	virtual void Deallocate(void* apMemory);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
void Scaleform_RefCountNTSImplCore_dtor(void* apThis);

void* Scaleform_RefCountBaseNTS_scalar_deleting_destructor(void* apThis, unsigned int auiFlags)
{
	Scaleform_RefCountNTSImplCore_dtor(apThis);
	if (auiFlags & 1)
		Scaleform_Memory_pGlobalHeap->Deallocate(apThis);
	return apThis;
}
}   // namespace f4m_142425320

// @f4 0x142425a60
// Scaleform::HashSetBase<Scaleform::GFx::FontCompactor::ContourKeyType,Scaleform::GFx::FontCompactor::ContourKeyType,Scaleform::GFx::FontCompactor::ContourKeyType,Scaleform::AllocatorGH<Scaleform::GFx::   sf_hash.h:236
namespace f4m_142425a70 {
// Clears every slot of an open-addressed table (marks it empty) and frees the table block.

class HeapAllocator
{
public:
    virtual void Func00();
    virtual void Func01();
    virtual void Func02();
    virtual void Func03();
    virtual void Func04();
    virtual void Func05();
    virtual void Func06();
    virtual void Func07();
    virtual void Func08();
    virtual void Func09();
    virtual void Func10();
    virtual void Func11();
    virtual void Deallocate(void* block);
};

extern HeapAllocator* Scaleform_Memory_pGlobalHeap;

struct WideTableEntry_142425a70
{
    unsigned long long key;
    void* value;
    void* extra;
    void* next;
};

struct TableData_1420691b0_142425a70
{
    void* reserved;
    unsigned long long lastIndex;
    WideTableEntry_142425a70 entries[1];
};

struct WideTableOwner_142425a70
{
    TableData_1420691b0_142425a70* data;
};

void Scaleform_HashSetBase_Clear_2(WideTableOwner_142425a70* owner)
{
    if (owner->data != 0)
    {
        unsigned long long lastIndex = owner->data->lastIndex;
        for (unsigned long long i = 0; i <= lastIndex; ++i)
        {
            if (owner->data->entries[i].key != 0xfffffffffffffffeULL)
            {
                owner->data->entries[i].key = 0xfffffffffffffffeULL;
            }
        }
        if (owner->data != 0)
        {
            Scaleform_Memory_pGlobalHeap->Deallocate(owner->data);
        }
        owner->data = 0;
    }
}
}   // namespace f4m_142425a70

// @f4 0x142425ac0
// Scaleform::HashSetBase<Scaleform::GFx::FontCompactor::GlyphKeyType,Scaleform::GFx::FontCompactor::GlyphKeyType,Scaleform::GFx::FontCompactor::GlyphKeyType,Scaleform::AllocatorGH<Scaleform::GFx::FontCo   sf_hash.h:236
namespace f4m_142425ad0 {
// Clears every slot of an open-addressed table (marks it empty) and frees the table block.

class HeapAllocator
{
public:
    virtual void Func00();
    virtual void Func01();
    virtual void Func02();
    virtual void Func03();
    virtual void Func04();
    virtual void Func05();
    virtual void Func06();
    virtual void Func07();
    virtual void Func08();
    virtual void Func09();
    virtual void Func10();
    virtual void Func11();
    virtual void Deallocate(void* block);
};

extern HeapAllocator* Scaleform_Memory_pGlobalHeap;

struct WideTableEntry_142425ad0
{
    unsigned long long key;
    void* value;
    void* extra;
    void* next;
};

struct TableData_1420691b0_142425ad0
{
    void* reserved;
    unsigned long long lastIndex;
    WideTableEntry_142425ad0 entries[1];
};

struct WideTableOwner_142425ad0
{
    TableData_1420691b0_142425ad0* data;
};

void Scaleform_HashSetBase_Clear_3(WideTableOwner_142425ad0* owner)
{
    if (owner->data != 0)
    {
        unsigned long long lastIndex = owner->data->lastIndex;
        for (unsigned long long i = 0; i <= lastIndex; ++i)
        {
            if (owner->data->entries[i].key != 0xfffffffffffffffeULL)
            {
                owner->data->entries[i].key = 0xfffffffffffffffeULL;
            }
        }
        if (owner->data != 0)
        {
            Scaleform_Memory_pGlobalHeap->Deallocate(owner->data);
        }
        owner->data = 0;
    }
}
}   // namespace f4m_142425ad0

// @f4 0x142425c20
// Scaleform::ArrayPagedBase<Scaleform::GFx::FontCompactor::ContourType,6,64,Scaleform::AllocatorPagedGH_POD<Scaleform::GFx::FontCompactor::ContourType,261> >::ClearAndRelease   sf_arraypaged.h:155
namespace f4m_142425c30 {
// Scaleform_ArrayPagedBase_ClearAndRelease: empties a paged array and gives its memory back: every page from the last to the first, then the
// page table, goes to the global heap in Scaleform_Memory_pGlobalHeap (its virtual at +0x60); all counts and the table pointer are
// reset. Written after the Scaleform GFx source (private reference); the array and the heap are private stand-ins with
// names of our own.

class MemoryHeap
{
public:
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060(void* block);   // gives a block back
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;   // the global heap

inline void FreeBlock(void* block)
{
    if (block)
        Scaleform_Memory_pGlobalHeap->unknown060(block);
}

struct PagedArray
{
    void Scaleform_ArrayPagedBase_ClearAndRelease();

    uint8_t unknown000[0x8];
    uint64_t size;
    uint64_t pageCount;
    uint64_t pageCapacity;
    void** pages;
};

void PagedArray::Scaleform_ArrayPagedBase_ClearAndRelease()
{
    if (pageCount)
    {
        void** page = pages + pageCount - 1;
        while (pageCount--)
        {
            FreeBlock(*page);
            --page;
        }
        FreeBlock(pages);
    }
    pageCapacity = 0;
    pageCount = 0;
    size = 0;
    pages = 0;
}
}   // namespace f4m_142425c30

// @f4 0x142425ca0
// Scaleform::ArrayPagedBase<Scaleform::GFx::FontCompactor::GlyphInfoType,6,64,Scaleform::AllocatorPagedGH_POD<Scaleform::GFx::FontCompactor::GlyphInfoType,261> >::ClearAndRelease   sf_arraypaged.h:155
namespace f4m_142425cb0 {
struct ScrapAllocator {
    virtual void Fn00();
    virtual void Fn01();
    virtual void Fn02();
    virtual void Fn03();
    virtual void Fn04();
    virtual void Fn05();
    virtual void Fn06();
    virtual void Fn07();
    virtual void Fn08();
    virtual void Fn09();
    virtual void Fn0A();
    virtual void Fn0B();
    virtual void Deallocate(void* block);
};

extern ScrapAllocator* Scaleform_Memory_pGlobalHeap;

struct PointerStack {
    uint64_t unk00;
    uint64_t capacity;
    uint64_t count;
    uint64_t unk18;
    void** data;
};

void Scaleform_ArrayPagedBase_ClearAndRelease_2(PointerStack* stack)
{
    if (stack->count) {
        void** item = &stack->data[stack->count - 1];
        while (stack->count--) {
            if (*item) {
                Scaleform_Memory_pGlobalHeap->Deallocate(*item);
            }
            --item;
        }
        if (stack->data) {
            Scaleform_Memory_pGlobalHeap->Deallocate(stack->data);
        }
    }
    stack->unk18 = 0;
    stack->count = 0;
    stack->capacity = 0;
    stack->data = 0;
}
}   // namespace f4m_142425cb0

// @f4 0x142425d20
// Scaleform::ArrayPagedBase<Scaleform::GFx::FontCompactor::KerningPairType,6,64,Scaleform::AllocatorPagedGH_POD<Scaleform::GFx::FontCompactor::KerningPairType,261> >::ClearAndRelease   sf_arraypaged.h:155
namespace f4m_142425d30 {
// Paged array of KerningPairType entries, six entries per page (GFx font compaction).
struct ArrayPagedBase {
    char allocator[0x08];      // +0x00 paged allocator subobject
    unsigned __int64 Size;     // +0x08 number of live entries
    unsigned __int64 NumPages; // +0x10 number of allocated pages
    unsigned __int64 MaxPages; // +0x18 capacity in pages
    void** Pages;              // +0x20 page pointer table
};

// Scaleform memory heap; slot 12 of the vtable releases a block.
struct MemoryHeap {
    virtual void slot00();
    virtual void slot01();
    virtual void slot02();
    virtual void slot03();
    virtual void slot04();
    virtual void slot05();
    virtual void slot06();
    virtual void slot07();
    virtual void slot08();
    virtual void slot09();
    virtual void slot10();
    virtual void slot11();
    virtual void Free(void* block);
};

extern "C" MemoryHeap* Scaleform_Memory_pGlobalHeap;

// Scaleform::ArrayPagedBase<Scaleform::GFx::FontCompactor::KerningPairType,6,64,
//     Scaleform::AllocatorPagedGH_POD<Scaleform::GFx::FontCompactor::KerningPairType,261> >::ClearAndRelease
// src: PDB 1.10.155
// Frees every page from the last one down, then the page table, and resets the array.
void Scaleform_ArrayPagedBase_ClearAndRelease_3(ArrayPagedBase* self)
{
    if (self->NumPages != 0)
    {
        void** page = &self->Pages[self->NumPages - 1];
        while (self->NumPages != 0)
        {
            --self->NumPages;
            if (*page != nullptr)
                Scaleform_Memory_pGlobalHeap->Free(*page);
            --page;
        }
        void** pages = self->Pages;
        --self->NumPages;
        if (pages != nullptr)
            Scaleform_Memory_pGlobalHeap->Free(pages);
    }
    self->MaxPages = 0;
    self->NumPages = 0;
    self->Size = 0;
    self->Pages = nullptr;
}
}   // namespace f4m_142425d30

// @f4 0x142425da0
// Scaleform::ArrayPagedBase<Scaleform::GFx::FontCompactor::VertexType,6,64,Scaleform::AllocatorPagedGH_POD<Scaleform::GFx::FontCompactor::VertexType,261> >::ClearAndRelease   sf_arraypaged.h:155
namespace f4m_142425db0 {
struct ResourceHeap;
struct ResourceHeapDispatch
{
    void* allocationMethods[12];
    void (*free)(ResourceHeap* heap, void* memory);
};

struct ResourceHeap
{
    ResourceHeapDispatch* dispatch;

    void Free(void* memory) { dispatch->free(this, memory); }
};

extern ResourceHeap* Scaleform_Memory_pGlobalHeap;

struct ResourceArray
{
    void* owner;
    size_t capacity;
    size_t count;
    size_t growth;
    void** entries;

    void Scaleform_ArrayPagedBase_ClearAndRelease_4();
};

void ResourceArray::Scaleform_ArrayPagedBase_ClearAndRelease_4()
{
    if (count)
    {
        void** cursor = entries + (count - 1);
        while (count--)
        {
            void* entry = *cursor;
            if (entry)
                Scaleform_Memory_pGlobalHeap->Free(entry);
            --cursor;
        }

        void** storage = entries;
        if (storage)
            Scaleform_Memory_pGlobalHeap->Free(storage);
    }

    growth = 0;
    count = 0;
    capacity = 0;
    entries = 0;
}
}   // namespace f4m_142425db0

// @f4 0x142426e60
// Scaleform::ArrayPagedBase<Scaleform::GFx::FontCompactor::ContourType,6,64,Scaleform::AllocatorPagedGH_POD<Scaleform::GFx::FontCompactor::ContourType,261> >::PushBack   sf_arraypaged.h:181
namespace f4m_142426e70 {
extern "C" void Scaleform_ArrayPagedBase_allocatePage_3(void* self, uint64_t index);

struct Container_142426e70 {
    uint64_t unk00;
    uint64_t count;
    uint64_t capacity;
    uint64_t unk18;
    uint64_t* blocks;
};

extern "C" void Scaleform_ArrayPagedBase_PushBack_2(Container_142426e70* self, uint64_t* value)
{
    uint64_t index = self->count >> 6;
    if (index >= self->capacity) {
        Scaleform_ArrayPagedBase_allocatePage_3(self, index);
    }
    uint64_t offset = self->count & 0x3f;
    uint64_t* block = reinterpret_cast<uint64_t*>(self->blocks[index]);
    block[offset] = *value;
    ++self->count;
}
}   // namespace f4m_142426e70

// @f4 0x142426ec0
// Scaleform::ArrayPagedBase<Scaleform::GFx::FontCompactor::GlyphInfoType,6,64,Scaleform::AllocatorPagedGH_POD<Scaleform::GFx::FontCompactor::GlyphInfoType,261> >::PushBack   sf_arraypaged.h:181
namespace f4m_142426ed0 {
extern "C" void Scaleform_ArrayPagedBase_allocatePage(void* self, uint64_t index);

struct Container_142426e70 {
    uint64_t unk00;
    uint64_t count;
    uint64_t capacity;
    uint64_t unk18;
    uint64_t* blocks;
};

extern "C" void Scaleform_ArrayPagedBase_PushBack_3(Container_142426e70* self, uint64_t* value)
{
    uint64_t index = self->count >> 6;
    if (index >= self->capacity) {
        Scaleform_ArrayPagedBase_allocatePage(self, index);
    }
    uint64_t offset = self->count & 0x3f;
    uint64_t* block = reinterpret_cast<uint64_t*>(self->blocks[index]);
    block[offset] = *value;
    ++self->count;
}
}   // namespace f4m_142426ed0

// @f4 0x142426f20
// Scaleform::ArrayPagedBase<Scaleform::GFx::FontCompactor::KerningPairType,6,64,Scaleform::AllocatorPagedGH_POD<Scaleform::GFx::FontCompactor::KerningPairType,261> >::PushBack   sf_arraypaged.h:181
namespace f4m_142426f30 {
extern "C" void Scaleform_ArrayPagedBase_allocatePage_5(void* self, uint64_t index);

struct Container_142426e70 {
    uint64_t unk00;
    uint64_t count;
    uint64_t capacity;
    uint64_t unk18;
    uint64_t* blocks;
};

extern "C" void Scaleform_ArrayPagedBase_PushBack_4(Container_142426e70* self, uint64_t* value)
{
    uint64_t index = self->count >> 6;
    if (index >= self->capacity) {
        Scaleform_ArrayPagedBase_allocatePage_5(self, index);
    }
    uint64_t offset = self->count & 0x3f;
    uint64_t* block = reinterpret_cast<uint64_t*>(self->blocks[index]);
    block[offset] = *value;
    ++self->count;
}
}   // namespace f4m_142426f30

// @f4 0x142426f80
// Scaleform::ArrayPagedBase<Scaleform::GFx::FontCompactor::VertexType,6,64,Scaleform::AllocatorPagedGH_POD<Scaleform::GFx::FontCompactor::VertexType,261> >::PushBack   sf_arraypaged.h:181
namespace f4m_142426f90 {
struct Object
{
    uint8_t unknown000[0x8];
    uint64_t count;
    uint64_t blockCount;
    uint8_t unknown018[0x8];
    uint32_t** blocks;
};

void Scaleform_ArrayPagedBase_allocatePage_2(Object* object, uint64_t blockIndex);

void Scaleform_ArrayPagedBase_PushBack_5(Object* object, const uint32_t* value)
{
    uint64_t blockIndex = object->count >> 6;
    if (blockIndex >= object->blockCount)
        Scaleform_ArrayPagedBase_allocatePage_2(object, blockIndex);
    uint32_t slot = (uint32_t)object->count & 0x3f;
    object->blocks[blockIndex][slot] = *value;
    object->count++;
}
}   // namespace f4m_142426f90

// @f4 0x142429310
// Scaleform::ArrayPagedBase<Scaleform::GFx::FontCompactor::ContourType,6,64,Scaleform::AllocatorPagedGH_POD<Scaleform::GFx::FontCompactor::ContourType,261> >::acquireDataPtr   sf_arraypaged.h:394
namespace f4m_142429320 {
struct Element
{
    uint64_t unknown000;
};

struct Object
{
    uint8_t unknown000[0x8];
    uint64_t count;
    uint64_t capacity;
    uint8_t unknown018[0x8];
    Element** blocks;
};

void Scaleform_ArrayPagedBase_allocatePage_3(Object* object, uint64_t blockIndex);

Element* Scaleform_ArrayPagedBase_acquireDataPtr_2(Object* object)
{
    uint64_t blockIndex = object->count >> 6;
    if (blockIndex >= object->capacity)
    {
        Scaleform_ArrayPagedBase_allocatePage_3(object, blockIndex);
    }
    uint32_t slot = (uint32_t)object->count & 0x3f;
    Element* block = object->blocks[blockIndex];
    return &block[slot];
}
}   // namespace f4m_142429320

// @f4 0x142429350
// Scaleform::ArrayPagedBase<Scaleform::GFx::FontCompactor::GlyphInfoType,6,64,Scaleform::AllocatorPagedGH_POD<Scaleform::GFx::FontCompactor::GlyphInfoType,261> >::acquireDataPtr   sf_arraypaged.h:394
namespace f4m_142429360 {
struct Element
{
    uint64_t unknown000;
};

struct Object
{
    uint8_t unknown000[0x8];
    uint64_t count;
    uint64_t capacity;
    uint8_t unknown018[0x8];
    Element** blocks;
};

void Scaleform_ArrayPagedBase_allocatePage(Object* object, uint64_t blockIndex);

Element* Scaleform_ArrayPagedBase_acquireDataPtr_3(Object* object)
{
    uint64_t blockIndex = object->count >> 6;
    if (blockIndex >= object->capacity)
    {
        Scaleform_ArrayPagedBase_allocatePage(object, blockIndex);
    }
    uint32_t slot = (uint32_t)object->count & 0x3f;
    Element* block = object->blocks[blockIndex];
    return &block[slot];
}
}   // namespace f4m_142429360

// @f4 0x142429390
// Scaleform::ArrayPagedBase<Scaleform::GFx::FontCompactor::KerningPairType,6,64,Scaleform::AllocatorPagedGH_POD<Scaleform::GFx::FontCompactor::KerningPairType,261> >::acquireDataPtr   sf_arraypaged.h:394
namespace f4m_1424293a0 {
struct Element
{
    uint64_t unknown000;
};

struct Object
{
    uint8_t unknown000[0x8];
    uint64_t count;
    uint64_t capacity;
    uint8_t unknown018[0x8];
    Element** blocks;
};

void Scaleform_ArrayPagedBase_allocatePage_5(Object* object, uint64_t blockIndex);

Element* Scaleform_ArrayPagedBase_acquireDataPtr_4(Object* object)
{
    uint64_t blockIndex = object->count >> 6;
    if (blockIndex >= object->capacity)
    {
        Scaleform_ArrayPagedBase_allocatePage_5(object, blockIndex);
    }
    uint32_t slot = (uint32_t)object->count & 0x3f;
    Element* block = object->blocks[blockIndex];
    return &block[slot];
}
}   // namespace f4m_1424293a0

// @f4 0x1424293d0
// Scaleform::ArrayPagedBase<Scaleform::GFx::FontCompactor::VertexType,6,64,Scaleform::AllocatorPagedGH_POD<Scaleform::GFx::FontCompactor::VertexType,261> >::acquireDataPtr   sf_arraypaged.h:394
namespace f4m_1424293e0 {
struct Element
{
    uint32_t unknown000;
};

struct Object
{
    uint8_t unknown000[0x8];
    uint64_t count;
    uint64_t capacity;
    uint8_t unknown018[0x8];
    Element** blocks;
};

void Scaleform_ArrayPagedBase_allocatePage_2(Object* object, uint64_t blockIndex);

Element* Scaleform_ArrayPagedBase_acquireDataPtr_5(Object* object)
{
    uint64_t blockIndex = object->count >> 6;
    if (blockIndex >= object->capacity)
    {
        Scaleform_ArrayPagedBase_allocatePage_2(object, blockIndex);
    }
    uint32_t count = (uint32_t)object->count;
    Element* block = object->blocks[blockIndex];
    return &block[count & 0x3f];
}
}   // namespace f4m_1424293e0

// @f4 0x1424294b0
// Scaleform::ArrayPagedBase<Scaleform::GFx::FontCompactor::ContourType,6,64,Scaleform::AllocatorPagedGH_POD<Scaleform::GFx::FontCompactor::ContourType,261> >::allocatePage   sf_arraypaged.h:372
namespace f4m_1424294c0 {
struct Allocator {
    virtual ~Allocator();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void* Allocate(size_t size, uint32_t* flags);
    virtual void* Reallocate(void* block, size_t size);
};
struct BlockTable {
    uint64_t field_00;
    uint64_t field_08;
    uint64_t count;
    uint64_t capacity;
    void** blocks;
};

extern Allocator* Scaleform_Memory_pGlobalHeap;

static inline void* AllocateBlock()
{
    uint32_t flags = 0x105;
    return Scaleform_Memory_pGlobalHeap->Allocate(0x200, &flags);
}

// Appends a freshly allocated block at the given index, growing the table first when needed.
void Scaleform_ArrayPagedBase_allocatePage_3(BlockTable* table, size_t index)
{
    if (index >= table->capacity) {
        void** grown;
        if (table->blocks) {
            grown = static_cast<void**>(Scaleform_Memory_pGlobalHeap->Reallocate(table->blocks, table->capacity * 8 + 0x200));
        } else {
            grown = static_cast<void**>(AllocateBlock());
        }
        table->capacity += 0x40;
        table->blocks = grown;
    }
    table->blocks[index] = AllocateBlock();
    ++table->count;
}
}   // namespace f4m_1424294c0

// @f4 0x142429540
// Scaleform::ArrayPagedBase<Scaleform::GFx::FontCompactor::GlyphInfoType,6,64,Scaleform::AllocatorPagedGH_POD<Scaleform::GFx::FontCompactor::GlyphInfoType,261> >::allocatePage   sf_arraypaged.h:372
namespace f4m_142429550 {
struct Allocator {
    virtual ~Allocator();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void* Allocate(size_t size, uint32_t* flags);
    virtual void* Reallocate(void* block, size_t size);
};
struct BlockTable {
    uint64_t field_00;
    uint64_t field_08;
    uint64_t count;
    uint64_t capacity;
    void** blocks;
};

extern Allocator* Scaleform_Memory_pGlobalHeap;

static inline void* AllocateBlock()
{
    uint32_t flags = 0x105;
    return Scaleform_Memory_pGlobalHeap->Allocate(0x200, &flags);
}

// Appends a freshly allocated block at the given index, growing the table first when needed.
void Scaleform_ArrayPagedBase_allocatePage(BlockTable* table, size_t index)
{
    if (index >= table->capacity) {
        void** grown;
        if (table->blocks) {
            grown = static_cast<void**>(Scaleform_Memory_pGlobalHeap->Reallocate(table->blocks, table->capacity * 8 + 0x200));
        } else {
            grown = static_cast<void**>(AllocateBlock());
        }
        table->capacity += 0x40;
        table->blocks = grown;
    }
    table->blocks[index] = AllocateBlock();
    ++table->count;
}
}   // namespace f4m_142429550

// @f4 0x1424295d0
// Scaleform::ArrayPagedBase<Scaleform::GFx::FontCompactor::KerningPairType,6,64,Scaleform::AllocatorPagedGH_POD<Scaleform::GFx::FontCompactor::KerningPairType,261> >::allocatePage   sf_arraypaged.h:372
namespace f4m_1424295e0 {
struct Allocator {
    virtual ~Allocator();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void* Allocate(size_t size, uint32_t* flags);
    virtual void* Reallocate(void* block, size_t size);
};
struct BlockTable {
    uint64_t field_00;
    uint64_t field_08;
    uint64_t count;
    uint64_t capacity;
    void** blocks;
};

extern Allocator* Scaleform_Memory_pGlobalHeap;

static inline void* AllocateBlock()
{
    uint32_t flags = 0x105;
    return Scaleform_Memory_pGlobalHeap->Allocate(0x200, &flags);
}

// Appends a freshly allocated block at the given index, growing the table first when needed.
void Scaleform_ArrayPagedBase_allocatePage_5(BlockTable* table, size_t index)
{
    if (index >= table->capacity) {
        void** grown;
        if (table->blocks) {
            grown = static_cast<void**>(Scaleform_Memory_pGlobalHeap->Reallocate(table->blocks, table->capacity * 8 + 0x200));
        } else {
            grown = static_cast<void**>(AllocateBlock());
        }
        table->capacity += 0x40;
        table->blocks = grown;
    }
    table->blocks[index] = AllocateBlock();
    ++table->count;
}
}   // namespace f4m_1424295e0

// @f4 0x142429660
// Scaleform::ArrayPagedBase<Scaleform::GFx::FontCompactor::VertexType,6,64,Scaleform::AllocatorPagedGH_POD<Scaleform::GFx::FontCompactor::VertexType,261> >::allocatePage   sf_arraypaged.h:372
namespace f4m_142429670 {
// Stand-in for the Scaleform global heap and its vtable layout.
struct ScaleformHeap
{
    virtual void reserved0() = 0;
    virtual void reserved1() = 0;
    virtual void reserved2() = 0;
    virtual void reserved3() = 0;
    virtual void reserved4() = 0;
    virtual void reserved5() = 0;
    virtual void reserved6() = 0;
    virtual void reserved7() = 0;
    virtual void reserved8() = 0;
    virtual void reserved9() = 0;
    virtual void* Alloc(size_t bytes, const uint32_t* category) = 0;   // src: PDB 1.10.155
    virtual void* Realloc(void* ptr, size_t bytes) = 0;                // src: PDB 1.10.155
};

extern unsigned __int64 Scaleform_Memory_pGlobalHeap;

// Layout of the paged array object.
struct PageArray
{
    size_t field0;
    size_t field1;
    size_t numPages;   // src: PDB 1.10.155
    size_t maxPages;   // src: PDB 1.10.155
    void** pages;      // src: PDB 1.10.155
};

// Scaleform::ArrayPagedBase<Scaleform::GFx::FontCompactor::VertexType,6,64,
//     Scaleform::AllocatorPagedGH_POD<Scaleform::GFx::FontCompactor::VertexType,261>>::allocatePage
// src: PDB 1.10.155
void Scaleform_ArrayPagedBase_allocatePage_2(PageArray* array, size_t pageIndex)
{
    uint32_t category;
    if (pageIndex >= array->maxPages)
    {
        void** newPages;
        if (array->pages)
            newPages = static_cast<void**>(((ScaleformHeap*)Scaleform_Memory_pGlobalHeap)->Realloc(array->pages, (array->maxPages + 64) * sizeof(void*)));
        else
        {
            category = 261;
            newPages = static_cast<void**>(((ScaleformHeap*)Scaleform_Memory_pGlobalHeap)->Alloc(64 * sizeof(void*), &category));
        }
        array->maxPages += 64;
        array->pages = newPages;
    }
    category = 261;
    array->pages[pageIndex] = static_cast<void*>(((ScaleformHeap*)Scaleform_Memory_pGlobalHeap)->Alloc(256, &category));
    ++array->numPages;
}
}   // namespace f4m_142429670
