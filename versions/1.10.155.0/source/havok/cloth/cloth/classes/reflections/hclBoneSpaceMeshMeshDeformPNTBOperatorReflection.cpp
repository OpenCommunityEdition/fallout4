#include "f4_common.h"
#include <limits.h>
#include <xmmintrin.h>

// @f4 0x141df6ac0
// finishLoadedObjecthclBoneSpaceMeshMeshDeformPNTBOperator   hclbonespacemeshmeshdeformpntboperatorreflection.cpp:72
namespace f4m_141df6ad0 {
extern const void* const DAT_142e858f8[];
extern const void* const DAT_142e85de8[];

struct OperatorSettings;
OperatorSettings* hkStringPtr_ctor(OperatorSettings* settings);

struct ClothOperator
{
    const void* const* dispatch;
    uint64_t referenceState;

    struct
    {
        uint64_t bindingState;
        uint32_t vertexFormat;
    } settings;
};

void finishLoadedObjecthclBoneSpaceMeshMeshDeformPNTBOperator_f(ClothOperator* storage)
{
    if (storage)
    {
        storage->dispatch = DAT_142e858f8;
        hkStringPtr_ctor(reinterpret_cast<OperatorSettings*>(&storage->settings));
        storage->dispatch = DAT_142e85de8;
        storage->settings.vertexFormat = 0x1d;
    }
}
}   // namespace f4m_141df6ad0

// @f4 0x141df6b00
// cleanupLoadedObjecthclBoneSpaceMeshMeshDeformPNTBOperator   hclbonespacemeshmeshdeformpntboperatorreflection.cpp:78
namespace f4m_141df6b10 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthclBoneSpaceMeshMeshDeformPNTBOperator_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141df6b10

// @f4 0x141df6ba0
// hclBoneSpaceMeshMeshDeformPNTBOperator::hclBoneSpaceMeshMeshDeformPNTBOperator   hclbonespacemeshmeshdeformpntboperator.h:65
namespace f4m_141df6bb0 {
// The default constructor of hclBoneSpaceMeshMeshDeformPNTBOperator: the hclOperator part sets its vtable and builds its name string, then the class
// sets its own vtable and its type (29).  src: RTTI (the vtables it stores); Havok SDK class names

// The name string of a Havok object. Its out-of-line constructor (0x1414b01b0) has no bound name yet, so this
// stand-in only forwards to it.
struct NameString_141df6bb0 {
    NameString_141df6bb0() { hkStringPtr_ctor(); }

    void hkStringPtr_ctor();  // the string's constructor body

    const char* text;  // 00
};

// src: RTTI (Havok cloth)
class hclOperator {
public:
    hclOperator() {}
    virtual ~hclOperator();

    uint64_t           unk08;  // 08
    NameString_141df6bb0   name;   // 10
    uint32_t           type;   // 18
};

// src: RTTI (Havok cloth)
class hclBoneSpaceMeshMeshDeformPNTBOperator : public hclOperator {
public:
    hclBoneSpaceMeshMeshDeformPNTBOperator();
    virtual ~hclBoneSpaceMeshMeshDeformPNTBOperator();
};

hclBoneSpaceMeshMeshDeformPNTBOperator::hclBoneSpaceMeshMeshDeformPNTBOperator()
{
    type = 29;
}
}   // namespace f4m_141df6bb0

// @f4 0x141df6be0
// hkArray<hclBoneSpaceDeformer::LocalBlockPNTB,hkContainerHeapAllocator>::~hkArray<hclBoneSpaceDeformer::LocalBlockPNTB,hkContainerHeapAllocator>   hkarray.inl:533
namespace f4m_141df6bf0 {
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
        alloc->bufFree(self->m_data, (self->m_capacityAndFlags & 0x3fffffff) * 640);
    }
    self->m_data = 0;
    self->m_capacityAndFlags = 0x80000000;
}
}   // namespace f4m_141df6bf0

// @f4 0x141df6c40
// hkArray<hclBoneSpaceDeformer::LocalBlockUnpackedPNTB,hkContainerHeapAllocator>::~hkArray<hclBoneSpaceDeformer::LocalBlockUnpackedPNTB,hkContainerHeapAllocator>   hkarray.inl:533
namespace f4m_141df6c50 {
typedef void (*BufFreeFn_141df6c50)(void* self, void* p, int numBytes);
struct HeapAllocator_141df6c50 { BufFreeFn_141df6c50* vtable; };
extern HeapAllocator_141df6c50 hkContainerHeapAllocator_s_alloc;
struct hkArray1024_141df6c50 { void* data; int size; int capacityAndFlags; void clearAndDeallocate(); };
void hkArray1024_141df6c50::clearAndDeallocate() { size = 0; if (capacityAndFlags >= 0) hkContainerHeapAllocator_s_alloc.vtable[4](&hkContainerHeapAllocator_s_alloc, data, (capacityAndFlags & 0x3fffffff) * 1024); data = 0; capacityAndFlags = 0x80000000; }
}   // namespace f4m_141df6c50

// @f4 0x141df6cd0
// hclBoneSpaceMeshMeshDeformPNTBOperator::operator delete   hclbonespacemeshmeshdeformpntboperator.h:21
namespace f4m_141df6ce0 {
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
void hclBoneSpaceMeshMeshDeformPNTBOperator_op_delete(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace f4m_141df6ce0

// @f4 0x141df6d20
// hclBoneSpaceMeshMeshDeformPNTBOperator::`scalar deleting destructor'
namespace f4m_141df6d30 {
void hclBoneSpaceMeshMeshDeformPNTBOperator_dtor(void* object);
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
extern unsigned long hkMemoryRouter_s_memoryRouter;
typedef void (*FreePhysicsStorage)(void*, void*, uint32_t);

// src: RTTI hclBoneSpaceMeshMeshDeformPNTBOperator; REASONED destroys the object and conditionally releases its storage.
void* DeletehclBoneSpaceMeshMeshDeformPNTBOperator(void* object, uint32_t flags) {
    hclBoneSpaceMeshMeshDeformPNTBOperator_dtor(object);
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
}   // namespace f4m_141df6d30

// @f4 0x141df6d80
// hkArrayBase<hclBoneSpaceDeformer::LocalBlockPNTB>::_clearAndDeallocate   hkarray.inl:169
namespace f4m_141df6d90 {
// Havok's heap allocator interface.  src: modding community (Buffout 4 PDB)
class hkMemoryAllocator {
public:
    // Slot order: src: reasoned (bufFree is slot 4)
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* block, int numBytes);
    virtual void* bufAlloc(int& numBytes);
    virtual void bufFree(void* buffer, int numBytes);
};

// class key unknown (no RTTI)
class hclBoneSpaceDeformer {
public:
    // class key unknown (no RTTI)
    struct LocalBlockPNTB {
        uint8_t data[0x280];  // src: reasoned (the size the code uses)
    };
};

// The storage of Havok's dynamic array.  src: modding community (Buffout 4 PDB)
template <class T>
class hkArrayBase {
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF, DONT_DEALLOCATE_FLAG = 0x80000000 };

    void _clearAndDeallocate(hkMemoryAllocator& allocator);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// Empties the array and frees its heap block (unless it does not own it).  src: modding community (Buffout 4 PDB)
template <>
void hkArrayBase<hclBoneSpaceDeformer::LocalBlockPNTB>::_clearAndDeallocate(hkMemoryAllocator& allocator)
{
    m_size = 0;
    if (m_capacityAndFlags >= 0) {
        allocator.bufFree(m_data, (m_capacityAndFlags & CAPACITY_MASK) * static_cast<int>(sizeof(hclBoneSpaceDeformer::LocalBlockPNTB)));
    }
    m_data = 0;
    m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}
}   // namespace f4m_141df6d90

// @f4 0x141df6dd0
// hkArrayBase<hclBoneSpaceDeformer::LocalBlockUnpackedPNTB>::_clearAndDeallocate   hkarray.inl:169
namespace f4m_141df6de0 {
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
    unsigned char unknown000[0x400];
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

    Element* _data;
    int32_t _size;
    int32_t _capacityAndFlags;
};

void hkArray::hkArrayBase_clearAndDeallocate(MemoryAllocator& allocator)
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
}   // namespace f4m_141df6de0

// @f4 0x141df6e50
// hkArray<hclBoneSpaceDeformer::LocalBlockPNTB,hkContainerHeapAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_141df6e60 {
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
        alloc->bufFree(self->m_data, (self->m_capacityAndFlags & 0x3fffffff) * 640);
    }
    self->m_data = 0;
    self->m_capacityAndFlags = 0x80000000;
}
}   // namespace f4m_141df6e60

// @f4 0x141df6eb0
// hkArray<hclBoneSpaceDeformer::LocalBlockUnpackedPNTB,hkContainerHeapAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_141df6ec0 {
typedef void (*BufFreeFn_141df6ec0)(void* self, void* p, int numBytes);
struct HeapAllocator_141df6ec0 { BufFreeFn_141df6ec0* vtable; };
extern HeapAllocator_141df6ec0 hkContainerHeapAllocator_s_alloc;
struct hkArray1024_141df6ec0 { void* data; int size; int capacityAndFlags; void clearAndDeallocate(); };
void hkArray1024_141df6ec0::clearAndDeallocate() { size = 0; if (capacityAndFlags >= 0) hkContainerHeapAllocator_s_alloc.vtable[4](&hkContainerHeapAllocator_s_alloc, data, (capacityAndFlags & 0x3fffffff) * 1024); data = 0; capacityAndFlags = 0x80000000; }
}   // namespace f4m_141df6ec0

// @f4 0x142b0b4a0
// `dynamic initializer for 'hclBoneSpaceMeshMeshDeformPNTBOperatorClass''   hclbonespacemeshmeshdeformpntboperatorreflection.cpp:62
namespace f4m_142b0b4b0 {
extern const char hclBoneSpaceMeshMeshDeformPNTBOperatorClass_Members[];
extern unsigned char hclBoneSpaceMeshMeshDeformOperatorClass[];
extern unsigned char hclBoneSpaceMeshMeshDeformPNTBOperatorClass_f[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, const char*, uint32_t, int64_t, int64_t, int, uint32_t);

void init_hclBoneSpaceMeshMeshDeformPNTBOperatorClass()
{
    hkClass_ctor(hclBoneSpaceMeshMeshDeformPNTBOperatorClass_f, "hclBoneSpaceMeshMeshDeformPNTBOperator", hclBoneSpaceMeshMeshDeformOperatorClass, 184, 0, 0, 0, 0, hclBoneSpaceMeshMeshDeformPNTBOperatorClass_Members, 2, 0, 0, 0, 1);
}
}   // namespace f4m_142b0b4b0

// @f4 0x142b0b510
// `dynamic initializer for 'hclBoneSpaceMeshMeshDeformPNTBOperatorTypeInfo''   hclbonespacemeshmeshdeformpntboperatorreflection.cpp:104
namespace f4m_142b0b520 {
extern const void* hclBoneSpaceMeshMeshDeformPNTBOperatorTypeInfo_f;
extern const void* DAT_146571108;
extern void (*DAT_146571110)();
extern void (*DAT_146571118)();
extern void* DAT_146571120;
extern unsigned __int64 DAT_146571128;
extern char DAT_142e85e50[];
extern char DAT_142e85e78[];
void* getVtablehclBoneSpaceMeshMeshDeformPNTBOperator();
void finishLoadedObjecthclBoneSpaceMeshMeshDeformPNTBOperator_f();
void cleanupLoadedObjecthclBoneSpaceMeshMeshDeformPNTBOperator_f();

void init_hclBoneSpaceMeshMeshDeformPNTBOperatorTypeInfo()
{
	void* pResult = getVtablehclBoneSpaceMeshMeshDeformPNTBOperator();
	hclBoneSpaceMeshMeshDeformPNTBOperatorTypeInfo_f = DAT_142e85e50;
	DAT_146571108 = DAT_142e85e78;
	DAT_146571110 = finishLoadedObjecthclBoneSpaceMeshMeshDeformPNTBOperator_f;
	DAT_146571118 = cleanupLoadedObjecthclBoneSpaceMeshMeshDeformPNTBOperator_f;
	DAT_146571120 = pResult;
	DAT_146571128 = 0xb8;
}
}   // namespace f4m_142b0b520
