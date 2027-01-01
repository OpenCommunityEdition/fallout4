#include "f4_common.h"
#include <stdint.h>

// @f4 0x141df7400
// cleanupLoadedObjecthclBoneSpaceMeshMeshDeformPOperator   hclbonespacemeshmeshdeformpoperatorreflection.cpp:78
namespace f4m_141df7410 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthclBoneSpaceMeshMeshDeformPOperator_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141df7410

// @f4 0x141df74a0
// hclBoneSpaceMeshMeshDeformPOperator::hclBoneSpaceMeshMeshDeformPOperator   hclbonespacemeshmeshdeformpoperator.h:65
namespace f4m_141df74b0 {
// The default constructor of hclBoneSpaceMeshMeshDeformPOperator: the hclOperator part sets its vtable and builds its name string, then the class
// sets its own vtable and its type (26).  src: RTTI (the vtables it stores); Havok SDK class names

// The name string of a Havok object. Its out-of-line constructor (0x1414b01b0) has no bound name yet, so this
// stand-in only forwards to it.
struct NameString_141df74b0 {
    NameString_141df74b0() { hkStringPtr_ctor(); }

    void hkStringPtr_ctor();  // the string's constructor body

    const char* text;  // 00
};

// src: RTTI (Havok cloth)
class hclOperator {
public:
    hclOperator() {}
    virtual ~hclOperator();

    uint64_t           unk08;  // 08
    NameString_141df74b0   name;   // 10
    uint32_t           type;   // 18
};

// src: RTTI (Havok cloth)
class hclBoneSpaceMeshMeshDeformPOperator : public hclOperator {
public:
    hclBoneSpaceMeshMeshDeformPOperator();
    virtual ~hclBoneSpaceMeshMeshDeformPOperator();
};

hclBoneSpaceMeshMeshDeformPOperator::hclBoneSpaceMeshMeshDeformPOperator()
{
    type = 26;
}
}   // namespace f4m_141df74b0

// @f4 0x141df74e0
// hkArray<hclBoneSpaceDeformer::LocalBlockP,hkContainerHeapAllocator>::~hkArray<hclBoneSpaceDeformer::LocalBlockP,hkContainerHeapAllocator>   hkarray.inl:533
namespace f4m_141df74f0 {
struct hkMemoryAllocator {
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};
extern "C" extern const void* hkContainerHeapAllocator_s_alloc[];

struct hkArray48 {
    void* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
};

void hkArray_dtor(hkArray48* self) {
    self->m_size = 0;
    if (self->m_capacityAndFlags >= 0) {
        hkMemoryAllocator* alloc = (hkMemoryAllocator*)hkContainerHeapAllocator_s_alloc;
        alloc->bufFree(self->m_data, (self->m_capacityAndFlags & 0x3fffffff) * 256);
    }
    self->m_data = 0;
    self->m_capacityAndFlags = 0x80000000;
}
}   // namespace f4m_141df74f0

// @f4 0x141df7540
// hkArray<hclBoneSpaceDeformer::LocalBlockUnpackedP,hkContainerHeapAllocator>::~hkArray<hclBoneSpaceDeformer::LocalBlockUnpackedP,hkContainerHeapAllocator>   hkarray.inl:533
namespace f4m_141df7550 {
struct hkMemoryAllocator {
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};
extern "C" extern const void* hkContainerHeapAllocator_s_alloc[];

struct hkArray48 {
    void* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
};

void hkArray_dtor_2(hkArray48* self) {
    self->m_size = 0;
    if (self->m_capacityAndFlags >= 0) {
        hkMemoryAllocator* alloc = (hkMemoryAllocator*)hkContainerHeapAllocator_s_alloc;
        alloc->bufFree(self->m_data, (self->m_capacityAndFlags & 0x3fffffff) * 256);
    }
    self->m_data = 0;
    self->m_capacityAndFlags = 0x80000000;
}
}   // namespace f4m_141df7550

// @f4 0x141df75d0
// hclBoneSpaceMeshMeshDeformPOperator::operator delete   hclbonespacemeshmeshdeformpoperator.h:21
namespace f4m_141df75e0 {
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
void hclBoneSpaceMeshMeshDeformPOperator_op_delete(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace f4m_141df75e0

// @f4 0x141df7620
// hclBoneSpaceMeshMeshDeformPOperator::`scalar deleting destructor'
namespace f4m_141df7630 {
void hclBoneSpaceMeshMeshDeformPOperator_dtor(void* object);
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
extern unsigned long hkMemoryRouter_s_memoryRouter;
typedef void (*FreePhysicsStorage)(void*, void*, uint32_t);

// src: RTTI hclBoneSpaceMeshMeshDeformPOperator; REASONED destroys the object and conditionally releases its storage.
void* DeletehclBoneSpaceMeshMeshDeformPOperator(void* object, uint32_t flags) {
    hclBoneSpaceMeshMeshDeformPOperator_dtor(object);
    if (flags & 1) {
        uint16_t storedSize = *reinterpret_cast<uint16_t*>(static_cast<unsigned char*>(object) + 0xA);
        const uint32_t size = storedSize == 0xFFFF ? 184 : storedSize;
        auto context = static_cast<unsigned char*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        void* allocator = *reinterpret_cast<void**>(context + 0x58);
        auto methods = *static_cast<FreePhysicsStorage**>(allocator);
        methods[2](allocator, object, size);
    }
    return object;
}
}   // namespace f4m_141df7630

// @f4 0x141df7680
// hkArrayBase<hclBoneSpaceDeformer::LocalBlockP>::_clearAndDeallocate   hkarray.inl:169
namespace f4m_141df7690 {
struct Element256
{
    unsigned char unknown000[0x100];
};

class MemoryAllocator
{
public:
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020(void* buffer, int32_t numBytes);
};

class hkArray
{
public:
    enum
    {
        kCapacityMask = 0x3FFFFFFF,
        kDontDeallocate = (int32_t)0x80000000
    };

    void hkArrayBase_clearAndDeallocate(MemoryAllocator& allocator);

    Element256* _data;
    int32_t _size;
    int32_t _capacityAndFlags;
};

void hkArray::hkArrayBase_clearAndDeallocate(MemoryAllocator& allocator)
{
    _size = 0;
    if ((_capacityAndFlags & kDontDeallocate) == 0)
        allocator.unknown020(_data, (_capacityAndFlags & kCapacityMask) * sizeof(Element256));
    _data = 0;
    _capacityAndFlags = kDontDeallocate;
}
}   // namespace f4m_141df7690

// @f4 0x141df76e0
// hkArrayBase<hclBoneSpaceDeformer::LocalBlockUnpackedP>::_clearAndDeallocate   hkarray.inl:169
namespace f4m_141df76f0 {
struct hkMemoryAllocator {
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};
struct hkArray48 {
    void* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
};

void hkArrayBase_clearAndDeallocate_2(hkArray48* self, hkMemoryAllocator* alloc) {
    self->m_size = 0;
    if (self->m_capacityAndFlags >= 0) {
        alloc->bufFree(self->m_data, (self->m_capacityAndFlags & 0x3fffffff) * 256);
    }
    self->m_data = 0;
    self->m_capacityAndFlags = 0x80000000;
}
}   // namespace f4m_141df76f0

// @f4 0x141df7760
// hkArray<hclBoneSpaceDeformer::LocalBlockP,hkContainerHeapAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_141df7770 {
struct hkMemoryAllocator {
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};
extern "C" extern const void* hkContainerHeapAllocator_s_alloc[];

struct hkArray48 {
    void* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
};

void hkArray_clearAndDeallocate(hkArray48* self) {
    self->m_size = 0;
    if (self->m_capacityAndFlags >= 0) {
        hkMemoryAllocator* alloc = (hkMemoryAllocator*)hkContainerHeapAllocator_s_alloc;
        alloc->bufFree(self->m_data, (self->m_capacityAndFlags & 0x3fffffff) * 256);
    }
    self->m_data = 0;
    self->m_capacityAndFlags = 0x80000000;
}
}   // namespace f4m_141df7770

// @f4 0x141df77c0
// hkArray<hclBoneSpaceDeformer::LocalBlockUnpackedP,hkContainerHeapAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_141df77d0 {
struct PhysicsArrayEntry;
struct HavokHeap;

struct HeapDispatch
{
    void* allocateBlock;
    void* freeBlock;
    void* allocateBuffer;
    void* freeBuffer;
    void (*releaseArray)(HavokHeap* heap, void* storage, int32_t bytes);
};

struct HavokHeap
{
    const HeapDispatch* dispatch;

    void ReleaseArray(void* storage, int32_t bytes)
    {
        dispatch->releaseArray(this, storage, bytes);
    }
};

extern HavokHeap hkContainerHeapAllocator_s_alloc;

struct PhysicsArray
{
    PhysicsArrayEntry* data;
    int32_t size;
    int32_t capacityAndFlags;

    void hkArray_clearAndDeallocate_2();
};

void PhysicsArray::hkArray_clearAndDeallocate_2()
{
    const int32_t capacity = capacityAndFlags;
    size = 0;
    if (capacity >= 0)
    {
        const int32_t elementBytes = 256;
        hkContainerHeapAllocator_s_alloc.ReleaseArray(data, (capacity & 0x3fffffff) * elementBytes);
    }
    data = 0;
    capacityAndFlags = INT32_MIN;
}
}   // namespace f4m_141df77d0

// @f4 0x142b0b640
// `dynamic initializer for 'hclBoneSpaceMeshMeshDeformPOperatorClass''   hclbonespacemeshmeshdeformpoperatorreflection.cpp:62
namespace f4m_142b0b650 {
extern const char hclBoneSpaceMeshMeshDeformPOperatorClass_Members[];
extern unsigned char hclBoneSpaceMeshMeshDeformOperatorClass[];
extern unsigned char hclBoneSpaceMeshMeshDeformPOperatorClass_f[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, const char*, uint32_t, int64_t, int64_t, int, uint32_t);

void init_hclBoneSpaceMeshMeshDeformPOperatorClass()
{
    hkClass_ctor(hclBoneSpaceMeshMeshDeformPOperatorClass_f, "hclBoneSpaceMeshMeshDeformPOperator", hclBoneSpaceMeshMeshDeformOperatorClass, 184, 0, 0, 0, 0, hclBoneSpaceMeshMeshDeformPOperatorClass_Members, 2, 0, 0, 0, 1);
}
}   // namespace f4m_142b0b650

// @f4 0x142b0b6b0
// `dynamic initializer for 'hclBoneSpaceMeshMeshDeformPOperatorTypeInfo''   hclbonespacemeshmeshdeformpoperatorreflection.cpp:104
namespace f4m_142b0b6c0 {
extern const void* hclBoneSpaceMeshMeshDeformPOperatorTypeInfo_f;
extern const void* DAT_146571208;
extern void (*DAT_146571210)();
extern void (*DAT_146571218)();
extern void* DAT_146571220;
extern unsigned __int64 DAT_146571228;
extern char DAT_142e860c0[];
extern char DAT_142e860e8[];
void* getVtablehclBoneSpaceMeshMeshDeformPOperator();
void finishLoadedObjecthclBoneSpaceMeshMeshDeformPOperator();
void cleanupLoadedObjecthclBoneSpaceMeshMeshDeformPOperator_f();

void init_hclBoneSpaceMeshMeshDeformPOperatorTypeInfo()
{
	void* pResult = getVtablehclBoneSpaceMeshMeshDeformPOperator();
	hclBoneSpaceMeshMeshDeformPOperatorTypeInfo_f = DAT_142e860c0;
	DAT_146571208 = DAT_142e860e8;
	DAT_146571210 = finishLoadedObjecthclBoneSpaceMeshMeshDeformPOperator;
	DAT_146571218 = cleanupLoadedObjecthclBoneSpaceMeshMeshDeformPOperator_f;
	DAT_146571220 = pResult;
	DAT_146571228 = 0xb8;
}
}   // namespace f4m_142b0b6c0
