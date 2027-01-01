#include "f4_common.h"
#include <stdint.h>
#include <intrin.h>
#include "NiRefObject.h"
#include "hkPlanarPrelude.h"
#include "MemoryManager.h"
#include <cstdint>
#include "BSTArray.h"
#include "BSScrapArray.h"
#include <new>
#include <stdlib.h>
#include "Setting.h"
#include <windows.h>
#include <xmmintrin.h>

// @f4 0x141d87440
// Find<hknpMotionPropertiesId,ArrayEqualFunctor<hknpMotionPropertiesId,hknpMotionPropertiesId>,BSScrapArrayAllocator,hknpMotionPropertiesId>   bstarrayalg.h:197
namespace f4m_141d87450 {
struct FUN_141d87310_Struct {
    uint64_t unk00;
    uint16_t* data;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t size;
};

extern "C" uint32_t Find_5(FUN_141d87310_Struct* self, const uint16_t* value, uint32_t start)
{
    uint32_t count = self->size;
    uint32_t index = 0xFFFFFFFF;
    uint32_t i = start;
    if (start < count) {
        do {
            if (index != 0xFFFFFFFF) {
                break;
            }
            if (self->data[i] == *value) {
                index = i;
            }
            ++i;
        } while (i < count);
    }
    return index;
}
}   // namespace f4m_141d87450

// @f4 0x141d87490
// Find<hknpMotionPropertiesId,BSScrapArrayAllocator,hknpMotionPropertiesId>   bstarrayalg.h:220
namespace f4m_141d874a0 {
uint32_t Find_6(uint8_t* arr, const uint16_t* key)
{
    uint32_t size = *reinterpret_cast<uint32_t*>(arr + 24);
    uint32_t idx = static_cast<uint32_t>(-1);
    for (uint32_t i = 0; i < size && idx == static_cast<uint32_t>(-1); ++i) {
        const uint16_t* buf = *reinterpret_cast<const uint16_t* const*>(arr + 8);
        if (buf[i] == *key) {
            idx = i;
        }
    }
    return idx;
}
}   // namespace f4m_141d874a0

// @f4 0x141d875d0
// hkAllocateStack<hknpShapeScalingUtil::ShapePair>   hkmemoryrouter.h:372
namespace f4m_141d875e0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void* hkLifoAllocator_allocateFromNewSlab(void* stack, int bytes);

struct hkLifoAllocator {
    uint64_t unk00[2];
    int32_t m_maxAllocSize;
    uint32_t pad14;
    uint8_t* m_cur;
    uint8_t* m_end;
};

struct hkMemoryRouter {
    hkLifoAllocator m_stack;
};

struct Elem { uint64_t d[2]; };

Elem* hkAllocateStack_f(int numElems) {
    hkMemoryRouter* r = (hkMemoryRouter*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    int bytes = ((numElems * (int)sizeof(Elem)) + 0x7f) & ~0x7f;
    uint8_t* cur = r->m_stack.m_cur;
    uint8_t* next = cur + bytes;
    if (bytes <= r->m_stack.m_maxAllocSize && next <= r->m_stack.m_end) {
        r->m_stack.m_cur = next;
        return (Elem*)cur;
    }
    return (Elem*)hkLifoAllocator_allocateFromNewSlab(&r->m_stack, bytes);
}
}   // namespace f4m_141d875e0

// @f4 0x141d87620
// hkDeallocateStack<hknpShapeScalingUtil::ShapePair>   hkmemoryrouter.h:385
namespace f4m_141d87630 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

// The TLS slot holding this thread's scrap heap.  src: reasoned name
extern unsigned long hkMemoryRouter_s_memoryRouter;

// A per-thread bump allocator: blocks grow up from base; top is the next free byte.  src: reasoned name
struct ScrapHeap {
    char pad0[0x10];
    int limit;
    char pad14[0x4];
    char* top;
    char pad20[0x8];
    char* base;
};

void hkLifoAllocator_slowBlockFree(ScrapHeap* heap, void* block, int size);

// An entry of 0x10 bytes.  src: reasoned name
struct Entry10 {
    char data[0x10];
};

// Frees a block of count entries: pops it off the scrap heap when it is the last block, else hands it back.
void hkDeallocateStack_f(Entry10* block, int count)
{
    int size = (count * (int)sizeof(Entry10) + 0x7f) & ~0x7f;
    ScrapHeap* heap = (ScrapHeap*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    int aligned = (size + 0xf) & ~0xf;
    if (size <= heap->limit && (char*)block + aligned == heap->top && heap->base != (char*)block)
        heap->top = (char*)block;
    else
        hkLifoAllocator_slowBlockFree(heap, block, aligned);
}
}   // namespace f4m_141d87630

// @f4 0x141d87690
// BSScrapArray<hknpMaterialId>::BSScrapArray<hknpMaterialId>   bsscraparray.inl:35
namespace f4m_141d876a0 {
class ScrapHeap;

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(BSTArrayBase* array);
// BSTArrayBase::InitialReserve  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

// BSScrapArray<hknpMaterialId>: a BSTArray<hknpMaterialId, BSScrapArrayAllocator>.
class HknpMaterialIdScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    // BSScrapArray::BSScrapArray(uint)  // src: modding community (Buffout 4 PDB)
    HknpMaterialIdScrapArray* BSScrapArray(uint32_t count);
};

// Constructs an empty array and reserves room for count items.
HknpMaterialIdScrapArray* HknpMaterialIdScrapArray::BSScrapArray(uint32_t count)
{
    heap = nullptr;
    data = nullptr;
    capacity = 0;
    BSTArrayBase_ctor(this);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    BSTArrayBase_InitialReserve(this, functor, count, 2  /* sizeof(hknpMaterialId) */);
    return this;
}
}   // namespace f4m_141d876a0

// @f4 0x141d87700
// BSScrapArray<hknpMotionId>::BSScrapArray<hknpMotionId>   bsscraparray.inl:35
namespace f4m_141d87710 {
// The scrap heap a scratch array takes its blocks from.
class ScrapHeap;

void* BSTArrayBase_ctor(BSTArrayBase* base);
bool BSTArrayBase_InitialReserve(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor* functor,
                   uint32_t count, uint32_t itemSize);

// An array of 32-bit items taken from a scrap heap.
class UintScrapBSTArray : public BSScrapArrayAllocator, public BSTArrayBase
{
};

// Builds an empty array with room for count items and returns it.
UintScrapBSTArray* BSScrapArray_ctor(UintScrapBSTArray* array, uint32_t count)
{
    array->heap = nullptr;
    array->data = nullptr;
    array->capacity = 0;
    BSTArrayBase_ctor(static_cast<BSTArrayBase*>(array));
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(array);
    BSTArrayBase_InitialReserve(static_cast<BSTArrayBase*>(array), &functor, count, sizeof(uint32_t));
    return array;
}
}   // namespace f4m_141d87710

// @f4 0x141d87770
// BSScrapArray<hknpMotionPropertiesId>::BSScrapArray<hknpMotionPropertiesId>   bsscraparray.inl:35
namespace f4m_141d87780 {
class ScrapHeap;

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(BSTArrayBase* array);
// BSTArrayBase::InitialReserve  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

// BSScrapArray<hknpMotionPropertiesId>: a BSTArray<hknpMotionPropertiesId, BSScrapArrayAllocator>.
class HknpMotionPropertiesIdScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    // BSScrapArray::BSScrapArray(uint)  // src: modding community (Buffout 4 PDB)
    HknpMotionPropertiesIdScrapArray* BSScrapArray(uint32_t count);
};

// Constructs an empty array and reserves room for count items.
HknpMotionPropertiesIdScrapArray* HknpMotionPropertiesIdScrapArray::BSScrapArray(uint32_t count)
{
    heap = nullptr;
    data = nullptr;
    capacity = 0;
    BSTArrayBase_ctor(this);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    BSTArrayBase_InitialReserve(this, functor, count, 2  /* sizeof(hknpMotionPropertiesId) */);
    return this;
}
}   // namespace f4m_141d87780

// @f4 0x141d877e0
// BSTArray<hknpMaterialId,BSScrapArrayAllocator>::BSTArray<hknpMaterialId,BSScrapArrayAllocator>   bstarray.inl:56
namespace f4m_141d877f0 {
class ScrapHeap;

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(BSTArrayBase* array);
// BSTArrayBase::InitialReserve  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

// BSTArray<hknpMaterialId, BSScrapArrayAllocator>
class HknpMaterialIdScrapBSTArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    // BSTArray::BSTArray(uint)  // src: modding community (Buffout 4 PDB)
    HknpMaterialIdScrapBSTArray* BSTArray(uint32_t count);
};

// Constructs an empty array and reserves room for count items.
HknpMaterialIdScrapBSTArray* HknpMaterialIdScrapBSTArray::BSTArray(uint32_t count)
{
    heap = nullptr;
    data = nullptr;
    capacity = 0;
    BSTArrayBase_ctor(this);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    BSTArrayBase_InitialReserve(this, functor, count, 2  /* sizeof(hknpMaterialId) */);
    return this;
}
}   // namespace f4m_141d877f0

// @f4 0x141d87850
// BSTArray<hknpMotionId,BSScrapArrayAllocator>::BSTArray<hknpMotionId,BSScrapArrayAllocator>   bstarray.inl:56
namespace f4m_141d87860 {
class ScrapHeap;

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(BSTArrayBase* array);
// BSTArrayBase::InitialReserve  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

// BSTArray<hknpMotionId, BSScrapArrayAllocator>
class HknpMotionIdScrapBSTArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    // BSTArray::BSTArray(uint)  // src: modding community (Buffout 4 PDB)
    HknpMotionIdScrapBSTArray* BSTArray(uint32_t count);
};

// Constructs an empty array and reserves room for count items.
HknpMotionIdScrapBSTArray* HknpMotionIdScrapBSTArray::BSTArray(uint32_t count)
{
    heap = nullptr;
    data = nullptr;
    capacity = 0;
    BSTArrayBase_ctor(this);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    BSTArrayBase_InitialReserve(this, functor, count, 4  /* sizeof(hknpMotionId) */);
    return this;
}
}   // namespace f4m_141d87860

// @f4 0x141d878c0
// BSTArray<hknpMotionPropertiesId,BSScrapArrayAllocator>::BSTArray<hknpMotionPropertiesId,BSScrapArrayAllocator>   bstarray.inl:56
namespace f4m_141d878d0 {
class ScrapHeap;

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(BSTArrayBase* array);
// BSTArrayBase::InitialReserve  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

// BSTArray<hknpMotionPropertiesId, BSScrapArrayAllocator>
class HknpMotionPropertiesIdScrapBSTArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    // BSTArray::BSTArray(uint)  // src: modding community (Buffout 4 PDB)
    HknpMotionPropertiesIdScrapBSTArray* BSTArray(uint32_t count);
};

// Constructs an empty array and reserves room for count items.
HknpMotionPropertiesIdScrapBSTArray* HknpMotionPropertiesIdScrapBSTArray::BSTArray(uint32_t count)
{
    heap = nullptr;
    data = nullptr;
    capacity = 0;
    BSTArrayBase_ctor(this);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    BSTArrayBase_InitialReserve(this, functor, count, 2  /* sizeof(hknpMotionPropertiesId) */);
    return this;
}
}   // namespace f4m_141d878d0

// @f4 0x141d87c00
// BSTArray<hknpMaterialId,BSScrapArrayAllocator>::~BSTArray<hknpMaterialId,BSScrapArrayAllocator>   bstarray.inl:155
namespace f4m_141d87c10 {
// An array with an allocator pointer in front: data at +0x08, count at +0x18.  src: reasoned name
struct ArrayCount {
    uint32_t size;
};

struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void BSTArray_dtor();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSTArray_dtor()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace f4m_141d87c10

// @f4 0x141d87c30
// BSTArray<hknpMotionId,BSScrapArrayAllocator>::~BSTArray<hknpMotionId,BSScrapArrayAllocator>   bstarray.inl:155
namespace f4m_141d87c40 {
// An array with an allocator pointer in front: data at +0x08, count at +0x18.  src: reasoned name
struct ArrayCount {
    uint32_t size;
};

struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void BSTArray_dtor_2();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSTArray_dtor_2()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace f4m_141d87c40

// @f4 0x141d87c60
// BSTArray<hknpMotionPropertiesId,BSScrapArrayAllocator>::~BSTArray<hknpMotionPropertiesId,BSScrapArrayAllocator>   bstarray.inl:155
namespace f4m_141d87c70 {
// An array with an allocator pointer in front: data at +0x08, count at +0x18.  src: reasoned name
struct ArrayCount {
    uint32_t size;
};

struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void BSTArray_dtor_3();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSTArray_dtor_3()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace f4m_141d87c70

// @f4 0x141d87e80
// hknpShapeScalingUtil::ShapePair::~ShapePair
namespace f4m_141d87e90 {
// src: RTTI
class hkReferencedObject
{
public:
    virtual void unk00();
    virtual void unk01();
    virtual void unk02();
    virtual void DeleteThisReferencedObject(); // slot 3

    // Drops a reference: the count is the low 16 bits, decremented atomically; objects with no memory size are not counted.
    void RemoveReference()
    {
        if (memSize != 0)
        {
            long previous;
            long next;
            do
            {
                previous = countAndSize;
                next = (((previous - 1) ^ previous) & 0xFFFF) ^ previous;
            } while (_InterlockedCompareExchange(&countAndSize, next, previous) != previous);
            if (static_cast<uint16_t>(next) == 0)
            {
                DeleteThisReferencedObject();
            }
        }
    }

    union
    {
        volatile long countAndSize; // 0x08
        struct
        {
            uint16_t count;   // 0x08
            uint16_t memSize; // 0x0A
        };
    };
};

// src: modding community (Havok hkRefPtr)
struct hkRefPtr_141d87e90
{
    void Release()
    {
        if (object)
        {
            object->RemoveReference();
        }
        object = NULL;
    }

    hkReferencedObject* object;
};

struct Pair_141d87e90
{
    void hknpShapeScalingUtil_ShapePair_dtor();

    hkRefPtr_141d87e90 first;  // 0x00
    hkRefPtr_141d87e90 second; // 0x08
};

// Releases both references and clears them.
void Pair_141d87e90::hknpShapeScalingUtil_ShapePair_dtor()
{
    second.Release();
    first.Release();
}
}   // namespace f4m_141d87e90

// @f4 0x141d88020
// hknpShapeScalingUtil::ShapePair::operator delete   hknpshapescalingutil.h:27
namespace f4m_141d88030 {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

// operator delete of a Havok class with a fixed size (HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR), out of line
void hknpShapeScalingUtil_ShapePair_op_delete(void* p)
{
    if (p)
    {
        hkMemoryRouter::getInstance().heap().blockFree(p, 0x10);
    }
}
}   // namespace f4m_141d88030

// @f4 0x141d882d0
// hknpShapeScalingUtil::ShapePair::`scalar deleting destructor'
namespace f4m_141d882e0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hknpShapeScalingUtil_ShapePair_dtor(void* p);

struct hkMemoryAllocator {
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
};
struct hkMemoryRouter {
    uint64_t unk00[11];
    hkMemoryAllocator* m_heap;
};

void* hknpShapeScalingUtil_ShapePair_scalar_deleting_destructor(void* p, uint32_t flags) {
    hknpShapeScalingUtil_ShapePair_dtor(p);
    if ((flags & 1) && p) {
        hkMemoryRouter* r = (hkMemoryRouter*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
        r->m_heap->blockFree(p, 0x10);
    }
    return p;
}
}   // namespace f4m_141d882e0

// @f4 0x141d883e0
// BSTArray<hknpMaterialId,BSScrapArrayAllocator>::Add   bstarray.inl:584
namespace f4m_141d883f0 {
class BSScrapArrayAllocator {
public:
    void* reserved;
    uint16_t* data;
    uint32_t capacity;
    uint32_t pad;
    BSTArrayBase base;

    uint32_t BSTArray_Add(const uint16_t& value);
};

uint32_t BSScrapArrayAllocator::BSTArray_Add(const uint16_t& value) {
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    uint32_t idx = base.AddUninitialized(functor, capacity, sizeof(uint16_t));
    if (idx != static_cast<uint32_t>(-1)) {
        uint16_t* p = data + idx;
        if (p) *p = value;
    }
    return idx;
}
}   // namespace f4m_141d883f0

// @f4 0x141d88440
// BSTArray<hknpMotionId,BSScrapArrayAllocator>::Add   bstarray.inl:584
namespace f4m_141d88450 {
// The same machine code as BSTArray<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>>,BSScrapArrayAllocator>::Add(BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>>&) (0x14023eec0); the declarations below are named after that copy's types.

// BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>>
struct BSPointerHandleTESObjectREFRBSUntypedPointerHandle215 {
    BSPointerHandleTESObjectREFRBSUntypedPointerHandle215(const BSPointerHandleTESObjectREFRBSUntypedPointerHandle215& other)
    {
        value0 = other.value0;
    }

    uint32_t value0;
};
class ScrapHeap;

// BSTArray<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>>, BSScrapArrayAllocator>
struct BSPointerHandleTESObjectREFRBSUntypedPointerHandle215ArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t BSTArray_Add_2(const BSPointerHandleTESObjectREFRBSUntypedPointerHandle215& item);  // BSTArray::Add  // src: modding community (Buffout 4 PDB)
};

// Adds a copy of item at the end; returns its index, or -1 when the block could not grow.
uint32_t BSPointerHandleTESObjectREFRBSUntypedPointerHandle215ArrayScrap::BSTArray_Add_2(const BSPointerHandleTESObjectREFRBSUntypedPointerHandle215& item)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSPointerHandleTESObjectREFRBSUntypedPointerHandle215));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSPointerHandleTESObjectREFRBSUntypedPointerHandle215*>(data)[index]) BSPointerHandleTESObjectREFRBSUntypedPointerHandle215(item);
    }
    return index;
}
}   // namespace f4m_141d88450

// @f4 0x141d884a0
// BSTArray<hknpMotionPropertiesId,BSScrapArrayAllocator>::Add   bstarray.inl:584
namespace f4m_141d884b0 {
// hknpMotionPropertiesId
struct HknpMotionPropertiesId {
    HknpMotionPropertiesId(const HknpMotionPropertiesId& other)
    {
        value0 = other.value0;
    }

    uint16_t value0;
};
class ScrapHeap;

// BSTArray<hknpMotionPropertiesId, BSScrapArrayAllocator>
struct HknpMotionPropertiesIdArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t Add(const HknpMotionPropertiesId& item);  // BSTArray::Add  // src: modding community (Buffout 4 PDB)
};

// Adds a copy of item at the end; returns its index, or -1 when the block could not grow.
uint32_t HknpMotionPropertiesIdArrayScrap::Add(const HknpMotionPropertiesId& item)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(HknpMotionPropertiesId));
    if (index != (uint32_t)-1) {
        new (&static_cast<HknpMotionPropertiesId*>(data)[index]) HknpMotionPropertiesId(item);
    }
    return index;
}
}   // namespace f4m_141d884b0

// @f4 0x141d88500
// BSTArray<hknpMaterialId,BSScrapArrayAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_141d88510 {
// The scrap-heap block of an array.  src: RTTI (class key); layout: modding community
class BSScrapArrayAllocator {
public:
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
};

// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    uint32_t BSTArray_AddUninitialized();
};

// Makes room for one more item; returns its index.
uint32_t Array::BSTArray_AddUninitialized()
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    return AddUninitialized(functor, oldCapacity, 2);
}
}   // namespace f4m_141d88510

// @f4 0x141d88540
// BSTArray<hknpMotionId,BSScrapArrayAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_141d88550 {
struct HknpMotionId;  // hknpMotionId
class ScrapHeap;

// BSTArray<hknpMotionId, BSScrapArrayAllocator>
struct HknpMotionIdArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t HknpMotionIdArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 4  /* sizeof(hknpMotionId) */);
}
}   // namespace f4m_141d88550

// @f4 0x141d88580
// BSTArray<hknpMotionPropertiesId,BSScrapArrayAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_141d88590 {
struct HknpMotionPropertiesId;  // hknpMotionPropertiesId
class ScrapHeap;

// BSTArray<hknpMotionPropertiesId, BSScrapArrayAllocator>
struct HknpMotionPropertiesIdArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t HknpMotionPropertiesIdArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 2  /* sizeof(hknpMotionPropertiesId) */);
}
}   // namespace f4m_141d88590

// @f4 0x141d885c0
// BSTArray<hknpMaterialId,BSScrapArrayAllocator>::Clear   bstarray.inl:1188
namespace f4m_141d885d0 {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void BSScrapArrayAllocator_Deallocate(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void BSTArray_Clear(bool enable);
};

void NiCamera::BSTArray_Clear(bool enable)
{
    if (unk08) {
        if (enable) {
            BSScrapArrayAllocator_Deallocate(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace f4m_141d885d0

// @f4 0x141d885f0
// BSTArray<hknpMotionId,BSScrapArrayAllocator>::Clear   bstarray.inl:1188
namespace f4m_141d88600 {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void BSScrapArrayAllocator_Deallocate(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void BSTArray_Clear_2(bool enable);
};

void NiCamera::BSTArray_Clear_2(bool enable)
{
    if (unk08) {
        if (enable) {
            BSScrapArrayAllocator_Deallocate(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace f4m_141d88600

// @f4 0x141d88620
// BSTArray<hknpMotionPropertiesId,BSScrapArrayAllocator>::Clear   bstarray.inl:1188
namespace f4m_141d88630 {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void BSScrapArrayAllocator_Deallocate(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void BSTArray_Clear_3(bool enable);
};

void NiCamera::BSTArray_Clear_3(bool enable)
{
    if (unk08) {
        if (enable) {
            BSScrapArrayAllocator_Deallocate(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace f4m_141d88630

// @f4 0x141d886b0
// BSTArray<hknpMaterialId,BSScrapArrayAllocator>::InitialReserve   bstarray.inl:1486
namespace f4m_141d886c0 {
// The scrap-heap block of an array.  src: RTTI (class key); layout: modding community
class BSScrapArrayAllocator {
public:
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
};

// An array: the allocator, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;

    void BSTArray_InitialReserve(uint32_t count);
};

void BSTArrayBase_InitialReserve(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t count, uint32_t itemSize);

// Reserves room for the count, growing through the allocator.
void Array::BSTArray_InitialReserve(uint32_t count)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    BSTArrayBase_InitialReserve(&base, functor, count, 2);
}
}   // namespace f4m_141d886c0

// @f4 0x141d886f0
// BSTArray<hknpMotionId,BSScrapArrayAllocator>::InitialReserve   bstarray.inl:1486
namespace f4m_141d88700 {
// The scrap-heap block of an array.  src: RTTI (class key); layout: modding community
class BSScrapArrayAllocator {
public:
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
};

// An array: the allocator, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;

    void BSTArray_InitialReserve_2(uint32_t count);
};

void BSTArrayBase_InitialReserve(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t count, uint32_t itemSize);

// Reserves room for the count, growing through the allocator.
void Array::BSTArray_InitialReserve_2(uint32_t count)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    BSTArrayBase_InitialReserve(&base, functor, count, 4);
}
}   // namespace f4m_141d88700

// @f4 0x141d88730
// BSTArray<hknpMotionPropertiesId,BSScrapArrayAllocator>::InitialReserve   bstarray.inl:1486
namespace f4m_141d88740 {
// The scrap-heap block of an array.  src: RTTI (class key); layout: modding community
class BSScrapArrayAllocator {
public:
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
};

// An array: the allocator, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;

    void BSTArray_InitialReserve_3(uint32_t count);
};

void BSTArrayBase_InitialReserve(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t count, uint32_t itemSize);

// Reserves room for the count, growing through the allocator.
void Array::BSTArray_InitialReserve_3(uint32_t count)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    BSTArrayBase_InitialReserve(&base, functor, count, 2);
}
}   // namespace f4m_141d88740

// @f4 0x141d88800
// hkArrayBase<hknpShapeScalingUtil::ShapePair>::_pushBack   hkarray.inl:274
namespace f4m_141d88810 {
class hkMemoryAllocator;

class hkArrayUtil
{
public:
    static void _reserveMore(hkMemoryAllocator& allocator, void* array, int elementSize);
};

class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();
    virtual void virtualSlot1();
    virtual void virtualSlot2();

    void addReference() const
    {
        if (m_flags == 0)
        {
            return;
        }
        for (;;)
        {
            unsigned int oldWord = m_word;
            unsigned int newWord = (oldWord & 0xffff0000u) | ((oldWord + 1u) & 0xffffu);
            if (_InterlockedCompareExchange(reinterpret_cast<long*>(const_cast<unsigned int*>(&m_word)), newWord, oldWord) == oldWord)
            {
                break;
            }
        }
    }

private:
    union
    {
        struct
        {
            unsigned short m_referenceCount;
            unsigned short m_flags;
        };
        unsigned int m_word;
    };
};

class hknpShape : public hkReferencedObject
{
};

template <class T>
class hkRefPtr
{
public:
    T* m_object;

    hkRefPtr() {}

    __forceinline hkRefPtr(const hkRefPtr& other)
    {
        if (other.m_object != 0)
        {
            other.m_object->addReference();
        }
        m_object = other.m_object;
    }
};

namespace hknpShapeScalingUtil
{
struct ShapePair
{
    hkRefPtr<const hknpShape> m_originalShape;
    hkRefPtr<hknpShape> m_newShape;

    __forceinline ShapePair(const ShapePair& other)
        : m_originalShape(other.m_originalShape), m_newShape(other.m_newShape)
    {
    }
};
}

template <class Element>
class hkArrayBase
{
protected:
    Element* m_data;
    int m_size;
    int m_capacityAndFlags;

public:
    void _pushBack(hkMemoryAllocator& alloc, const Element& t);
};

// src: PC_PDB_2019 0x141d88810
template <>
void hkArrayBase<hknpShapeScalingUtil::ShapePair>::_pushBack(hkMemoryAllocator& alloc, const hknpShapeScalingUtil::ShapePair& t)
{
    if (m_size == (m_capacityAndFlags & 0x3fffffff))
    {
        hkArrayUtil::_reserveMore(alloc, this, sizeof(hknpShapeScalingUtil::ShapePair));
    }
    new (m_data + m_size) hknpShapeScalingUtil::ShapePair(t);
    ++m_size;
}
}   // namespace f4m_141d88810

// @f4 0x141d88a20
// hkArray<hknpShapeScalingUtil::ShapePair,hkContainerHeapAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_141d88a30 {
// Havok's array base: storage, size and capacity with a "do not deallocate" flag; the allocator is passed
// to every operation that allocates or frees.

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);

    template <class T>
    void _bufFree(T* p, int numElements) { bufFree(p, numElements * int(sizeof(T))); }

    // Allocates room for at least numInOut elements and returns how many fit.
    template <class T>
    T* _bufAlloc(int& numInOut)
    {
        int numBytes = numInOut * int(sizeof(T));
        T* p = static_cast<T*>(bufAlloc(numBytes));
        numInOut = numBytes / int(sizeof(T));
        return p;
    }
};

namespace hkTrait
{
template <bool B>
struct TraitBool
{
    enum
    {
        result = B
    };
};
}

struct hkResult
{
    enum hkResultEnum
    {
        HK_SUCCESS,
        HK_FAILURE
    };

    hkResult(hkResultEnum e) : m_enum(e) {}

    hkResultEnum m_enum;
};

struct hkArrayUtil
{
    // Destroys n elements, last first.
    template <class T>
    static __forceinline void destruct(T* ptr, int numElements)
    {
        for (int i = numElements - 1; i >= 0; --i)
            ptr[i].~T();
    }

    // Copy-constructs n plain-data elements from one value.
    template <class T>
    static __forceinline void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
            t[i] = tcopy;
    }

    // Copies n plain-data elements.
    template <class T>
    static __forceinline void copy(T* dst, const T* src, int n)
    {
        for (int i = 0; i < n; ++i)
            dst[i] = src[i];
    }

    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqCapacity, int sizeElem);
};

template <class T>
class hkArrayBase
{
public:
    enum
    {
        CAPACITY_MASK = 0x3fffffff,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    __forceinline void clear()
    {
        hkArrayUtil::destruct(m_data, m_size);
        m_size = 0;
    }

    void _clearAndDeallocate(hkMemoryAllocator& alloc);
    void _pushBack(hkMemoryAllocator& alloc, const T& t);
    void _setSize(hkMemoryAllocator& alloc, int n, const T& fill);

protected:
    hkArrayBase& copyFromArray(hkMemoryAllocator& alloc, const hkArrayBase& a, hkTrait::TraitBool<true>);

public:

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <class T>
__forceinline void hkArrayBase<T>::_clearAndDeallocate(hkMemoryAllocator& alloc)
{
    clear();
    if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        alloc._bufFree<T>(m_data, getCapacity());
    m_data = 0;
    m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}

template <class T>
__forceinline void hkArrayBase<T>::_pushBack(hkMemoryAllocator& alloc, const T& t)
{
    if (m_size == getCapacity())
        hkArrayUtil::_reserveMore(alloc, this, int(sizeof(T)));
    hkArrayUtil::constructWithCopy<T>(m_data + m_size, 1, t);
    m_size++;
}

template <class T>
__forceinline void hkArrayBase<T>::_setSize(hkMemoryAllocator& alloc, int n, const T& fill)
{
    const int cap = getCapacity();
    if (cap < n)
    {
        int cap2 = 2 * cap;
        int newSize = (n < cap2) ? cap2 : n;
        hkArrayUtil::_reserve(alloc, this, newSize, int(sizeof(T)));
    }
    hkArrayUtil::destruct<T>(m_data + n, m_size - n);
    hkArrayUtil::constructWithCopy<T>(m_data + m_size, n - m_size, fill);
    m_size = n;
}

// The container heap allocator's shared instance.
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

struct hkContainerHeapAllocator
{
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};

template <class T, class Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    void pushBack(const T& t);
    void clearAndDeallocate();
    T* expandBy(int n);
};

template <class T, class Allocator>
__forceinline void hkArray<T, Allocator>::pushBack(const T& t)
{
    this->_pushBack(Allocator::get(), t);
}

template <class T, class Allocator>
__forceinline void hkArray<T, Allocator>::clearAndDeallocate()
{
    this->_clearAndDeallocate(Allocator::get());
}

template <class T, class Allocator>
__forceinline T* hkArray<T, Allocator>::expandBy(int n)
{
    const int oldSize = this->m_size;
    const int newSize = oldSize + n;
    const int cap = this->getCapacity();
    if (cap < newSize)
    {
        int cap2 = 2 * cap;
        hkArrayUtil::_reserve(Allocator::get(), this, (newSize < cap2) ? cap2 : newSize, int(sizeof(T)));
    }
    this->m_size += n;
    return this->m_data + oldSize;
}

class hknpShapeScalingUtil
{
public:
    struct ShapePair
    {
    public:
        ~ShapePair();

        void* unk00;
        void* unk08;
    };
};

// src: PC_PDB_2019 0x141d88a30
template <>
void hkArray<hknpShapeScalingUtil::ShapePair, hkContainerHeapAllocator>::clearAndDeallocate()
{
    this->_clearAndDeallocate(hkContainerHeapAllocator::get());
}
}   // namespace f4m_141d88a30

// @f4 0x141d88ab0
// hkArray<hknpShapeScalingUtil::ShapePair,hkContainerHeapAllocator>::pushBack   hkarray.h:345
namespace f4m_141d88ac0 {
extern char hkContainerHeapAllocator_s_alloc[];

extern "C" void hkArrayUtil_reserveMore(void* allocator, void* array, int elemSize);

class hkReferencedObject_d88ac0
{
public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();

    void addReference()
    {
        if (((m_memSizeAndRefCount >> 16) & 0xffff) != 0)
        {
            long* word = (long*)&m_memSizeAndRefCount;
            long oldVal, newVal;
            do
            {
                oldVal = *word;
                newVal = (oldVal & 0xffff0000) | ((oldVal + 1) & 0xffff);
            } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
        }
    }

    unsigned int m_memSizeAndRefCount;
};

template <class T>
class hkRefPtr
{
public:
    hkRefPtr& operator=(T* value)
    {
        if (value != 0)
        {
            value->addReference();
        }
        m_pntr = value;
        return *this;
    }

    T* m_pntr;
};

namespace hknpShapeScalingUtil
{
    struct ShapePair
    {
        hkRefPtr<const hkReferencedObject_d88ac0> m_originalShape;
        hkRefPtr<hkReferencedObject_d88ac0> m_newShape;
    };
}

class hkArrayBase_hknpShapeScalingUtil_ShapePair
{
public:
    hknpShapeScalingUtil::ShapePair* m_data;
    int m_size;
    int m_capacityAndFlags;
};

class hkArray_hknpShapeScalingUtil_ShapePair_hkContainerHeapAllocator : public hkArrayBase_hknpShapeScalingUtil_ShapePair
{
public:
    void pushBack(const hknpShapeScalingUtil::ShapePair& e);
};

// src: PC_PDB_2019 0x141d88ac0
void hkArray_hknpShapeScalingUtil_ShapePair_hkContainerHeapAllocator::pushBack(const hknpShapeScalingUtil::ShapePair& e)
{
    int capacity = m_capacityAndFlags & 0x3fffffff;
    if (m_size == capacity)
    {
        hkArrayUtil_reserveMore(&hkContainerHeapAllocator_s_alloc, this, 16);
    }

    hknpShapeScalingUtil::ShapePair* dest = m_data + (int64_t)m_size;
    if (dest != 0)
    {
        const hkReferencedObject_d88ac0* original = e.m_originalShape.m_pntr;
        if (original != 0)
        {
            if (((original->m_memSizeAndRefCount >> 16) & 0xffff) != 0)
            {
                long* word = (long*)&original->m_memSizeAndRefCount;
                long oldVal, newVal;
                do
                {
                    oldVal = *word;
                    newVal = (oldVal & 0xffff0000) | ((oldVal + 1) & 0xffff);
                } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
            }
        }
        const hkReferencedObject_d88ac0* storedOriginal = e.m_originalShape.m_pntr;
        dest->m_originalShape.m_pntr = storedOriginal;

        hkReferencedObject_d88ac0* newShape = e.m_newShape.m_pntr;
        if (newShape != 0)
        {
            if (((newShape->m_memSizeAndRefCount >> 16) & 0xffff) != 0)
            {
                long* word = (long*)&newShape->m_memSizeAndRefCount;
                long oldVal, newVal;
                do
                {
                    oldVal = *word;
                    newVal = (oldVal & 0xffff0000) | ((oldVal + 1) & 0xffff);
                } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
            }
        }
        hkReferencedObject_d88ac0* storedNewShape = e.m_newShape.m_pntr;
        dest->m_newShape.m_pntr = storedNewShape;
    }
    ++m_size;
}
}   // namespace f4m_141d88ac0
