#include "f4_common.h"
#include <limits.h>
#include <xmmintrin.h>
#include <stdint.h>

// @f4 0x141df6f80
// cleanupLoadedObjecthclBoneSpaceMeshMeshDeformPNTOperator   hclbonespacemeshmeshdeformpntoperatorreflection.cpp:78
namespace f4m_141df6f90 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthclBoneSpaceMeshMeshDeformPNTOperator_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141df6f90

// @f4 0x141df7020
// hclBoneSpaceMeshMeshDeformPNTOperator::hclBoneSpaceMeshMeshDeformPNTOperator   hclbonespacemeshmeshdeformpntoperator.h:66
namespace f4m_141df7030 {
// The default constructor of hclBoneSpaceMeshMeshDeformPNTOperator: the hclOperator part sets its vtable and builds its name string, then the class
// sets its own vtable and its type (28).  src: RTTI (the vtables it stores); Havok SDK class names

// The name string of a Havok object. Its out-of-line constructor (0x1414b01b0) has no bound name yet, so this
// stand-in only forwards to it.
struct NameString_141df7030 {
    NameString_141df7030() { hkStringPtr_ctor(); }

    void hkStringPtr_ctor();  // the string's constructor body

    const char* text;  // 00
};

// src: RTTI (Havok cloth)
class hclOperator {
public:
    hclOperator() {}
    virtual ~hclOperator();

    uint64_t           unk08;  // 08
    NameString_141df7030   name;   // 10
    uint32_t           type;   // 18
};

// src: RTTI (Havok cloth)
class hclBoneSpaceMeshMeshDeformPNTOperator : public hclOperator {
public:
    hclBoneSpaceMeshMeshDeformPNTOperator();
    virtual ~hclBoneSpaceMeshMeshDeformPNTOperator();
};

hclBoneSpaceMeshMeshDeformPNTOperator::hclBoneSpaceMeshMeshDeformPNTOperator()
{
    type = 28;
}
}   // namespace f4m_141df7030

// @f4 0x141df7060
// hkArray<hclBoneSpaceDeformer::LocalBlockPNT,hkContainerHeapAllocator>::~hkArray<hclBoneSpaceDeformer::LocalBlockPNT,hkContainerHeapAllocator>   hkarray.inl:533
namespace f4m_141df7070 {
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
        alloc->bufFree(self->m_data, (self->m_capacityAndFlags & 0x3fffffff) * 512);
    }
    self->m_data = 0;
    self->m_capacityAndFlags = 0x80000000;
}
}   // namespace f4m_141df7070

// @f4 0x141df70c0
// hkArray<hclBoneSpaceDeformer::LocalBlockUnpackedPNT,hkContainerHeapAllocator>::~hkArray<hclBoneSpaceDeformer::LocalBlockUnpackedPNT,hkContainerHeapAllocator>   hkarray.inl:533
namespace f4m_141df70d0 {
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
        alloc->bufFree(self->m_data, (self->m_capacityAndFlags & 0x3fffffff) * 768);
    }
    self->m_data = 0;
    self->m_capacityAndFlags = 0x80000000;
}
}   // namespace f4m_141df70d0

// @f4 0x141df7150
// hclBoneSpaceMeshMeshDeformPNTOperator::operator delete   hclbonespacemeshmeshdeformpntoperator.h:21
namespace f4m_141df7160 {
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
void hclBoneSpaceMeshMeshDeformPNTOperator_op_delete(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace f4m_141df7160

// @f4 0x141df71a0
// hclBoneSpaceMeshMeshDeformPNTOperator::`scalar deleting destructor'
namespace f4m_141df71b0 {
void hclBoneSpaceMeshMeshDeformPNTOperator_dtor(void* object);
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
extern unsigned long hkMemoryRouter_s_memoryRouter;
typedef void (*FreePhysicsStorage)(void*, void*, uint32_t);

// src: RTTI hclBoneSpaceMeshMeshDeformPNTOperator; REASONED destroys the object and conditionally releases its storage.
void* DeletehclBoneSpaceMeshMeshDeformPNTOperator(void* object, uint32_t flags) {
    hclBoneSpaceMeshMeshDeformPNTOperator_dtor(object);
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
}   // namespace f4m_141df71b0

// @f4 0x141df7200
// hkArrayBase<hclBoneSpaceDeformer::LocalBlockPNT>::_clearAndDeallocate   hkarray.inl:169
namespace f4m_141df7210 {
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

void hkArrayBase_clearAndDeallocate(hkArray48* self, hkMemoryAllocator* alloc) {
    self->m_size = 0;
    if (self->m_capacityAndFlags >= 0) {
        alloc->bufFree(self->m_data, (self->m_capacityAndFlags & 0x3fffffff) * 512);
    }
    self->m_data = 0;
    self->m_capacityAndFlags = 0x80000000;
}
}   // namespace f4m_141df7210

// @f4 0x141df7260
// hkArrayBase<hclBoneSpaceDeformer::LocalBlockUnpackedPNT>::_clearAndDeallocate   hkarray.inl:169
namespace f4m_141df7270 {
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
    struct LocalBlockUnpackedPNT {
        uint8_t data[0x300];  // src: reasoned (the size the code uses)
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
void hkArrayBase<hclBoneSpaceDeformer::LocalBlockUnpackedPNT>::_clearAndDeallocate(hkMemoryAllocator& allocator)
{
    m_size = 0;
    if (m_capacityAndFlags >= 0) {
        allocator.bufFree(m_data, (m_capacityAndFlags & CAPACITY_MASK) * static_cast<int>(sizeof(hclBoneSpaceDeformer::LocalBlockUnpackedPNT)));
    }
    m_data = 0;
    m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}
}   // namespace f4m_141df7270

// @f4 0x141df72d0
// hkArray<hclBoneSpaceDeformer::LocalBlockPNT,hkContainerHeapAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_141df72e0 {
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
        alloc->bufFree(self->m_data, (self->m_capacityAndFlags & 0x3fffffff) * 512);
    }
    self->m_data = 0;
    self->m_capacityAndFlags = 0x80000000;
}
}   // namespace f4m_141df72e0

// @f4 0x141df7330
// hkArray<hclBoneSpaceDeformer::LocalBlockUnpackedPNT,hkContainerHeapAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_141df7340 {
class MemoryAllocator
{
public:
    virtual ~MemoryAllocator();
    virtual void* BlockAlloc(int32_t bytes);
    virtual void BlockFree(void* memory, int32_t bytes);
    virtual void* BufferAlloc(int32_t& bytes);
    virtual void BufferFree(void* memory, int32_t bytes);
};

extern MemoryAllocator hkContainerHeapAllocator_s_alloc;

inline MemoryAllocator* ArrayAllocator()
{
    return &hkContainerHeapAllocator_s_alloc;
}

struct RecordArray
{
    void* data;
    int32_t size;
    int32_t capacityAndFlags;
};

void hkArray_clearAndDeallocate_2(RecordArray* records)
{
    int32_t capacityAndFlags = records->capacityAndFlags;
    records->size = 0;
    if (capacityAndFlags >= 0)
    {
        uint32_t capacity = static_cast<uint32_t>(capacityAndFlags) & 0x3fffffffu;
        ArrayAllocator()->BufferFree(records->data, static_cast<int32_t>(capacity * 0x300u));
    }
    records->data = 0;
    records->capacityAndFlags = INT32_MIN;
}
}   // namespace f4m_141df7340

// @f4 0x142b0b570
// `dynamic initializer for 'hclBoneSpaceMeshMeshDeformPNTOperatorClass''   hclbonespacemeshmeshdeformpntoperatorreflection.cpp:62
namespace f4m_142b0b580 {
extern const char hclBoneSpaceMeshMeshDeformPNTOperatorClass_Members[];
extern unsigned char hclBoneSpaceMeshMeshDeformOperatorClass[];
extern unsigned char hclBoneSpaceMeshMeshDeformPNTOperatorClass_f[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, const char*, uint32_t, int64_t, int64_t, int, uint32_t);

void init_hclBoneSpaceMeshMeshDeformPNTOperatorClass()
{
    hkClass_ctor(hclBoneSpaceMeshMeshDeformPNTOperatorClass_f, "hclBoneSpaceMeshMeshDeformPNTOperator", hclBoneSpaceMeshMeshDeformOperatorClass, 184, 0, 0, 0, 0, hclBoneSpaceMeshMeshDeformPNTOperatorClass_Members, 2, 0, 0, 0, 1);
}
}   // namespace f4m_142b0b580

// @f4 0x142b0b5e0
// `dynamic initializer for 'hclBoneSpaceMeshMeshDeformPNTOperatorTypeInfo''   hclbonespacemeshmeshdeformpntoperatorreflection.cpp:104
namespace f4m_142b0b5f0 {
extern const void* hclBoneSpaceMeshMeshDeformPNTOperatorTypeInfo_f;
extern const void* DAT_146571188;
extern void (*DAT_146571190)();
extern void (*DAT_146571198)();
extern void* DAT_1465711a0;
extern unsigned __int64 DAT_1465711a8;
extern char DAT_142e85f90[];
extern char DAT_142e85fb8[];
void* getVtablehclBoneSpaceMeshMeshDeformPNTOperator();
void finishLoadedObjecthclBoneSpaceMeshMeshDeformPNTOperator();
void cleanupLoadedObjecthclBoneSpaceMeshMeshDeformPNTOperator_f();

void init_hclBoneSpaceMeshMeshDeformPNTOperatorTypeInfo()
{
	void* pResult = getVtablehclBoneSpaceMeshMeshDeformPNTOperator();
	hclBoneSpaceMeshMeshDeformPNTOperatorTypeInfo_f = DAT_142e85f90;
	DAT_146571188 = DAT_142e85fb8;
	DAT_146571190 = finishLoadedObjecthclBoneSpaceMeshMeshDeformPNTOperator;
	DAT_146571198 = cleanupLoadedObjecthclBoneSpaceMeshMeshDeformPNTOperator_f;
	DAT_1465711a0 = pResult;
	DAT_1465711a8 = 0xb8;
}
}   // namespace f4m_142b0b5f0
