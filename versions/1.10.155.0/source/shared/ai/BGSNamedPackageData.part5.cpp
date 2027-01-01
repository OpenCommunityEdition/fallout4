#include "f4_common.h"
#include <intrin.h>
#include <string.h>
#include <stdint.h>
#include "BSFixedString.h"
#include "BSTArray.h"
#include "BSTArray_inst.h"
#include "MemoryManager.h"
#include <new>
#include "BSScrapArray.h"
#include <stdlib.h>

// @f4 0x1406a8330
// BSTArray<BGSPackageDataNameMap::NameMapData,BSTArrayHeapAllocator>::ConstructItems<BGSPackageDataNameMap::NameMapData const &>   bstarray.inl:1352
namespace f4m_1406a8340 {
class BSFixedString;
extern void BSFixedString_ctor_2(BSFixedString* destination, const BSFixedString& source) throw();

class BSFixedString {
public:
    BSFixedString(const BSFixedString& other) { BSFixedString_ctor_2(this, other); }
private:
    const char* data;
};

class BGSPackageDataNameMap {
public:
    struct NameMapData {
        BSFixedString name;
        unsigned char index;
        unsigned char flags;
    };
};

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    template<class P> void ConstructItems(unsigned aiStartIndex, unsigned aiCount, P aP0);
};

template<class T, class Allocator>
template<class P>
// src: PC_PDB_2019 0x1406a8340
void BSTArray<T, Allocator>::ConstructItems(unsigned aiStartIndex, unsigned aiCount, P aP0) {
    T* next = static_cast<T*>(this->data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        new (next) T(aP0);
}

template void BSTArray<BGSPackageDataNameMap::NameMapData, BSTArrayHeapAllocator>::ConstructItems<const BGSPackageDataNameMap::NameMapData&>(
    unsigned, unsigned, const BGSPackageDataNameMap::NameMapData&);
}   // namespace f4m_1406a8340

// @f4 0x1406a8700
// BGSPackageDataNameMap::NameMapData::NameMapData
namespace f4m_1406a8710 {
extern "C" void BSFixedString_ctor_2(void* self, const void* other);

struct BSFixedString_1406a8710 {
    void* data;
    uint8_t unk08;
    uint8_t unk09;
};

extern "C" BSFixedString_1406a8710* BGSPackageDataNameMap_NameMapData_ctor(BSFixedString_1406a8710* self, const BSFixedString_1406a8710* other)
{
    BSFixedString_ctor_2(self, other);
    self->unk08 = other->unk08;
    self->unk09 = other->unk09;
    return self;
}
}   // namespace f4m_1406a8710

// @f4 0x1406a8740
// BGSPackageDataNameMap::NameMapData::NameMapData   bgsnamedpackagedata.h:174
namespace f4m_1406a8750 {
struct FUN_1406a8750_Object;
void BSFixedString_ctor(FUN_1406a8750_Object* object);

// Reasoned: constructor; after the base part, sets the two bytes at 0x08 (0xff, 0x01).
struct FUN_1406a8750_Object
{
    FUN_1406a8750_Object* BGSPackageDataNameMap_NameMapData_ctor_2();

    uint64_t unk00;
    uint8_t  low;  // 0x08
    uint8_t  high; // 0x09
};

FUN_1406a8750_Object* FUN_1406a8750_Object::BGSPackageDataNameMap_NameMapData_ctor_2()
{
    BSFixedString_ctor(this);
    low = 0xff;
    high = 1;
    return this;
}
}   // namespace f4m_1406a8750

// @f4 0x1406a8a20
// BGSPackageDataNameMap::NameMapData::`scalar deleting destructor'
namespace f4m_1406a8a30 {
struct MemoryManager;

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

struct FixedString
{
    const char* text;

    FixedString* BGSPackageDataNameMap_NameMapData_scalar_deleting_destructor(uint32_t deleteFlags);
};

void BSFixedString_dtor(FixedString* text);

FixedString* FixedString::BGSPackageDataNameMap_NameMapData_scalar_deleting_destructor(uint32_t deleteFlags)
{
    BSFixedString_dtor(this);
    if (deleteFlags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_1406a8a30

// @f4 0x1406a8ae0
// BSTArray<BGSPackageDataNameMap::NameMapData,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_1406a8af0 {
extern void* DAT_142c4a948;
extern void* DAT_142c496c8;

extern "C" uint32_t BSTArrayBase_AddUninitialized(void* a1, void* a2, uint32_t a3, uint32_t a4);
extern "C" void BSFixedString_ctor_2(void* a1, const void* a2);

struct Functor_1406a8af0 {
    void* vftable;
    void* m_o8;
    Functor_1406a8af0(void* a) : vftable(&DAT_142c4a948), m_o8(a) {}
    ~Functor_1406a8af0() { vftable = &DAT_142c496c8; }
};

struct Elem_1406a8af0 {
    uint64_t m_o0;
    uint8_t m_o8;
    uint8_t m_o9;
};

struct Obj_1406a8af0 {
    Elem_1406a8af0* m_o0;
    uint32_t m_o8;

    uint32_t BSTArray_Add_3(const Elem_1406a8af0* src);
};

uint32_t Obj_1406a8af0::BSTArray_Add_3(const Elem_1406a8af0* src) {
    uint32_t idx;
    {
        Functor_1406a8af0 f(this);
        idx = BSTArrayBase_AddUninitialized(reinterpret_cast<char*>(this) + 0x10, &f, m_o8, 0x10);
    }
    if (idx != 0xFFFFFFFF) {
        Elem_1406a8af0* dst = reinterpret_cast<Elem_1406a8af0*>(reinterpret_cast<char*>(m_o0) + (static_cast<uint64_t>(idx) << 4));
        if (dst) {
            BSFixedString_ctor_2(dst, src);
            dst->m_o8 = src->m_o8;
            dst->m_o9 = src->m_o9;
        }
    }
    return idx;
}
}   // namespace f4m_1406a8af0

// @f4 0x1406a8b90
// BSTArray<BGSPackageDataNameMap::NameMapData,BSTArrayHeapAllocator>::Add   bstarray.inl:616
namespace f4m_1406a8ba0 {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown1406a8ba0Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// The engine's pooled string handle.  src: f4decomp_symbols.json (BSFixedString default constructor)
class BSFixedString {
public:
    BSFixedString() throw();

    const char* data;
};

// A named package data entry.  src: PC_PDB_2019 BGSPackageDataNameMap::NameMapData
struct Unknown1406a8ba0NameMapData {
    Unknown1406a8ba0NameMapData() : ucUID(0xff), bPublic(true) {}

    BSFixedString strName;
    uint8_t ucUID;
    bool bPublic;
};

// A BSTArray of name map entries on the heap allocator.
class Unknown1406a8ba0Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    // Adds a default entry and returns its index.
    // src: PC_PDB_2019 0x1406a8ba0 (BSTArray<BGSPackageDataNameMap::NameMapData,BSTArrayHeapAllocator>::Add)
    uint32_t BSTArray_Add();
};

uint32_t Unknown1406a8ba0Array::BSTArray_Add()
{
    Unknown1406a8ba0Functor functor;
    functor.vtable = DAT_142c4a948;
    functor.allocator = this;
    uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(Unknown1406a8ba0NameMapData));
    functor.vtable = DAT_142c496c8;
    if (index != 0xffffffff) {
        new (static_cast<Unknown1406a8ba0NameMapData*>(data) + index) Unknown1406a8ba0NameMapData();
    }
    return index;
}
}   // namespace f4m_1406a8ba0

// @f4 0x1406a8c60
// BSTArray<BGSPackageDataNameMap::NameMapData,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_1406a8c70 {
struct BGSPackageDataNameMap_NameMapData;  // BGSPackageDataNameMap::NameMapData

// BSTArray<BGSPackageDataNameMap::NameMapData, BSTArrayHeapAllocator>
struct BGSPackageDataNameMap_NameMapDataArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BGSPackageDataNameMap_NameMapDataArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 16  /* sizeof(BGSPackageDataNameMap::NameMapData) */);
}
}   // namespace f4m_1406a8c70

// @f4 0x1406a8cd0
// BSTArray<BGSPackageDataNameMap::NameMapData,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_1406a8ce0 {
extern "C" void BSFixedString_dtor(void*);
extern "C" void BSTArrayHeapAllocator_Deallocate(void*);
struct Elem {
    uint64_t v0;
    uint64_t v1;
};
struct Arr {
    Elem* data;
    uint32_t cap;
    uint32_t unk14;
    uint32_t size;
};
void BSTArray_Clear_2(Arr* arr, bool freeMem) {
    Elem* p = arr->data;
    if (p) {
        uint32_t n = arr->size;
        if (n) {
            uint64_t cnt = n;
            do {
                BSFixedString_dtor(p);
                ++p;
                --cnt;
            } while (cnt);
        }
        if (freeMem) {
            BSTArrayHeapAllocator_Deallocate(arr);
        }
        arr->size = 0;
    }
}
}   // namespace f4m_1406a8ce0

// @f4 0x1406a8d40
// BSTArray<BGSPackageDataNameMap::NameMapData,BSTArrayHeapAllocator>::ConstructDefaultItems   bstarray.inl:1313
namespace f4m_1406a8d50 {
class BSFixedString { const void* entry; };
extern void BSFixedString_ctor(BSFixedString* string) throw();

class BGSPackageDataNameMap {
public:
    struct NameMapData {
        BSFixedString name;
        unsigned char index;
        bool enabled;

        NameMapData() {
            BSFixedString_ctor(&name);
            index = 0xff;
            enabled = true;
        }
    };
};

template <class T, class Allocator> class BSTArray;
template <> class BSTArray<BGSPackageDataNameMap::NameMapData, BSTArrayHeapAllocator>
    : public BSTArrayHeapAllocator, public BSTArrayBase {
    void ConstructDefaultItems(unsigned int aiStartIndex, unsigned int aiCount);
};

// src: PC_PDB_2019 0x1406a8d50
void BSTArray<BGSPackageDataNameMap::NameMapData, BSTArrayHeapAllocator>::ConstructDefaultItems(unsigned int aiStartIndex, unsigned int aiCount)
{
    typedef BGSPackageDataNameMap::NameMapData Element;
    Element* next = static_cast<Element*>(data) + aiStartIndex;
    for (unsigned int i = 0; i < aiCount; ++i, ++next)
        new (next) Element;
}
}   // namespace f4m_1406a8d50

// @f4 0x1406a8e00
// BSTArray<BGSPackageDataNameMap::NameMapData,BSTArrayHeapAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_1406a8e10 {
void BSFixedString_dtor(void* entry);

struct Entry
{
    void* unk00;
    void* unk08;
};

struct Owner
{
    Entry* entries;
};

void BSTArray_DestructItems(Owner* owner, uint32_t index, uint32_t count)
{
    Entry* entry = &owner->entries[index];
    for (uint32_t i = 0; i < count; ++i)
    {
        BSFixedString_dtor(entry);
        ++entry;
    }
}
}   // namespace f4m_1406a8e10

// @f4 0x1406a9060
// BSTArray<BGSPackageDataNameMap::NameMapData,BSTArrayHeapAllocator>::MoveItems   bstarray.inl:1478
namespace f4m_1406a9070 {
struct BGSPackageDataNameMap_NameMapData;  // BGSPackageDataNameMap::NameMapData

// BSTArray<BGSPackageDataNameMap::NameMapData, BSTArrayHeapAllocator>
struct BGSPackageDataNameMap_NameMapDataArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BGSPackageDataNameMap_NameMapDataArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, 16  /* sizeof(BGSPackageDataNameMap::NameMapData) */);
}
}   // namespace f4m_1406a9070

// @f4 0x1406a91d0
// BSTArray<BGSPackageDataNameMap::NameMapData,BSTArrayHeapAllocator>::Remove   bstarray.inl:1040
namespace f4m_1406a91e0 {
// BSTArray_Remove: removes a run of pairs from an array of string-keyed pairs: a run as long as the array just empties it;
// otherwise the run's pairs are destroyed and the pairs after them move down. The array uses include/ BSTArray.h;
// BSFixedString's destructor is bound by name; the pair and the owning struct are private stand-ins in own words.

class BSFixedString
{
public:
    ~BSFixedString();

    uint8_t unknown000[0x8];
};

struct StringPair
{
    BSFixedString key;
    void* value;
};

static inline void DestroyPairs(StringPair* first, uint32_t count)
{
    for (uint32_t i = 0; i < count; ++i)
        first[i].~StringPair();
}

struct StringPairArray
{
    void BSTArray_Remove(uint32_t index, uint32_t count);

    StringPair* data() { return static_cast<StringPair*>(allocator.data); }

    void clear()
    {
        if (allocator.data)
        {
            DestroyPairs(data(), base.size);
            base.size = 0;
        }
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

void StringPairArray::BSTArray_Remove(uint32_t index, uint32_t count)
{
    if (count == base.size)
    {
        clear();
    }
    else
    {
        StringPair* first = data() + index;
        DestroyPairs(first, count);
        base.MoveItems(allocator.data, index, index + count, base.size - index - count, sizeof(StringPair));
        base.size -= count;
    }
}
}   // namespace f4m_1406a91e0

// @f4 0x1406a9290
// BSTArray<BGSPackageDataNameMap::NameMapData,BSTArrayHeapAllocator>::SetAllocSize   bstarray.inl:451
namespace f4m_1406a92a0 {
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
    BSTArrayBase_SetAllocSize(this, functor, oldCapacity, count, 16);
}
}   // namespace f4m_1406a92a0
