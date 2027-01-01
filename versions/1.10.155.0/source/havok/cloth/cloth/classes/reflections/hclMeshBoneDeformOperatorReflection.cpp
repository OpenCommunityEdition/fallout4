#include "f4_common.h"
#include <limits.h>
#include <new>
#include <stdint.h>

// @f4 0x141dfc300
// cleanupLoadedObjecthclMeshBoneDeformOperatorTriangleBonePair   hclmeshbonedeformoperatorreflection.cpp:69
namespace f4m_141dfc310 {
// Does nothing (an empty override or callback).
void cleanupLoadedObjecthclMeshBoneDeformOperatorTriangleBonePair_f()
{
}
}   // namespace f4m_141dfc310

// @f4 0x141dfc350
// cleanupLoadedObjecthclMeshBoneDeformOperator   hclmeshbonedeformoperatorreflection.cpp:126
namespace f4m_141dfc360 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthclMeshBoneDeformOperator_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141dfc360

// @f4 0x141dfc3c0
// hclMeshBoneDeformOperator::hclMeshBoneDeformOperator   hclmeshbonedeformoperator.h:109
namespace f4m_141dfc3d0 {
// The default constructor of hclMeshBoneDeformOperator: the hclOperator part sets its vtable and builds its name string, then the class
// sets its own vtable and its type (16).  src: RTTI (the vtables it stores); Havok SDK class names

// The name string of a Havok object. Its out-of-line constructor (0x1414b01b0) has no bound name yet, so this
// stand-in only forwards to it.
struct NameString_141dfc3d0 {
    NameString_141dfc3d0() { hkStringPtr_ctor(); }

    void hkStringPtr_ctor();  // the string's constructor body

    const char* text;  // 00
};

// src: RTTI (Havok cloth)
class hclOperator {
public:
    hclOperator() {}
    virtual ~hclOperator();

    uint64_t           unk08;  // 08
    NameString_141dfc3d0   name;   // 10
    uint32_t           type;   // 18
};

// src: RTTI (Havok cloth)
class hclMeshBoneDeformOperator : public hclOperator {
public:
    hclMeshBoneDeformOperator();
    virtual ~hclMeshBoneDeformOperator();
};

hclMeshBoneDeformOperator::hclMeshBoneDeformOperator()
{
    type = 16;
}
}   // namespace f4m_141dfc3d0

// @f4 0x141dfc400
// hkArray<hclMeshBoneDeformOperator::TriangleBonePair,hkContainerHeapAllocator>::~hkArray<hclMeshBoneDeformOperator::TriangleBonePair,hkContainerHeapAllocator>   hkarray.inl:533
namespace f4m_141dfc410 {
struct hkMemoryAllocator;

struct hkMemoryAllocatorVtbl {
    void* reserved[4];
    void (*bufFree)(hkMemoryAllocator* allocator, void* p, int numBytes);
};

struct hkMemoryAllocator {
    hkMemoryAllocatorVtbl* vtbl;
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

template <typename T>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    ~hkArray()
    {
        m_size = 0;
        if (m_capacityAndFlags >= 0) {
            hkContainerHeapAllocator_s_alloc.vtbl->bufFree(&hkContainerHeapAllocator_s_alloc, m_data, (m_capacityAndFlags & 0x3fffffff) * sizeof(T));
        }
        m_data = 0;
        m_capacityAndFlags = 0x80000000;
    }
};

// An 80-byte array element whose type is not identified yet.
struct hkArrayElement141dfc410 {
    char data[0x50];
};

// src: reasoned name (hkArray<T>::~hkArray for an 80-byte element: frees the buffer and resets the array)
void hkArray141dfc410_Destroy(hkArray<hkArrayElement141dfc410>* array)
{
    array->~hkArray();
}
}   // namespace f4m_141dfc410

// @f4 0x141dfc470
// hclMeshBoneDeformOperator::~hclMeshBoneDeformOperator   hclmeshbonedeformoperator.h:34
namespace f4m_141dfc480 {
struct ArrayAllocator;
struct AllocatorVtable {void* slots[4];void (*FreeArray)(ArrayAllocator*,void*,unsigned);};
struct ArrayAllocator {AllocatorVtable* vtable;void FreeArray(void* data,unsigned size){vtable->FreeArray(this,data,size);}};
extern ArrayAllocator hkContainerHeapAllocator_s_alloc;
struct ArrayStorage {void* data;int count;unsigned capacity;void release(unsigned elementSize){unsigned cap=capacity;count=0;if((cap&0x80000000u)==0)hkContainerHeapAllocator_s_alloc.FreeArray(data,(cap&0x3fffffffu)*elementSize);data=0;capacity=0x80000000u;}};
extern void* DAT_142e88d48[];extern void* DAT_142e858f8[];extern void* DAT_142c4a7c0[];
struct Subobject {unsigned long long unk00,unk08,unk10;void hkStringPtr_dtor();};
struct Owner{void* vtable;unsigned long long unk08;Subobject sub;ArrayStorage first,second;void hclMeshBoneDeformOperator_dtor();};
void Owner::hclMeshBoneDeformOperator_dtor(){vtable=DAT_142e88d48;second.release(2);first.release(80);vtable=DAT_142e858f8;sub.hkStringPtr_dtor();vtable=DAT_142c4a7c0;}
}   // namespace f4m_141dfc480

// @f4 0x141dfc530
// hclMeshBoneDeformOperator::operator delete   hclmeshbonedeformoperator.h:27
namespace f4m_141dfc540 {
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
void hclMeshBoneDeformOperator_op_delete(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace f4m_141dfc540

// @f4 0x141dfc580
// hclMeshBoneDeformOperator::`scalar deleting destructor'
namespace f4m_141dfc590 {
void hclMeshBoneDeformOperator_dtor(void* object);
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
extern unsigned long hkMemoryRouter_s_memoryRouter;
typedef void (*FreePhysicsStorage)(void*, void*, uint32_t);

// src: RTTI hclMeshBoneDeformOperator; REASONED destroys the object and conditionally releases its storage.
void* DeletehclMeshBoneDeformOperator(void* object, uint32_t flags) {
    hclMeshBoneDeformOperator_dtor(object);
    if (flags & 1) {
        uint16_t storedSize = *reinterpret_cast<uint16_t*>(static_cast<unsigned char*>(object) + 0xA);
        const uint32_t size = storedSize == 0xFFFF ? 72 : storedSize;
        auto context = static_cast<unsigned char*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        void* allocator = *reinterpret_cast<void**>(context + 0x58);
        auto methods = *static_cast<FreePhysicsStorage**>(allocator);
        methods[2](allocator, object, size);
    }
    return object;
}
}   // namespace f4m_141dfc590

// @f4 0x141dfc5e0
// hkArrayBase<hclMeshBoneDeformOperator::TriangleBonePair>::_clearAndDeallocate   hkarray.inl:169
namespace f4m_141dfc5f0 {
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

// src: RTTI (class key)
class hclMeshBoneDeformOperator {
public:
    // class key unknown (no RTTI)
    struct TriangleBonePair {
        uint8_t data[0x50];  // src: reasoned (the size the code uses)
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
void hkArrayBase<hclMeshBoneDeformOperator::TriangleBonePair>::_clearAndDeallocate(hkMemoryAllocator& allocator)
{
    m_size = 0;
    if (m_capacityAndFlags >= 0) {
        allocator.bufFree(m_data, (m_capacityAndFlags & CAPACITY_MASK) * static_cast<int>(sizeof(hclMeshBoneDeformOperator::TriangleBonePair)));
    }
    m_data = 0;
    m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}
}   // namespace f4m_141dfc5f0

// @f4 0x141dfc640
// hkArray<hclMeshBoneDeformOperator::TriangleBonePair,hkContainerHeapAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_141dfc650 {
struct hkMemoryAllocator;

struct hkMemoryAllocatorVtbl {
    void* reserved[4];
    void (*bufFree)(hkMemoryAllocator* allocator, void* p, int numBytes);
};

struct hkMemoryAllocator {
    hkMemoryAllocatorVtbl* vtbl;
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

template <typename T>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    ~hkArray()
    {
        m_size = 0;
        if (m_capacityAndFlags >= 0) {
            hkContainerHeapAllocator_s_alloc.vtbl->bufFree(&hkContainerHeapAllocator_s_alloc, m_data, (m_capacityAndFlags & 0x3fffffff) * sizeof(T));
        }
        m_data = 0;
        m_capacityAndFlags = 0x80000000;
    }
};

// An 80-byte array element whose type is not identified yet.
struct hkArrayElement141dfc650 {
    char data[0x50];
};

// src: reasoned name (hkArray<T>::~hkArray for an 80-byte element: frees the buffer and resets the array)
void hkArray141dfc650_Destroy(hkArray<hkArrayElement141dfc650>* array)
{
    array->~hkArray();
}
}   // namespace f4m_141dfc650

// @f4 0x142b0ca30
// `dynamic initializer for 'hclMeshBoneDeformOperatorClass''   hclmeshbonedeformoperatorreflection.cpp:110
namespace f4m_142b0ca40 {
extern unsigned char hclMeshBoneDeformOperatorClass_Members[];
extern unsigned char hclOperatorClass[];
extern unsigned char hclMeshBoneDeformOperatorClass_f[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hclMeshBoneDeformOperatorClass()
{
    hkClass_ctor(hclMeshBoneDeformOperatorClass_f, "hclMeshBoneDeformOperator", hclOperatorClass, 72, 0, 0, 0, 0, hclMeshBoneDeformOperatorClass_Members, 4, 0, 0, 0, 0);
}
}   // namespace f4m_142b0ca40

// @f4 0x142b0caa0
// `dynamic initializer for 'hclMeshBoneDeformOperatorTriangleBonePairClass''   hclmeshbonedeformoperatorreflection.cpp:59
namespace f4m_142b0cab0 {
extern unsigned char hclMeshBoneDeformOperator_TriangleBonePairClass_Members[];
extern unsigned char hclMeshBoneDeformOperatorTriangleBonePairClass_f[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hclMeshBoneDeformOperatorTriangleBonePairClass()
{
    hkClass_ctor(hclMeshBoneDeformOperatorTriangleBonePairClass_f, "hclMeshBoneDeformOperatorTriangleBonePair", 0, 80, 0, 0, 0, 0, hclMeshBoneDeformOperator_TriangleBonePairClass_Members, 3, 0, 0, 0, 0);
}
}   // namespace f4m_142b0cab0

// @f4 0x142b0cb00
// `dynamic initializer for 'hclMeshBoneDeformOperatorTypeInfo''   hclmeshbonedeformoperatorreflection.cpp:152
namespace f4m_142b0cb10 {
typedef void (*FinishObject)(void*, int);
typedef void (*CleanupObject)(void*);

struct ClothTypeInfo
{
    const char* name;
    const char* scopedName;
    FinishObject finish;
    CleanupObject cleanup;
    const void* vtable;
    size_t size;

    void Initialize(const char* typeName, const char* scopedTypeName, FinishObject finishObject,
                    CleanupObject cleanupObject, const void* virtualTable, size_t objectSize)
    {
        name = typeName;
        scopedName = scopedTypeName;
        finish = finishObject;
        cleanup = cleanupObject;
        vtable = virtualTable;
        size = objectSize;
    }
};

extern ClothTypeInfo hclMeshBoneDeformOperatorTypeInfo_f;
void finishLoadedObjecthclMeshBoneDeformOperator(void* object, int finishing);
void cleanupLoadedObjecthclMeshBoneDeformOperator_2(void* object);
const void* getVtablehclMeshBoneDeformOperator();

void init_hclMeshBoneDeformOperatorTypeInfo()
{
    hclMeshBoneDeformOperatorTypeInfo_f.Initialize("hclMeshBoneDeformOperator", "!hclMeshBoneDeformOperator",
                             finishLoadedObjecthclMeshBoneDeformOperator, cleanupLoadedObjecthclMeshBoneDeformOperator_2, getVtablehclMeshBoneDeformOperator(), 0x48);
}
}   // namespace f4m_142b0cb10
