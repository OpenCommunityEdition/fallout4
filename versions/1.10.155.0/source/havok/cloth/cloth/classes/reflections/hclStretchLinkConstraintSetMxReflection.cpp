#include "f4_common.h"
#include <new>
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <stdint.h>

// @f4 0x141e032c0
// cleanupLoadedObjecthclStretchLinkConstraintSetMxBatch   hclstretchlinkconstraintsetmxreflection.cpp:71
namespace f4m_141e032d0 {
// Does nothing (an empty override or callback).
void cleanupLoadedObjecthclStretchLinkConstraintSetMxBatch_f()
{
}
}   // namespace f4m_141e032d0

// @f4 0x141e032d0
// cleanupLoadedObjecthclStretchLinkConstraintSetMxSingle   hclstretchlinkconstraintsetmxreflection.cpp:119
namespace f4m_141e032e0 {
// Does nothing (an empty override or callback).
void cleanupLoadedObjecthclStretchLinkConstraintSetMxSingle_f()
{
}
}   // namespace f4m_141e032e0

// @f4 0x141e032e0
// finishLoadedObjecthclStretchLinkConstraintSetMx   hclstretchlinkconstraintsetmxreflection.cpp:168
namespace f4m_141e032f0 {
extern "C" void hkStringPtr_ctor(void* p);

// src: RTTI (vtable of the cloth constraint-set base)
class hclConstraintSet {
public:
    hclConstraintSet() {}
    virtual void update() {}
    uint64_t m_padding;
};

// src: RTTI (secondary base of the stretch-link constraint set)
class EmptyBase {
public:
    EmptyBase() { hkStringPtr_ctor(this); }
    uint64_t m_padding;
};

// src: RTTI (stretch-link constraint set with per-link maximums)
class hclStretchLinkConstraintSetMx : public hclConstraintSet, public EmptyBase {
public:
    hclStretchLinkConstraintSetMx();
    virtual void update() {}
    uint32_t m_linkCount;
};

hclStretchLinkConstraintSetMx::hclStretchLinkConstraintSetMx() {
    m_linkCount = 15;
}

// src: RTTI (in-place construction of an hclStretchLinkConstraintSetMx)
void finishLoadedObjecthclStretchLinkConstraintSetMx_f(hclStretchLinkConstraintSetMx* p) {
    if (!p) return;
    new (p) hclStretchLinkConstraintSetMx();
}
}   // namespace f4m_141e032f0

// @f4 0x141e03320
// cleanupLoadedObjecthclStretchLinkConstraintSetMx   hclstretchlinkconstraintsetmxreflection.cpp:174
namespace f4m_141e03330 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthclStretchLinkConstraintSetMx_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141e03330

// @f4 0x141e03330
// getVtablehclStretchLinkConstraintSetMx   hclstretchlinkconstraintsetmxreflection.cpp:178
namespace f4m_141e03340 {
// vftables (src: RTTI): hclConstraintSet and hclAntiPinchConstraintSet.
extern const void* const DAT_142e842b8[];
extern const void* const DAT_142e8e3a8[];

// hkStringPtr finish-loading constructor (hkFinishLoadedObjectFlag).
void hkStringPtr_ctor(void* string, int32_t finishing);

// A finish-loaded hclAntiPinchConstraintSet laid out on the stack.
struct ConstraintSet141e03340 {
    const void* const* vftable;  // 00
    char pad08[8];
    char name[0x30];             // 10
};

// The vftable of hclAntiPinchConstraintSet, found by finish-constructing a temporary (Havok vtable registry helper).
const void* const* getVtablehclStretchLinkConstraintSetMx_f()
{
    ConstraintSet141e03340 object;
    object.vftable = DAT_142e842b8;
    hkStringPtr_ctor(object.name, 0);
    return DAT_142e8e3a8;
}
}   // namespace f4m_141e03340

// @f4 0x141e033c0
// hclStretchLinkConstraintSetMx::hclStretchLinkConstraintSetMx   hclstretchlinkconstraintsetmx.h:96
namespace f4m_141e033d0 {
// The default constructor of hclStretchLinkConstraintSetMx: the hclConstraintSet part sets its vtable and builds its name string, then the class
// sets its own vtable and its type (15).  src: RTTI (the vtables it stores); Havok SDK class names

// The name string of a Havok object. Its out-of-line constructor (0x1414b01b0) has no bound name yet, so this
// stand-in only forwards to it.
struct NameString_141e033d0 {
    NameString_141e033d0() { hkStringPtr_ctor(); }

    void hkStringPtr_ctor();  // the string's constructor body

    const char* text;  // 00
};

// src: RTTI (Havok cloth)
class hclConstraintSet {
public:
    hclConstraintSet() {}
    virtual ~hclConstraintSet();

    uint64_t           unk08;  // 08
    NameString_141e033d0   name;   // 10
    uint32_t           type;   // 18
};

// src: RTTI (Havok cloth)
class hclStretchLinkConstraintSetMx : public hclConstraintSet {
public:
    hclStretchLinkConstraintSetMx();
    virtual ~hclStretchLinkConstraintSetMx();
};

hclStretchLinkConstraintSetMx::hclStretchLinkConstraintSetMx()
{
    type = 15;
}
}   // namespace f4m_141e033d0

// @f4 0x141e03400
// hkArray<hclStretchLinkConstraintSetMx::Batch,hkContainerHeapAllocator>::~hkArray<hclStretchLinkConstraintSetMx::Batch,hkContainerHeapAllocator>   hkarray.inl:533
namespace f4m_141e03410 {
struct _141e03410_Alloc {
    virtual void v0() = 0;
    virtual void v1() = 0;
    virtual void v2() = 0;
    virtual void v3() = 0;
    virtual void __fastcall Free(void* p, uint32_t bytes) = 0;
};

extern "C" uint8_t hkContainerHeapAllocator_s_alloc[];

struct _141e03410_Arr {
    void* data;
    uint32_t size;
    int32_t capAndFlags;

    // src: reasoned name
    void Clear();
};

void _141e03410_Arr::Clear() {
    int32_t cap = capAndFlags;
    size = 0;
    if (cap >= 0) {
        ((_141e03410_Alloc*)hkContainerHeapAllocator_s_alloc)->Free(data, (uint32_t)(cap & 0x3fffffff) * 0xc0);
    }
    data = 0;
    capAndFlags = (int32_t)0x80000000u;
}
}   // namespace f4m_141e03410

// @f4 0x141e03460
// hkArray<hclStretchLinkConstraintSetMx::Single,hkContainerHeapAllocator>::~hkArray<hclStretchLinkConstraintSetMx::Single,hkContainerHeapAllocator>   hkarray.inl:533
namespace f4m_141e03470 {
// Allocator interface; slot 4 frees a block of a given size.
class BlockAllocator
{
public:
    virtual void Function00();
    virtual void Function01();
    virtual void Function02();
    virtual void Function03();
    virtual void Free(void* memory, int size);
};

extern BlockAllocator hkContainerHeapAllocator_s_alloc;

// The global allocator the arrays use.
inline BlockAllocator* GetAllocator()
{
    return &hkContainerHeapAllocator_s_alloc;
}

// Array of 16-byte items; the top bit of capacityAndFlags marks storage the array does not own.
struct ItemArray
{
    void* data;                 // 0x00
    uint32_t size;              // 0x08
    uint32_t capacityAndFlags;  // 0x0c

    static const uint32_t kNotOwned = 0x80000000;
    static const uint32_t kCapacityMask = 0x3fffffff;

    int GetCapacity() const { return (int)(capacityAndFlags & kCapacityMask); }

    void hkArray_dtor();
};

// Empties the array, freeing owned storage, and leaves it without storage.
void ItemArray::hkArray_dtor()
{
    size = 0;
    if (!(capacityAndFlags & kNotOwned))
    {
        GetAllocator()->Free(data, GetCapacity() * 16);
        data = 0;
        capacityAndFlags = kNotOwned;
    }
    else
    {
        data = 0;
        capacityAndFlags = kNotOwned;
    }
}
}   // namespace f4m_141e03470

// @f4 0x141e034e0
// hclStretchLinkConstraintSetMx::~hclStretchLinkConstraintSetMx
namespace f4m_141e034f0 {
struct ArrayAllocator;
struct AllocatorVtable {void* slots[4];void (*FreeArray)(ArrayAllocator*,void*,unsigned);};
struct ArrayAllocator {AllocatorVtable* vtable;void FreeArray(void* data,unsigned size){vtable->FreeArray(this,data,size);}};
extern ArrayAllocator hkContainerHeapAllocator_s_alloc;
struct ArrayStorage {void* data;int count;unsigned capacity;void release(unsigned elementSize){unsigned cap=capacity;count=0;if((cap&0x80000000u)==0)hkContainerHeapAllocator_s_alloc.FreeArray(data,(cap&0x3fffffffu)*elementSize);data=0;capacity=0x80000000u;}};
struct Object{void* field00;void* field08;void* field10;void* field18;ArrayStorage first;ArrayStorage second;void hclConstraintSet_dtor();void hclStretchLinkConstraintSetMx_dtor();};void Object::hclStretchLinkConstraintSetMx_dtor(){second.release(16);first.release(192);hclConstraintSet_dtor();}
}   // namespace f4m_141e034f0

// @f4 0x141e03580
// hclStretchLinkConstraintSetMx::operator delete   hclstretchlinkconstraintsetmx.h:29
namespace f4m_141e03590 {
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
void hclStretchLinkConstraintSetMx_op_delete(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace f4m_141e03590

// @f4 0x141e035d0
// hclStretchLinkConstraintSetMx::`scalar deleting destructor'
namespace f4m_141e035e0 {
void hclStretchLinkConstraintSetMx_dtor(void* object);
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
extern unsigned long hkMemoryRouter_s_memoryRouter;
typedef void (*FreePhysicsStorage)(void*, void*, uint32_t);

// src: RTTI hclStretchLinkConstraintSetMx; REASONED destroys the object and conditionally releases its storage.
void* DeletehclStretchLinkConstraintSetMx(void* object, uint32_t flags) {
    hclStretchLinkConstraintSetMx_dtor(object);
    if (flags & 1) {
        uint16_t storedSize = *reinterpret_cast<uint16_t*>(static_cast<unsigned char*>(object) + 0xA);
        const uint32_t size = storedSize == 0xFFFF ? 64 : storedSize;
        auto context = static_cast<unsigned char*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        void* allocator = *reinterpret_cast<void**>(context + 0x58);
        auto methods = *static_cast<FreePhysicsStorage**>(allocator);
        methods[2](allocator, object, size);
    }
    return object;
}
}   // namespace f4m_141e035e0

// @f4 0x141e03630
// hkArrayBase<hclStretchLinkConstraintSetMx::Batch>::_clearAndDeallocate   hkarray.inl:169
namespace f4m_141e03640 {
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
class hclStretchLinkConstraintSetMx {
public:
    // class key unknown (no RTTI)
    struct Batch {
        uint8_t data[0xC0];  // src: reasoned (the size the code uses)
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
void hkArrayBase<hclStretchLinkConstraintSetMx::Batch>::_clearAndDeallocate(hkMemoryAllocator& allocator)
{
    m_size = 0;
    if (m_capacityAndFlags >= 0) {
        allocator.bufFree(m_data, (m_capacityAndFlags & CAPACITY_MASK) * static_cast<int>(sizeof(hclStretchLinkConstraintSetMx::Batch)));
    }
    m_data = 0;
    m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}
}   // namespace f4m_141e03640

// @f4 0x141e03680
// hkArrayBase<hclStretchLinkConstraintSetMx::Single>::_clearAndDeallocate   hkarray.inl:169
namespace f4m_141e03690 {
struct Element { void* agent; void* collidable; };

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
}   // namespace f4m_141e03690

// @f4 0x141e03700
// hkArray<hclStretchLinkConstraintSetMx::Batch,hkContainerHeapAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_141e03710 {
// Havok memory allocator interface; slot 4 frees a buffer of a known size.
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

// A 192-byte array element.
struct Element192
{
    uint64_t data[24];
};

// hkArray<Element192> (hkArrayBase layout: data, size, capacity with the "don't deallocate" flag in the top bit).
struct Element192Array
{
    enum
    {
        CAPACITY_MASK = 0x3fffffff,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    Element192* m_data;
    int m_size;              // 0x08
    int m_capacityAndFlags;  // 0x0c

    void hkArray_clearAndDeallocate();
};

// The container heap allocator (hkContainerHeapAllocator::s_alloc).
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

// Empties the array and returns its buffer to the container heap unless the buffer is not owned.
void Element192Array::hkArray_clearAndDeallocate()
{
    hkMemoryAllocator& allocator = hkContainerHeapAllocator_s_alloc;
    m_size = 0;
    if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        allocator.bufFree(m_data, (m_capacityAndFlags & CAPACITY_MASK) * sizeof(Element192));
    m_data = 0;
    m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}
}   // namespace f4m_141e03710

// @f4 0x141e03760
// hkArray<hclStretchLinkConstraintSetMx::Single,hkContainerHeapAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_141e03770 {
// The Havok container heap allocator; slot 4 frees a buffer.
struct HeapAllocator141e03770 {
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void BufFree(void* buffer, int32_t bytes);
};
// The allocator instance (hkContainerHeapAllocator::s_alloc).
extern char hkContainerHeapAllocator_s_alloc[];

// A 16-byte element.
struct Item141e03770 {
    float v[4];
};

// hkArray<Item>: data, size, capacity (top bit = buffer not owned).
struct HavokArray141e03770 {
    Item141e03770* data;  // 00
    int32_t size;         // 08
    int32_t capacity;     // 0C

    void hkArray_clearAndDeallocate_2();
};

// hkArray::clearAndDeallocate.
void HavokArray141e03770::hkArray_clearAndDeallocate_2()
{
    size = 0;
    if (capacity >= 0)
    {
        reinterpret_cast<HeapAllocator141e03770*>(hkContainerHeapAllocator_s_alloc)->BufFree(data, (capacity & 0x3fffffff) * static_cast<int32_t>(sizeof(Item141e03770)));
    }
    data = NULL;
    capacity = static_cast<int32_t>(0x80000000);
}
}   // namespace f4m_141e03770

// @f4 0x142b0f420
// `dynamic initializer for 'hclStretchLinkConstraintSetMxBatchClass''   hclstretchlinkconstraintsetmxreflection.cpp:61
namespace f4m_142b0f430 {
extern unsigned char hclStretchLinkConstraintSetMx_BatchClass_Members[];
extern unsigned char hclStretchLinkConstraintSetMxBatchClass_f[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hclStretchLinkConstraintSetMxBatchClass()
{
    hkClass_ctor(hclStretchLinkConstraintSetMxBatchClass_f, "hclStretchLinkConstraintSetMxBatch", 0, 192, 0, 0, 0, 0, hclStretchLinkConstraintSetMx_BatchClass_Members, 4, 0, 0, 0, 0);
}
}   // namespace f4m_142b0f430

// @f4 0x142b0f480
// `dynamic initializer for 'hclStretchLinkConstraintSetMxClass''   hclstretchlinkconstraintsetmxreflection.cpp:158
namespace f4m_142b0f490 {
extern unsigned char hclStretchLinkConstraintSetMxClass_Members[];
extern unsigned char hclConstraintSetClass[];
extern unsigned char hclStretchLinkConstraintSetMxClass_f[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hclStretchLinkConstraintSetMxClass()
{
    hkClass_ctor(hclStretchLinkConstraintSetMxClass_f, "hclStretchLinkConstraintSetMx", hclConstraintSetClass, 64, 0, 0, 0, 0, hclStretchLinkConstraintSetMxClass_Members, 2, 0, 0, 0, 0);
}
}   // namespace f4m_142b0f490

// @f4 0x142b0f4f0
// `dynamic initializer for 'hclStretchLinkConstraintSetMxSingleClass''   hclstretchlinkconstraintsetmxreflection.cpp:109
namespace f4m_142b0f500 {
struct hkClass;
struct hkClassMember;
struct hkClassEnum;

extern hkClass hclStretchLinkConstraintSetMxSingleClass_f;
extern const hkClassMember hclStretchLinkConstraintSetMx_SingleClass_Members[];

void hkClass_ctor(hkClass* klass, const char* className, const hkClass* parentClass, int objectSizeInBytes,
                   const hkClass** implementedInterfaces, int numImplementedInterfaces, const hkClassEnum* declaredEnums,
                   int numDeclaredEnums, const hkClassMember* declaredMembers, int numDeclaredMembers,
                   const void* defaults, const void* attributes, uint32_t flags, int describedVersion);

// Constructs the reflection class of hclStretchLinkConstraintSetMxSingle at startup.
void init_hclStretchLinkConstraintSetMxSingleClass()
{
    hkClass_ctor(&hclStretchLinkConstraintSetMxSingleClass_f, "hclStretchLinkConstraintSetMxSingle", 0, 0x10, 0, 0, 0, 0, hclStretchLinkConstraintSetMx_SingleClass_Members, 4, 0, 0, 0, 0);
}
}   // namespace f4m_142b0f500

// @f4 0x142b0f550
// `dynamic initializer for 'hclStretchLinkConstraintSetMxTypeInfo''   hclstretchlinkconstraintsetmxreflection.cpp:200
namespace f4m_142b0f560 {
extern const char* hclStretchLinkConstraintSetMxTypeInfo_f;
extern const char* DAT_146573b88;
extern void* DAT_146573b90;
extern void* DAT_146573b98;
extern void* DAT_146573ba0;
extern unsigned __int64 DAT_146573ba8;
void* getVtablehclStretchLinkConstraintSetMx_f();
void finishLoadedObjecthclStretchLinkConstraintSetMx_f(void* apObject);
void cleanupLoadedObjecthclStretchLinkConstraintSetMx_f(void* apObject);

void init_hclStretchLinkConstraintSetMxTypeInfo()
{
	void* pType = getVtablehclStretchLinkConstraintSetMx_f();
	hclStretchLinkConstraintSetMxTypeInfo_f = "hclStretchLinkConstraintSetMx";
	DAT_146573b88 = "!hclStretchLinkConstraintSetMx";
	DAT_146573b90 = finishLoadedObjecthclStretchLinkConstraintSetMx_f;
	DAT_146573b98 = cleanupLoadedObjecthclStretchLinkConstraintSetMx_f;
	DAT_146573ba0 = pType;
	DAT_146573ba8 = 0x40;
}
}   // namespace f4m_142b0f560
