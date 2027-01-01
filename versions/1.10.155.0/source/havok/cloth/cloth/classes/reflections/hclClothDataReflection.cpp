#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "hkPlanarPrelude.h"
#include <xmmintrin.h>
#include <stdint.h>

// @f4 0x141df8ea0
// hclClothData::staticClass   hclclothdatareflection.cpp:104
namespace f4m_141df8eb0 {
extern char hclClothDataClass_f;

class BGSProcedureRangeExecState
{
public:
    const void* hclClothData_staticClass() const;
};

const void* BGSProcedureRangeExecState::hclClothData_staticClass() const
{
    return &hclClothDataClass_f;
}
}   // namespace f4m_141df8eb0

// @f4 0x141df8eb0
// finishLoadedObjecthclClothData   hclclothdatareflection.cpp:111
namespace f4m_141df8ec0 {
uint64_t hkStringPtr_ctor(uint64_t);

extern unsigned char DAT_142e86fe8[];

void finishLoadedObjecthclClothData_f(uint64_t arg1)
{
    if (!(arg1 == 0)) {
        *reinterpret_cast<uint64_t*>((arg1 + 16) - 0x10) = reinterpret_cast<uintptr_t>(DAT_142e86fe8);
        hkStringPtr_ctor((arg1 + 16));
    }
}
}   // namespace f4m_141df8ec0

// @f4 0x141df8ee0
// cleanupLoadedObjecthclClothData   hclclothdatareflection.cpp:117
namespace f4m_141df8ef0 {
struct Object_141df8ef0
{
    virtual void Call(uint32_t flags); // slot 0

    void cleanupLoadedObjecthclClothData_f();
};

// Calls virtual function 0 with 0.
void Object_141df8ef0::cleanupLoadedObjecthclClothData_f()
{
    Call(0);
}
}   // namespace f4m_141df8ef0

// @f4 0x141df8ef0
// getVtablehclClothData   hclclothdatareflection.cpp:121
namespace f4m_141df8f00 {
// src: PC_PDB_2019 0x141df8f00
extern uint8_t DAT_142e86fe8[];
extern "C" void hkStringPtr_ctor(void* self, uint32_t flag);

struct Obj
{
    uint64_t vtablePtr;   // 0x00 -> rsp+0x20
    uint8_t pad[0x10];    // 0x08..0x17
    uint8_t tail[0x60];   // 0x18..0x77
};

uint64_t getVtablehclClothData_f()
{
    Obj o;
    o.vtablePtr = (uint64_t)DAT_142e86fe8;
    hkStringPtr_ctor(&o.pad[8], 0);
    return o.vtablePtr;
}
}   // namespace f4m_141df8f00

// @f4 0x141df9040
// hclClothData::hclClothData   hclclothdata.h:224
namespace f4m_141df9050 {
extern void* DAT_142e86fe8[];
void hkStringPtr_ctor(void* apThis);

void** hclClothData_ctor(void** apThis)
{
	*apThis = DAT_142e86fe8;
	hkStringPtr_ctor(apThis + 2);
	return apThis;
}
}   // namespace f4m_141df9050

// @f4 0x141df9070
// hkArray<hclBufferDefinition const *,hkContainerHeapAllocator>::~hkArray<hclBufferDefinition const *,hkContainerHeapAllocator>   hkarray.inl:533
namespace f4m_141df9080 {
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
        hkContainerHeapAllocator_s_alloc[4](&hkContainerHeapAllocator_s_alloc, array->data, (capacityAndFlags & 0x3fffffffu) * 8);
    }
    array->data = nullptr;
    array->capacityAndFlags = INT32_MIN;
}
}   // namespace f4m_141df9080

// @f4 0x141df90d0
// hkArray<hclClothState const *,hkContainerHeapAllocator>::~hkArray<hclClothState const *,hkContainerHeapAllocator>   hkarray.inl:533
namespace f4m_141df90e0 {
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
        hkContainerHeapAllocator_s_alloc[4](&hkContainerHeapAllocator_s_alloc, array->data, (capacityAndFlags & 0x3fffffffu) * 8);
    }
    array->data = nullptr;
    array->capacityAndFlags = INT32_MIN;
}
}   // namespace f4m_141df90e0

// @f4 0x141df9130
// hkArray<hclOperator const *,hkContainerHeapAllocator>::~hkArray<hclOperator const *,hkContainerHeapAllocator>   hkarray.inl:533
namespace f4m_141df9140 {
struct PhysicsArrayStorage {
    void* data;
    int32_t size;
    int32_t capacityAndFlags;
};
typedef void (*ReleasePhysicsBlock)(void*, void*, uint32_t);
extern ReleasePhysicsBlock* hkContainerHeapAllocator_s_alloc;

// src: REASONED; Frees owned physics array storage and resets the header.
void hkArray_dtor_3(PhysicsArrayStorage* array) {
    const int32_t capacityAndFlags = array->capacityAndFlags;
    array->size = 0;
    if (capacityAndFlags >= 0) {
        hkContainerHeapAllocator_s_alloc[4](&hkContainerHeapAllocator_s_alloc, array->data, (capacityAndFlags & 0x3fffffffu) * 8);
    }
    array->data = nullptr;
    array->capacityAndFlags = INT32_MIN;
}
}   // namespace f4m_141df9140

// @f4 0x141df9190
// hkArray<hclSimClothData const *,hkContainerHeapAllocator>::~hkArray<hclSimClothData const *,hkContainerHeapAllocator>   hkarray.inl:533
namespace f4m_141df91a0 {
struct PhysicsArrayStorage {
    void* data;
    int32_t size;
    int32_t capacityAndFlags;
};
typedef void (*ReleasePhysicsBlock)(void*, void*, uint32_t);
extern ReleasePhysicsBlock* hkContainerHeapAllocator_s_alloc;

// src: REASONED; Frees owned physics array storage and resets the header.
void hkArray_dtor_4(PhysicsArrayStorage* array) {
    const int32_t capacityAndFlags = array->capacityAndFlags;
    array->size = 0;
    if (capacityAndFlags >= 0) {
        hkContainerHeapAllocator_s_alloc[4](&hkContainerHeapAllocator_s_alloc, array->data, (capacityAndFlags & 0x3fffffffu) * 8);
    }
    array->data = nullptr;
    array->capacityAndFlags = INT32_MIN;
}
}   // namespace f4m_141df91a0

// @f4 0x141df91f0
// hkArray<hclTransformSetDefinition const *,hkContainerHeapAllocator>::~hkArray<hclTransformSetDefinition const *,hkContainerHeapAllocator>   hkarray.inl:533
namespace f4m_141df9200 {
// hkContainerHeapAllocator::s_alloc — first field is the vtable pointer // src: reasoned
struct hkContainerHeapAllocator_s {
    void* vtable;
};

extern hkContainerHeapAllocator_s hkContainerHeapAllocator_s_alloc;

// hkArray<hclTransformSetDefinition const*,hkContainerHeapAllocator>::~hkArray // src: PDB 1.10.155
void hkArray_dtor_5(void* _this) {
    // hkArray layout: m_data (0x0), m_size (0x8), m_capacityAndFlags (0xC) // src: reasoned
    void** m_data = (void**)_this;
    int32_t* m_size = (int32_t*)((uint8_t*)_this + 8);
    int32_t* m_capacityAndFlags = (int32_t*)((uint8_t*)_this + 0xC);

    int32_t capacityAndFlags = *m_capacityAndFlags;
    *m_size = 0;

    if (capacityAndFlags >= 0) {
        void* data = *m_data;
        // bufFree via vtable[4] (offset 0x20), this=&hkContainerHeapAllocator_s_alloc // src: reasoned
        void** vtable = (void**)hkContainerHeapAllocator_s_alloc.vtable;
        ((void(*)(void*, void*, int32_t))vtable[4])(&hkContainerHeapAllocator_s_alloc, data, (capacityAndFlags & 0x3FFFFFFF) * 8);
        *m_data = 0;
        *m_capacityAndFlags = 0x80000000;
    } else {
        *m_data = 0;
        *m_capacityAndFlags = 0x80000000;
    }
}
}   // namespace f4m_141df9200

// @f4 0x141df92b0
// hclClothData::operator delete   hclclothdata.h:36
namespace f4m_141df92c0 {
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
void hclClothData_op_delete(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace f4m_141df92c0

// @f4 0x141df9300
// hclClothData::`scalar deleting destructor'
namespace f4m_141df9310 {
void hclClothData_dtor(void* object);
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
extern unsigned long hkMemoryRouter_s_memoryRouter;
typedef void (*FreePhysicsStorage)(void*, void*, uint32_t);

// src: RTTI hclClothData; REASONED destroys the object and conditionally releases its storage.
void* DeletehclClothData(void* object, uint32_t flags) {
    hclClothData_dtor(object);
    if (flags & 1) {
        uint16_t storedSize = *reinterpret_cast<uint16_t*>(static_cast<unsigned char*>(object) + 0xA);
        const uint32_t size = storedSize == 0xFFFF ? 128 : storedSize;
        auto context = static_cast<unsigned char*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        void* allocator = *reinterpret_cast<void**>(context + 0x58);
        auto methods = *static_cast<FreePhysicsStorage**>(allocator);
        methods[2](allocator, object, size);
    }
    return object;
}
}   // namespace f4m_141df9310

// @f4 0x141df9360
// hkArrayBase<hclBufferDefinition const *>::_clearAndDeallocate   hkarray.inl:169
namespace f4m_141df9370 {
typedef void* Element;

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
    void hkArrayBase_clearAndDeallocate(Allocator& allocator);
};
// src: New Vegas Havok array clear and deallocate reference.
void Array::hkArrayBase_clearAndDeallocate(Allocator& allocator)
{
    count = 0;
    if ((capacity & 0x80000000) == 0)
        allocator.ReturnMemory(data, (capacity & 0x3fffffff) * sizeof(Element));
    data = 0;
    capacity = 0x80000000;
}
}   // namespace f4m_141df9370

// @f4 0x141df93c0
// hkArrayBase<hclClothState const *>::_clearAndDeallocate   hkarray.inl:169
namespace f4m_141df93d0 {
typedef void* Element;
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
}   // namespace f4m_141df93d0

// @f4 0x141df9420
// hkArrayBase<hclOperator const *>::_clearAndDeallocate   hkarray.inl:169
namespace f4m_141df9430 {
typedef void* Element;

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
    void hkArrayBase_clearAndDeallocate_3(Allocator& allocator);
};
// src: New Vegas Havok array clear and deallocate reference.
void Array::hkArrayBase_clearAndDeallocate_3(Allocator& allocator)
{
    count = 0;
    if ((capacity & 0x80000000) == 0)
        allocator.ReturnMemory(data, (capacity & 0x3fffffff) * sizeof(Element));
    data = 0;
    capacity = 0x80000000;
}
}   // namespace f4m_141df9430

// @f4 0x141df9480
// hkArrayBase<hclSimClothData const *>::_clearAndDeallocate   hkarray.inl:169
namespace f4m_141df9490 {
typedef void* Element;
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
    void hkArrayBase_clearAndDeallocate_4(Allocator& allocator);
};
// src: New Vegas Havok array clear/deallocate reference; concrete original type unknown.
void Array::hkArrayBase_clearAndDeallocate_4(Allocator& allocator) {
    count = 0;
    if ((capacity & 0x80000000) == 0)
        allocator.ReturnMemory(data, (capacity & 0x3fffffff) * sizeof(Element));
    data = 0;
    capacity = 0x80000000;
}
}   // namespace f4m_141df9490

// @f4 0x141df94e0
// hkArrayBase<hclTransformSetDefinition const *>::_clearAndDeallocate   hkarray.inl:169
namespace f4m_141df94f0 {
// The heap interface the array frees its block through.
struct MemoryHeap
{
    virtual ~MemoryHeap();
    virtual void* Allocate(size_t size, uint32_t alignment);
    virtual void* Reallocate(void* block, size_t size, uint32_t alignment);
    virtual void Unknown18();
    virtual void Deallocate(void* block, uint32_t size);
};

// A dynamic array of pointers whose block comes from a caller-supplied heap. The top bit of the
// capacity word marks a block the array does not own.
struct HeapPointerArray
{
    void** data;        // 00
    uint32_t size;      // 08
    int32_t capacity;   // 0C

    void hkArrayBase_clearAndDeallocate_5(MemoryHeap* heap);
};

// Empties the array and returns its block to the heap when the array owns it.
void HeapPointerArray::hkArrayBase_clearAndDeallocate_5(MemoryHeap* heap)
{
    size = 0;
    if (capacity >= 0) {
        heap->Deallocate(data, static_cast<uint32_t>(capacity & 0x3fffffff) * 8u);
    }
    data = 0;
    capacity = static_cast<int32_t>(0x80000000);
}
}   // namespace f4m_141df94f0

// @f4 0x141df9590
// hkArray<hclBufferDefinition const *,hkContainerHeapAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_141df95a0 {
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
        hkContainerHeapAllocator_s_alloc[4](&hkContainerHeapAllocator_s_alloc, array->data, (capacityAndFlags & 0x3fffffffu) * 8);
    }
    array->data = nullptr;
    array->capacityAndFlags = INT32_MIN;
}
}   // namespace f4m_141df95a0

// @f4 0x141df95f0
// hkArray<hclClothState const *,hkContainerHeapAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_141df9600 {
// hkArray of 8-byte elements: clears the size and, when the storage is heap-allocated (capacity flag clear), frees
// it through the container heap allocator; leaves the array empty with the "don't free" flag set.

class hkContainerHeapAllocator
{
public:
	virtual void Unk00() = 0;
	virtual void Unk01() = 0;
	virtual void Unk02() = 0;
	virtual void Unk03() = 0;
	virtual void BufFree(void* a_ptr, int32_t a_numBytes) = 0;  // 0x20
};

extern uint64_t hkContainerHeapAllocator_s_alloc;

struct Element8
{
	uint64_t unk00;  // 00
};

struct hkArray8
{
	void hkArray_clearAndDeallocate_2();

	Element8* data;                 // 00
	int32_t size;                    // 08
	int32_t capacityAndFlags;        // 0C
};

void hkArray8::hkArray_clearAndDeallocate_2()
{
	size = 0;
	if (capacityAndFlags >= 0)
		reinterpret_cast<hkContainerHeapAllocator*>(&hkContainerHeapAllocator_s_alloc)->BufFree(data, (capacityAndFlags & 0x3FFFFFFF) * sizeof(Element8));
	data = 0;
	capacityAndFlags = 0x80000000;
}
}   // namespace f4m_141df9600

// @f4 0x141df9650
// hkArray<hclOperator const *,hkContainerHeapAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_141df9660 {
struct PhysicsArrayStorage {
    void* data;
    int32_t size;
    int32_t capacityAndFlags;
};
typedef void (*ReleasePhysicsBlock)(void*, void*, uint32_t);
extern ReleasePhysicsBlock* hkContainerHeapAllocator_s_alloc;

// src: REASONED; Frees owned physics array storage and resets the header.
void hkArray_clearAndDeallocate_3(PhysicsArrayStorage* array) {
    const int32_t capacityAndFlags = array->capacityAndFlags;
    array->size = 0;
    if (capacityAndFlags >= 0) {
        hkContainerHeapAllocator_s_alloc[4](&hkContainerHeapAllocator_s_alloc, array->data, (capacityAndFlags & 0x3fffffffu) * 8);
    }
    array->data = nullptr;
    array->capacityAndFlags = INT32_MIN;
}
}   // namespace f4m_141df9660

// @f4 0x141df96b0
// hkArray<hclSimClothData const *,hkContainerHeapAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_141df96c0 {
struct PhysicsArrayStorage {
    void* data;
    int32_t size;
    int32_t capacityAndFlags;
};
typedef void (*ReleasePhysicsBlock)(void*, void*, uint32_t);
extern ReleasePhysicsBlock* hkContainerHeapAllocator_s_alloc;

// src: REASONED; Frees owned physics array storage and resets the header.
void hkArray_clearAndDeallocate_4(PhysicsArrayStorage* array) {
    const int32_t capacityAndFlags = array->capacityAndFlags;
    array->size = 0;
    if (capacityAndFlags >= 0) {
        hkContainerHeapAllocator_s_alloc[4](&hkContainerHeapAllocator_s_alloc, array->data, (capacityAndFlags & 0x3fffffffu) * 8);
    }
    array->data = nullptr;
    array->capacityAndFlags = INT32_MIN;
}
}   // namespace f4m_141df96c0

// @f4 0x141df9710
// hkArray<hclTransformSetDefinition const *,hkContainerHeapAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_141df9720 {
struct PhysicsArrayStorage {
    void* data;
    int32_t size;
    int32_t capacityAndFlags;
};
typedef void (*ReleasePhysicsBlock)(void*, void*, uint32_t);
extern ReleasePhysicsBlock* hkContainerHeapAllocator_s_alloc;

// src: REASONED; Frees owned physics array storage and resets the header.
void hkArray_clearAndDeallocate_5(PhysicsArrayStorage* array) {
    const int32_t capacityAndFlags = array->capacityAndFlags;
    array->size = 0;
    if (capacityAndFlags >= 0) {
        hkContainerHeapAllocator_s_alloc[4](&hkContainerHeapAllocator_s_alloc, array->data, (capacityAndFlags & 0x3fffffffu) * 8);
    }
    array->data = nullptr;
    array->capacityAndFlags = INT32_MIN;
}
}   // namespace f4m_141df9720

// @f4 0x142b0bcc0
// `dynamic initializer for 'hclClothDataClass''   hclclothdatareflection.cpp:101
namespace f4m_142b0bcd0 {
extern unsigned char hclClothDataEnums[];
extern unsigned char hclClothDataClass_Members_f[];
extern unsigned char hkReferencedObjectClass_f[];
extern unsigned char hclClothDataClass_f[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, void*, uint32_t, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void init_hclClothDataClass()
{
    hkClass_ctor(hclClothDataClass_f, "hclClothData", hkReferencedObjectClass_f, 128, 0, 0, hclClothDataEnums, 1, hclClothDataClass_Members_f, 8, 0, 0, 0, 1);
}
}   // namespace f4m_142b0bcd0

// @f4 0x142b0bd40
// `dynamic initializer for 'hclClothDataClass_Members''   hclclothdatareflection.cpp:84
namespace f4m_142b0bd50 {
extern uint64_t hclClothDataPlatformEnum;
extern uint64_t DAT_1438601d8;

// src: REASONED; Copies the static scalar value.
void init_hclClothDataClass_Members() {
    DAT_1438601d8 = hclClothDataPlatformEnum;
}
}   // namespace f4m_142b0bd50

// @f4 0x142b0bd50
// `dynamic initializer for 'hclClothDataTypeInfo''   hclclothdatareflection.cpp:143
namespace f4m_142b0bd60 {
extern const void* hclClothDataTypeInfo_f;
extern const void* DAT_146571608;
extern void (*DAT_146571610)();
extern void (*DAT_146571618)();
extern void* DAT_146571620;
extern unsigned __int64 DAT_146571628;
extern char DAT_142de00b8[];
extern char DAT_142e87008[];
void* getVtablehclClothData_f();
void finishLoadedObjecthclClothData_f();
void cleanupLoadedObjecthclClothData_f();

void init_hclClothDataTypeInfo()
{
	void* pResult = getVtablehclClothData_f();
	hclClothDataTypeInfo_f = DAT_142de00b8;
	DAT_146571608 = DAT_142e87008;
	DAT_146571610 = finishLoadedObjecthclClothData_f;
	DAT_146571618 = cleanupLoadedObjecthclClothData_f;
	DAT_146571620 = pResult;
	DAT_146571628 = 0x80;
}
}   // namespace f4m_142b0bd60
