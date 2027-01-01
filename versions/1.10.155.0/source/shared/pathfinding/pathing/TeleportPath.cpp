#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include <atomic>
#include <stdint.h>
#include <string.h>
#include "BSScrapArray.h"
#include "NiPoint3.h"
#include <intrin.h>
#include <cstdint>

// @f4 0x14077ff30
// TeleportPath::TeleportPath   teleportpath.cpp:18
namespace f4m_14077ff40 {
// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(void* array);
// BSTArrayHeapAllocator::BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_ctor(void* allocator);

// An array on the heap.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct BSTArray {
    BSTArray() { BSTArrayHeapAllocator_ctor(&allocator); BSTArrayBase_ctor(&base); }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// The doors and points of a path that teleports.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
class TeleportPath {
public:
    TeleportPath();

    BSTArray doors;
    BSTArray points;
    uint8_t unknown30[0x18];
    bool valid;
};

// src: modding community (Buffout 4 PDB)
TeleportPath::TeleportPath() : valid(false)
{
}
}   // namespace f4m_14077ff40

// @f4 0x14077ff80
// TeleportPath::TeleportPath   teleportpath.cpp:30
namespace f4m_14077ff90 {
extern "C" void BSTArrayHeapAllocator_ctor(void* self);
extern "C" void BSTArrayBase_ctor(void* self);
extern "C" void BSTArray_CopyTo(void* self, void* src);
extern "C" void BSTArray_CopyTo_2(void* self, void* src);

struct Cls_14077ff90 {
    uint8_t unk00[0x10];
    uint8_t unk10[8];
    uint8_t unk18[0x10];
    uint8_t unk28[8];
    uint32_t unk30;
    uint32_t unk34;
    uint32_t unk38;
    uint32_t unk3c;
    uint32_t unk40;
    uint32_t unk44;
    uint8_t unk48;
};

extern "C" Cls_14077ff90* TeleportPath_ctor(Cls_14077ff90* self, Cls_14077ff90* src)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->unk10);
    BSTArrayHeapAllocator_ctor(&self->unk18);
    BSTArrayBase_ctor(&self->unk28);
    BSTArray_CopyTo(src, self);
    BSTArray_CopyTo_2(&src->unk18, &self->unk18);
    self->unk30 = src->unk30;
    self->unk34 = src->unk34;
    self->unk38 = src->unk38;
    self->unk3c = src->unk3c;
    self->unk40 = src->unk40;
    self->unk44 = src->unk44;
    self->unk48 = src->unk48;
    return self;
}
}   // namespace f4m_14077ff90

// @f4 0x140780020
// TeleportPath::~TeleportPath   teleportpath.cpp:24
namespace f4m_140780030 {
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// A BSTArray whose element type needs no destruction.
struct FUN_140780030_Array_140125010_140780030 {
    ~FUN_140780030_Array_140125010_140780030()
    {
        if (allocator.data) {
            allocator.Deallocate();
            base.size = 0;
        }
        BSTArrayBase_dtor(&base);
        BSTArrayHeapAllocator_dtor(&allocator);
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Two BSTArrays side by side.
struct FUN_140780030_ArrayPair_140125010_140780030 {
    FUN_140780030_Array_140125010_140780030 first;
    FUN_140780030_Array_140125010_140780030 second;
};

void TeleportPath_dtor(FUN_140780030_ArrayPair_140125010_140780030* pair)
{
    pair->second.~FUN_140780030_Array_140125010_140780030();
    pair->first.~FUN_140780030_Array_140125010_140780030();
}
}   // namespace f4m_140780030

// @f4 0x140780090
// TeleportPath::operator=   teleportpath.cpp:41
namespace f4m_1407800a0 {
struct Part_1407800a0
{
    void BSTArray_CopyTo_2(Part_1407800a0* target) const; // copies into the target

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
};

struct Record_1407800a0
{
    void              BSTArray_CopyTo(Record_1407800a0* target) const; // copies the first part into the target
    Record_1407800a0* TeleportPath_op_assign(const Record_1407800a0* source);

    uint64_t       unk00;
    uint64_t       unk08;
    uint64_t       unk10;
    Part_1407800a0 part;      // 0x18
    uint32_t       values[6]; // 0x30
    uint8_t        flag;      // 0x48
};

// Copies the source record into this one.
Record_1407800a0* Record_1407800a0::TeleportPath_op_assign(const Record_1407800a0* source)
{
    source->BSTArray_CopyTo(this);
    source->part.BSTArray_CopyTo_2(&part);
    values[0] = source->values[0];
    values[1] = source->values[1];
    values[2] = source->values[2];
    values[3] = source->values[3];
    values[4] = source->values[4];
    values[5] = source->values[5];
    flag = source->flag;
    return this;
}
}   // namespace f4m_1407800a0

// @f4 0x140780100
// TeleportPath::Clear   teleportpath.cpp:53
namespace f4m_140780110 {
// A BSTArray: allocator then base.
struct Array_140780110
{
    void Free() { if (allocator.data) { allocator.Deallocate(); base.size = 0; } }
    BSTArrayHeapAllocator allocator;
    BSTArrayBase          base;
};

struct Object_140780110
{
    void TeleportPath_Clear(); // clear

    Array_140780110 first;  // 0x00
    Array_140780110 second; // 0x18
    uint8_t         unk30[0x18];
    bool            unk48;  // 0x48
};

void Object_140780110::TeleportPath_Clear()
{
    first.Free();
    second.Free();
    unk48 = false;
}
}   // namespace f4m_140780110

// @f4 0x1407802f0
// <lambda_c140cca9a90b14f7a079a5d0937a3afe>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140780300 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd0;
void BSResource_Streamer_RescheduleEntry(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_c140cca9_op_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry(&DAT_1438ccfd0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_140780300

// @f4 0x140780370
// <lambda_41ef18d4f055abf14819ae696892ad47>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140780380 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd8;
void BSResource_Streamer_RescheduleEntry_2(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_41ef18d4_op_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_2(&DAT_1438ccfd8->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_140780380

// @f4 0x140780400
// <lambda_ad5c88d44b1d81f197f1b743278da953>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140780410 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_ad5c88d4_op_call(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140780410

// @f4 0x140780450
// <lambda_ad5c88d44b1d81f197f1b743278da953>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140780460 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_ad5c88d4(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140780460

// @f4 0x1407804d0
// <lambda_878b6190a225bba8749aaa14e985d29e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1407804e0 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_878b6190_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_1407804e0

// @f4 0x1407804f0
// <lambda_878b6190a225bba8749aaa14e985d29e>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140780500 {
extern void* DAT_1438ccfd8;

void BSResource_EntryDB_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool lambda_878b6190(void* const& item)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_140780500

// @f4 0x140780520
// BSTArray<ParentSpaceNode,BSTArrayHeapAllocator>::CopyTo<ParentSpaceNode,BSTArrayHeapAllocator>   bstarray.inl:166
namespace f4m_140780530 {
struct ParentSpaceNode
{
    void* pNode;
    void* pParent;
    void* pSpace;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    struct const_iterator {
        const_iterator(const T* apCurrent) : pCurrent(apCurrent) {}
        const T& operator*() const { return *pCurrent; }
        const_iterator& operator++()
        {
            ++pCurrent;
            return *this;
        }
        bool operator!=(const const_iterator& arOther) const { return pCurrent != arOther.pCurrent; }
        const T* pCurrent;
    };

    const_iterator begin() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(Allocator::data)); }
    const_iterator end() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(Allocator::data) + size); }
    T& operator[](uint32_t auiIndex) { return static_cast<T*>(Allocator::data)[auiIndex]; }

    uint32_t Add(const T& arItem);
    bool SetSize(uint32_t auiSize);

    template <class T2, class Allocator2>
    bool CopyTo(BSTArray<T2, Allocator2>& arDestArray) const;
};

class ParentSpaceNodeArray
{
public:
    uint32_t Add(const ParentSpaceNode& arItem);
    bool SetSize(uint32_t auiSize);
};

template <>
inline uint32_t BSTArray<ParentSpaceNode, BSTArrayHeapAllocator>::Add(const ParentSpaceNode& arItem)
{
    return reinterpret_cast<ParentSpaceNodeArray*>(this)->Add(arItem);
}

template <>
inline bool BSTArray<ParentSpaceNode, BSTArrayHeapAllocator>::SetSize(uint32_t auiSize)
{
    return reinterpret_cast<ParentSpaceNodeArray*>(this)->SetSize(auiSize);
}

// src: PC_PDB_2019 0x140780530
template <>
template <>
bool BSTArray<ParentSpaceNode, BSTArrayHeapAllocator>::CopyTo<ParentSpaceNode, BSTArrayHeapAllocator>(BSTArray<ParentSpaceNode, BSTArrayHeapAllocator>& arDestArray) const
{
    bool bResult = false;
    if (arDestArray.size >= size)
    {
        uint32_t uiIndex = 0;
        for (auto& rItem : *this)
            arDestArray[uiIndex++] = rItem;
        arDestArray.SetSize(size);
        bResult = true;
    }
    else
    {
        const uint32_t uiCapacity = arDestArray.capacity;
        if (uiCapacity >= size || arDestArray.SetAllocSize(BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>(&arDestArray), uiCapacity, size, sizeof(ParentSpaceNode)))
        {
            uint32_t uiIndex = 0;
            const uint32_t uiDestSize = arDestArray.size;
            for (auto& rItem : *this)
            {
                if (uiIndex < uiDestSize)
                    arDestArray[uiIndex++] = rItem;
                else
                    arDestArray.Add(rItem);
            }
            bResult = true;
        }
    }
    return bResult;
}
}   // namespace f4m_140780530

// @f4 0x140780680
// BSTArray<TeleportLink,BSTArrayHeapAllocator>::CopyTo<TeleportLink,BSTArrayHeapAllocator>   bstarray.inl:166
namespace f4m_140780690 {
class TESObjectREFR;

// The game's NiPoint3 has its own copy assignment; the shared header leaves it out, so it is written here.
inline void AssignPoint(NiPoint3& arDest, const NiPoint3& arSource)
{
    arDest.x = arSource.x;
    arDest.y = arSource.y;
    arDest.z = arSource.z;
}

struct TeleportLink
{
    TeleportLink& operator=(const TeleportLink& arRhs)
    {
        pDoor = arRhs.pDoor;
        AssignPoint(DoorTeleportLocation, arRhs.DoorTeleportLocation);
        return *this;
    }

    TESObjectREFR* pDoor;
    NiPoint3 DoorTeleportLocation;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    class const_iterator
    {
    public:
        explicit const_iterator(const T* apEntry) : pEntry(apEntry) {}

        const T& operator*() const { return *pEntry; }
        const_iterator& operator++() { ++pEntry; return *this; }
        bool operator!=(const const_iterator& arRhs) const { return pEntry != arRhs.pEntry; }

        const T* pEntry;
    };

    const_iterator begin() const
    {
        const T* first = 0;
        if (size)
            first = static_cast<const T*>(this->data);
        return const_iterator(first);
    }

    const_iterator end() const
    {
        const T* last;
        if (!size)
            last = 0;
        else
            last = static_cast<const T*>(this->data) + size;
        return const_iterator(last);
    }

    T& operator[](uint32_t auiIndex) { return static_cast<T*>(this->data)[auiIndex]; }

    uint32_t Add(const T& arItem);
    bool SetSize(uint32_t auiSize);

    template <class T2, class Allocator2>
    bool CopyTo(BSTArray<T2, Allocator2>& arDestArray) const;
};

// src: PC_PDB_2019 0x140780690
template <>
template <>
bool BSTArray<TeleportLink, BSTArrayHeapAllocator>::CopyTo<TeleportLink, BSTArrayHeapAllocator>(BSTArray<TeleportLink, BSTArrayHeapAllocator>& arDestArray) const
{
    bool bResult = false;
    if (arDestArray.size >= size)
    {
        uint32_t uiIndex = 0;
        for (const TeleportLink& rItem : *this)
            arDestArray[uiIndex++] = rItem;
        arDestArray.SetSize(size);
        bResult = true;
    }
    else
    {
        const uint32_t uiCapacity = arDestArray.capacity;
        if (uiCapacity >= size
            || arDestArray.SetAllocSize(BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>(&arDestArray), uiCapacity, size, sizeof(TeleportLink)))
        {
            uint32_t uiIndex = 0;
            const uint32_t uiDestSize = arDestArray.size;
            for (const TeleportLink& rItem : *this)
            {
                if (uiIndex < uiDestSize)
                    arDestArray[uiIndex++] = rItem;
                else
                    arDestArray.Add(rItem);
            }
            bResult = true;
        }
    }
    return bResult;
}
}   // namespace f4m_140780690

// @f4 0x1407807f0
// BSTArray<ParentSpaceNode,BSTArrayHeapAllocator>::BSTArray<ParentSpaceNode,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_140780800 {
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
}   // namespace f4m_140780800

// @f4 0x140780810
// BSTArray<TeleportLink,BSTArrayHeapAllocator>::BSTArray<TeleportLink,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_140780820 {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_2(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace f4m_140780820

// @f4 0x140780850
// BSTArray<ParentSpaceNode,BSTArrayHeapAllocator>::~BSTArray<ParentSpaceNode,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_140780860 {
struct ArrayStorage
{
    void* entries;
    uint32_t capacity;
};

struct ArrayCount
{
    uint32_t count;
};

struct HeapArray
{
    ArrayStorage storage;
    ArrayCount elements;
};

void BSTArrayHeapAllocator_Deallocate(ArrayStorage* storage);
void BSTArrayBase_dtor(ArrayCount* elements);
void BSTArrayHeapAllocator_dtor(ArrayStorage* storage);

void BSTArray_dtor(HeapArray* array)
{
    if (array->storage.entries)
    {
        BSTArrayHeapAllocator_Deallocate(&array->storage);
        array->elements.count = 0;
    }
    BSTArrayBase_dtor(&array->elements);
    return BSTArrayHeapAllocator_dtor(&array->storage);
}
}   // namespace f4m_140780860

// @f4 0x140780890
// BSTArray<TeleportLink,BSTArrayHeapAllocator>::~BSTArray<TeleportLink,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_1407808a0 {
struct TeleportLink;  // TeleportLink
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<TeleportLink, BSTArrayHeapAllocator>
struct TeleportLinkArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_2();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void TeleportLinkArray::BSTArray_dtor_2()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_1407808a0

// @f4 0x1407809b0
// BSTArray<ParentSpaceNode,BSTArrayHeapAllocator>::SetSize   bstarray.inl:380
namespace f4m_1407809c0 {
struct ParentSpaceNode;  // ParentSpaceNode
// BSTArrayHeapAllocator::Allocate  // src: modding community (Buffout 4 PDB)
bool BSTArrayHeapAllocator_Allocate(BSTArrayHeapAllocator* allocator, uint32_t count, uint32_t itemSize);
// BSTArrayHeapAllocator::Reallocate  // src: modding community (Buffout 4 PDB)
bool BSTArrayHeapAllocator_Reallocate(BSTArrayHeapAllocator* allocator, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);

// BSTArray<ParentSpaceNode, BSTArrayHeapAllocator>
struct ParentSpaceNodeArray : BSTArrayHeapAllocator, BSTArrayBase {
    bool SetSize(uint32_t newSize);  // BSTArray::SetSize  // src: modding community (Buffout 4 PDB)
};

// Sets the item count, growing the block when needed (the items need no constructor or destructor); false when
// the block could not grow.
bool ParentSpaceNodeArray::SetSize(uint32_t newSize)
{
    bool result = true;
    if (newSize == 0) {
        if (data) {
            size = 0;
        }
    } else if (newSize == size) {
        result = true;
    } else if (newSize > capacity) {
        if (capacity == 0) {
            result = BSTArrayHeapAllocator_Allocate(this, newSize, 24  /* sizeof(ParentSpaceNode) */);
        } else {
            result = BSTArrayHeapAllocator_Reallocate(this, newSize, size, 0, 0, 24  /* sizeof(ParentSpaceNode) */);
        }
    }
    if (result) {
        size = newSize;
    }
    return result;
}
}   // namespace f4m_1407809c0

// @f4 0x140780a40
// BSTArray<TeleportLink,BSTArrayHeapAllocator>::SetSize   bstarray.inl:380
namespace f4m_140780a50 {
struct TeleportLink;  // TeleportLink
// BSTArrayHeapAllocator::Allocate  // src: modding community (Buffout 4 PDB)
bool BSTArrayHeapAllocator_Allocate(BSTArrayHeapAllocator* allocator, uint32_t count, uint32_t itemSize);
// BSTArrayHeapAllocator::Reallocate  // src: modding community (Buffout 4 PDB)
bool BSTArrayHeapAllocator_Reallocate(BSTArrayHeapAllocator* allocator, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);

// BSTArray<TeleportLink, BSTArrayHeapAllocator>
struct TeleportLinkArray : BSTArrayHeapAllocator, BSTArrayBase {
    bool SetSize(uint32_t newSize);  // BSTArray::SetSize  // src: modding community (Buffout 4 PDB)
};

// Sets the item count, growing the block when needed (the items need no constructor or destructor); false when
// the block could not grow.
bool TeleportLinkArray::SetSize(uint32_t newSize)
{
    bool result = true;
    if (newSize == 0) {
        if (data) {
            size = 0;
        }
    } else if (newSize == size) {
        result = true;
    } else if (newSize > capacity) {
        if (capacity == 0) {
            result = BSTArrayHeapAllocator_Allocate(this, newSize, 24  /* sizeof(TeleportLink) */);
        } else {
            result = BSTArrayHeapAllocator_Reallocate(this, newSize, size, 0, 0, 24  /* sizeof(TeleportLink) */);
        }
    }
    if (result) {
        size = newSize;
    }
    return result;
}
}   // namespace f4m_140780a50

// @f4 0x142a65b90
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_142a65ba0 {
void destroy_MaxKeyValue();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue()
{
    atexit_f(destroy_MaxKeyValue);
}
}   // namespace f4m_142a65ba0

// @f4 0x142a65ba0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_142a65bb0 {
void destroy_MaxKeyValue_2();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_2()
{
    atexit_f(destroy_MaxKeyValue_2);
}
}   // namespace f4m_142a65bb0

// @f4 0x142a65bb0
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142a65bc0 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142a65bc0

// @f4 0x142bbe310
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142bbe320 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue()
{
}
}   // namespace f4m_142bbe320

// @f4 0x142bbe320
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142bbe330 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_2()
{
}
}   // namespace f4m_142bbe330
