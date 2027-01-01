#include "f4_common.h"
#include <limits.h>
#include <new>
#include <stdint.h>

// @f4 0x141dfcaf0
// cleanupLoadedObjecthclMoveParticlesOperatorVertexParticlePair   hclmoveparticlesoperatorreflection.cpp:80
namespace f4m_141dfcb00 {
// Does nothing (an empty override or callback).
void cleanupLoadedObjecthclMoveParticlesOperatorVertexParticlePair_f()
{
}
}   // namespace f4m_141dfcb00

// @f4 0x141dfcb40
// cleanupLoadedObjecthclMoveParticlesOperator   hclmoveparticlesoperatorreflection.cpp:136
namespace f4m_141dfcb50 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthclMoveParticlesOperator_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141dfcb50

// @f4 0x141dfcb50
// getVtablehclMoveParticlesOperator   hclmoveparticlesoperatorreflection.cpp:140
namespace f4m_141dfcb60 {
// vftables (src: RTTI): hclConstraintSet and hclAntiPinchConstraintSet.
extern const void* const DAT_142e858f8[];
extern const void* const DAT_142e89188[];

// hkStringPtr finish-loading constructor (hkFinishLoadedObjectFlag).
void hkStringPtr_ctor(void* string, int32_t finishing);

// A finish-loaded hclAntiPinchConstraintSet laid out on the stack.
struct ConstraintSet141dfcb60 {
    const void* const* vftable;  // 00
    char pad08[8];
    char name[0x30];             // 10
};

// The vftable of hclAntiPinchConstraintSet, found by finish-constructing a temporary (Havok vtable registry helper).
const void* const* getVtablehclMoveParticlesOperator_f()
{
    ConstraintSet141dfcb60 object;
    object.vftable = DAT_142e858f8;
    hkStringPtr_ctor(object.name, 0);
    return DAT_142e89188;
}
}   // namespace f4m_141dfcb60

// @f4 0x141dfcbb0
// hclMoveParticlesOperator::hclMoveParticlesOperator   hclmoveparticlesoperator.h:109
namespace f4m_141dfcbc0 {
// The default constructor of hclMoveParticlesOperator: the hclOperator part sets its vtable and builds its name string, then the class
// sets its own vtable and its type (11).  src: RTTI (the vtables it stores); Havok SDK class names

// The name string of a Havok object. Its out-of-line constructor (0x1414b01b0) has no bound name yet, so this
// stand-in only forwards to it.
struct NameString_141dfcbc0 {
    NameString_141dfcbc0() { hkStringPtr_ctor(); }

    void hkStringPtr_ctor();  // the string's constructor body

    const char* text;  // 00
};

// src: RTTI (Havok cloth)
class hclOperator {
public:
    hclOperator() {}
    virtual ~hclOperator();

    uint64_t           unk08;  // 08
    NameString_141dfcbc0   name;   // 10
    uint32_t           type;   // 18
};

// src: RTTI (Havok cloth)
class hclMoveParticlesOperator : public hclOperator {
public:
    hclMoveParticlesOperator();
    virtual ~hclMoveParticlesOperator();
};

hclMoveParticlesOperator::hclMoveParticlesOperator()
{
    type = 11;
}
}   // namespace f4m_141dfcbc0

// @f4 0x141dfcbf0
// hkArray<hclMoveParticlesOperator::VertexParticlePair,hkContainerHeapAllocator>::~hkArray<hclMoveParticlesOperator::VertexParticlePair,hkContainerHeapAllocator>   hkarray.inl:533
namespace f4m_141dfcc00 {
// src: Havok 2014.1.0 SDK
// The virtual slots of hkMemoryAllocator up to bufFree, in the SDK's declaration order.
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

// src: Havok 2014.1.0 SDK
// The array header of hkArray: element storage, element count, and capacity with flag bits.
struct hkArrayBase {
    void* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// src: Havok 2014.1.0 SDK
const int CAPACITY_MASK = 0x3FFFFFFF;
const int DONT_DEALLOCATE_FLAG = (int)0x80000000;

// Empties the array, frees its storage unless the array does not own it, then leaves it with no storage.
void hkArray_dtor(hkArrayBase* array)
{
    int capacityAndFlags = array->m_capacityAndFlags;
    array->m_size = 0;

    if (capacityAndFlags >= 0)
    {
        int numBytes = (capacityAndFlags & CAPACITY_MASK) * 4;
        hkMemoryAllocator* allocator = &hkContainerHeapAllocator_s_alloc;
        allocator->bufFree(array->m_data, numBytes);
    }

    array->m_data = 0;
    array->m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}
}   // namespace f4m_141dfcc00

// @f4 0x141dfcc60
// hclMoveParticlesOperator::~hclMoveParticlesOperator   hclmoveparticlesoperator.h:35
namespace f4m_141dfcc70 {
// Havok's memory allocator interface.  src: RTTI; layout: Havok SDK
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes) throw();
};

// The allocator Havok containers use (hkContainerHeapAllocator::s_alloc).  src: Havok SDK
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

// Returns a container buffer to the container allocator.  src: Havok SDK (hkContainerHeapAllocator)
inline void FreeBuffer(void* p, int numBytes) throw()
{
    hkMemoryAllocator* allocator = &hkContainerHeapAllocator_s_alloc;
    allocator->bufFree(p, numBytes);
}

// A Havok dynamic array; capacity's top bit means the buffer is not owned.  src: Havok SDK
template <class T>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    ~hkArray() throw()
    {
        m_size = 0;
        if (m_capacityAndFlags >= 0) {
            FreeBuffer(m_data, (m_capacityAndFlags & 0x3fffffff) * sizeof(T));
        }
        m_data = 0;
        m_capacityAndFlags = 0x80000000;
    }
};

struct hkStringPtr;
void hkStringPtr_dtor(hkStringPtr* string) throw();

// A string pointer whose low bit marks ownership.  src: Havok SDK
struct hkStringPtr {
    const char* m_stringAndFlag;
    ~hkStringPtr() throw() { hkStringPtr_dtor(this); }
};

// src: RTTI; layout: Havok SDK
class hkBaseObject {
public:
    virtual ~hkBaseObject() {}
};

// A cloth operator.  src: RTTI; layout: Havok SDK
class hclOperator : public hkBaseObject {
public:
    virtual ~hclOperator() throw() {}

    uint32_t m_memSizeAndFlags;
    uint32_t m_referenceCount;
    hkStringPtr m_name;
    uint32_t m_operatorID;
};

// src: RTTI
class hclMoveParticlesOperator : public hclOperator {
public:
    virtual ~hclMoveParticlesOperator() throw();

    hkArray<uint32_t> m_entries;
};

hclMoveParticlesOperator::~hclMoveParticlesOperator() throw()
{
}
}   // namespace f4m_141dfcc70

// @f4 0x141dfccf0
// hclMoveParticlesOperator::operator delete   hclmoveparticlesoperator.h:28
namespace f4m_141dfcd00 {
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
void hclMoveParticlesOperator_op_delete(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace f4m_141dfcd00

// @f4 0x141dfcd40
// hclMoveParticlesOperator::`scalar deleting destructor'
namespace f4m_141dfcd50 {
// Header Havok puts in front of every reference-counted allocation; the high half of
// m_memSizeAndRefCount remembers the block size.
// src: PDB 1.10.155 hkReferencedObject
struct hkReferencedObject
{
    unsigned char padding[0xa];
    unsigned short m_memSizeAndFlags;
};

// src: PDB 1.10.155 hkMemoryAllocator
struct hkMemoryAllocator
{
    virtual void* blockAlloc(int numBytes);
    virtual void* fastBlockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
};

// The per-thread router; slot 11 is the heap allocator.
// src: PDB 1.10.155 hkMemoryRouter
struct hkMemoryRouter
{
    unsigned char stack[0x50];
    hkMemoryAllocator* m_temp;
    hkMemoryAllocator* m_heap;
};

extern "C"
{
    extern unsigned hkMemoryRouter_s_memoryRouter;
    __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);
}

extern void hclMoveParticlesOperator_dtor(hkReferencedObject* p);

// hclMoveParticlesOperator scalar deleting destructor: destroys the object and, when the
// flags ask for it, returns its storage to the thread's heap allocator.
// src: RTTI hclMoveParticlesOperator
hkReferencedObject* hclMoveParticlesOperator_scalar_deleting_destructor(hkReferencedObject* p, int flags)
{
    hclMoveParticlesOperator_dtor(p);
    if (flags & 1)
    {
        unsigned int size = 56;
        if (p->m_memSizeAndFlags != (unsigned short)0xffff)
            size = p->m_memSizeAndFlags;

        hkMemoryRouter* router = (hkMemoryRouter*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
        router->m_heap->blockFree(p, (int)size);
    }
    return p;
}
}   // namespace f4m_141dfcd50

// @f4 0x141dfcda0
// hkArrayBase<hclMoveParticlesOperator::VertexParticlePair>::_clearAndDeallocate   hkarray.inl:169
namespace f4m_141dfcdb0 {
typedef float Element;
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
    void hkArrayBase_clearAndDeallocate(Allocator& allocator);
};
// src: New Vegas Havok array clear/deallocate reference; concrete original type unknown.
void Array::hkArrayBase_clearAndDeallocate(Allocator& allocator) {
    count = 0;
    if ((capacity & 0x80000000) == 0)
        allocator.ReturnMemory(data, (capacity & 0x3fffffff) * sizeof(Element));
    data = 0;
    capacity = 0x80000000;
}
}   // namespace f4m_141dfcdb0

// @f4 0x141dfce10
// hkArray<hclMoveParticlesOperator::VertexParticlePair,hkContainerHeapAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_141dfce20 {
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
        hkContainerHeapAllocator_s_alloc[4](&hkContainerHeapAllocator_s_alloc, array->data, (capacityAndFlags & 0x3fffffffu) * 4);
    }
    array->data = nullptr;
    array->capacityAndFlags = INT32_MIN;
}
}   // namespace f4m_141dfce20

// @f4 0x142b0ccc0
// `dynamic initializer for 'hclMoveParticlesOperatorClass''   hclmoveparticlesoperatorreflection.cpp:120
namespace f4m_142b0ccd0 {
extern char hclMoveParticlesOperatorClass_f;
extern char hclOperatorClass;
extern char hclMoveParticlesOperatorEnums;
extern char hclMoveParticlesOperatorClass_Members;

extern void hkClass_ctor(void* registry, const char* name, void* owner, int size,
                          void* a5, int a6, void* a7, int a8, void* a9, int a10,
                          void* a11, void* a12, int a13, int a14);

void init_hclMoveParticlesOperatorClass(void)
{
    hkClass_ctor(&hclMoveParticlesOperatorClass_f, "hclMoveParticlesOperator", &hclOperatorClass, 0x38,
                  nullptr, 0, &hclMoveParticlesOperatorEnums, 1, &hclMoveParticlesOperatorClass_Members, 3,
                  nullptr, nullptr, 0, 0);
}
}   // namespace f4m_142b0ccd0

// @f4 0x142b0cd30
// `dynamic initializer for 'hclMoveParticlesOperatorTypeInfo''   hclmoveparticlesoperatorreflection.cpp:162
namespace f4m_142b0cd40 {
extern const void* hclMoveParticlesOperatorTypeInfo_f;
extern const void* DAT_1465720a8;
extern void (*DAT_1465720b0)();
extern void (*DAT_1465720b8)();
extern void* DAT_1465720c0;
extern unsigned __int64 DAT_1465720c8;
extern char DAT_142ddf970[];
extern char DAT_142e89220[];
void* getVtablehclMoveParticlesOperator_f();
void finishLoadedObjecthclMoveParticlesOperator();
void cleanupLoadedObjecthclMoveParticlesOperator_f();

void init_hclMoveParticlesOperatorTypeInfo()
{
	void* pResult = getVtablehclMoveParticlesOperator_f();
	hclMoveParticlesOperatorTypeInfo_f = DAT_142ddf970;
	DAT_1465720a8 = DAT_142e89220;
	DAT_1465720b0 = finishLoadedObjecthclMoveParticlesOperator;
	DAT_1465720b8 = cleanupLoadedObjecthclMoveParticlesOperator_f;
	DAT_1465720c0 = pResult;
	DAT_1465720c8 = 0x38;
}
}   // namespace f4m_142b0cd40

// @f4 0x142b0cd90
// `dynamic initializer for 'hclMoveParticlesOperatorVertexParticlePairClass''   hclmoveparticlesoperatorreflection.cpp:70
namespace f4m_142b0cda0 {
extern unsigned char hclMoveParticlesOperator_VertexParticlePairClass_Members[];
extern unsigned char hclMoveParticlesOperatorVertexParticlePairClass_f[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hclMoveParticlesOperatorVertexParticlePairClass()
{
    hkClass_ctor(hclMoveParticlesOperatorVertexParticlePairClass_f, "hclMoveParticlesOperatorVertexParticlePair", 0, 4, 0, 0, 0, 0, hclMoveParticlesOperator_VertexParticlePairClass_Members, 2, 0, 0, 0, 0);
}
}   // namespace f4m_142b0cda0
