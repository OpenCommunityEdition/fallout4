#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <stdint.h>
#include <intrin.h>
#include <cstdint>
#include <emmintrin.h>
#include <xmmintrin.h>
#include <stddef.h>

// @f4 0x141e050c0
// cleanupLoadedObjecthclVolumeConstraintMxFrameBatchData   hclvolumeconstraintmxreflection.cpp:72
namespace f4m_141e050d0 {
// Does nothing (an empty override or callback).
void cleanupLoadedObjecthclVolumeConstraintMxFrameBatchData_f()
{
}
}   // namespace f4m_141e050d0

// @f4 0x141e050d0
// cleanupLoadedObjecthclVolumeConstraintMxFrameSingleData   hclvolumeconstraintmxreflection.cpp:119
namespace f4m_141e050e0 {
// Does nothing (an empty override or callback).
void cleanupLoadedObjecthclVolumeConstraintMxFrameSingleData_f()
{
}
}   // namespace f4m_141e050e0

// @f4 0x141e050e0
// cleanupLoadedObjecthclVolumeConstraintMxApplyBatchData   hclvolumeconstraintmxreflection.cpp:166
namespace f4m_141e050f0 {
// Does nothing (an empty override or callback).
void cleanupLoadedObjecthclVolumeConstraintMxApplyBatchData_f()
{
}
}   // namespace f4m_141e050f0

// @f4 0x141e050f0
// cleanupLoadedObjecthclVolumeConstraintMxApplySingleData   hclvolumeconstraintmxreflection.cpp:213
namespace f4m_141e05100 {
// Does nothing (an empty override or callback).
void cleanupLoadedObjecthclVolumeConstraintMxApplySingleData_f()
{
}
}   // namespace f4m_141e05100

// @f4 0x141e05140
// cleanupLoadedObjecthclVolumeConstraintMx   hclvolumeconstraintmxreflection.cpp:270
namespace f4m_141e05150 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthclVolumeConstraintMx_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141e05150

// @f4 0x141e05240
// hclVolumeConstraintMx::hclVolumeConstraintMx   hclvolumeconstraintmx.h:148
namespace f4m_141e05250 {
// The default constructor of hclVolumeConstraintMx: the hclConstraintSet part sets its vtable and builds its name string, then the class
// sets its own vtable and its type (17).  src: RTTI (the vtables it stores); Havok SDK class names

// The name string of a Havok object. Its out-of-line constructor (0x1414b01b0) has no bound name yet, so this
// stand-in only forwards to it.
struct NameString_141e05250 {
    NameString_141e05250() { hkStringPtr_ctor(); }

    void hkStringPtr_ctor();  // the string's constructor body

    const char* text;  // 00
};

// src: RTTI (Havok cloth)
class hclConstraintSet {
public:
    hclConstraintSet() {}
    virtual ~hclConstraintSet();

    uint64_t           unk08;  // 08
    NameString_141e05250   name;   // 10
    uint32_t           type;   // 18
};

// src: RTTI (Havok cloth)
class hclVolumeConstraintMx : public hclConstraintSet {
public:
    hclVolumeConstraintMx();
    virtual ~hclVolumeConstraintMx();
};

hclVolumeConstraintMx::hclVolumeConstraintMx()
{
    type = 17;
}
}   // namespace f4m_141e05250

// @f4 0x141e05280
// hkArray<hclVolumeConstraintMx::ApplyBatchData,hkContainerHeapAllocator>::~hkArray<hclVolumeConstraintMx::ApplyBatchData,hkContainerHeapAllocator>   hkarray.inl:533
namespace f4m_141e05290 {
struct _141e05290_Alloc {
    virtual void v0() = 0;
    virtual void v1() = 0;
    virtual void v2() = 0;
    virtual void v3() = 0;
    virtual void Free(void* p, int32_t bytes) = 0;
};

extern "C" uint8_t hkContainerHeapAllocator_s_alloc[];

struct _141e05290_Array {
    void* data;
    int32_t size;
    int32_t capAndFlags;

    // Resets element count to zero and deallocates owned array storage.
    // src: reasoned name
    void ClearAndDeallocate();
};

void _141e05290_Array::ClearAndDeallocate() {
    int32_t cap = capAndFlags;
    size = 0;
    if (cap >= 0) {
        ((_141e05290_Alloc*)hkContainerHeapAllocator_s_alloc)->Free(data, (cap & 0x3fffffff) * 0x160);
        data = 0;
        capAndFlags = (int32_t)0x80000000u;
    } else {
        data = 0;
        capAndFlags = (int32_t)0x80000000u;
    }
}
}   // namespace f4m_141e05290

// @f4 0x141e052f0
// hkArray<hclVolumeConstraintMx::ApplySingleData,hkContainerHeapAllocator>::~hkArray<hclVolumeConstraintMx::ApplySingleData,hkContainerHeapAllocator>   hkarray.inl:533
namespace f4m_141e05300 {
struct PhysicsArrayStorage {
    void* data;
    int32_t size;
    int32_t capacityAndFlags;
};
typedef void (*ReleasePhysicsBlock)(void*, void*, uint32_t);
extern ReleasePhysicsBlock* hkContainerHeapAllocator_s_alloc;

// src: REASONED; Frees owned physics array storage and resets the header.
void hkArray_dtor(PhysicsArrayStorage* array) {
    const int32_t capacityAndFlags = array->capacityAndFlags;
    array->size = 0;
    if (capacityAndFlags >= 0) {
        hkContainerHeapAllocator_s_alloc[4](&hkContainerHeapAllocator_s_alloc, array->data, (capacityAndFlags & 0x3fffffffu) * 32);
    }
    array->data = nullptr;
    array->capacityAndFlags = INT32_MIN;
}
}   // namespace f4m_141e05300

// @f4 0x141e05350
// hkArray<hclVolumeConstraintMx::FrameBatchData,hkContainerHeapAllocator>::~hkArray<hclVolumeConstraintMx::FrameBatchData,hkContainerHeapAllocator>   hkarray.inl:533
namespace f4m_141e05360 {
struct _141e05360_Alloc {
    virtual void v0() = 0;
    virtual void v1() = 0;
    virtual void v2() = 0;
    virtual void v3() = 0;
    virtual void Free(void* p, int32_t bytes) = 0;
};

extern "C" uint8_t hkContainerHeapAllocator_s_alloc[];

struct _141e05360_Array {
    void* data;
    int32_t size;
    int32_t capAndFlags;

    // Resets element count to zero and deallocates owned array storage.
    // src: reasoned name
    void ClearAndDeallocate();
};

void _141e05360_Array::ClearAndDeallocate() {
    int32_t cap = capAndFlags;
    size = 0;
    if (cap >= 0) {
        ((_141e05360_Alloc*)hkContainerHeapAllocator_s_alloc)->Free(data, (cap & 0x3fffffff) * 0x160);
        data = 0;
        capAndFlags = (int32_t)0x80000000u;
    } else {
        data = 0;
        capAndFlags = (int32_t)0x80000000u;
    }
}
}   // namespace f4m_141e05360

// @f4 0x141e053c0
// hkArray<hclVolumeConstraintMx::FrameSingleData,hkContainerHeapAllocator>::~hkArray<hclVolumeConstraintMx::FrameSingleData,hkContainerHeapAllocator>   hkarray.inl:533
namespace f4m_141e053d0 {
struct PhysicsArrayStorage {
    void* data;
    int32_t size;
    int32_t capacityAndFlags;
};
typedef void (*ReleasePhysicsBlock)(void*, void*, uint32_t);
extern ReleasePhysicsBlock* hkContainerHeapAllocator_s_alloc;

// src: REASONED; Frees owned physics array storage and resets the header.
void hkArray_dtor_2(PhysicsArrayStorage* array) {
    const int32_t capacityAndFlags = array->capacityAndFlags;
    array->size = 0;
    if (capacityAndFlags >= 0) {
        hkContainerHeapAllocator_s_alloc[4](&hkContainerHeapAllocator_s_alloc, array->data, (capacityAndFlags & 0x3fffffffu) * 32);
    }
    array->data = nullptr;
    array->capacityAndFlags = INT32_MIN;
}
}   // namespace f4m_141e053d0

// @f4 0x141e05460
// hclVolumeConstraintMx::~hclVolumeConstraintMx
namespace f4m_141e05470 {
struct ArrayAllocator;
struct AllocatorVtable {void* slots[4];void (*FreeArray)(ArrayAllocator*,void*,unsigned);};
struct ArrayAllocator {AllocatorVtable* vtable;void FreeArray(void* data,unsigned size){vtable->FreeArray(this,data,size);}};
extern ArrayAllocator hkContainerHeapAllocator_s_alloc;
struct ArrayStorage {void* data;int count;unsigned capacity;void release(unsigned elementSize){unsigned cap=capacity;count=0;if((cap&0x80000000u)==0)hkContainerHeapAllocator_s_alloc.FreeArray(data,(cap&0x3fffffffu)*elementSize);data=0;capacity=0x80000000u;}};
struct ArrayOwner{unsigned char base[0x20];ArrayStorage d,c,b,a;void hclConstraintSet_dtor();void hclVolumeConstraintMx_dtor();};
void ArrayOwner::hclVolumeConstraintMx_dtor(){a.release(32);b.release(352);c.release(32);d.release(352);hclConstraintSet_dtor();}
}   // namespace f4m_141e05470

// @f4 0x141e05580
// hclVolumeConstraintMx::operator delete   hclvolumeconstraintmx.h:42
namespace f4m_141e05590 {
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

// hkReferencedObject::operator delete (HK_DECLARE_CLASS_ALLOCATOR, hkMemoryRouter.h), out of line
void hclVolumeConstraintMx_op_delete(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace f4m_141e05590

// @f4 0x141e055d0
// hclVolumeConstraintMx::`scalar deleting destructor'
namespace f4m_141e055e0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

struct HavokAllocator
{
    virtual void* Allocate(int32_t size);
    virtual void* AllocateAligned(int32_t size);
    virtual void Free(void* memory, int32_t size);
};

struct HavokMemoryRouter
{
    struct AllocatorState { void* allocator; void* start; void* cursor; void* end; };
    AllocatorState stack;
    AllocatorState temporary;
    HavokAllocator* debugAllocator;
    HavokAllocator* solverAllocator;
    HavokAllocator* timerAllocator;
    HavokAllocator* heap;
};

struct hclVolumeConstraintMx
{
    void* dispatch;
    uint16_t references;
    uint16_t allocationSize;
    hclVolumeConstraintMx* hclVolumeConstraintMx_scalar_deleting_destructor(uint32_t flags);
};

extern unsigned long hkMemoryRouter_s_memoryRouter;
void hclVolumeConstraintMx_dtor(hclVolumeConstraintMx* constraint);

hclVolumeConstraintMx* hclVolumeConstraintMx::hclVolumeConstraintMx_scalar_deleting_destructor(uint32_t flags)
{
    hclVolumeConstraintMx_dtor(this);
    if (flags & 1)
    {
        const uint16_t allocation = allocationSize;
        int32_t size = 0x60;
        if (allocation != 0xffff)
            size = allocation;
        HavokMemoryRouter* router = static_cast<HavokMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        router->heap->Free(this, size);
    }
    return this;
}
}   // namespace f4m_141e055e0

// @f4 0x141e05630
// hkArrayBase<hclVolumeConstraintMx::ApplyBatchData>::_clearAndDeallocate   hkarray.inl:169
namespace f4m_141e05640 {
class Allocator
{
public:
    virtual void Method0();
    virtual void Method1();
    virtual void Method2();
    virtual void Method3();
    virtual void Free(void *memory, int size);
};

struct ArrayStorage
{
    void *data;
    int size;
    int capacity;
};

void hkArrayBase_clearAndDeallocate(ArrayStorage *array, Allocator *allocator)
{
    int capacity = array->capacity;
    array->size = 0;
    if (capacity >= 0) {
        allocator->Free(array->data, (capacity & 0x3fffffff) * 0x160);
    }
    array->data = 0;
    array->capacity = (int)0x80000000;
}
}   // namespace f4m_141e05640

// @f4 0x141e05690
// hkArrayBase<hclVolumeConstraintMx::ApplySingleData>::_clearAndDeallocate   hkarray.inl:169
namespace f4m_141e056a0 {
struct Element { const char* name; int type; const char* valueClass; int flags; };
struct Allocator {
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void ReturnMemory(void*, int);
};
struct Array {
    Element* data;
    int count;
    int capacity;
    void hkArrayBase_clearAndDeallocate_2(Allocator& allocator);
};
// src: New Vegas Havok array clear/deallocate reference; concrete original type unknown.
void Array::hkArrayBase_clearAndDeallocate_2(Allocator& allocator) {
    count = 0;
    if ((capacity & 0x80000000) == 0)
        allocator.ReturnMemory(data, (capacity & 0x3fffffff) * sizeof(Element));
    data = 0;
    capacity = 0x80000000;
}
}   // namespace f4m_141e056a0

// @f4 0x141e056f0
// hkArrayBase<hclVolumeConstraintMx::FrameBatchData>::_clearAndDeallocate   hkarray.inl:169
namespace f4m_141e05700 {
class MemoryAllocator
{
public:
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020(void* buffer, int32_t numBytes);
};

struct Element
{
    unsigned char unknown000[0x160];
};

class hkArray
{
public:
    enum
    {
        kCapacityMask = 0x3FFFFFFF,
        kDontDeallocate = (int32_t)0x80000000
    };

    void hkArrayBase_clearAndDeallocate_3(MemoryAllocator& allocator);

    Element* _data;
    int32_t _size;
    int32_t _capacityAndFlags;
};

void hkArray::hkArrayBase_clearAndDeallocate_3(MemoryAllocator& allocator)
{
    _size = 0;
    if ((_capacityAndFlags & kDontDeallocate) == 0)
    {
        allocator.unknown020(_data, (_capacityAndFlags & kCapacityMask) * sizeof(Element));
        _data = 0;
        _capacityAndFlags = kDontDeallocate;
    }
    else
    {
        _data = 0;
        _capacityAndFlags = kDontDeallocate;
    }
}
}   // namespace f4m_141e05700

// @f4 0x141e05750
// hkArrayBase<hclVolumeConstraintMx::FrameSingleData>::_clearAndDeallocate   hkarray.inl:169
namespace f4m_141e05760 {
struct Element { const char* name; int type; const char* valueClass; int flags; };

struct Allocator
{
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void ReturnMemory(void*, int);
};
struct Array
{
    Element* data;
    int count;
    int capacity;
    void hkArrayBase_clearAndDeallocate_4(Allocator& allocator);
};
// src: New Vegas Havok array clear and deallocate reference.
void Array::hkArrayBase_clearAndDeallocate_4(Allocator& allocator)
{
    count = 0;
    if ((capacity & 0x80000000) == 0)
        allocator.ReturnMemory(data, (capacity & 0x3fffffff) * sizeof(Element));
    data = 0;
    capacity = 0x80000000;
}
}   // namespace f4m_141e05760

// @f4 0x141e057f0
// hkArray<hclVolumeConstraintMx::ApplyBatchData,hkContainerHeapAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_141e05800 {
struct _141e05800_Alloc {
    virtual void v0() = 0;
    virtual void v1() = 0;
    virtual void v2() = 0;
    virtual void v3() = 0;
    virtual void Free(void* p, int32_t bytes) = 0;
};

extern "C" uint8_t hkContainerHeapAllocator_s_alloc[];

struct _141e05800_Array {
    void* data;
    int32_t size;
    int32_t capAndFlags;

    // Resets element count to zero and deallocates owned array storage.
    // src: reasoned name
    void ClearAndDeallocate();
};

void _141e05800_Array::ClearAndDeallocate() {
    int32_t cap = capAndFlags;
    size = 0;
    if (cap >= 0) {
        ((_141e05800_Alloc*)hkContainerHeapAllocator_s_alloc)->Free(data, (cap & 0x3fffffff) * 0x160);
        data = 0;
        capAndFlags = (int32_t)0x80000000u;
    } else {
        data = 0;
        capAndFlags = (int32_t)0x80000000u;
    }
}
}   // namespace f4m_141e05800

// @f4 0x141e05860
// hkArray<hclVolumeConstraintMx::ApplySingleData,hkContainerHeapAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_141e05870 {
struct PhysicsArrayStorage {
    void* data;
    int32_t size;
    int32_t capacityAndFlags;
};
typedef void (*ReleasePhysicsBlock)(void*, void*, uint32_t);
extern ReleasePhysicsBlock* hkContainerHeapAllocator_s_alloc;

// src: REASONED; Frees owned physics array storage and resets the header.
void hkArray_clearAndDeallocate(PhysicsArrayStorage* array) {
    const int32_t capacityAndFlags = array->capacityAndFlags;
    array->size = 0;
    if (capacityAndFlags >= 0) {
        hkContainerHeapAllocator_s_alloc[4](&hkContainerHeapAllocator_s_alloc, array->data, (capacityAndFlags & 0x3fffffffu) * 32);
    }
    array->data = nullptr;
    array->capacityAndFlags = INT32_MIN;
}
}   // namespace f4m_141e05870

// @f4 0x141e058c0
// hkArray<hclVolumeConstraintMx::FrameBatchData,hkContainerHeapAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_141e058d0 {
struct _141e058d0_Alloc {
    virtual void v0() = 0;
    virtual void v1() = 0;
    virtual void v2() = 0;
    virtual void v3() = 0;
    virtual void Free(void* p, int32_t bytes) = 0;
};

extern "C" uint8_t hkContainerHeapAllocator_s_alloc[];

struct _141e058d0_Array {
    void* data;
    int32_t size;
    int32_t capAndFlags;

    // Resets element count to zero and deallocates owned array storage.
    // src: reasoned name
    void ClearAndDeallocate();
};

void _141e058d0_Array::ClearAndDeallocate() {
    int32_t cap = capAndFlags;
    size = 0;
    if (cap >= 0) {
        ((_141e058d0_Alloc*)hkContainerHeapAllocator_s_alloc)->Free(data, (cap & 0x3fffffff) * 0x160);
        data = 0;
        capAndFlags = (int32_t)0x80000000u;
    } else {
        data = 0;
        capAndFlags = (int32_t)0x80000000u;
    }
}
}   // namespace f4m_141e058d0

// @f4 0x141e05930
// hkArray<hclVolumeConstraintMx::FrameSingleData,hkContainerHeapAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_141e05940 {
struct EntryAllocator
{
    virtual void ReservedSlot0();
    virtual void ReservedSlot1();
    virtual void ReservedSlot2();
    virtual void ReservedSlot3();
    virtual void FreeBlock(void* block, uint32_t bytes);
};

extern EntryAllocator hkContainerHeapAllocator_s_alloc;

struct EntryBuffer
{
    void* entries;
    uint32_t count;
    int32_t capacityFlags;

    void hkArray_clearAndDeallocate_2();
};

inline void FreeEntries(void* entries, uint32_t bytes)
{
    EntryAllocator* allocator = &hkContainerHeapAllocator_s_alloc;
    allocator->FreeBlock(entries, bytes);
}

void EntryBuffer::hkArray_clearAndDeallocate_2()
{
    const int32_t flags = capacityFlags;
    count = 0;
    if (flags >= 0)
    {
        const uint32_t capacity = flags & 0x3fffffffu;
        FreeEntries(entries, capacity * 32);
    }
    entries = 0;
    capacityFlags = INT32_MIN;
}
}   // namespace f4m_141e05940

// @f4 0x142b10100
// `dynamic initializer for 'hclVolumeConstraintMxApplyBatchDataClass''   hclvolumeconstraintmxreflection.cpp:156
namespace f4m_142b10110 {
struct HkClass;
struct HkClassInterface;
struct HkClassEnum;
struct HkClassMember;
struct HkCustomAttributes;

extern HkClass hclVolumeConstraintMxApplyBatchDataClass_f;
extern const HkClassMember hclVolumeConstraintMx_ApplyBatchDataClass_Members[];

HkClass* hkClass_ctor(HkClass* descriptor, const char* name, const HkClass* parent,
                      int32_t objectSize, const HkClassInterface* interfaces, int32_t interfaceCount,
                      const HkClassEnum* enums, int32_t enumCount,
                      const HkClassMember* members, int32_t memberCount,
                      const void* defaults, const HkCustomAttributes* attributes,
                      uint32_t flags, int32_t version);

void init_hclVolumeConstraintMxApplyBatchDataClass()
{
    hkClass_ctor(&hclVolumeConstraintMxApplyBatchDataClass_f, "hclVolumeConstraintMxApplyBatchData", 0, 0x160,
                  0, 0, 0, 0, hclVolumeConstraintMx_ApplyBatchDataClass_Members, 3, 0, 0, 0, 0);
}
}   // namespace f4m_142b10110

// @f4 0x142b10160
// `dynamic initializer for 'hclVolumeConstraintMxApplySingleDataClass''   hclvolumeconstraintmxreflection.cpp:203
namespace f4m_142b10170 {
extern unsigned char hclVolumeConstraintMx_ApplySingleDataClass_Members[];
extern unsigned char hclVolumeConstraintMxApplySingleDataClass_f[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hclVolumeConstraintMxApplySingleDataClass()
{
    hkClass_ctor(hclVolumeConstraintMxApplySingleDataClass_f, "hclVolumeConstraintMxApplySingleData", 0, 32, 0, 0, 0, 0, hclVolumeConstraintMx_ApplySingleDataClass_Members, 3, 0, 0, 0, 0);
}
}   // namespace f4m_142b10170

// @f4 0x142b101c0
// `dynamic initializer for 'hclVolumeConstraintMxClass''   hclvolumeconstraintmxreflection.cpp:254
namespace f4m_142b101d0 {
class hkClass;
class hkClassEnum;
class hkClassMember;
class hkCustomAttributes;

extern hkClass hclVolumeConstraintMxClass_f;
extern const hkClass hclConstraintSetClass;
extern const hkClassMember hclVolumeConstraintMxClass_Members;

hkClass* hkClass_ctor(hkClass* destination, const char* name, const hkClass* parent, int objectSize,
                     const hkClass* const* interfaces, int interfaceCount, const hkClassEnum* enums,
                     int enumCount, const hkClassMember* members, int memberCount, const void* defaults,
                     const hkCustomAttributes* attributes, unsigned int flags, int version);

// src: string "hclVolumeConstraintMx" in the reflection descriptor.
void InitializeHclVolumeConstraintMxClass()
{
    hkClass_ctor(&hclVolumeConstraintMxClass_f, "hclVolumeConstraintMx", &hclConstraintSetClass, 0x60,
                 nullptr, 0, nullptr, 0, &hclVolumeConstraintMxClass_Members, 4, nullptr, nullptr, 0, 0);
}
}   // namespace f4m_142b101d0

// @f4 0x142b10230
// `dynamic initializer for 'hclVolumeConstraintMxFrameBatchDataClass''   hclvolumeconstraintmxreflection.cpp:62
namespace f4m_142b10240 {
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

extern unsigned char hclVolumeConstraintMx_FrameBatchDataClass_Members[];
extern unsigned char hclVolumeConstraintMxFrameBatchDataClass_f[];

void hkClass_ctor(void* registry, const char* name, void* typeInfo, int typeSize,
                   void* primary, int primaryFlags, void* secondary, int secondaryFlags,
                   void* tertiary, int tertiaryFlags, void* auxiliary, void* context,
                   int auxiliaryFlags, int contextFlags);

void init_hclVolumeConstraintMxFrameBatchDataClass()
{
    hkClass_ctor(hclVolumeConstraintMxFrameBatchDataClass_f, "hclVolumeConstraintMxFrameBatchData", 0, 352,
                  0, 0, 0, 0, hclVolumeConstraintMx_FrameBatchDataClass_Members, 3, 0, 0, 0, 0);
}
}   // namespace f4m_142b10240

// @f4 0x142b10290
// `dynamic initializer for 'hclVolumeConstraintMxFrameSingleDataClass''   hclvolumeconstraintmxreflection.cpp:109
namespace f4m_142b102a0 {
extern unsigned char hclVolumeConstraintMx_FrameSingleDataClass_Members[];
extern unsigned char hclVolumeConstraintMxFrameSingleDataClass_f[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hclVolumeConstraintMxFrameSingleDataClass()
{
    hkClass_ctor(hclVolumeConstraintMxFrameSingleDataClass_f, "hclVolumeConstraintMxFrameSingleData", 0, 32, 0, 0, 0, 0, hclVolumeConstraintMx_FrameSingleDataClass_Members, 3, 0, 0, 0, 0);
}
}   // namespace f4m_142b102a0

// @f4 0x142b102f0
// `dynamic initializer for 'hclVolumeConstraintMxTypeInfo''   hclvolumeconstraintmxreflection.cpp:296
namespace f4m_142b10300 {
extern const char* hclVolumeConstraintMxTypeInfo_f;
extern const char* DAT_146574488;
extern void* DAT_146574490;
extern void* DAT_146574498;
extern void* DAT_1465744a0;
extern unsigned __int64 DAT_1465744a8;
void* getVtablehclVolumeConstraintMx();
void finishLoadedObjecthclVolumeConstraintMx(void* apObject);
void cleanupLoadedObjecthclVolumeConstraintMx_f(void* apObject);

void init_hclVolumeConstraintMxTypeInfo()
{
	void* pType = getVtablehclVolumeConstraintMx();
	hclVolumeConstraintMxTypeInfo_f = "hclVolumeConstraintMx";
	DAT_146574488 = "!hclVolumeConstraintMx";
	DAT_146574490 = finishLoadedObjecthclVolumeConstraintMx;
	DAT_146574498 = cleanupLoadedObjecthclVolumeConstraintMx_f;
	DAT_1465744a0 = pType;
	DAT_1465744a8 = 0x60;
}
}   // namespace f4m_142b10300
